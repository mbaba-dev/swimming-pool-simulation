#ifndef INSTRUCTOR_HPP
#define INSTRUCTOR_HPP

#include "employee.hpp"
#include <vector>

class Instructor : public Employee
{
    private:
        Time instruction_time_left;
        unsigned max_instructed_clients;
        std::vector<const void*> instructed_clients;  // TODO Change to Client*

    public:
        Instructor(const std::string &name, unsigned hourly_rate_cents, unsigned max_clients);
        Instructor(const Employee &emp, unsigned max_clients);

        void add_client(const void *client);  // TODO Change to Client*
        bool has_client(const void *client) const;  // TODO Change to Client*
        void remove_client(const void *client);  // TODO Change to Client*

        void start_instructing_clients(Time instructing_time);
        void finish_instructing_clients();

        Time get_instruction_time() const;
        unsigned get_max_instructed_clients() const;
        const std::vector<const void *>& get_instructed_clients() const;

        void update();
        std::string to_string() const;
};

#endif
