#ifndef RANDOM_HPP
#define RANDOM_HPP

#include "client.hpp"

namespace Random
{
    int random_int(int min_int, int max_int);
    Time random_time(int min_int, int max_int);
    float random_float();
    template<typename T>
    T random_choice(const std::vector<T> &vec);
    Client generate_random_client(float discount_prob);
};

#endif
