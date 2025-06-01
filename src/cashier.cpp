#include <format>
#include <map>
#include "cashier.hpp"
#include "employee.hpp"
#include "random.hpp"
#include "client.hpp"
#include "time_of_day.hpp"

// TODO move to config
const unsigned discount_percent = 35;
const std::map<ETicketType, unsigned> price_map = {
    { ETicketType::TICKET_1H, 3000 },
    { ETicketType::TICKET_2H, 5000 },
    { ETicketType::TICKET_3H, 7000 },
    { ETicketType::TICKET_DAY, 10000 }
};

Cashier::Cashier(const std::string &name, unsigned hourly_rate_cents) :
    Employee(name, hourly_rate_cents), served_client(nullptr), service_time_left(Time(0)) {}

Cashier::Cashier(const Employee &emp) :
    Employee(emp), served_client(nullptr), service_time_left(Time(0)) {}

void Cashier::set_served_client(const Client* client)
{
    served_client = client;
}

const Client* Cashier::get_served_client() const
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

void Cashier::serve_client(const Client *client, Time service_time)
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
    return std::format("Employee {}; hourly rate: {:.2f}, working hours: {}-{}, status: {}, served client: {}, service time left: {}",
        get_name(),
        double(get_hourly_rate_cents()) / 100.0,
        get_working_hours().first.to_string(),
        get_working_hours().second.to_string(),
        std::string(is_busy() ? "busy" : "free"),
        (get_served_client() == nullptr) ? "<none>" : std::format("{} {}", get_served_client()->get_first_name(), get_served_client()->get_last_name()),
        get_service_time_left().to_string()
    );
}

Receipt Cashier::generate_receipt(const Client &client, TimeOfDay current_time) const
{
    // Pick random ticket type
    auto type = ETicketType(Random::random_int(0, 3));
    auto cost = price_map.at(type);
    bool discounted = client.get_discount_eligibility();

    // Apply discount
    if (discounted) cost = cost * (100 - discount_percent) / 100;

    return Receipt(type, cost, current_time, discounted);
}
