#pragma once

#include <optional>
#include <string>
#include <string_view>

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
[[nodiscard]] std::optional<ChargerState> charger_state_from_string(std::string_view value);

}  // namespace evcs::domain
