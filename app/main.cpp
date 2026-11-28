#include "evcs/io/charger_csv_reader.h"

#include <filesystem>
#include <iomanip>
#include <iostream>

int main(const int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: evcs_monitor [path/to/chargers.csv]\n";
        return 2;
    }

    const std::filesystem::path input_path =
        argc == 2 ? argv[1] : std::filesystem::path("data/chargers.csv");
    const auto result = evcs::io::read_chargers_csv(input_path);
    for (const auto& error : result.errors) {
        std::cerr << "[CSV] " << error << '\n';
    }
    if (result.chargers.empty()) {
        std::cerr << "No valid charger records were loaded.\n";
        return 1;
    }

    int charging_count = 0;
    int available_count = 0;
    int fault_count = 0;
    double total_rated_power_kw = 0.0;

    std::cout << "EV Charging Station Monitor\n";
    std::cout << "Input: " << input_path.string() << '\n';
    std::cout << "----------------------------------------\n";
    std::cout << std::left << std::setw(10) << "Charger"
              << std::setw(12) << "Connector"
              << std::right << std::setw(12) << "Rated kW"
              << "  State\n";

    for (const auto& charger : result.chargers) {
        total_rated_power_kw += charger.rated_power_kw;

        switch (charger.state) {
            case evcs::domain::ChargerState::Charging:
                ++charging_count;
                break;
            case evcs::domain::ChargerState::Available:
                ++available_count;
                break;
            case evcs::domain::ChargerState::Fault:
                ++fault_count;
                break;
        }

        std::cout << std::left << std::setw(10) << charger.id
                  << std::setw(12) << charger.connector_type
                  << std::right << std::setw(12) << std::fixed
                  << std::setprecision(1) << charger.rated_power_kw
                  << "  " << evcs::domain::to_string(charger.state) << '\n';
    }

    std::cout << "\nStation summary\n";
    std::cout << "  Total chargers: " << result.chargers.size() << '\n';
    std::cout << "  Charging:      " << charging_count << '\n';
    std::cout << "  Available:     " << available_count << '\n';
    std::cout << "  Fault:         " << fault_count << '\n';
    std::cout << "  Rated capacity: " << std::fixed << std::setprecision(1)
              << total_rated_power_kw << " kW\n";

    return result.errors.empty() ? 0 : 3;
}
