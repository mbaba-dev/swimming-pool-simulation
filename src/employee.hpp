#ifndef EMPLOYEE_HPP
#define EMPLOYEE_HPP

// TODO Make this class abstract

#include <string>
#include "time.hpp"

class Employee
{
    private:
        std::string name;
        unsigned hourly_rate_cents;
        std::pair<Time, Time> working_hours;
        bool busy;

    public:
        Employee(const std::string &name, unsigned hourly_rate_cents);

        std::string get_name() const;
        unsigned get_hourly_rate_cents() const;
        std::pair<Time, Time> get_working_hours() const;

        void set_name(std::string name);
        void set_hourly_rate_cents(unsigned rate);
        void set_working_hours(const std::string& start_time, const std::string& end_time);
        void set_working_hours(int start_ticks, int end_ticks);

        bool is_busy() const;
        void make_busy();
        void make_free();

        virtual void update();

        // TODO add "virtual" tag when tests are fixed
        std::string to_string() const;
};


#endif
