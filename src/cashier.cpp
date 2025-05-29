#include <format>
#include "cashier.hpp"
#include "employee.hpp"

Cashier::Cashier(const std::string &name, unsigned hourly_rate_cents) :
    Employee(name, hourly_rate_cents), served_client(nullptr), service_time_left(0) {}

void Cashier::set_served_client(const void* client)
{
    served_client = client;
}

const void* Cashier::get_served_client() const
{
    return served_client;
}

void Cashier::set_service_time_left(const Time& time)
{
    service_time_left = time;
}

Time Cashier::get_service_time_left() const
{
    return service_time_left;
}

void Cashier::serve_client(const void *client, Time service_time)
{
    served_client = client;
    service_time_left = service_time;
}

void Cashier::finish_service()
{
    served_client = nullptr;
    service_time_left = 0;
}

std::string Cashier::to_string() const
{
    // TODO Change the served client logic once the client is implemted
    // get_served_client()->get_name(),

    return std::format("Employee {}; hourly rate: {:.2f}, working hours: {}-{}, status: {}, served client: {}, service time left: {}",
        get_name(),
        double(get_hourly_rate_cents()) / 100.0,
        get_working_hours().first.to_string(),
        get_working_hours().second.to_string(),
        std::string(is_busy() ? "busy" : "free"),
        (get_served_client() == nullptr) ? "<none>" : "",
        get_service_time_left().to_string()
    );
}
