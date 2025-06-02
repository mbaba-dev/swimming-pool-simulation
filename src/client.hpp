#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>
#include <optional>

#include "enums.hpp"
#include "receipt.hpp"
#include "time_of_day.hpp"

class Attraction;
class Track;
class Instructor;

class Client {
private:
    std::string first_name;
    std::string last_name;
    bool discount_eligibility;
    SkillLevel skill_level;
    std::vector<const Attraction*> attraction_preferences;
    std::optional<Receipt> receipt;
    const Attraction* current_attraction;
    bool needs_intervention;
    TimeOfDay attraction_entry_time; // FIXME is this even used?
    Time time_left; // FIXME is this even used?

public:
    Client(std::string first_name, std::string last_name, bool discount_eligibility, const std::string& skill_level_str, std::optional<Receipt> receipt = std::nullopt);

    const std::optional<Receipt> &get_receipt() const;
    void set_receipt(const std::optional<Receipt> &receipt);

    const std::string &get_first_name() const;
    void set_first_name(const std::string &first_name);

    const std::string &get_last_name() const;
    void set_last_name(const std::string &last_name);

    bool get_discount_eligibility() const;
    void set_discount_eligibility(bool discount_eligibility);

    SkillLevel get_skill_level() const;
    void set_skill_level(const std::string& skill_level_str);

    const std::vector<const Attraction*> &get_attraction_preferences() const;
    void set_attraction_preferences(const std::vector<const Attraction*> &attraction_preferences);

    const Attraction* get_current_attraction() const;
    void set_current_attraction(const Attraction* current_attraction);
    void remove_current_attraction();

    bool get_needs_intervention() const;
    void set_needs_intervention(bool needs_intervention);

    Time get_time_left() const;
    void set_time_left(Time time_left);

    TimeOfDay get_attraction_entry_time() const;
    void set_attraction_entry_time(TimeOfDay attraction_entry_time);

    const Attraction* select_attraction(const std::vector<const Attraction*> &attractions);
    const Track* select_track(const std::vector<const Track*> &tracks);
    const Instructor* select_instructor(const std::vector<const Instructor*> &instructors);

    bool is_ticket_expired(TimeOfDay current_time) const;

    std::string to_string() const;
};

#endif
