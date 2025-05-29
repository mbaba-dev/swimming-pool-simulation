#ifndef TRACK_HPP
#define TRACK_HPP

#include "enums.hpp"
#include "attraction.hpp"

class Track : Attraction
{
    private:
        SkillLevel skill_level;

    public:
        SkillLevel get_skill_level() const;
        void get_skill_level(SkillLevel level);
};

#endif
