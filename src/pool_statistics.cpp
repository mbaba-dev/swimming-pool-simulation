#include "pool_statistics.hpp"
#include <fstream>
#include <iostream>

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

unsigned PoolStatistics::calculate_employee_total_cost(const Employee* employee) const {
  unsigned total_cost = 0;
  auto it = employee_costs_map.find(employee);
  if (it != employee_costs_map.end()) {
    for (unsigned cost : it->second) {
      total_cost += cost;
    }
  }
  return total_cost;
}

unsigned PoolStatistics::calculate_money_earned() const {
  return money_earned;
}

unsigned PoolStatistics::calculate_total_money_spent() const {
  unsigned total_spent = 0;
  for (const auto& pair : employee_costs_map) {
    for (unsigned cost : pair.second) {
      total_spent += cost;
    }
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

void PoolStatistics::output_stats_to_file(const std::string &file_name) const {
  std::ifstream infile(file_name);
  if (infile.good()) {
    std::cerr << "File already exists: " << file_name << ". Will not overwrite." << std::endl;
    return;
  }
  infile.close();

  std::ofstream file(file_name);
  if (!file.is_open()) {
    std::cerr << "Failed to open file for writing: " << file_name << std::endl;
    return;
  }

  unsigned total_spent = calculate_total_money_spent();
  unsigned total_earned = calculate_money_earned();
  int total_profit = int(total_earned) - int(total_spent);

  file << "total money spent\n" << total_spent << "\n";
  file << "total money earned\n" << total_earned << "\n";
  file << "total profit\n" << total_profit << "\n\n";

  file << "employees:\n";
  for (const auto& pair : employee_stats_map) {
    const Employee* employee = pair.first;
    const EmployeeStats& stats = pair.second;
    unsigned total_cost = calculate_employee_total_cost(employee);
    file << "employee: " << employee->get_name() << "\n";
    file << "total cost: " << total_cost << "\n";
    file << "total work time: " << stats.work_time.to_string() << "\n\n";
  }

  file << "attractions:\n";
  for (const auto& pair : attraction_stats_map) {
    const Attraction* attraction = pair.first;
    file << "attraction: " << attraction->get_name() << "\n";
    file << "average occupancy: " << calculate_average_occupancy(attraction) << "\n";
    file << "average number of entries per day: " << calculate_average_entries_per_day(attraction) << "\n";
    file << "total open time: " << pair.second.open_time.to_string() << "\n\n";
  }

  file.close();
}
