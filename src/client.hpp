#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>

#include "enums.hpp"

// #include "attraction.hpp"
class Attraction;

class Client {
private:
    std::string first_name;
    std::string last_name;
    bool discount_eligibility;
    SkillLevel skill_level;
    std::vector<const Attraction*> attraction_preferences;
    // TODO Receipt class not implemented yet
    // Receipt receipt_;
    const Attraction* current_attraction;
    bool needs_intervention;
    int attraction_entry_time; // FIXME is this even used?
    int time_left; // FIXME is this even used?

public:
    Client(std::string first_name, std::string last_name, bool discount_eligibility, const std::string& skill_level_str);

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

    // TODO Receipt class not implemented yet
    // const Receipt &get_receipt() const;
    // void set_receipt(const Receipt &receipt);

    const Attraction* get_current_attraction() const;
    void set_current_attraction(const Attraction* current_attraction);
    void remove_current_attraction(); 

    bool get_needs_intervention() const;
    void set_needs_intervention(bool needs_intervention);

    int get_time_left() const;
    void set_time_left(int time_left);

    int get_attraction_entry_time() const;
    void set_attraction_entry_time(int attraction_entry_time);

    // TODO Implement select methods
    // void select_attraction(const std::vector<const Attraction*> &attractions);
    // void select_track(const std::vector<const Track*> &tracks);
    // void select_instructor(const std::vector<const Instructor*> &instructors);
    
    std::string to_string() const;
};

#endif
