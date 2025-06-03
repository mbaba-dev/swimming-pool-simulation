#ifndef TIME_HPP
#define TIME_HPP

#include <string>

constexpr unsigned tick_length = 5; // length of one tick in minutes

constexpr unsigned working_hours_start = (0 * 60) / tick_length; // 00:00 in ticks
constexpr unsigned working_hours_end = (24 * 60) / tick_length;  // 24:00 in ticks

class Time {
private:
    unsigned ticks;
    virtual void validate_time(unsigned time);

public:
    Time();
    Time(unsigned ticks);
    Time(const std::string& time_str);

    Time operator++(int);
    Time operator--(int);

    void set_time(unsigned ticks);
    void set_time(const std::string& time_str);
    unsigned get_time_in_ticks() const;
    unsigned get_hours() const;
    unsigned get_minutes() const;

    std::string to_string() const;

    bool operator==(const Time& other) const;
    int operator<=>(const Time& other) const;
};

#endif
