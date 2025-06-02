#include "simulation.hpp"
#include "cashier.hpp"
#include "random.hpp"
#include "time_of_day.hpp"
#include <memory>
#include <iostream>
#include <format>
#include <random>
#include <fstream>

const float client_spawn_prob = 0.5f;
const Time cashier_client_time(1);

Simulation::Simulation(const Config &config) :
    pool(Pool(config)), current_time(0)
{
    std::ofstream ofs("logfile.txt", std::ios::out | std::ios::trunc);
    ofs.close();
}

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

void Simulation::update_employees(std::ostream& output)
{
    for (auto &employee : pool.get_employee_pointers())
    {
        Cashier* cashier = dynamic_cast<Cashier*>(employee);
        if (cashier)
            cashier->update(current_time, output);
        else
            employee->update(current_time);
    }
}

void Simulation::spawn_new_clients(std::ostream& output)
{
    while (Random::random_float() < client_spawn_prob)
    {
        auto client = Random::generate_random_client();
        output << std::format("A wild client {} has spawned!\n", client.get_last_name());
        pool.add_client(std::make_unique<Client>(client));
    }
}

void Simulation::make_clients_buy_tickets(std::ostream& output)
{
    auto cashiers = pool.get_available_cashiers(current_time);
    auto clients = pool.get_clients_without_tickets();

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::ranges::shuffle(clients, gen);

    if (clients.size() > cashiers.size()) {
        output << std::format("{} clients are waiting to in a queue buy a ticket\n",
            clients.size() - cashiers.size());
    }

    for (unsigned i = 0; i < std::min(cashiers.size(), clients.size()); i++)
    {
        output << std::format("Cashier {} is serving {}\n",
            cashiers[i]->get_name(), clients[i]->get_last_name());
        cashiers[i]->serve_client(clients[i], cashier_client_time);
    }
}

void Simulation::find_clients_something_to_do(std::ostream& /*output*/)
{

}

void Simulation::kick_clients_off_the_attractions(std::ostream& /*output*/)
{

}

void Simulation::kick_clients_off_the_pool(std::ostream& output)
{
    auto clients = pool.get_clients_with_expired_tickets(current_time);

    for (auto &client : clients)
    {
        output << std::format("{}'s ticket expired, get the fuck out!\n", client->get_last_name());
        pool.remove_client(client);
    }
}

void Simulation::step()
{
    if (current_time.to_string() == "00:00") {
        if (logfile.is_open()) {
            logfile.close();
        }
        logfile.open("logfile.txt", std::ios::out | std::ios::trunc);
    }

    std::ostream* output = &std::cout;
    if (current_time.to_string() >= "08:00") {
        if (!logfile.is_open()) {
            logfile.open("logfile.txt", std::ios::out | std::ios::app);
        }
        output = &logfile;
    }

    *output << std::format("--- Computing tick {} ---\n", current_time.to_string());

    update_employees(*output);
    spawn_new_clients(*output);
    make_clients_buy_tickets(*output);
    find_clients_something_to_do(*output);
    kick_clients_off_the_attractions(*output);
    kick_clients_off_the_pool(*output);

    current_time ++;
}
