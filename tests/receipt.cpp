#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>
#include "../src/receipt.hpp"
#include "../src/time_of_day.hpp"
#include <string>

TEST_CASE("Receipt constructor and getters") {
    TimeOfDay entry_time("08:00");
    Receipt receipt(ETicketType::TICKET_1H, 150, entry_time, false);

    REQUIRE(receipt.get_type() == ETicketType::TICKET_1H);
    REQUIRE(receipt.get_cost() == 150);
    REQUIRE(receipt.get_entry_time().to_string() == "08:00");
    REQUIRE(receipt.get_is_discounted() == false);
}

TEST_CASE("Receipt duration calculation and clamping") {
    TimeOfDay entry_time("23:00"); // Late entry time
    Receipt receipt(ETicketType::TICKET_2H, 300, entry_time, false);

    // Duration should be clamped to working_hours_end - entry_time
    auto duration = receipt.get_duration();
    unsigned working_hours_end_ticks = static_cast<unsigned>(working_hours_end);
    unsigned entry_time_ticks = entry_time.get_time_in_ticks();
    REQUIRE(duration.get_time_in_ticks() <= working_hours_end_ticks - entry_time_ticks);

    // Duration for 2h ticket in ticks
    unsigned expected_duration = 2 * 60 / tick_length;
    if ((entry_time_ticks + expected_duration) > working_hours_end_ticks) {
        expected_duration = working_hours_end_ticks - entry_time_ticks;
    }
    REQUIRE(duration.get_time_in_ticks() == expected_duration);
}

TEST_CASE("Receipt to_string output format") {
    TimeOfDay entry_time("10:00");
    Receipt receipt(ETicketType::TICKET_3H, 450, entry_time, true);

    std::string output = receipt.to_string();

    REQUIRE(output.find("===START OF RECEIPT===") != std::string::npos);
    REQUIRE(output.find("entry time: 10:00") != std::string::npos);
    REQUIRE(output.find("duration: 3 hours") != std::string::npos);
    REQUIRE(output.find("discounted ticket") != std::string::npos);
    REQUIRE(output.find("price: 4,50 zł") != std::string::npos);
    REQUIRE(output.find("====END OF RECEIPT====") != std::string::npos);
}

TEST_CASE("Receipt all-day ticket duration and output") {
    TimeOfDay entry_time("07:00");
    Receipt receipt(ETicketType::TICKET_DAY, 1000, entry_time, false);

    std::string output = receipt.to_string();

    REQUIRE(output.find("all-day ticket") != std::string::npos);
    REQUIRE(output.find("normal ticket") != std::string::npos);
    unsigned expected_duration = working_hours_end - entry_time.get_time_in_ticks();
    REQUIRE(std::to_string(receipt.get_duration().get_time_in_ticks()) == std::to_string(expected_duration));
}

TEST_CASE("Receipt discounted ticket setters") {
    TimeOfDay entry_time("09:00");
    Receipt receipt(ETicketType::TICKET_1H, 200, entry_time, false);

    REQUIRE(receipt.get_is_discounted() == false);
    receipt.set_is_discounted(true);
    REQUIRE(receipt.get_is_discounted() == true);
}

TEST_CASE("Receipt cost setters and getters") {
    TimeOfDay entry_time("11:00");
    Receipt receipt(ETicketType::TICKET_1H, 200, entry_time, false);

    REQUIRE(receipt.get_cost() == 200);
    receipt.set_cost(300);
    REQUIRE(receipt.get_cost() == 300);
}

TEST_CASE("Receipt entry time setters and getters") {
    TimeOfDay entry_time("12:00");
    Receipt receipt(ETicketType::TICKET_1H, 200, entry_time, false);

    REQUIRE(receipt.get_entry_time().to_string() == "12:00");
    TimeOfDay new_entry_time("13:00");
    receipt.set_entry_time(new_entry_time);
    REQUIRE(receipt.get_entry_time().to_string() == "13:00");
}

TEST_CASE("Receipt duration setters and getters") {
    TimeOfDay entry_time("14:00");
    Receipt receipt(ETicketType::TICKET_1H, 200, entry_time, false);

    auto original_duration = receipt.get_duration();
    receipt.set_duration(TimeOfDay(original_duration.get_time_in_ticks() + 1));
    REQUIRE(receipt.get_duration().get_time_in_ticks() == original_duration.get_time_in_ticks() + 1);
}
