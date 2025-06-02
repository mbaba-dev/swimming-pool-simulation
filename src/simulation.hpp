#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "config.hpp"
#include "pool.hpp"
#include "time_of_day.hpp"

class Simulation
{
    private:
        Pool pool;
        TimeOfDay current_time;

    public:
        Simulation(const Config &config);

        void step();
};

#endif
