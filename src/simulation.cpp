#include "simulation.hpp"
#include "random.hpp"
#include "time_of_day.hpp"
#include <memory>
#include <iostream>

const float client_spawn_prob = 0.2f;

Simulation::Simulation(const Config &config) :
    pool(Pool(config)), current_time(0) {}

void Simulation::spawn_new_clients()
{
    // Multiple clients can spawn at once but it's unlikely
    while (Random::random_float() < client_spawn_prob)
    {
        // TODO Log me!
        std::cout << "A wild client has spawned!\n";
        pool.add_client(std::make_unique<Client>(Random::generate_random_client()));
    }
}

void Simulation::make_clients_buy_tickets()
{

}

void Simulation::find_clients_something_to_do()
{

}

void Simulation::kick_clients_off_the_attractions()
{

}

void Simulation::kick_clients_off_the_pool()
{

}

void Simulation::step()
{
    spawn_new_clients();
    make_clients_buy_tickets();
    find_clients_something_to_do();
    kick_clients_off_the_attractions();
    kick_clients_off_the_pool();
    // Spawn new clients
    // Assign clients without tickets to the cashiers
    // Find the clients with no current attraction and "give them something to do"
    // Kick out clients that have no time left (off the attractions)
    // Kick out clients that have no time left (off the pool)

    current_time ++;
}
