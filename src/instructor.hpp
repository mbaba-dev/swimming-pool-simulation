#ifndef INSTRUCTOR_HPP
#define INSTRUCTOR_HPP

#include "employee.hpp"
#include "client.hpp"
#include <vector>

class Instructor : public Employee
{
    private:
        Time instruction_time_left;
        unsigned max_instructed_clients;
        std::vector<const Client*> instructed_clients;

    public:
        Instructor(const std::string &name, unsigned hourly_rate_cents, unsigned max_clients);
        Instructor(const Employee &emp, unsigned max_clients);

        void add_client(const Client* client);
        bool has_client(const Client* client) const;
        void remove_client(const Client* client);

        void start_instructing_clients(Time instructing_time);
        void finish_instructing_clients();

        Time get_instruction_time() const;
        unsigned get_max_instructed_clients() const;
        const std::vector<const Client*>& get_instructed_clients() const;

        void update(TimeOfDay current_time) override;
        std::string to_string() const override;
};

#endif
