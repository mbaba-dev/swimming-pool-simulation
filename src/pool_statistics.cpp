#include "pool_statistics.hpp"
#include <format>
#include <sstream>

PoolStatistics::PoolStatistics() {}

PoolStatistics::PoolStatistics(const std::vector<Employee*> &employees, const std::vector<Attraction*> &attractions) {
  for (const Employee* employee : employees) {
    employee_stats_map[employee] = EmployeeStats{};
  }
  for (const Attraction* attraction : attractions) {
    attraction_stats_map[attraction] = AttractionStats{};
  }
}

void PoolStatistics::add_employee_work_time(const Employee* employee, const Time &time) {
  unsigned current_ticks = employee_stats_map[employee].work_time.get_time_in_ticks();
  employee_stats_map[employee].work_time.set_time(current_ticks + time.get_time_in_ticks());
}

void PoolStatistics::add_attraction_open_time(const Attraction* attraction, const Time &time) {
  unsigned current_ticks = attraction_stats_map[attraction].open_time.get_time_in_ticks();
  attraction_stats_map[attraction].open_time.set_time(current_ticks + time.get_time_in_ticks());
}

void PoolStatistics::add_attraction_number_of_entries(const Attraction* attraction, int count) {
  attraction_stats_map[attraction].number_of_entries += count;
}

void PoolStatistics::add_money_earned(unsigned amount) {
  money_earned += amount;
}

void PoolStatistics::add_attraction_occupancy(const Attraction* attraction, unsigned occupancy) {
  attraction_stats_map[attraction].occupancy += occupancy;
}

EmployeeStats PoolStatistics::get_employee_stats(const Employee* employee) const {
  auto it = employee_stats_map.find(employee);
  if (it != employee_stats_map.end()) {
    return it->second;
  }
  return EmployeeStats{};
}

AttractionStats PoolStatistics::get_attraction_stats(const Attraction* attraction) const {
  auto it = attraction_stats_map.find(attraction);
  if (it != attraction_stats_map.end()) {
    return it->second;
  }
  return AttractionStats{};
}

unsigned long long PoolStatistics::calculate_employee_total_cost(const Employee* employee) const {
  auto it = employee_stats_map.find(employee);
  if (it != employee_stats_map.end()) {
    return it->first->get_hourly_rate_cents() * it->second.work_time.get_time_in_ticks() * 5 / 60;
  }
  return 0;
}

unsigned long long PoolStatistics::calculate_money_earned() const {
  return money_earned;
}

unsigned long long PoolStatistics::calculate_total_money_spent() const {
  unsigned long long total_spent = 0;
  for (const auto& pair : employee_stats_map) {
    total_spent += calculate_employee_total_cost(pair.first);
  }
  return total_spent;
}

void PoolStatistics::set_number_of_days(unsigned days) {
  if (days > 0) {
    number_of_days = days;
  }
}

double PoolStatistics::calculate_average_occupancy(const Attraction* attraction) const {
  auto it = attraction_stats_map.find(attraction);
  if (it == attraction_stats_map.end()) {
    return 0.0;
  }
  const AttractionStats& stats = it->second;
  unsigned open_time_ticks = stats.open_time.get_time_in_ticks();
  if (open_time_ticks == 0) {
    return 0.0;
  }
  return double(stats.occupancy) / open_time_ticks;
}

double PoolStatistics::calculate_average_entries_per_day(const Attraction* attraction) const {
  auto it = attraction_stats_map.find(attraction);
  if (it == attraction_stats_map.end() || number_of_days == 0) {
    return 0.0;
  }
  const AttractionStats& stats = it->second;
  return double(stats.number_of_entries) / number_of_days;
}

std::string PoolStatistics::get_stats() const {
  std::stringstream ss;

  unsigned long long total_spent = calculate_total_money_spent();
  unsigned long long total_earned = calculate_money_earned();
  int long long total_profit = (long long)(total_earned) - (long long)(total_spent);

  ss << "## Simulation Statistics\n";

  ss << std::format("* Total money spent: {:.2f} PLN\n", float(total_spent) / 100.0f);
  ss << std::format("* Total money earned: {:.2f} PLN\n", float(total_earned) / 100.0f);
  ss << std::format("* Total profit: {:.2f} PLN\n\n", float(total_profit) / 100.0f);

  ss << "### Employees\n";
  for (const auto& pair : employee_stats_map) {
    const Employee* employee = pair.first;
    const EmployeeStats& stats = pair.second;
    unsigned total_cost = calculate_employee_total_cost(employee);
    ss << std::format("#### Employee: {}\n", employee->get_name());
    ss << std::format("* Total cost: {:.2f} PLN\n", float(total_cost) / 100.0f);
    ss << std::format("* Total work time: {}h\n", stats.work_time.get_hours());
  }

  ss << "\n### Attractions:\n";
  for (const auto& pair : attraction_stats_map) {
    const Attraction* attraction = pair.first;
    ss << std::format("#### Attraction: {}\n", attraction->get_name());
    ss << std::format("* Average occupancy: {:.2f}/{}\n",
      calculate_average_occupancy(attraction), attraction->get_capacity());
    ss << std::format("* Average number of entries per day: {:.1f}\n", calculate_average_entries_per_day(attraction));
    ss << std::format("* Total open time: {}h\n", pair.second.open_time.get_hours());
  }

  return ss.str();
}
