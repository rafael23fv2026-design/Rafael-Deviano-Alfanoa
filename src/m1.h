#pragma once

#include "record.h"

#include <cstddef>
#include <string>
#include <vector>

struct M1IndicatorScores {
    double concentrationA = 0.0;
    double concentrationB = 0.0;
    double location = 0.0;
};

struct M1Result {
    bool ok = false;
    std::string reason;
    M1IndicatorScores scores;
    double m1 = 0.0;
};

struct M1Bounds {
    double minA = 0.0;
    double maxA = 0.0;
    double minB = 0.0;
    double maxB = 0.0;
    bool hasValid = false;
    bool zeroRangeA = false;
    bool zeroRangeB = false;
};

double normalizeBenefit(double value, double minValue, double maxValue,
                        bool& zeroRange);
double normalizeCost(double value, double minValue, double maxValue,
                     bool& zeroRange);
double normalizeUrgency(double value, double minValue, double maxValue,
                        bool& zeroRange);

bool scoreLocationCategory(const std::string& location, double& score,
                           std::string& reason);

M1Bounds collectM1Bounds(const std::vector<Record>& records);
M1Result calculateM1(const Record& record, const M1Bounds& bounds);
