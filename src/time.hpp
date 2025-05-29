#ifndef TIME_HPP
#define TIME_HPP

#include <string>

class Time {
private:
    int ticks_from_start_of_day;

public:
    Time(int ticks_from_start_of_day);
    Time(const std::string& time_str);

    Time operator=(int ticks_from_start_of_day);

    void set_time(int ticks_from_start_of_day);
    void set_time(const std::string& time_str);
    int get_time_in_ticks() const;
    int get_hours() const;
    int get_minutes() const;

    std::string to_string() const;
};

void validate_time(int time);

#endif
