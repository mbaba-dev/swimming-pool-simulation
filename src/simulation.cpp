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

const float client_spawn_prob = 0.5f;
const float track_prob = 0.5f;
const float attraction_prob = 0.5f;
const Time cashier_client_time(1);
const Time attraction_time(3);
const Time track_time(3);
const Time instructor_time(3);

Simulation::Simulation(const Config &config, const std::filesystem::path &log_path) :
    pool(Pool(config)), current_time(0), log_file_stream(log_path)
{
    output << "# Pool Simulation Log\n";
    output << "## Simulation config\n";
    output << pool.to_string();
    output << "## Simulation Event Log\n";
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

void Simulation::update_employees()
{
    for (auto &employee : pool.get_employee_pointers())
    {
        Cashier* cashier = dynamic_cast<Cashier*>(employee);
        if (cashier)
        {
            auto client = cashier->get_served_client();
            cashier->update(current_time);
            if (client && client->get_receipt())
            {
                output << std::format("* Client **{} {}** bought a **{}** ticket\n",
                    client->get_first_name(), client->get_last_name(),
                    client->get_receipt()->get_duration().to_string()
                );
            }
        }
        else
        {
            employee->update(current_time);
        }
    }
}

void Simulation::spawn_new_clients()
{
    while (Random::random_float() < client_spawn_prob)
    {
        auto client = Random::generate_random_client();
        output << std::format("* New client **{} {}** has arrived\n",
            client.get_first_name(), client.get_last_name());
        pool.add_client(std::make_unique<Client>(client));
    }
}

void Simulation::make_clients_buy_tickets()
{
    auto cashiers = pool.get_available_cashiers(current_time);
    auto clients = pool.get_clients_without_tickets();

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::ranges::shuffle(clients, gen);

    if (clients.size() > cashiers.size()) {
        output << std::format("* **{}** client(s) waiting in the ticket queue\n",
            clients.size() - cashiers.size());
    }

    for (unsigned i = 0; i < std::min(cashiers.size(), clients.size()); i++)
    {
        output << std::format("* Cashier **{}** is serving **{} {}**\n",
            cashiers[i]->get_name(), clients[i]->get_first_name(), clients[i]->get_last_name());
        cashiers[i]->serve_client(clients[i], cashier_client_time);
    }
}

void Simulation::find_clients_something_to_do()
{
    auto clients = pool.get_clients_with_nothing_to_do();

    // TODO Improve picking algo
    for (auto &client : clients)
    {
        if (Random::random_float() < attraction_prob)
        {
            auto attr = client->select_attraction(pool.get_open_attractions(current_time));
            if (attr) {
                output << std::format("* Client **{} {}** has picked an attraction **{}**\n",
                    client->get_first_name(), client->get_last_name(), attr->get_name());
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
                output << std::format("* Client **{} {}** has picked a track **{}**\n",
                    client->get_first_name(), client->get_last_name(), track->get_name());
                track->add_client(client);
                client->set_current_attraction(track);
                client->set_time_left(track_time);
            }
        }
        else
        {
            auto instr = client->select_instructor(pool.get_available_instructors(current_time));
            if (instr) {
                output << std::format("* Client **{} {}** has picked a instructor **{}**\n",
                    client->get_first_name(), client->get_last_name(), instr->get_name());
                instr->add_client(client);
                client->set_current_instructor(instr);
                client->set_time_left(track_time);
            }
        }
    }

    clients = pool.get_clients_with_nothing_to_do();
    if (clients.size())
        output << std::format("* **{}** client(s) are waiting in queue\n", clients.size());
}

void Simulation::kick_clients_off_the_attractions()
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

void Simulation::kick_clients_off_the_pool()
{
    auto clients = pool.get_clients_with_expired_tickets(current_time);

    for (auto &client : clients)
    {
        output << std::format("* Client **{} {}** is leaving the pool\n",
            client->get_first_name(), client->get_last_name());
        pool.remove_client(client);
    }
}

void Simulation::step()
{
    output << std::format("### Tick {}\n", current_time.to_string());

    update_employees();
    spawn_new_clients();
    make_clients_buy_tickets();
    kick_clients_off_the_attractions();
    find_clients_something_to_do();
    kick_clients_off_the_pool();

    output << "\n";

    std::cout << output.str();
    log_file_stream << output.str();
    output.str("");

    current_time ++;
}
