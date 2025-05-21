#include <format>
#include "attraction.hpp"

Attraction::Attraction(const std::string &name, unsigned capacity) :
    name(name), capacity(capacity) {}

std::string Attraction::get_name() const
{
    return name;
}

unsigned Attraction::get_capacity() const
{
    return capacity;
}

const std::vector<const void *>& Attraction::get_current_clients() const
{
    return current_clients;
}

const std::queue<const void *>& Attraction::get_queued_clients() const
{
    return queued_clients;
}

std::pair<unsigned, unsigned> Attraction::get_working_hours() const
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

void Attraction::set_working_hours(std::pair<unsigned, unsigned> hours)
{
    this->working_hours = hours;
}

std::string to_string(const Attraction& attr)
{
    return std::format("Attraction {}; working hours: {}-{}, capacity: {}, clients: {}, queued: {}",
        attr.get_name(),
        attr.get_working_hours().first,
        attr.get_working_hours().second,
        attr.get_capacity(),
        attr.get_current_clients().size(),
        attr.get_queued_clients().size()
    );
}
