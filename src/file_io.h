#pragma once

#include "record.h"

#include <string>
#include <vector>

struct SaveResult {
    bool ok = false;
    std::string error;
};

struct StrictLoadResult {
    std::vector<Record> records;
    std::vector<std::string> errors;
    bool ok = false;
};

SaveResult saveDatasetCsv(const std::vector<Record>& records,
                          const std::string& path);
StrictLoadResult loadDatasetTransactional(const std::string& path);
