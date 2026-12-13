#pragma once

#include "record.h"

#include <cstddef>
#include <string>
#include <vector>

struct SearchResult {
    const Record* record = nullptr;
    std::size_t comparisons = 0;
};

struct LocationSearchResult {
    std::vector<const Record*> matches;
    std::size_t comparisons = 0;
};

SearchResult linearSearchById(const std::vector<Record>& records,
                              const std::string& id);
LocationSearchResult linearSearchByLocation(
    const std::vector<Record>& records, const std::string& location);
