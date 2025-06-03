#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "config.hpp"
#include "pool.hpp"
#include "pool_statistics.hpp"
#include "time_of_day.hpp"

#include <fstream>

class Simulation
{
    private:
        Pool pool;
        PoolStatistics stats;
        TimeOfDay current_time;

        std::map<std::string, float> prob_map;
        std::map<std::string, Time> time_map;

        std::ofstream log_file_stream;
        std::ofstream receipt_file_stream;
        std::stringstream output;
        bool print_to_terminal;

        void update_cashier(Cashier *cashier);
        void update_employees();
        void spawn_new_clients();
        void make_clients_buy_tickets();
        void find_clients_something_to_do();
        void kick_clients_off_the_attractions();
        void kick_clients_off_the_pool();

        void step();
        void simulate_day(unsigned day);

    public:
        Simulation();
        Simulation(
            const Config &config,
            const std::filesystem::path &log_path,
            const std::filesystem::path &receipt_path,
            bool print_to_terminal
        );

        TimeOfDay get_time() const;
        const Pool& get_pool() const;

        void simulate_days(unsigned days = 1);

        void print_stats();
};

#endif
