#ifndef TRACK_HPP
#define TRACK_HPP

#include "enums.hpp"
#include "attraction.hpp"

class Track : public Attraction
{
    private:
        SkillLevel skill_level;

    public:
        Track(const Attraction &attr, SkillLevel skill_level);

        SkillLevel get_skill_level() const;
        void set_skill_level(SkillLevel level);

        std::string to_string() const override;
};

#endif
