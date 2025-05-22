#ifndef ATTRACTION_HPP
#define ATTRACTION_HPP

#include <string>
#include <vector>
#include <queue>
#include "time.hpp"

class Attraction
{
    private:
        std::string name;
        unsigned capacity;
        std::vector<const void *> current_clients;  // TODO Replace with client ptrs
        std::queue<const void *> queued_clients;  // TODO Replace with client ptrs
        std::pair<Time, Time> working_hours;

    public:
        Attraction(const std::string &name, unsigned capacity);

        std::string get_name() const;
        unsigned get_capacity() const;
        const std::vector<const void *>& get_current_clients() const;
        const std::queue<const void *>& get_queued_clients() const;
        std::pair<Time, Time> get_working_hours() const;

        void set_name(std::string name);
        void set_capacity(unsigned capacity);
        void set_working_hours(const std::string& start_time, const std::string& end_time);
        void set_working_hours(int start_ticks, int end_ticks);
};

std::string to_string(const Attraction& attr);

#endif
