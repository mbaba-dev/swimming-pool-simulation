#include <iostream>
#include <memory>
#include "pool.hpp"
#include "cxxopts.hpp"

int main(int argc, char* argv[])
{
    std::string config_path;

    try
    {
        cxxopts::Options options("pool_simulation", "Pool simulation for PROI 25L.");
        options.add_options()
            ("h, help", "Print help message")
            ("c, config", "Path to the pool config file (required)", cxxopts::value<std::string>());

        auto result = options.parse(argc, argv);

        if (result.count("help")) {
            std::cout << options.help() << std::endl;
            return 0;
        }

        config_path = result["config"].as<std::string>();
    }
    catch (const cxxopts::exceptions::exception& e)
    {
        std::cerr << "Error parsing command-line arguments: " << e.what() << std::endl;
        std::cerr << "Run with --help for usage instructions." << std::endl;
        return 1;
    }

    Config config(config_path);
    Pool pool(config);
    std::cout << pool.to_string();

    return 0;
}
