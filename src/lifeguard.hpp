#ifndef LIFEGUARD_HPP
#define LIFEGUARD_HPP

#include <vector>
#include "attraction.hpp"
#include "employee.hpp"
#include "time.hpp"

class Lifeguard : public Employee
{
    private:
        std::vector <const Attraction*> guarded_attractions;
        const void *intervention_client;  // TODO change to a client pointer
        Time intervention_time_left;

    public:
        Lifeguard(const std::string &name, unsigned hourly_rate_cents);
        Lifeguard(const Employee &emp);

        const void* get_intervention_client() const;
        Time get_intervention_time_left() const;

        void set_intervention_client(const void *client);
        void set_intervention_time_left(const Time &time);

        void add_guarded_attraction(const Attraction *attraction);
        bool is_guarding_attraction(const Attraction *attraction) const;
        void remove_guarded_attraction(const Attraction *attraction);

        void start_intervention(const void *client, Time service_time);
        void finish_intervention();

        void update();

        std::string to_string() const;

        // TODO Implement the receipt generation
        // Receipt generate_receipt();
};

#endif
