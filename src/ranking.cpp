#include "ranking.h"

#include <utility>

bool isHigherPriority(const RankingEntry& left, const RankingEntry& right) {
    if (left.priorityScore != right.priorityScore) {
        return left.priorityScore > right.priorityScore;
    }
    return left.record.id < right.record.id;
}

void selectionSortRanking(std::vector<RankingEntry>& entries) {
    if (entries.size() < 2) {
        return;
    }

    for (std::size_t i = 0; i + 1 < entries.size(); ++i) {
        std::size_t best = i;
        for (std::size_t j = i + 1; j < entries.size(); ++j) {
            if (isHigherPriority(entries[j], entries[best])) {
                best = j;
            }
        }
        if (best != i) {
            std::swap(entries[i], entries[best]);
        }
    }
}
