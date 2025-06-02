#ifndef EMPLOYEE_HPP
#define EMPLOYEE_HPP

#include <string>
#include "time_of_day.hpp"

class Employee
{
    private:
        std::string name;
        unsigned hourly_rate_cents;
        std::pair<TimeOfDay, TimeOfDay> working_hours;
        bool busy;

    public:
        Employee(const std::string &name, unsigned hourly_rate_cents);
        virtual ~Employee() = default;

        std::string get_name() const;
        unsigned get_hourly_rate_cents() const;
        std::pair<TimeOfDay, TimeOfDay> get_working_hours() const;

        void set_name(std::string name);
        void set_hourly_rate_cents(unsigned rate);
        void set_working_hours(const std::string& start_time, const std::string& end_time);
        void set_working_hours(int start_ticks, int end_ticks);

        bool is_busy() const;
        void make_busy();
        void make_free();

        virtual void update(TimeOfDay current_time);
        virtual std::string to_string() const;
};


#endif
