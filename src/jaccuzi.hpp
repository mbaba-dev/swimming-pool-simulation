#ifndef JACCUZI_HPP
#define JACCUZI_HPP

#include "attraction.hpp"

class Jaccuzi : public Attraction
{
    public:
        Jaccuzi(const Attraction &attr);

        std::string to_string() const override;
};

#endif
