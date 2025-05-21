#include "employee.hpp"
#include <format>

Employee::Employee(const std::string &name, unsigned hourly_rate_cents)
    : name(name), hourly_rate_cents(hourly_rate_cents) {}

std::string Employee::get_name() const
{
    return name;
}

unsigned Employee::get_hourly_rate_cents() const
{
    return hourly_rate_cents;
}

std::pair<unsigned, unsigned> Employee::get_working_hours() const
{
    return working_hours;
}

void Employee::set_name(std::string name)
{
    this->name = name;
}
void Employee::set_hourly_rate_cents(unsigned rate)
{
    this->hourly_rate_cents = rate;
}
void Employee::set_working_hours(std::pair<unsigned, unsigned> hours)
{
    this->working_hours = hours;
}

bool Employee::is_busy() const
{
    return this->busy;
}

void Employee::make_busy()
{
    this->busy = true;
}

void Employee::make_free()
{
    this->busy = false;
}

std::string to_string(const Employee &emp)
{
    return std::format("Employee {}; hourly rate: {:.2f}, working hours: {}-{}, status: {}",
        emp.get_name(),
        double(emp.get_hourly_rate_cents()) / 100.0,
        emp.get_working_hours().first,
        emp.get_working_hours().second,
        std::string(emp.is_busy() ? "busy" : "free")
    );
}
