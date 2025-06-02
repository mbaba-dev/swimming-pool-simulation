#include "pool.hpp"
#include <stdexcept>
#include <vector>

Pool::Pool() {}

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

std::vector<const Attraction*> Pool::get_attraction_pointers() const
{
    std::vector<const Attraction*> pointers(attractions.size());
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

std::vector<const Employee*> Pool::get_employee_pointers() const
{
    std::vector<const Employee*> pointers(employees.size());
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

std::vector<const Client*> Pool::get_client_pointers() const
{
    std::vector<const Client*> pointers(clients.size());
    pointers.resize(clients.size());
    for (unsigned i = 0; i < clients.size(); i++)
        pointers[i] = clients[i].get();
    return pointers;
}
