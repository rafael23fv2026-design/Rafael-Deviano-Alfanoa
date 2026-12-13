#pragma once

#include "record.h"

#include <string>
#include <vector>

struct LoadResult {
    std::vector<Record> records;
    std::vector<std::string> errors;
    bool ok = false;
};

LoadResult loadDataset(const std::string& path);
