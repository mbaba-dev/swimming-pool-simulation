#ifndef POOL_HPP
#define POOL_HPP

#include "attraction.hpp"
#include "config.hpp"
#include "employee.hpp"
#include "client.hpp"
#include <memory>
#include <vector>

class Pool
{
    private:
        std::vector<std::unique_ptr<Attraction>> attractions;
        std::vector<std::unique_ptr<Employee>> employees;
        std::vector<std::unique_ptr<Client>> clients;

    public:
        Pool();
        Pool(const Config &config);

        // Attractions
        void add_attraction(std::unique_ptr<Attraction> attraction);
        bool has_attraction(const Attraction *attraction) const;
        void remove_attraction(const Attraction *attraction);
        std::vector<Attraction*> get_attraction_pointers() const;

        // Employees
        void add_employee(std::unique_ptr<Employee> employee);
        bool has_employee(const Employee *employee) const;
        void remove_employee(const Employee *employee);
        std::vector<Employee*> get_employee_pointers() const;

        // Clients
        void add_client(std::unique_ptr<Client> client);
        bool has_client(const Client *client) const;
        void remove_client(const Client *client);
        std::vector<Client*> get_client_pointers() const;
        unsigned get_client_count() const;

        // Filtered getters
        std::vector<Track*> get_open_tracks(TimeOfDay current_time) const;
        std::vector<Attraction*> get_open_attractions(TimeOfDay current_time) const;
        std::vector<Instructor*> get_available_instructors(TimeOfDay current_time) const;
        std::vector<Cashier*> get_available_cashiers(TimeOfDay current_time) const;
        std::vector<Client*> get_clients_without_tickets() const;
        std::vector<Client*> get_clients_with_expired_tickets(TimeOfDay current_time) const;
        std::vector<Client*> get_clients_leaving_attractions() const;
        std::vector<Client*> get_clients_with_nothing_to_do() const;

        std::string to_string() const;
};

#endif
