#include "track.hpp"

SkillLevel Track::get_skill_level() const
{
    return skill_level;
}

void Track::get_skill_level(SkillLevel level)
{
    skill_level = level;
}
