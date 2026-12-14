#include "m2.h"

#include "m1.h"

#include <cstddef>

namespace {

bool isFinite(double value) {
    return value == value && value <= 1e308 && value >= -1e308;
}

} // namespace

bool scoreRiskCategory(const std::string& riskCategory, double& score,
                       std::string& reason) {
    reason.clear();
    if (riskCategory == "Sangat Rendah") {
        score = 0.0;
        return true;
    }
    if (riskCategory == "Rendah") {
        score = 25.0;
        return true;
    }
    if (riskCategory == "Sedang") {
        score = 50.0;
        return true;
    }
    if (riskCategory == "Tinggi") {
        score = 75.0;
        return true;
    }
    if (riskCategory == "Sangat Tinggi") {
        score = 100.0;
        return true;
    }
    reason = "kategori risiko tidak dikenal untuk rubrik M2";
    return false;
}

double calculateExposureIndex(double scoreA, double scoreB, double durationScore) {
    return 0.50 * ((scoreA + scoreB) / 2.0) + 0.50 * durationScore;
}

M2Bounds collectM2Bounds(const std::vector<Record>& records) {
    M2Bounds bounds;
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
            bounds.minDuration = record.exposureDuration;
            bounds.maxDuration = record.exposureDuration;
            bounds.minVulnerable = record.vulnerableCount;
            bounds.maxVulnerable = record.vulnerableCount;
            bounds.hasValid = true;
            continue;
        }
        if (record.concentrationA < bounds.minA) bounds.minA = record.concentrationA;
        if (record.concentrationA > bounds.maxA) bounds.maxA = record.concentrationA;
        if (record.concentrationB < bounds.minB) bounds.minB = record.concentrationB;
        if (record.concentrationB > bounds.maxB) bounds.maxB = record.concentrationB;
        if (record.exposureDuration < bounds.minDuration) bounds.minDuration = record.exposureDuration;
        if (record.exposureDuration > bounds.maxDuration) bounds.maxDuration = record.exposureDuration;
        if (record.vulnerableCount < bounds.minVulnerable) bounds.minVulnerable = record.vulnerableCount;
        if (record.vulnerableCount > bounds.maxVulnerable) bounds.maxVulnerable = record.vulnerableCount;
    }
    return bounds;
}

M2Result calculateM2(const Record& record, const M2Bounds& bounds) {
    M2Result result;
    if (record.status != RecordStatus::Valid) {
        result.reason = "record bukan VALID";
        return result;
    }
    if (!bounds.hasValid) {
        result.reason = "tidak ada record VALID untuk normalisasi M2";
        return result;
    }
    if (!isFinite(record.concentrationA) || !isFinite(record.concentrationB) ||
        !isFinite(record.exposureDuration)) {
        result.reason = "nilai numerik tidak valid";
        return result;
    }

    double riskScore = 0.0;
    std::string riskReason;
    if (!scoreRiskCategory(record.riskCategory, riskScore, riskReason)) {
        result.reason = riskReason;
        return result;
    }

    bool zeroA = false;
    bool zeroB = false;
    bool zeroDuration = false;
    bool zeroVulnerable = false;

    result.scores.concentrationAScore =
        normalizeUrgency(record.concentrationA, bounds.minA, bounds.maxA, zeroA);
    result.scores.concentrationBScore =
        normalizeUrgency(record.concentrationB, bounds.minB, bounds.maxB, zeroB);
    result.scores.durationScore = normalizeUrgency(record.exposureDuration,
                                                   bounds.minDuration,
                                                   bounds.maxDuration,
                                                   zeroDuration);
    result.scores.exposureIndex = calculateExposureIndex(
        result.scores.concentrationAScore, result.scores.concentrationBScore,
        result.scores.durationScore);
    result.scores.riskCategory = riskScore;
    result.scores.vulnerable = normalizeUrgency(
        static_cast<double>(record.vulnerableCount),
        static_cast<double>(bounds.minVulnerable),
        static_cast<double>(bounds.maxVulnerable), zeroVulnerable);

    result.m2 = 0.40 * result.scores.exposureIndex +
                0.35 * result.scores.riskCategory +
                0.25 * result.scores.vulnerable;
    result.ok = true;
    return result;
}
