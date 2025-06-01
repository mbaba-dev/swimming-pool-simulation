#include <format>
#include "attraction.hpp"
#include "client.hpp"
#include "time_of_day.hpp"

Attraction::Attraction(const std::string &name, unsigned capacity) :
    name(name), capacity(capacity), working_hours(std::pair<TimeOfDay, TimeOfDay>(TimeOfDay(0), TimeOfDay(0))) {}

std::string Attraction::get_name() const
{
    return name;
}

unsigned Attraction::get_capacity() const
{
    return capacity;
}

const std::vector<const Client*>& Attraction::get_current_clients() const
{
    return current_clients;
}

const std::queue<const Client*>& Attraction::get_queued_clients() const
{
    return queued_clients;
}

std::pair<TimeOfDay, TimeOfDay> Attraction::get_working_hours() const
{
    return working_hours;
}

void Attraction::set_name(std::string name)
{
    this->name = name;
}

void Attraction::set_capacity(unsigned capacity)
{
    this->capacity = capacity;
}

void Attraction::set_working_hours(const std::string& start_time, const std::string& end_time)
{
    this->working_hours = std::pair<TimeOfDay, TimeOfDay>(TimeOfDay(start_time), TimeOfDay(end_time));
}

void Attraction::set_working_hours(int start_ticks, int end_ticks)
{
    this->working_hours = std::pair<TimeOfDay, TimeOfDay>(TimeOfDay(start_ticks), TimeOfDay(end_ticks));
}

std::string to_string(const Attraction& attr)
{
    return std::format("Attraction {}; working hours: {}-{}, capacity: {}, clients: {}, queued: {}",
        attr.get_name(),
        attr.get_working_hours().first.to_string(),
        attr.get_working_hours().second.to_string(),
        attr.get_capacity(),
        attr.get_current_clients().size(),
        attr.get_queued_clients().size()
    );
}
