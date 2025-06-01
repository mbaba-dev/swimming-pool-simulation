#ifndef ATTRACTION_HPP
#define ATTRACTION_HPP

#include <string>
#include <vector>
#include <queue>
#include "time.hpp"
#include "client.hpp"

class Attraction
{
    private:
        std::string name;
        unsigned capacity;
        std::vector<const Client*> current_clients;
        std::queue<const Client*> queued_clients;
        std::pair<Time, Time> working_hours;

    public:
        Attraction(const std::string &name, unsigned capacity);

        std::string get_name() const;
        unsigned get_capacity() const;
        const std::vector<const Client*>& get_current_clients() const; // Changed return type
        const std::queue<const Client*>& get_queued_clients() const; // Changed return type
        std::pair<Time, Time> get_working_hours() const;

        void set_name(std::string name);
        void set_capacity(unsigned capacity);
        void set_working_hours(const std::string& start_time, const std::string& end_time);
        void set_working_hours(int start_ticks, int end_ticks);
};

std::string to_string(const Attraction& attr);

#endif
