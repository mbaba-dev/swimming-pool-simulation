#include <format>
#include <algorithm>
#include "instructor.hpp"

Instructor::Instructor(const std::string &name, unsigned hourly_rate_cents, unsigned max_clients) :
    Employee(name, hourly_rate_cents), instruction_time_left(0),
    max_instructed_clients(max_clients), instructed_clients()
{}

Instructor::Instructor(const Employee &emp, unsigned max_clients) :
    Employee(emp), instruction_time_left(0),
    max_instructed_clients(max_clients), instructed_clients()
{}

void Instructor::add_client(const void *client)
{
    if (has_client(client)) {
        throw std::runtime_error("Client is already instructed");
    }
    if (instructed_clients.size() >= max_instructed_clients) {
        throw std::runtime_error("Instructor can't instruct any more clients");
    }

    instructed_clients.push_back(client);
}

bool Instructor::has_client(const void *client) const
{
    return std::ranges::find(instructed_clients, client) != instructed_clients.end();
}

void Instructor::remove_client(const void *client)
{
    auto it = std::ranges::find(instructed_clients, client);
    if (it == instructed_clients.end()) {
        throw std::runtime_error("Client not instructed by this instructor");
    }

    instructed_clients.erase(it);
}

void Instructor::start_instructing_clients(Time instructing_time)
{
    instruction_time_left = instructing_time;
}

void Instructor::finish_instructing_clients()
{
    instruction_time_left = 0;
    instructed_clients.clear();
}

Time Instructor::get_instruction_time() const
{
    return instruction_time_left;
}

unsigned Instructor::get_max_instructed_clients() const
{
    return max_instructed_clients;
}

const std::vector<const void*>& Instructor::get_instructed_clients() const
{
    return instructed_clients;
}

void Instructor::update()
{
    ;; // TODO
}

std::string Instructor::to_string() const
{
    return std::format("Instructor {}; hourly rate: {:.2f}, working hours: {}-{}, max clients: {}, status: {}, instruction time left: {}, instructed clients count: {}",
        get_name(),
        double(get_hourly_rate_cents()) / 100.0,
        get_max_instructed_clients(),
        get_working_hours().first.to_string(),
        get_working_hours().second.to_string(),
        std::string(is_busy() ? "busy" : "free"),
        instruction_time_left.to_string(),
        instructed_clients.size()
    );
}
