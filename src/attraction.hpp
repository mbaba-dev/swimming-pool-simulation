#ifndef ATTRACTION_HPP
#define ATTRACTION_HPP

#include <string>
#include <vector>
#include "client.hpp"
#include "time_of_day.hpp"

class Attraction
{
    private:
        std::string name;
        unsigned capacity;
        std::vector<Client*> current_clients;
        std::pair<TimeOfDay, TimeOfDay> working_hours;

    public:
        Attraction(const std::string &name, unsigned capacity);
        virtual ~Attraction() = default;

        std::string get_name() const;
        unsigned get_capacity() const;
        const std::vector<Client*>& get_current_clients() const;
        std::pair<TimeOfDay, TimeOfDay> get_working_hours() const;

        void add_client(Client *client);
        bool has_client(Client *client) const;
        void remove_client(Client *client);
        void clear_clients();
        unsigned get_clients_count() const;

        void set_name(std::string name);
        void set_capacity(unsigned capacity);
        void set_working_hours(const std::string& start_time, const std::string& end_time);
        void set_working_hours(int start_ticks, int end_ticks);

        virtual std::string to_string() const;
};


#endif
