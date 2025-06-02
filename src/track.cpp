#include <format>
#include "track.hpp"

Track::Track(const Attraction &attr, SkillLevel skill_level) :
    Attraction(attr), skill_level(skill_level) {}

SkillLevel Track::get_skill_level() const
{
    return skill_level;
}

void Track::set_skill_level(SkillLevel level)
{
    skill_level = level;
}

std::string Track::to_string() const
{
    return std::format("Track {}, required skill level: {}",
        Attraction::to_string(),
        skill_level_to_string(get_skill_level())
    );
}
