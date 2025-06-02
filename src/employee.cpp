#include <format>
#include <utility>
#include "employee.hpp"
#include "time_of_day.hpp"

Employee::Employee(const std::string &name, unsigned hourly_rate_cents)
    : name(name), hourly_rate_cents(hourly_rate_cents), working_hours(std::pair<TimeOfDay, TimeOfDay>(TimeOfDay(0), TimeOfDay(0))) {}

std::string Employee::get_name() const
{
    return name;
}

unsigned Employee::get_hourly_rate_cents() const
{
    return hourly_rate_cents;
}

std::pair<TimeOfDay, TimeOfDay> Employee::get_working_hours() const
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

void Employee::set_working_hours(const std::string& start_time, const std::string& end_time)
{
    this->working_hours = std::pair<TimeOfDay, TimeOfDay>(TimeOfDay(start_time), TimeOfDay(end_time));
}

void Employee::set_working_hours(int start_ticks, int end_ticks)
{
    this->working_hours = std::pair<TimeOfDay, TimeOfDay>(TimeOfDay(start_ticks), TimeOfDay(end_ticks));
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

// TODO make pure virtual
void Employee::update(TimeOfDay current_time)
{
    (void)current_time;
}

std::string Employee::to_string() const
{
    return std::format("{}; hourly rate: {:.2f}, working hours: {}-{}, status: {}",
        get_name(),
        double(get_hourly_rate_cents()) / 100.0,
        get_working_hours().first.to_string(),
        get_working_hours().second.to_string(),
        std::string(is_busy() ? "busy" : "free")
    );
}
