#ifndef ATTRACTION_HPP
#define ATTRACTION_HPP

#include <string>
#include <vector>
#include <queue>

class Attraction
{
    private:
        std::string name;
        unsigned capacity;
        std::vector<const void *> current_clients;  // TODO Replace with client ptrs
        std::queue<const void *> queued_clients;  // TODO Replace with client ptrs
        std::pair<unsigned, unsigned> working_hours;

    public:
        Attraction(const std::string &name, unsigned capacity);

        std::string get_name() const;
        unsigned get_capacity() const;
        const std::vector<const void *>& get_current_clients() const;
        const std::queue<const void *>& get_queued_clients() const;
        std::pair<unsigned, unsigned> get_working_hours() const;

        void set_name(std::string name);
        void set_capacity(unsigned capacity);
        void set_working_hours(std::pair<unsigned, unsigned> hours);
};

std::string to_string(const Attraction& attr);

#endif
