#include "pool.hpp"
#include "attraction.hpp"
#include "jaccuzi.hpp"
#include "sauna.hpp"
#include "slide.hpp"
#include "time_of_day.hpp"
#include "track.hpp"
#include <memory>
#include <optional>
#include <stdexcept>
#include <vector>

Pool::Pool() {}

Pool::Pool(const Config &config)
{
    for (unsigned i = 0; i < config.get_cashier_count(); i++)
        add_employee(std::make_unique<Cashier>(config.get_cashier(i)));
    for (unsigned i = 0; i < config.get_lifeguard_count(); i++)
        add_employee(std::make_unique<Lifeguard>(config.get_lifeguard(i)));
    for (unsigned i = 0; i < config.get_instructor_count(); i++)
        add_employee(std::make_unique<Instructor>(config.get_instructor(i)));

    for (unsigned i = 0; i < config.get_track_count(); i++)
        add_attraction(std::make_unique<Track>(config.get_track(i)));
    for (unsigned i = 0; i < config.get_jaccuzi_count(); i++)
        add_attraction(std::make_unique<Jaccuzi>(config.get_jaccuzi(i)));
    for (unsigned i = 0; i < config.get_slide_count(); i++)
        add_attraction(std::make_unique<Slide>(config.get_slide(i)));
    for (unsigned i = 0; i < config.get_sauna_count(); i++)
        add_attraction(std::make_unique<Sauna>(config.get_sauna(i)));
}

void Pool::add_attraction(std::unique_ptr<Attraction> attraction)
{
    attractions.push_back(std::move(attraction));
}

bool Pool::has_attraction(const Attraction *attraction) const
{
    auto it = std::ranges::find_if(attractions, [&attraction](const auto &p) {
        return p.get() == attraction;
    });
    return (it != attractions.end());
}

void Pool::remove_attraction(const Attraction *attraction)
{
    auto it = std::ranges::find_if(attractions, [&attraction](const auto &p) {
        return p.get() == attraction;
    });
    if (it == attractions.end())
        throw std::invalid_argument("Attraction not found in the pool");
    attractions.erase(it);
}

std::vector<Attraction*> Pool::get_attraction_pointers() const
{
    std::vector<Attraction*> pointers(attractions.size());
    pointers.resize(attractions.size());
    for (unsigned i = 0; i < attractions.size(); i++)
        pointers[i] = attractions[i].get();
    return pointers;
}

void Pool::add_employee(std::unique_ptr<Employee> employee)
{
    employees.push_back(std::move(employee));
}

bool Pool::has_employee(const Employee *employee) const
{
    auto it = std::ranges::find_if(employees, [&employee](const auto &p) {
        return p.get() == employee;
    });
    return (it != employees.end());
}

void Pool::remove_employee(const Employee *employee)
{
    auto it = std::ranges::find_if(employees, [&employee](const auto &p) {
        return p.get() == employee;
    });
    if (it == employees.end())
        throw std::invalid_argument("Employee not found in the pool");
    employees.erase(it);
}

std::vector<Employee*> Pool::get_employee_pointers() const
{
    std::vector<Employee*> pointers(employees.size());
    pointers.resize(employees.size());
    for (unsigned i = 0; i < employees.size(); i++)
        pointers[i] = employees[i].get();
    return pointers;
}

void Pool::add_client(std::unique_ptr<Client> client)
{
    clients.push_back(std::move(client));
}

bool Pool::has_client(const Client *client) const
{
    auto it = std::ranges::find_if(clients, [&client](const auto &p) {
        return p.get() == client;
    });
    return (it != clients.end());
}

void Pool::remove_client(const Client *client)
{
    auto it = std::ranges::find_if(clients, [&client](const auto &p) {
        return p.get() == client;
    });
    if (it == clients.end())
        throw std::invalid_argument("Client not found in the pool");
    clients.erase(it);
}

std::vector<Client*> Pool::get_client_pointers() const
{
    std::vector<Client*> pointers(clients.size());
    pointers.resize(clients.size());
    for (unsigned i = 0; i < clients.size(); i++)
        pointers[i] = clients[i].get();
    return pointers;
}

std::string Pool::to_string() const
{
    std::string str = "### Attractions\n";
    for (auto &attraction : get_attraction_pointers())
        str += "* " + attraction->to_string() + '\n';

    str += "\n### Employees\n";
    for (auto &employee : get_employee_pointers())
        str += "* " + employee->to_string() + '\n';

    str += "\n### Clients\n";
    if (get_client_pointers().size() > 0) {
        for (auto &client : get_client_pointers())
            str += "* " + client->to_string() + '\n';
    } else {
        str += " No clients yet...\n";
    }

    return str + "\n";
}

std::vector<Track*> Pool::get_open_tracks(TimeOfDay current_time) const
{
    std::vector<Track*> open_tracks;
    for (const auto& attraction : attractions)
    {
        Track* track = dynamic_cast<Track*>(attraction.get());
        if (!track) continue;
        if (current_time < track->get_working_hours().first) continue;
        if (current_time > track->get_working_hours().second) continue;
        open_tracks.push_back(track);
    }
    return open_tracks;
}

std::vector<Attraction*> Pool::get_open_attractions(TimeOfDay current_time) const
{
    std::vector<Attraction*> open_attractions;
    for (const auto& attraction : attractions)
    {
        if (dynamic_cast<const Track*>(attraction.get())) continue;  // Skip the tracks
        if (current_time < attraction.get()->get_working_hours().first) continue;
        if (current_time > attraction.get()->get_working_hours().second) continue;
        open_attractions.push_back(attraction.get());
    }
    return open_attractions;
}

std::vector<Instructor*> Pool::get_available_instructors(TimeOfDay current_time) const
{
    std::vector<Instructor*> available_instructors;
    for (const auto& employee : employees)
    {
        Instructor* instructor = dynamic_cast<Instructor*>(employee.get());
        if (!instructor) continue;
        if (current_time < instructor->get_working_hours().first) continue;
        if (current_time > instructor->get_working_hours().second) continue;
        available_instructors.push_back(instructor);
    }
    return available_instructors;
}

std::vector<Cashier*> Pool::get_available_cashiers(TimeOfDay current_time) const
{
    std::vector<Cashier*> available_cashiers;
    for (const auto& employee : employees)
    {
        Cashier* cashier = dynamic_cast<Cashier*>(employee.get());
        if (!cashier) continue;
        if (current_time < cashier->get_working_hours().first) continue;
        if (current_time > cashier->get_working_hours().second) continue;
        if (cashier->is_busy()) continue;
        available_cashiers.push_back(cashier);
    }
    return available_cashiers;
}

std::vector<Client*> Pool::get_clients_without_tickets() const
{
    std::vector<Client*> noticket_clients;
    for (const auto& client : clients)
    {
        Client* client_ptr = client.get();
        if (client_ptr->get_receipt() == std::nullopt)
            noticket_clients.push_back(client_ptr);
    }
    return noticket_clients;
}

std::vector<Client*> Pool::get_clients_with_expired_tickets(TimeOfDay current_time) const
{
    std::vector<Client*> noticket_clients;
    for (const auto& client : clients)
    {
        Client* client_ptr = client.get();
        if (client_ptr->is_ticket_expired(current_time))
            noticket_clients.push_back(client_ptr);
    }
    return noticket_clients;
}

std::vector<Client*> Pool::get_clients_leaving_attractions() const
{
    std::vector<Client*> leaving_clients;
    for (const auto& client : clients)
    {
        if (!client->get_receipt()) continue;
        if (client->get_current_attraction() || client->get_current_instructor())
            if (client->get_time_left() == 0)
                leaving_clients.push_back(client.get());
    }
    return leaving_clients;
}

std::vector<Client*> Pool::get_clients_with_nothing_to_do() const
{
    std::vector<Client*> bored_clients;
    for (const auto& client : clients)
    {
        if (!client->get_receipt()) continue;
        if (!client->get_current_attraction() && !client->get_current_instructor()) {
            bored_clients.push_back(client.get());
        }
    }
    return bored_clients;
}
