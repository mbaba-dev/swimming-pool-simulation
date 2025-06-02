#include "pool_statistics.hpp"

PoolStatistics::PoolStatistics(const std::vector<const Employee*> &employees, const std::vector<const Attraction*> &attractions) {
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
