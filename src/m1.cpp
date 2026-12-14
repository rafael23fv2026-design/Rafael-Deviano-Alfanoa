#include "m1.h"

#include <cstddef>

namespace {

bool isFinite(double value) {
    return value == value && value <= 1e308 && value >= -1e308;
}

} // namespace

double normalizeBenefit(double value, double minValue, double maxValue,
                        bool& zeroRange) {
    zeroRange = false;
    if (maxValue == minValue) {
        zeroRange = true;
        return 50.0;
    }
    return 100.0 * (value - minValue) / (maxValue - minValue);
}

double normalizeCost(double value, double minValue, double maxValue,
                     bool& zeroRange) {
    zeroRange = false;
    if (maxValue == minValue) {
        zeroRange = true;
        return 50.0;
    }
    return 100.0 * (maxValue - value) / (maxValue - minValue);
}

double normalizeUrgency(double value, double minValue, double maxValue,
                        bool& zeroRange) {
    return normalizeBenefit(value, minValue, maxValue, zeroRange);
}

bool scoreLocationCategory(const std::string& location, double& score,
                           std::string& reason) {
    reason.clear();
    if (location == "Jalan") {
        score = 75.0;
        return true;
    }
    if (location == "Industri") {
        score = 100.0;
        return true;
    }
    if (location == "Permukiman") {
        score = 60.0;
        return true;
    }
    if (location == "Taman") {
        score = 25.0;
        return true;
    }
    reason = "lokasi tidak dikenal untuk rubrik M1";
    return false;
}

M1Bounds collectM1Bounds(const std::vector<Record>& records) {
    M1Bounds bounds;
    for (std::size_t i = 0; i < records.size(); ++i) {
        const Record& record = records[i];
        if (record.status != RecordStatus::Valid) {
            continue;
        }
        if (!bounds.hasValid) {
            bounds.minA = record.concentrationA;
            bounds.maxA = record.concentrationA;
            bounds.minB = record.concentrationB;
            bounds.maxB = record.concentrationB;
            bounds.hasValid = true;
            continue;
        }
        if (record.concentrationA < bounds.minA) {
            bounds.minA = record.concentrationA;
        }
        if (record.concentrationA > bounds.maxA) {
            bounds.maxA = record.concentrationA;
        }
        if (record.concentrationB < bounds.minB) {
            bounds.minB = record.concentrationB;
        }
        if (record.concentrationB > bounds.maxB) {
            bounds.maxB = record.concentrationB;
        }
    }
    return bounds;
}

M1Result calculateM1(const Record& record, const M1Bounds& bounds) {
    M1Result result;
    if (record.status != RecordStatus::Valid) {
        result.reason = "record bukan VALID";
        return result;
    }
    if (!bounds.hasValid) {
        result.reason = "tidak ada record VALID untuk normalisasi M1";
        return result;
    }
    if (!isFinite(record.concentrationA) || !isFinite(record.concentrationB)) {
        result.reason = "nilai konsentrasi tidak valid";
        return result;
    }

    double locationScore = 0.0;
    std::string locationReason;
    if (!scoreLocationCategory(record.location, locationScore, locationReason)) {
        result.reason = locationReason;
        return result;
    }

    bool zeroA = false;
    bool zeroB = false;
    result.scores.concentrationA =
        normalizeUrgency(record.concentrationA, bounds.minA, bounds.maxA, zeroA);
    result.scores.concentrationB =
        normalizeUrgency(record.concentrationB, bounds.minB, bounds.maxB, zeroB);
    result.scores.location = locationScore;
    result.m1 = 0.50 * result.scores.concentrationA +
                0.30 * result.scores.concentrationB +
                0.20 * result.scores.location;
    result.ok = true;
    return result;
}
