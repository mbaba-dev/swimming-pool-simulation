#include <catch2/catch_all.hpp>
#include "../src/config.hpp"
#include "../src/instructor.hpp"

const std::filesystem::path test_config_path = "configs/example_config.json";

TEST_CASE("Config loads instructors correctly", "[Config]") 
{
    Config config(test_config_path);

    SECTION("Instructor count matches expected") 
    {
        REQUIRE(config.get_instructor_count() == 2);
    }

    SECTION("First instructor loads correctly") 
    {
        Instructor instructor1 = config.get_instructor(0);
        REQUIRE(instructor1.get_name() == "Instructor 1 name");
        REQUIRE(instructor1.get_hourly_rate_cents() == 2000);
        REQUIRE(instructor1.get_max_instructed_clients() == 3);
        REQUIRE(instructor1.get_working_hours().first.to_string() == "08:00");
        REQUIRE(instructor1.get_working_hours().second.to_string() == "16:00");
    }

    SECTION("Second instructor loads correctly") 
    {
        Instructor instructor2 = config.get_instructor(1);
        REQUIRE(instructor2.get_name() == "Instructor 2 name");
        REQUIRE(instructor2.get_hourly_rate_cents() == 2300);
        REQUIRE(instructor2.get_max_instructed_clients() == 2);
        REQUIRE(instructor2.get_working_hours().first.to_string() == "12:00");
        REQUIRE(instructor2.get_working_hours().second.to_string() == "20:00");
    }
}

TEST_CASE("Config loads lifeguards correctly", "[Config]") 
{
    Config config(test_config_path);

    SECTION("Lifeguard count matches expected") 
    {
        REQUIRE(config.get_lifeguard_count() == 2);
    }

    SECTION("First lifeguard loads correctly") 
    {
        Lifeguard lifeguard1 = config.get_lifeguard(0);
        REQUIRE(lifeguard1.get_name() == "Lifeguard 1 name");
        REQUIRE(lifeguard1.get_hourly_rate_cents() == 2000);
        REQUIRE(lifeguard1.get_working_hours().first.to_string() == "08:00");
        REQUIRE(lifeguard1.get_working_hours().second.to_string() == "16:00");
    }

    SECTION("Second lifeguard loads correctly") 
    {
        Lifeguard lifeguard2 = config.get_lifeguard(1);
        REQUIRE(lifeguard2.get_name() == "Lifeguard 2 name");
        REQUIRE(lifeguard2.get_hourly_rate_cents() == 2300);
        REQUIRE(lifeguard2.get_working_hours().first.to_string() == "12:00");
        REQUIRE(lifeguard2.get_working_hours().second.to_string() == "20:00");
    }
}

TEST_CASE("Config loads cashiers correctly", "[Config]") 
{
    Config config(test_config_path);

    SECTION("Cashier count matches expected") 
    {
        REQUIRE(config.get_cashier_count() == 2);
    }

    SECTION("First cashier loads correctly") 
    {
        Cashier cashier1 = config.get_cashier(0);
        REQUIRE(cashier1.get_name() == "Cashier 1 name");
        REQUIRE(cashier1.get_hourly_rate_cents() == 2000);
        REQUIRE(cashier1.get_working_hours().first.to_string() == "08:00");
        REQUIRE(cashier1.get_working_hours().second.to_string() == "16:00");
    }

    SECTION("Second cashier loads correctly") 
    {
        Cashier cashier2 = config.get_cashier(1);
        REQUIRE(cashier2.get_name() == "Cashier 2 name");
        REQUIRE(cashier2.get_hourly_rate_cents() == 2300);
        REQUIRE(cashier2.get_working_hours().first.to_string() == "12:00");
        REQUIRE(cashier2.get_working_hours().second.to_string() == "20:00");
    }
}

TEST_CASE("Config loads tracks correctly", "[Config]") 
{
    Config config(test_config_path);

    SECTION("Track count matches expected") 
    {
        REQUIRE(config.get_track_count() == 2);
    }

    SECTION("First track loads correctly") 
    {
        Track track1 = config.get_track(0);
        REQUIRE(track1.get_name() == "Track 1 name");
        REQUIRE(track1.get_capacity() == 1);
        REQUIRE(track1.get_working_hours().first.to_string() == "08:00");
        REQUIRE(track1.get_working_hours().second.to_string() == "20:00");
        REQUIRE(track1.get_skill_level() == SkillLevel::BASIC);
    }

    SECTION("Second track loads correctly") 
    {
        Track track2 = config.get_track(1);
        REQUIRE(track2.get_name() == "Track 2 name");
        REQUIRE(track2.get_capacity() == 1);
        REQUIRE(track2.get_working_hours().first.to_string() == "08:00");
        REQUIRE(track2.get_working_hours().second.to_string() == "20:00");
        REQUIRE(track2.get_skill_level() == SkillLevel::ADVANCED);
    }
}

TEST_CASE("Config loads slides correctly", "[Config]") 
{
    Config config(test_config_path);

    SECTION("Slide count matches expected") 
    {
        REQUIRE(config.get_slide_count() == 2);
    }

    SECTION("First slide loads correctly") 
    {
        Slide slide1 = config.get_slide(0);
        REQUIRE(slide1.get_name() == "Slide 1 name");
        REQUIRE(slide1.get_capacity() == 1);
        REQUIRE(slide1.get_working_hours().first.to_string() == "08:00");
        REQUIRE(slide1.get_working_hours().second.to_string() == "16:00");
    }

    SECTION("Second slide loads correctly") 
    {
        Slide slide2 = config.get_slide(1);
        REQUIRE(slide2.get_name() == "Slide 2 name");
        REQUIRE(slide2.get_capacity() == 1);
        REQUIRE(slide2.get_working_hours().first.to_string() == "08:00");
        REQUIRE(slide2.get_working_hours().second.to_string() == "18:00");
    }
}

TEST_CASE("Config loads saunas correctly", "[Config]") 
{
    Config config(test_config_path);

    SECTION("Sauna count matches expected") 
    {
        REQUIRE(config.get_sauna_count() == 2);
    }

    SECTION("First sauna loads correctly") 
    {
        Sauna sauna1 = config.get_sauna(0);
        REQUIRE(sauna1.get_name() == "Sauna 1 name");
        REQUIRE(sauna1.get_capacity() == 3);
        REQUIRE(sauna1.get_working_hours().first.to_string() == "08:00");
        REQUIRE(sauna1.get_working_hours().second.to_string() == "16:00");
    }

    SECTION("Second sauna loads correctly") 
    {
        Sauna sauna2 = config.get_sauna(1);
        REQUIRE(sauna2.get_name() == "Sauna 2 name");
        REQUIRE(sauna2.get_capacity() == 5);
        REQUIRE(sauna2.get_working_hours().first.to_string() == "08:00");
        REQUIRE(sauna2.get_working_hours().second.to_string() == "18:00");
    }
}

TEST_CASE("Config loads jaccuzis correctly", "[Config]") 
{
    Config config(test_config_path);

    SECTION("Jaccuzi count matches expected") 
    {
        REQUIRE(config.get_jaccuzi_count() == 2);
    }

    SECTION("First jaccuzi loads correctly") 
    {
        Jaccuzi jaccuzi1 = config.get_jaccuzi(0);
        REQUIRE(jaccuzi1.get_name() == "Jaccuzi 1 name");
        REQUIRE(jaccuzi1.get_capacity() == 3);
        REQUIRE(jaccuzi1.get_working_hours().first.to_string() == "08:00");
        REQUIRE(jaccuzi1.get_working_hours().second.to_string() == "16:00");
    }

    SECTION("Second jaccuzi loads correctly") 
    {
        Jaccuzi jaccuzi2 = config.get_jaccuzi(1);
        REQUIRE(jaccuzi2.get_name() == "Jaccuzi 2 name");
        REQUIRE(jaccuzi2.get_capacity() == 5);
        REQUIRE(jaccuzi2.get_working_hours().first.to_string() == "08:00");
        REQUIRE(jaccuzi2.get_working_hours().second.to_string() == "18:00");
    }
}
