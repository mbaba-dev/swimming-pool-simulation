#ifndef EMPLOYEE_HPP
#define EMPLOYEE_HPP

#include <string>

class Employee
{
    private:
        std::string name;
        unsigned hourly_rate_cents;
        std::pair<unsigned, unsigned> working_hours;
        bool busy;

    public:
        Employee(const std::string &name, unsigned hourly_rate_cents);

        std::string get_name() const;
        unsigned get_hourly_rate_cents() const;
        std::pair<unsigned, unsigned> get_working_hours() const;

        void set_name(std::string name);
        void set_hourly_rate_cents(unsigned rate);
        void set_working_hours(std::pair<unsigned, unsigned> hours);

        bool is_busy() const;
        void make_busy();
        void make_free();
};

std::string to_string(const Employee& emp);

#endif
