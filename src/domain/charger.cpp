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

}  // namespace evcs::domain
