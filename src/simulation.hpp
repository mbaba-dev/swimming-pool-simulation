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

        std::map<std::string, float> prob_map;
        std::map<std::string, unsigned> time_map;

        std::ofstream log_file_stream;
        std::stringstream output;

        void update_employees();
        void spawn_new_clients();
        void make_clients_buy_tickets();
        void find_clients_something_to_do();
        void kick_clients_off_the_attractions();
        void kick_clients_off_the_pool();

    public:
        Simulation(const Config &config, const std::filesystem::path &log_path);

        TimeOfDay get_time() const;
        const Pool& get_pool() const;

        void set_time(TimeOfDay time);

        void step();
};

#endif
