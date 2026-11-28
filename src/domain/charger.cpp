#include "evcs/domain/charger.h"

namespace evcs::domain {

std::string to_string(const ChargerState state) {
    switch (state) {
        case ChargerState::Available:
            return "Available";
        case ChargerState::Charging:
            return "Charging";
        case ChargerState::Fault:
            return "Fault";
    }

    return "Unknown";
}

std::optional<ChargerState> charger_state_from_string(const std::string_view value) {
    if (value == "Available") {
        return ChargerState::Available;
    }
    if (value == "Charging") {
        return ChargerState::Charging;
    }
    if (value == "Fault") {
        return ChargerState::Fault;
    }

    return std::nullopt;
}

}  // namespace evcs::domain
