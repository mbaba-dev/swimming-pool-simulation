#include <format>
#include <iostream>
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

void Cashier::set_served_client(Client* client)
{
    served_client = client;
}

Client* Cashier::get_served_client() const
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

void Cashier::serve_client(Client *client, Time service_time)
{
    served_client = client;
    service_time_left = service_time;
    make_busy();
}

void Cashier::finish_service()
{
    served_client = nullptr;
    service_time_left = 0;
    make_free();
}

void Cashier::update(TimeOfDay current_time)
{
    if (!served_client) return;

    service_time_left --;
    if (service_time_left.get_time_in_ticks() == 0)
    {
        auto receipt = generate_receipt(*served_client, current_time);
        // TODO Log me!
        std::cout << std::format("{} bought a {} ticket!\n",
            served_client->get_last_name(), receipt.get_duration().to_string());
        served_client->set_receipt(receipt);
        finish_service();
    }
}

std::string Cashier::to_string() const
{
    return std::format("Cashier {}, served client: {}, service time left: {}",
        Employee::to_string(),
        (get_served_client() == nullptr) ? "<none>" :
        std::format("{} {}",
            get_served_client()->get_first_name(),
            get_served_client()->get_last_name()
        ),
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
