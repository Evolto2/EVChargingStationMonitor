#include "evcs/io/charger_csv_reader.h"

#include <cctype>
#include <cmath>
#include <fstream>
#include <sstream>
#include <unordered_set>

namespace evcs::io {
namespace {

std::string trim(std::string value) {
    const auto is_space = [](const unsigned char character) {
        return std::isspace(character) != 0;
    };

    while (!value.empty() && is_space(static_cast<unsigned char>(value.front()))) {
        value.erase(value.begin());
    }
    while (!value.empty() && is_space(static_cast<unsigned char>(value.back()))) {
        value.pop_back();
    }
    return value;
}

std::vector<std::string> split_fields(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;

    while (std::getline(stream, field, ',')) {
        fields.push_back(trim(field));
    }
    if (!line.empty() && line.back() == ',') {
        fields.emplace_back();
    }
    return fields;
}

}  // namespace

ChargerCsvResult read_chargers_csv(const std::filesystem::path& file_path) {
    ChargerCsvResult result;
    std::ifstream input(file_path);
    if (!input) {
        result.errors.push_back("Cannot open file: " + file_path.string());
        return result;
    }

    std::string line;
    if (!std::getline(input, line)) {
        result.errors.push_back("The CSV file is empty; expected a header row.");
        return result;
    }

    const std::vector<std::string> expected_header{
        "id", "connector_type", "rated_power_kw", "state"};
    if (split_fields(line) != expected_header) {
        result.errors.push_back(
            "Line 1: expected header id,connector_type,rated_power_kw,state.");
        return result;
    }

    std::unordered_set<std::string> seen_ids;
    std::size_t line_number = 1;
    while (std::getline(input, line)) {
        ++line_number;
        if (trim(line).empty()) {
            continue;
        }

        const auto fields = split_fields(line);
        if (fields.size() != 4) {
            result.errors.push_back("Line " + std::to_string(line_number) +
                                    ": expected 4 comma-separated fields.");
            continue;
        }

        const auto& id = fields[0];
        const auto& connector_type = fields[1];
        const auto& power_text = fields[2];
        const auto& state_text = fields[3];
        if (id.empty() || connector_type.empty()) {
            result.errors.push_back("Line " + std::to_string(line_number) +
                                    ": charger ID and connector type are required.");
            continue;
        }
        double rated_power_kw = 0.0;
        std::size_t parsed_characters = 0;
        try {
            rated_power_kw = std::stod(power_text, &parsed_characters);
        } catch (const std::exception&) {
            result.errors.push_back("Line " + std::to_string(line_number) +
                                    ": rated power must be a number.");
            continue;
        }
        if (parsed_characters != power_text.size() || !std::isfinite(rated_power_kw) ||
            rated_power_kw <= 0.0) {
            result.errors.push_back("Line " + std::to_string(line_number) +
                                    ": rated power must be a finite positive number.");
            continue;
        }

        const auto state = domain::charger_state_from_string(state_text);
        if (!state.has_value()) {
            result.errors.push_back("Line " + std::to_string(line_number) +
                                    ": state must be Available, Charging, or Fault.");
            continue;
        }

        if (!seen_ids.insert(id).second) {
            result.errors.push_back("Line " + std::to_string(line_number) +
                                    ": duplicate charger ID '" + id + "'.");
            continue;
        }

        result.chargers.push_back({id, connector_type, rated_power_kw, *state});
    }

    return result;
}

}  // namespace evcs::io
