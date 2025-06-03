#include <exception>
#include <iostream>
#include <memory>
#include "cxxopts.hpp"
#include "simulation.hpp"

int main(int argc, char* argv[])
{
    // Configuration load
    std::string config_path, log_path, receipt_path;
    bool print_to_terminal = false;
    unsigned simulation_duration = 1;
    try
    {
        cxxopts::Options options("pool_simulation", "Pool simulation for PROI 25L.");
        options.add_options()
            ("h, help", "Print help message")
            ("c, config", "Path to the pool config file (required)", cxxopts::value<std::string>())
            ("l, log", "Path to the log file (required)", cxxopts::value<std::string>())
            ("r, receipt", "Path to the receipts file (required)", cxxopts::value<std::string>())
            ("d, days", "Simulation duration in days", cxxopts::value<unsigned>())
            ("p, print", "Print log output to terminal");

        auto result = options.parse(argc, argv);

        if (result.count("help")) {
            std::cout << options.help() << std::endl;
            return 0;
        }

        config_path = result["config"].as<std::string>();
        log_path = result["log"].as<std::string>();
        receipt_path = result["receipt"].as<std::string>();
        print_to_terminal = result.count("print") > 0;
        simulation_duration = (result.count("days") > 0) ? result["days"].as<unsigned>() : 1;
    }
    catch (const cxxopts::exceptions::exception& e)
    {
        std::cerr << "Error parsing command-line arguments: " << e.what() << std::endl;
        std::cerr << "Run with --help for usage instructions." << std::endl;
        return 1;
    }

    // Simulation setup
    Simulation sim;
    try
    {
        sim = Simulation(Config(config_path), log_path, receipt_path, print_to_terminal);
    }
    catch (std::exception &e)
    {
        std::cout << "Critical Error; Setting up simulation failed:\n  " << e.what() << "\n";
        return 1;
    }

    // Simulation run
    try
    {
        sim.simulate_days(simulation_duration);
    }
    catch (std::exception &e)
    {
        std::cout << "Critical Error; Failed to run simulation step:\n  " << e.what() << "\n";
        return 1;
    }

    // Print the stats
    sim.print_stats();

    return 0;
}
