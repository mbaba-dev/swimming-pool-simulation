#ifndef TIMEOFDAY_HPP
#define TIMEOFDAY_HPP

#include "time.hpp"

class TimeOfDay : public Time {
public:
    TimeOfDay();
    TimeOfDay(unsigned ticks);
    TimeOfDay(const std::string& time_str);

private:
    void validate_time(unsigned time) override;

};

#endif
