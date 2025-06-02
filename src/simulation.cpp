#include "simulation.hpp"
#include "cashier.hpp"
#include "random.hpp"
#include "time_of_day.hpp"
#include <memory>
#include <iostream>
#include <format>
#include <random>

const float client_spawn_prob = 0.5f;
const Time cashier_client_time(1);

Simulation::Simulation(const Config &config) :
    pool(Pool(config)), current_time(0) {}

const Pool& Simulation::get_pool() const
{
    return pool;
}

TimeOfDay Simulation::get_time() const
{
    return current_time;
}

void Simulation::set_time(TimeOfDay time)
{
    current_time = time;
}

void Simulation::update_employees()
{
    for (auto &employee : pool.get_employee_pointers())
        employee->update(current_time);
}

void Simulation::spawn_new_clients()
{
    // Multiple clients can spawn at once but it's unlikely
    while (Random::random_float() < client_spawn_prob)
    {
        auto client = Random::generate_random_client();
        // TODO Log me!
        std::cout << std::format("A wild client {} has spawned!\n", client.get_last_name());
        pool.add_client(std::make_unique<Client>(client));
    }
}

void Simulation::make_clients_buy_tickets()
{
    auto cashiers = pool.get_available_cashiers(current_time);
    auto clients = pool.get_clients_without_tickets();

    // Shuffle clients to randomly assign them to cashiers
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::ranges::shuffle(clients, gen);

    // TODO Log me!
    if (clients.size() > cashiers.size()) {
        std::cout << std::format("{} clients are waiting to in a queue buy a ticket\n",
            clients.size() - cashiers.size());
    }

    // Assign clients to the cashiers
    for (unsigned i = 0; i < std::min(cashiers.size(), clients.size()); i++)
    {
        // TODO Log me!
        std::cout << std::format("Cashier {} is serving {}\n",
            cashiers[i]->get_name(), clients[i]->get_last_name());
        cashiers[i]->serve_client(clients[i], cashier_client_time);
    }
}

void Simulation::find_clients_something_to_do()
{

}

void Simulation::kick_clients_off_the_attractions()
{

}

void Simulation::kick_clients_off_the_pool()
{
    auto clients = pool.get_clients_with_expired_tickets(current_time);

    for (auto &client : clients)
    {
        std::cout << std::format("{}'s ticket expired, get the fuck out!\n", client->get_last_name());
        pool.remove_client(client);
    }
}

void Simulation::step()
{
    // TODO Log me!
    std::cout << std::format("--- Computing tick {} ---\n", current_time.to_string());

    update_employees();
    spawn_new_clients();
    make_clients_buy_tickets();
    find_clients_something_to_do();
    kick_clients_off_the_attractions();
    kick_clients_off_the_pool();

    current_time ++;
}
