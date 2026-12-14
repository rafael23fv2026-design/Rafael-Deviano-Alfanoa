#pragma once

#include "record.h"

#include <cstddef>
#include <string>
#include <vector>

struct M2IndicatorScores {
    double concentrationAScore = 0.0;
    double concentrationBScore = 0.0;
    double durationScore = 0.0;
    double exposureIndex = 0.0;
    double riskCategory = 0.0;
    double vulnerable = 0.0;
};

struct M2Result {
    bool ok = false;
    std::string reason;
    M2IndicatorScores scores;
    double m2 = 0.0;
};

struct M2Bounds {
    double minA = 0.0;
    double maxA = 0.0;
    double minB = 0.0;
    double maxB = 0.0;
    double minDuration = 0.0;
    double maxDuration = 0.0;
    int minVulnerable = 0;
    int maxVulnerable = 0;
    bool hasValid = false;
};

bool scoreRiskCategory(const std::string& riskCategory, double& score,
                       std::string& reason);
double calculateExposureIndex(double scoreA, double scoreB, double durationScore);

M2Bounds collectM2Bounds(const std::vector<Record>& records);
M2Result calculateM2(const Record& record, const M2Bounds& bounds);
