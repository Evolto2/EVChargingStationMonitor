#pragma once

#include <string>

namespace evcs::domain {

enum class ChargerState {
    Available,
    Charging,
    Fault
};

struct Charger {
    std::string id;
    std::string connector_type;
    double rated_power_kw;
    ChargerState state;
};

[[nodiscard]] std::string to_string(ChargerState state);

}  // namespace evcs::domain
