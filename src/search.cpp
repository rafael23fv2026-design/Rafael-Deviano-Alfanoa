#include "search.h"

#include "text_utils.h"

SearchResult linearSearchById(const std::vector<Record>& records,
                              const std::string& id) {
    SearchResult result;
    const std::string target = trim(id);
    for (const Record& record : records) {
        ++result.comparisons;
        if (trim(record.id) == target) {
            result.record = &record;
            return result;
        }
    }
    return result;
}

LocationSearchResult linearSearchByLocation(
    const std::vector<Record>& records, const std::string& location) {
    LocationSearchResult result;
    const std::string target = toLower(trim(location));
    for (const Record& record : records) {
        ++result.comparisons;
        if (toLower(trim(record.location)) == target) {
            result.matches.push_back(&record);
        }
    }
    return result;
}
