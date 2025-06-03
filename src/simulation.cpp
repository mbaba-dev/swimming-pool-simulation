#include "simulation.hpp"
#include "attraction.hpp"
#include "cashier.hpp"
#include "random.hpp"
#include "time_of_day.hpp"
#include <memory>
#include <iostream>
#include <format>
#include <random>
#include <fstream>

// TODO fix this abomination of logging implementation

const float client_spawn_prob = 0.5f;
const float track_prob = 0.5f;
const float attraction_prob = 0.5f;
const Time cashier_client_time(1);
const Time attraction_time(3);
const Time track_time(3);
const Time instructor_time(3);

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

void Simulation::find_clients_something_to_do(std::ostream& output)
{
    auto clients = pool.get_clients_with_nothing_to_do();

    for (auto &client : clients)
    {
        if (Random::random_float() < attraction_prob)
        {
            auto attr = client->select_attraction(pool.get_open_attractions(current_time));
            if (attr) {
                output << std::format("Client {} picked attraction {}\n",
                    client->get_last_name(), attr->get_name());
                attr->add_client(client);
                client->set_current_attraction(attr);
                client->set_time_left(attraction_time);
                continue;
            }
        }
        else if (Random::random_float() < track_prob)
        {
            auto track = client->select_track(pool.get_open_tracks(current_time));
            if (track) {
                output << std::format("Client {} picked track {}\n",
                    client->get_last_name(), track->get_name());
                track->add_client(client);
                client->set_current_attraction(track);
                client->set_time_left(track_time);
            }
        }
        else
        {
            auto instr = client->select_instructor(pool.get_available_instructors(current_time));
            if (instr) {
                output << std::format("Client {} picked instructor {}\n",
                    client->get_last_name(), instr->get_name());
                instr->add_client(client);
                client->set_current_instructor(instr);
                client->set_time_left(track_time);
            }
        }
    }

    clients = pool.get_clients_with_nothing_to_do();
    if (clients.size())
        output << std::format("{} clients have nothing to do\n", clients.size());
}

void Simulation::kick_clients_off_the_attractions(std::ostream& output)
{
    auto clients = pool.get_clients_with_expired_tickets(current_time);

    for (auto &client : clients)
    {
        if (client->get_current_attraction())
        {
            output << std::format("Client {} is leaving attraction\n", client->get_last_name());
            auto attr = client->get_current_attraction();
            client->remove_current_attraction();
            attr->remove_client(client);
        }
        else if (client->get_current_instructor())
        {
            output << std::format("Client {} is leaving instructor\n", client->get_last_name());
            auto instr = client->get_current_instructor();
            client->remove_current_instructor();
            instr->remove_client(client);
        }
        else
        {
            ;; // FIXME ig something should happen here
        }
    }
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
    kick_clients_off_the_attractions(*output);
    find_clients_something_to_do(*output);
    kick_clients_off_the_pool(*output);

    current_time ++;
}
