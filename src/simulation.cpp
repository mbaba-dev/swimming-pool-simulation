#include "simulation.hpp"
#include "time_of_day.hpp"

Simulation::Simulation(const Config &config) :
    pool(Pool(config)), current_time(0) {}

void Simulation::step()
{
    current_time ++;
}
