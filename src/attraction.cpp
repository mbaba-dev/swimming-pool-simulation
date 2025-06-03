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

const std::vector<Client*>& Attraction::get_current_clients() const
{
    return current_clients;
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

void Attraction::add_client(Client *client)
{
    if (has_client(client)) {
        throw std::runtime_error("Client is already on the attraction");
    }
    if (current_clients.size() >= capacity) {
        throw std::runtime_error("Attraction can't fit any more clients");
    }

    current_clients.push_back(client);
}

bool Attraction::has_client(Client *client) const
{
    return std::ranges::find(current_clients, client) != current_clients.end();
}

void Attraction::remove_client(Client *client)
{
    auto it = std::ranges::find(current_clients, client);
    if (it == current_clients.end()) {
        throw std::runtime_error("Client not instructed by this instructor");
    }

    current_clients.erase(it);
}

unsigned Attraction::get_clients_count() const
{
    return current_clients.size();
}

void Attraction::clear_clients()
{
    current_clients.clear();
}

std::string Attraction::to_string() const
{
    return std::format("{}; working hours: {}-{}, capacity: {}",
        get_name(),
        get_working_hours().first.to_string(),
        get_working_hours().second.to_string(),
        get_capacity()
    );
}
