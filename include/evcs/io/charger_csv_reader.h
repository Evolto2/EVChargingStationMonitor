#pragma once

#include "evcs/domain/charger.h"

#include <filesystem>
#include <string>
#include <vector>

namespace evcs::io {

struct ChargerCsvResult {
    std::vector<domain::Charger> chargers;
    std::vector<std::string> errors;
};

[[nodiscard]] ChargerCsvResult read_chargers_csv(const std::filesystem::path& file_path);

}  // namespace evcs::io
