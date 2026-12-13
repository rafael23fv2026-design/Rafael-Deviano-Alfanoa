#pragma once

#include <string>

enum class RecordStatus {
    Valid,
    DataIncomplete,
    Invalid
};

inline const char* statusText(RecordStatus status) {
    switch (status) {
    case RecordStatus::Valid:
        return "VALID";
    case RecordStatus::DataIncomplete:
        return "DATA_INCOMPLETE";
    case RecordStatus::Invalid:
        return "INVALID";
    }
    return "INVALID";
}

struct Record {
    std::string id;
    std::string location;
    double concentrationA = 0.0;
    double concentrationB = 0.0;
    double exposureDuration = 0.0;
    std::string riskCategory;
    int vulnerableCount = 0;
    std::string dataOrigin;
    int seed = 0;
    RecordStatus status = RecordStatus::DataIncomplete;
    std::string statusReason;
};
