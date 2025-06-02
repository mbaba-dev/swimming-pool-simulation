#ifndef SLIDE_HPP
#define SLIDE_HPP

#include "attraction.hpp"

class Slide : public Attraction
{
    public:
        Slide(const Attraction &attr);

        std::string to_string() const override;
};

#endif
