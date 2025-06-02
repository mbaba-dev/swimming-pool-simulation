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
        std::vector<const Attraction*> get_attraction_pointers() const;

        // Employees
        void add_employee(std::unique_ptr<Employee> employee);
        bool has_employee(const Employee *employee) const;
        void remove_employee(const Employee *employee);
        std::vector<const Employee*> get_employee_pointers() const;

        // Clients
        void add_client(std::unique_ptr<Client> client);
        bool has_client(const Client *client) const;
        void remove_client(const Client *client);
        std::vector<const Client*> get_client_pointers() const;

        // Filtered getters
        std::vector<const Track*> get_open_tracks(TimeOfDay current_time) const;
        std::vector<const Attraction*> get_open_attractions(TimeOfDay current_time) const;
        std::vector<const Instructor*> get_available_instructors(TimeOfDay current_time) const;
        std::vector<const Client*> get_clients_without_tickets() const;

        std::string to_string() const;
};

#endif
