#include "simulation.hpp"
#include "attraction.hpp"
#include "cashier.hpp"
#include "instructor.hpp"
#include "pool_statistics.hpp"
#include "random.hpp"
#include "time_of_day.hpp"
#include <exception>
#include <memory>
#include <iostream>
#include <format>
#include <random>
#include <fstream>

Simulation::Simulation() {}

Simulation::Simulation(
    const Config &config,
    const std::filesystem::path &log_path,
    const std::filesystem::path &receipt_path,
    bool print_to_terminal
) :
    pool(Pool(config)),
    current_time(0),
    log_file_stream(log_path),
    receipt_file_stream(receipt_path),
    print_to_terminal(print_to_terminal)
{
    prob_map = config.get_prob_map();
    time_map = config.get_time_map();
    stats = PoolStatistics(
        pool.get_employee_pointers(),
        pool.get_attraction_pointers()
    );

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

void Simulation::update_cashier(Cashier *cashier)
{
    auto client = cashier->get_served_client();
    cashier->update(current_time);
    if (client && client->get_receipt())
    {
        stats.add_money_earned(client->get_receipt()->get_cost());

        output << std::format("* Client **{} {}** bought a **{}** ticket\n",
            client->get_first_name(), client->get_last_name(),
            client->get_receipt()->get_duration().to_string()
        );

        receipt_file_stream << std::format("{}\n",
            client->get_receipt()->to_string()
        );
    }
}

void Simulation::update_employees()
{
    for (auto &employee : pool.get_employee_pointers())
    {
        Cashier* cashier = dynamic_cast<Cashier*>(employee);
        if (cashier)
            update_cashier(cashier);
        else
            employee->update(current_time);
    }
}

void Simulation::spawn_new_clients()
{
    while (Random::random_float() < prob_map["new_client"])
    {
        auto client = Random::generate_random_client(prob_map["client_discount"]);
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
        cashiers[i]->serve_client(clients[i],
            Random::random_time(time_map["cashier_min"].get_hours(), time_map["cashier_max"].get_time_in_ticks()));
    }
}

void Simulation::find_clients_something_to_do()
{
    auto clients = pool.get_clients_with_nothing_to_do();

    for (auto &client : clients)
    {
        if (Random::random_float() < prob_map["attraction_first_selection"])
        {
            auto attr = client->select_attraction(pool.get_open_attractions(current_time));
            if (attr)
            {
                stats.add_attraction_number_of_entries(attr);
                output << std::format("* Client **{} {}** has picked an attraction **{}**\n",
                    client->get_first_name(), client->get_last_name(), attr->get_name());
                attr->add_client(client);

                auto time = Random::random_time(
                    time_map["cashier_min"].get_hours(),
                    time_map["cashier_max"].get_time_in_ticks()
                );
                if (time.get_time_in_ticks() <
                    attr->get_working_hours().second.get_time_in_ticks() -
                    current_time.get_time_in_ticks()
                ) {
                    client->set_current_attraction(attr);
                    client->set_time_left(time);
                }
            }
        }
        else if (Random::random_float() < prob_map["track_first_selection"])
        {
            auto track = client->select_track(pool.get_open_tracks(current_time));
            if (track) {
                stats.add_attraction_number_of_entries(track);
                output << std::format("* Client **{} {}** has picked a track **{}**\n",
                    client->get_first_name(), client->get_last_name(), track->get_name());
                track->add_client(client);

                auto time = Random::random_time(
                    time_map["cashier_min"].get_hours(),
                    time_map["cashier_max"].get_time_in_ticks()
                );
                if (time.get_time_in_ticks() <
                    track->get_working_hours().second.get_time_in_ticks() -
                    current_time.get_time_in_ticks()
                ) {
                    client->set_current_attraction(track);
                    client->set_time_left(time);
                }
            }
        }
        else
        {
            auto instr = client->select_instructor(pool.get_available_instructors(current_time));
            if (instr) {
                output << std::format("* Client **{} {}** has picked a instructor **{}**\n",
                    client->get_first_name(), client->get_last_name(), instr->get_name());
                instr->add_client(client);

                auto time = Random::random_time(
                    time_map["cashier_min"].get_hours(),
                    time_map["cashier_max"].get_time_in_ticks()
                );
                if (time.get_time_in_ticks() <
                    instr->get_working_hours().second.get_time_in_ticks() -
                    current_time.get_time_in_ticks()
                ) {
                    client->set_current_instructor(instr);
                    client->set_time_left(time);
                }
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
        if (client->get_current_attraction() != nullptr)
        {
            auto attr = client->get_current_attraction();
            output << std::format("* Client **{} {}** is leaving attraction **{}**\n",
                client->get_first_name(), client->get_last_name(), attr->get_name());
            client->remove_current_attraction();
            attr->remove_client(client);
        }
        else if (client->get_current_instructor() != nullptr)
        {
            auto instr = client->get_current_instructor();
            output << std::format("* Client **{} {}** is leaving instructor **{}**\n",
                client->get_first_name(), client->get_last_name(), instr->get_name());
            client->remove_current_instructor();
            instr->remove_client(client);
        }
    }
}

void Simulation::kick_clients_off_the_pool()
{
    auto clients = pool.get_clients_with_expired_tickets(current_time);

    for (auto &client : clients)
    {
        if (client->get_current_attraction())
            client->get_current_attraction()->remove_client(client);
        if (client->get_current_instructor())
            client->get_current_instructor()->remove_client(client);

        output << std::format("* Client **{} {}** is leaving the pool\n",
            client->get_first_name(), client->get_last_name());
        pool.remove_client(client);
    }
}

void Simulation::step()
{
    update_employees();
    spawn_new_clients();
    make_clients_buy_tickets();
    kick_clients_off_the_attractions();
    try {
        find_clients_something_to_do();
    } catch (std::exception &e) {
        (void)e;
    }
    kick_clients_off_the_pool();

    std::string log_str = (output.str().size() == 0) ? "" :
        std::format("### Tick {}\n", current_time.to_string()) +
        std::format("* **{}** client(s) are on the pool\n", pool.get_client_count()) +
        output.str() + "\n";

    if (print_to_terminal)
        std::cout << log_str;
    log_file_stream << log_str;

    output.str("");
    current_time ++;
}

void Simulation::simulate_day(unsigned day)
{
    // Start the day
    output << std::format("### Day {}", day);
    current_time = TimeOfDay(time_map["opening"].to_string());
    output << "* The pool is opening\n";

    // Add work times and open times to stats
    for (auto &attraction : pool.get_attraction_pointers()) {
        stats.add_attraction_open_time(attraction,
            (attraction->get_working_hours().second.get_time_in_ticks() -
            attraction->get_working_hours().first.get_time_in_ticks()));
    }

    for (auto &employee : pool.get_employee_pointers()) {
        stats.add_employee_work_time(employee,
            (employee->get_working_hours().second.get_time_in_ticks() -
            employee->get_working_hours().first.get_time_in_ticks()));
    }

    // Simulate
    while (current_time < time_map["closing"])
    {
        if (current_time == time_map["closing"])
            output << "* The pool is closing\n";

        step();

        // Add attraction and tracks occupancy
        for (auto &attraction : pool.get_open_attractions(current_time)) {
            stats.add_attraction_occupancy(attraction, attraction->get_clients_count());
        }
        for (auto &attraction : pool.get_open_tracks(current_time)) {
            stats.add_attraction_occupancy(attraction, attraction->get_clients_count());
        }
    }

    // Cleanup
    for (auto &employee : pool.get_employee_pointers())
    {
        Cashier *cashier = dynamic_cast<Cashier*>(employee);
        Instructor *instructor = dynamic_cast<Instructor*>(employee);
        if (cashier) cashier->finish_service();
        if (instructor) instructor->clear_clients();
    }

    for (auto &attraction : pool.get_attraction_pointers()) {
        attraction->clear_clients();
    }

    for (auto &client : pool.get_client_pointers()) {
        pool.remove_client(client);
    }
}

void Simulation::simulate_days(unsigned days)
{
    stats.set_number_of_days(days);
    for (unsigned i = 0; i < days; i++)
        simulate_day(i + 1);
}

void Simulation::print_stats()
{
    std::string stat_str = stats.get_stats();
    std::cout << stat_str;
    log_file_stream << stat_str;
}
