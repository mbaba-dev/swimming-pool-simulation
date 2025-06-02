#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "config.hpp"
#include "pool.hpp"
#include "time_of_day.hpp"

#include <fstream>

class Simulation
{
    private:
        Pool pool;
        TimeOfDay current_time;
        std::ofstream logfile;

        void update_employees(std::ostream& output);
        void spawn_new_clients(std::ostream& output);
        void make_clients_buy_tickets(std::ostream& output);
        void find_clients_something_to_do(std::ostream& output);
        void kick_clients_off_the_attractions(std::ostream& output);
        void kick_clients_off_the_pool(std::ostream& output);

    public:
        Simulation(const Config &config);

        TimeOfDay get_time() const;
        const Pool& get_pool() const;

        void set_time(TimeOfDay time);

        void step();
};

#endif
