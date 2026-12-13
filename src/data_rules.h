#pragma once

#include <string>

namespace data_rules {

constexpr double kMinConcentrationA = 0.0;
constexpr double kMaxConcentrationA = 500.0;
constexpr double kMinConcentrationB = 0.0;
constexpr double kMaxConcentrationB = 300.0;
constexpr double kMinExposureDuration = 0.0;
constexpr double kMaxExposureDuration = 24.0;
constexpr int kMinVulnerableCount = 0;
constexpr int kMaxVulnerableCount = 1000;
constexpr int kMinSeed = 0;
constexpr int kMaxSeed = 2147483647;

inline bool isValidLocation(const std::string& value) {
    return value == "Jalan" || value == "Industri" || value == "Permukiman" ||
           value == "Taman";
}

inline bool isValidRiskCategory(const std::string& value) {
    return value == "Sangat Rendah" || value == "Rendah" || value == "Sedang" ||
           value == "Tinggi" || value == "Sangat Tinggi";
}

inline bool isValidDataOrigin(const std::string& value) {
    return value == "SYNTHETIC";
}

} // namespace data_rules
