#ifndef CASHIER_HPP
#define CASHIER_HPP

#include "employee.hpp"
#include "time.hpp"

class Cashier : Employee
{
    private:
        const void *served_client;  // TODO change to a client pointer
        Time service_time_left;

    public:
        Cashier(const std::string &name, unsigned hourly_rate_cents);

        const void* get_served_client() const;
        Time get_service_time_left() const;

        void set_served_client(const void *client);
        void set_service_time_left(const Time &time);

        void serve_client(const void *client, Time service_time);
        void finish_service();

        void update() override;

        // TODO Add override tag one Employee becomes abstract
        std::string to_string() const;

        // TODO Implement the receipt generation
        // Receipt generate_receipt();
};

#endif
