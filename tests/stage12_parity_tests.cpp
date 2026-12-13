#include "call_trace.h"
#include "dataset_loader.h"
#include "ranking.h"
#include "search.h"
#include "stage05.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

const char* const kHeader =
    "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed";

LoadResult loadFixture(const std::string& name, const std::string& rows) {
    const std::string path = "/tmp/opencode/" + name;
    std::ofstream file(path);
    if (!file) {
        LoadResult result;
        result.errors.push_back("Tidak dapat membuat fixture " + path);
        return result;
    }
    file << kHeader << '\n' << rows;
    file.close();
    LoadResult result = loadDataset(path);
    std::remove(path.c_str());
    return result;
}

const RankingEntry* findEntry(const std::vector<RankingEntry>& entries,
                              const std::string& id) {
    for (const RankingEntry& entry : entries) {
        if (entry.record.id == id) {
            return &entry;
        }
    }
    return nullptr;
}

std::size_t indexOf(const std::vector<RankingEntry>& entries,
                    const std::string& id) {
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].record.id == id) {
            return i;
        }
    }
    return entries.size();
}

} // namespace

int main(int argc, char** argv) {
    const std::string path =
        argc > 1 ? argv[1] : "data/dataset_synthetic.csv";
    const LoadResult load = loadDataset(path);
    if (!load.ok) {
        std::cerr << "dataset_ok=0\n";
        for (const std::string& error : load.errors) {
            std::cerr << "error=" << error << '\n';
        }
        return 1;
    }

    int validCount = 0;
    for (const Record& record : load.records) {
        if (record.status == RecordStatus::Valid) {
            ++validCount;
        }
    }

    const SearchResult found = linearSearchById(load.records, "K14-011");
    const SearchResult missing = linearSearchById(load.records, "K14-999");
    const LocationSearchResult industri =
        linearSearchByLocation(load.records, "industri");
    const LocationSearchResult taman =
        linearSearchByLocation(load.records, "TAMAN");

    CallTrace trace;
    const std::vector<RankingEntry> ranking = buildRanking(load.records, trace);
    const RankingEntry* low = findEntry(ranking, "K14-004");
    const RankingEntry* high = findEntry(ranking, "K14-011");
    const std::size_t firstTie = indexOf(ranking, "K14-001");
    const std::size_t secondTie = indexOf(ranking, "K14-005");

    std::cout << "dataset_records=" << load.records.size() << '\n';
    std::cout << "dataset_valid=" << validCount << '\n';
    std::cout << "search_K14-011_found=" << (found.record != nullptr ? 1 : 0)
              << " comparisons=" << found.comparisons << '\n';
    std::cout << "search_K14-999_found=" << (missing.record != nullptr ? 1 : 0)
              << " comparisons=" << missing.comparisons << '\n';
    std::cout << "location_industri=" << industri.matches.size()
              << " comparisons=" << industri.comparisons << '\n';
    std::cout << "location_TAMAN=" << taman.matches.size()
              << " comparisons=" << taman.comparisons << '\n';
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "priority_K14-004="
              << (low != nullptr ? low->priorityScore : -1.0) << '\n';
    std::cout << "priority_K14-011="
              << (high != nullptr ? high->priorityScore : -1.0) << '\n';
    std::cout << "ranking_count=" << ranking.size() << '\n';
    std::cout << "ranking_first="
              << (ranking.empty() ? "(empty)" : ranking.front().record.id)
              << '\n';
    std::cout << "ranking_last="
              << (ranking.empty() ? "(empty)" : ranking.back().record.id)
              << '\n';
    std::cout << "tie_K14-001_before_K14-005="
              << (firstTie < secondTie ? 1 : 0) << '\n';

    const LoadResult missingDuration = loadFixture(
        "k14_stage12_missing.csv",
        "K14-901,Jalan,100.00,50.00,,Sedang,100,SYNTHETIC,42\n");
    const LoadResult outOfRange = loadFixture(
        "k14_stage12_range.csv",
        "K14-902,Jalan,600.00,50.00,10.00,Sedang,100,SYNTHETIC,42\n");
    const LoadResult duplicate = loadFixture(
        "k14_stage12_duplicate.csv",
        "K14-903,Jalan,100.00,50.00,10.00,Sedang,100,SYNTHETIC,42\n"
        "K14-903,Taman,100.00,50.00,10.00,Rendah,100,SYNTHETIC,42\n");

    std::cout << "status_missing_duration="
              << (missingDuration.records.empty()
                      ? "MISSING"
                      : statusText(missingDuration.records[0].status))
              << '\n';
    std::cout << "status_out_of_range="
              << (outOfRange.records.empty()
                      ? "MISSING"
                      : statusText(outOfRange.records[0].status))
              << '\n';
    int duplicateInvalid = 0;
    for (const Record& record : duplicate.records) {
        if (record.id == "K14-903" &&
            record.status == RecordStatus::Invalid) {
            ++duplicateInvalid;
        }
    }
    std::cout << "duplicate_invalid_count=" << duplicateInvalid << '\n';
    return 0;
}
