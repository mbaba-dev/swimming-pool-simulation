#ifndef CASHIER_HPP
#define CASHIER_HPP

#include "employee.hpp"
#include "time.hpp"
#include "client.hpp"
#include "receipt.hpp"
#include "time_of_day.hpp"

class Cashier : public Employee
{
    private:
        Client *served_client;
        Time service_time_left;

    public:
        Cashier(const std::string &name, unsigned hourly_rate_cents);
        Cashier(const Employee &emp);

        Client* get_served_client() const;
        Time get_service_time_left() const;

        void set_served_client(Client *client);
        void set_service_time_left(const Time &time);

        void serve_client(Client *client, Time service_time);
        void finish_service();

        using Employee::update;
        void update(TimeOfDay current_time, std::ostream& output);
        std::string to_string() const override;

        Receipt generate_receipt(const Client &client, TimeOfDay current_time) const;
};

#endif
