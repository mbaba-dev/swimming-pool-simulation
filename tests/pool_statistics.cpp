#include <iostream>
#include <cassert>
#include <fstream>
#include "../src/pool_statistics.hpp"
#include "../src/employee.hpp"
#include "../src/attraction.hpp"

class DummyEmployee : public Employee {
public:
  DummyEmployee() : Employee("dummy_employee", 1000) {}
};

class DummyAttraction : public Attraction {
public:
  DummyAttraction() : Attraction("dummy_attraction", 10) {}
};

void test_constructor() {
  std::vector<const Employee*> employees;
  std::vector<const Attraction*> attractions;
  PoolStatistics stats(employees, attractions);
  assert(stats.calculate_money_earned() == 0);
}

void test_employee_work_time() {
  DummyEmployee emp;
  std::vector<const Employee*> employees = {&emp};
  std::vector<const Attraction*> attractions;
  PoolStatistics stats(employees, attractions);

  stats.add_employee_work_time(&emp, Time(10));
  EmployeeStats emp_stats = stats.get_employee_stats(&emp);
  assert(emp_stats.work_time.get_time_in_ticks() == 10);

  stats.add_employee_work_time(&emp, Time(5));
  emp_stats = stats.get_employee_stats(&emp);
  assert(emp_stats.work_time.get_time_in_ticks() == 15);
}

void test_attraction_stats() {
  DummyAttraction attr;
  std::vector<const Employee*> employees;
  std::vector<const Attraction*> attractions = {&attr};
  PoolStatistics stats(employees, attractions);

  stats.add_attraction_open_time(&attr, Time(20));
  stats.add_attraction_number_of_entries(&attr, 5);
  stats.add_attraction_occupancy(&attr, 10);
  stats.add_attraction_occupancy(&attr, 20);

  AttractionStats attr_stats = stats.get_attraction_stats(&attr);
  assert(attr_stats.open_time.get_time_in_ticks() == 20);
  assert(attr_stats.number_of_entries == 5);
  assert(attr_stats.occupancy == 30);

  stats.set_number_of_days(2);
  double avg_occupancy = stats.calculate_average_occupancy(&attr);
  double avg_entries = stats.calculate_average_entries_per_day(&attr);
  assert(avg_occupancy == 15.0);
  assert(avg_entries == 2.5);
}

void test_money() {
  std::vector<const Employee*> employees;
  std::vector<const Attraction*> attractions;
  PoolStatistics stats(employees, attractions);

  stats.add_money_earned(100);
  assert(stats.calculate_money_earned() == 100);

  // total money spent depends on employee costs, which we cannot test without more info
  // just call the function to ensure no crash
  stats.calculate_total_money_spent();
}

void test_output_stats_to_file() {
  std::vector<const Employee*> employees;
  std::vector<const Attraction*> attractions;
  PoolStatistics stats(employees, attractions);

  const std::string filename = "test_stats_output.txt";
  stats.output_stats_to_file(filename);

  std::ifstream file(filename);
  assert(file.good());
  file.close();

  // Optionally remove the file after test
  std::remove(filename.c_str());
}

int main() {
  test_constructor();
  test_employee_work_time();
  test_attraction_stats();
  test_money();
  test_output_stats_to_file();

  std::cout << "All PoolStatistics tests passed." << std::endl;
  return 0;
}
