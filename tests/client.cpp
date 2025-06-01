#include <catch2/catch_all.hpp>
#include "../src/client.hpp"
#include "../src/attraction.hpp"
#include "../src/enums.hpp"
#include "../src/receipt.hpp"
#include "../src/time_of_day.hpp"

TEST_CASE("Client constructor and basic getters/setters", "[Client]") {
    SECTION("Default constructor values") {
        Client client("Walter", "White", true, "expert");
        REQUIRE(client.get_first_name() == "Walter");
        REQUIRE(client.get_last_name() == "White");
        REQUIRE(client.get_discount_eligibility() == true);
        REQUIRE(client.get_skill_level() == SkillLevel::EXPERT);
        REQUIRE(client.get_current_attraction() == nullptr);
        REQUIRE(client.get_needs_intervention() == false);
        REQUIRE(client.get_attraction_entry_time().get_time_in_ticks() == 0);
        REQUIRE(client.get_time_left().get_time_in_ticks() == 0);
        const Receipt &receipt = client.get_receipt();
        REQUIRE(receipt.get_type() == ETicketType::TICKET_1H);
        REQUIRE(receipt.get_cost() == 0);
        REQUIRE(receipt.get_is_discounted() == false);
    }

    SECTION("Setting and getting first name") {
        Client client("Walter", "White", true, "expert");
        client.set_first_name("Jesse");
        REQUIRE(client.get_first_name() == "Jesse");
    }

    SECTION("Setting and getting receipt") {
        Client client("Walter", "White", true, "expert");
        Receipt receipt(ETicketType::TICKET_2H, 100, TimeOfDay(10), true);
        client.set_receipt(receipt);
        const Receipt &client_receipt = client.get_receipt();
        REQUIRE(client_receipt.get_type() == ETicketType::TICKET_2H);
        REQUIRE(client_receipt.get_cost() == 100);
        REQUIRE(client_receipt.get_entry_time().get_time_in_ticks() == 10);
        REQUIRE(client_receipt.get_is_discounted() == true);
    }

    SECTION("Setting and getting last name") {
        Client client("Walter", "White", true, "expert");
        client.set_last_name("Pinkman");
        REQUIRE(client.get_last_name() == "Pinkman");
    }

    SECTION("Setting and getting discount eligibility") {
        Client client("Walter", "White", true, "expert");
        client.set_discount_eligibility(false);
        REQUIRE(client.get_discount_eligibility() == false);
        client.set_discount_eligibility(true);
        REQUIRE(client.get_discount_eligibility() == true);
    }

    SECTION("Setting and getting skill level") {
        Client client("Walter", "White", true, "expert");

        client.set_skill_level("beginner");
        REQUIRE(client.get_skill_level() == SkillLevel::BEGINNER);

        client.set_skill_level("basic");
        REQUIRE(client.get_skill_level() == SkillLevel::BASIC);

        client.set_skill_level("advanced");
        REQUIRE(client.get_skill_level() == SkillLevel::ADVANCED);

        client.set_skill_level("expert");
        REQUIRE(client.get_skill_level() == SkillLevel::EXPERT);

        REQUIRE_THROWS_AS(client.set_skill_level("dxhsthxvss"), std::invalid_argument);
    }

    SECTION("Setting and getting attraction preferences") {
        Client client("Walter", "White", true, "expert");
        Attraction attraction1("att1", 10);
        Attraction attraction2("att2", 15);
        std::vector<const Attraction*> attractions = {&attraction1, &attraction2};
        client.set_attraction_preferences(attractions);
        const std::vector<const Attraction*> &prefs = client.get_attraction_preferences();
        REQUIRE(prefs.size() == 2);
        REQUIRE(prefs[0]->get_name() == "att1");
        REQUIRE(prefs[1]->get_name() == "att2");

        std::vector<const Attraction*> empty_attractions;
        client.set_attraction_preferences(empty_attractions);
        REQUIRE(client.get_attraction_preferences().empty());
    }

    SECTION("Setting and getting needs intervention") {
        Client client("Walter", "White", true, "expert");
        client.set_needs_intervention(true);
        REQUIRE(client.get_needs_intervention() == true);
        client.set_needs_intervention(false);
        REQUIRE(client.get_needs_intervention() == false);
    }

    SECTION("Setting and getting time left") {
        Client client("Walter", "White", true, "expert");
        client.set_time_left(120);
        REQUIRE(client.get_time_left().get_time_in_ticks() == 120);
        client.set_time_left(0);
        REQUIRE(client.get_time_left().get_time_in_ticks() == 0);
    }

    SECTION("Setting and getting attraction entry time") {
        Client client("Walter", "White", true, "expert");
        client.set_attraction_entry_time(10);
        REQUIRE(client.get_attraction_entry_time().get_time_in_ticks() == 10);
        client.set_attraction_entry_time(0);
        REQUIRE(client.get_attraction_entry_time().get_time_in_ticks() == 0);
    }
}

TEST_CASE("Client current attraction management", "[Client][Attraction]") {
    Client client("Walter", "White", true, "expert");
    Attraction attraction_slide("slide_a", 10);
    Attraction attraction_sauna("sauna_b", 20);

    SECTION("Initial current attraction is nullptr") {
        REQUIRE(client.get_current_attraction() == nullptr);
    }

    SECTION("Set current attraction") {
        client.set_current_attraction(&attraction_slide);
        REQUIRE(client.get_current_attraction() == &attraction_slide);
        REQUIRE(client.get_current_attraction()->get_name() == "slide_a");
    }

    SECTION("Change current attraction") {
        client.set_current_attraction(&attraction_slide);
        client.set_current_attraction(&attraction_sauna);
        REQUIRE(client.get_current_attraction() == &attraction_sauna);
        REQUIRE(client.get_current_attraction()->get_name() == "sauna_b");
    }

    SECTION("Remove current attraction when set") {
        client.set_current_attraction(&attraction_slide);
        client.remove_current_attraction();
        REQUIRE(client.get_current_attraction() == nullptr);
    }

    SECTION("Remove current attraction when not set") {
        client.remove_current_attraction(); // Should do nothing
        REQUIRE(client.get_current_attraction() == nullptr);
    }
}

TEST_CASE("Client to_string method", "[Client]") {
    SECTION("Client with no current attraction") {
        Client client("Walter", "White", true, "expert");
        REQUIRE(client.to_string() == "CLIENT: Walter White, Discount Eligible: Yes, Skill Level: expert, Current Attraction: None");
    }

    SECTION("Client with current attraction") {
        Client client("Walter", "White", true, "expert");
        Attraction attraction_sauna("sauna_b", 20);
        client.set_current_attraction(&attraction_sauna);
        REQUIRE(client.to_string() == "CLIENT: Walter White, Discount Eligible: Yes, Skill Level: expert, Current Attraction: sauna_b");
    }

    SECTION("Client with different details") {
        Client client("Jesse", "Pinkman", false, "basic");
        REQUIRE(client.to_string() == "CLIENT: Jesse Pinkman, Discount Eligible: No, Skill Level: basic, Current Attraction: None");
    }

    SECTION("Client with different skill level") {
        Client client("Skyler", "White", true, "advanced");
        REQUIRE(client.to_string() == "CLIENT: Skyler White, Discount Eligible: Yes, Skill Level: advanced, Current Attraction: None");
    }
}
