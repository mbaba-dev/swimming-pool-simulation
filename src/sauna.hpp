#ifndef SAUNA_HPP
#define SAUNA_HPP

#include "attraction.hpp"

class Sauna : public Attraction 
{
    public:
        Sauna(const Attraction &attr);
};

#endif
