#include "evcs/domain/charger.h"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    // Demonstration records only; these are not measurements from a real station.
    const std::vector<evcs::domain::Charger> chargers{
        {"DC-001", "CCS2", 120.0, evcs::domain::ChargerState::Charging},
        {"DC-002", "CCS2", 120.0, evcs::domain::ChargerState::Available},
        {"AC-001", "Type 2", 7.0, evcs::domain::ChargerState::Fault},
    };

    int charging_count = 0;
    int available_count = 0;
    int fault_count = 0;
    double total_rated_power_kw = 0.0;

    std::cout << "EV Charging Station Monitor (demo data)\n";
    std::cout << "----------------------------------------\n";
    std::cout << std::left << std::setw(10) << "Charger"
              << std::setw(12) << "Connector"
              << std::right << std::setw(12) << "Rated kW"
              << "  State\n";

    for (const auto& charger : chargers) {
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
    std::cout << "  Total chargers: " << chargers.size() << '\n';
    std::cout << "  Charging:      " << charging_count << '\n';
    std::cout << "  Available:     " << available_count << '\n';
    std::cout << "  Fault:         " << fault_count << '\n';
    std::cout << "  Rated capacity: " << std::fixed << std::setprecision(1)
              << total_rated_power_kw << " kW\n";

    return 0;
}
