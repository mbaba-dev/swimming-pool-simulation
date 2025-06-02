#include <algorithm>
#include <format>
#include "lifeguard.hpp"
#include "employee.hpp"

Lifeguard::Lifeguard(const std::string &name, unsigned hourly_rate_cents) :
    Employee(name, hourly_rate_cents), intervention_client(nullptr), intervention_time_left(0) {}

Lifeguard::Lifeguard(const Employee &emp) :
    Employee(emp), intervention_client(nullptr), intervention_time_left(0) {}

void Lifeguard::set_intervention_client(const Client* client)
{
    intervention_client = client;
}

const Client* Lifeguard::get_intervention_client() const
{
    return intervention_client;
}

void Lifeguard::set_intervention_time_left(const Time& time)
{
    intervention_time_left = time;
}

Time Lifeguard::get_intervention_time_left() const
{
    return intervention_time_left;
}

void Lifeguard::add_guarded_attraction(const Attraction *attraction)
{
    if (is_guarding_attraction(attraction)) {
        throw std::runtime_error("Attraction is already guarded");
    }

    guarded_attractions.push_back(attraction);
}

bool Lifeguard::is_guarding_attraction(const Attraction *attraction) const
{
    return std::ranges::find(guarded_attractions, attraction) != guarded_attractions.end();
}

void Lifeguard::remove_guarded_attraction(const Attraction *attraction)
{
    auto it = std::find(guarded_attractions.begin(), guarded_attractions.end(), attraction);
    if (it == guarded_attractions.end()) {
        throw std::runtime_error("Attraction not found in guarded attractions");
    }

    guarded_attractions.erase(it);
}

void Lifeguard::start_intervention(const Client *client, Time service_time)
{
    intervention_client = client;
    intervention_time_left = service_time;
}

void Lifeguard::finish_intervention()
{
    intervention_client = nullptr;
    intervention_time_left = 0;
}

void Lifeguard::update(TimeOfDay current_time)
{
    (void)current_time;
    ;; // TODO
}

std::string Lifeguard::to_string() const
{
    const Client* client = static_cast<const Client*>(get_intervention_client());
    return std::format("Lifeguard {}, served client: {}, service time left: {}",
        Employee::to_string(),
        (client == nullptr) ? "<none>" : std::format("{} {}", client->get_first_name(), client->get_last_name()),
        get_intervention_time_left().to_string()
    );
}
