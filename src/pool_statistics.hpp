#ifndef POOL_STATISTICS_HPP
#define POOL_STATISTICS_HPP

#include <map>
#include <vector>
#include "employee.hpp"
#include "attraction.hpp"
#include "time.hpp"

struct EmployeeStats {
  Time work_time{0};
};

struct AttractionStats {
  int number_of_entries = 0;
  Time open_time{0};
  unsigned occupancy = 0; // sum of occupancies of which average can be calculated by devideing it by total number of ticks the attraction is open for
};

class PoolStatistics {
private:
  std::map<const Employee*, EmployeeStats> employee_stats_map;
  std::map<const Employee*, std::vector<unsigned>> employee_costs_map;
  std::map<const Attraction*, AttractionStats> attraction_stats_map;
  unsigned money_earned = 0;
  unsigned number_of_days = 1;

public:
  PoolStatistics();
  PoolStatistics(const std::vector<Employee*> &employees, const std::vector<Attraction*> &attractions);

  // once per day (at the start of shift)
  void add_employee_work_time(const Employee* employee, const Time &time);
  void add_attraction_open_time(const Attraction* attraction, const Time &time);

  // once accurs
  void add_attraction_number_of_entries(const Attraction* attraction, int count = 1);
  void add_money_earned(unsigned amount);

  // every tick
  void add_attraction_occupancy(const Attraction* attraction, unsigned occupancy);

  EmployeeStats get_employee_stats(const Employee* employee) const;
  AttractionStats get_attraction_stats(const Attraction* attraction) const;

  unsigned calculate_employee_total_cost(const Employee* employee) const;

  unsigned calculate_money_earned() const;
  unsigned calculate_total_money_spent() const;

  void output_stats_to_file(const std::string &file_name) const;

  void set_number_of_days(unsigned days);
  double calculate_average_occupancy(const Attraction* attraction) const;
  double calculate_average_entries_per_day(const Attraction* attraction) const;

};

#endif
