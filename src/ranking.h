#pragma once

#include "record.h"

#include <vector>

struct RankingEntry {
    Record record;
    double priorityScore = 0.0;
};

bool isHigherPriority(const RankingEntry& left, const RankingEntry& right);
void selectionSortRanking(std::vector<RankingEntry>& entries);
