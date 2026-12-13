#include "call_trace.h"
#include "dataset_loader.h"
#include "ranking.h"
#include "record.h"
#include "search.h"
#include "stage05.h"

#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int checks = 0;
int failures = 0;

void check(bool condition, const std::string& label) {
    ++checks;
    if (condition) {
        std::cout << "[PASS] " << label << '\n';
    } else {
        ++failures;
        std::cout << "[FAIL] " << label << '\n';
    }
}

Record makeRecord(const std::string& id, const std::string& location,
                  const std::string& risk, double a,
                  RecordStatus status = RecordStatus::Valid) {
    Record record;
    record.id = id;
    record.location = location;
    record.concentrationA = a;
    record.concentrationB = a / 2.0;
    record.exposureDuration = 10.0;
    record.riskCategory = risk;
    record.vulnerableCount = 100;
    record.dataOrigin = "SYNTHETIC";
    record.seed = 42;
    record.status = status;
    if (status == RecordStatus::Invalid) {
        record.statusReason = "fixture invalid";
    }
    return record;
}

RankingEntry makeEntry(const std::string& id, double score,
                       double concentrationA) {
    RankingEntry entry;
    entry.record = makeRecord(id, "Jalan", "Sedang", concentrationA);
    entry.priorityScore = score;
    return entry;
}

void testEmptySelection() {
    std::vector<RankingEntry> entries;
    selectionSortRanking(entries);
    check(entries.empty(), "Selection Sort pada data kosong tidak crash");

    CallTrace trace;
    const std::vector<RankingEntry> ranking = buildRanking({}, trace);
    check(ranking.empty(), "buildRanking pada data kosong menghasilkan ranking kosong");
    check(trace.depth() == 0, "Kedalaman Call Stack kembali 0 setelah ranking kosong");
}

void testSingleSelection() {
    std::vector<RankingEntry> entries{makeEntry("K14-001", 10.0, 1.0)};
    selectionSortRanking(entries);
    check(entries.size() == 1 && entries[0].record.id == "K14-001",
          "Selection Sort pada satu elemen mempertahankan elemen");
}

void testReverseSelection() {
    std::vector<RankingEntry> entries{
        makeEntry("K14-001", 10.0, 1.0),
        makeEntry("K14-002", 20.0, 2.0),
        makeEntry("K14-003", 30.0, 3.0),
    };
    selectionSortRanking(entries);
    check(entries[0].record.id == "K14-003" &&
              entries[1].record.id == "K14-002" &&
              entries[2].record.id == "K14-001",
          "Selection Sort membalik urutan naik menjadi prioritas menurun");
}

void testTieBreak() {
    std::vector<RankingEntry> entries{
        makeEntry("K14-003", 50.0, 20.0),
        makeEntry("K14-001", 50.0, 20.0),
        makeEntry("K14-002", 50.0, 10.0),
        makeEntry("K14-009", 60.0, 1.0),
    };
    selectionSortRanking(entries);
    check(entries[0].record.id == "K14-009", "Skor prioritas lebih tinggi di atas");
    check(entries[1].record.id == "K14-001",
          "Skor sama: ID lebih kecil menang");
    check(entries[2].record.id == "K14-002",
          "Skor sama: ID menengah berada di tengah");
    check(entries[3].record.id == "K14-003",
          "Skor sama: ID lebih besar berada di bawah");
}

void testAllEqualIds() {
    std::vector<RankingEntry> entries{
        makeEntry("K14-003", 50.0, 10.0),
        makeEntry("K14-001", 50.0, 10.0),
        makeEntry("K14-002", 50.0, 10.0),
    };
    selectionSortRanking(entries);
    check(entries[0].record.id == "K14-001" &&
              entries[1].record.id == "K14-002" &&
              entries[2].record.id == "K14-003",
          "Semua skor sama: ID ascending");
}

void testSearchById() {
    std::vector<Record> records{
        makeRecord("K14-001", "Jalan", "Sedang", 10.0),
        makeRecord("K14-002", "Industri", "Tinggi", 20.0),
        makeRecord("K14-003", "Industri", "Tinggi", 30.0),
    };

    const SearchResult found = linearSearchById(records, " K14-002 ");
    check(found.record != nullptr && found.record->id == "K14-002",
          "Linear Search ID menemukan target setelah trim");
    check(found.comparisons == 2, "Linear Search ID berhenti pada kecocokan pertama");

    const SearchResult missing = linearSearchById(records, "K14-999");
    check(missing.record == nullptr, "Linear Search ID tidak ditemukan");
    check(missing.comparisons == 3, "Linear Search ID memeriksa seluruh data bila tidak cocok");
}

void testSearchByLocation() {
    std::vector<Record> records{
        makeRecord("K14-001", "Jalan", "Sedang", 10.0),
        makeRecord("K14-002", "Industri", "Tinggi", 20.0),
        makeRecord("K14-003", "Industri", "Tinggi", 30.0),
    };

    const LocationSearchResult industry =
        linearSearchByLocation(records, "industri");
    check(industry.matches.size() == 2,
          "Linear Search lokasi mengumpulkan semua kecocokan");
    check(industry.comparisons == 3,
          "Linear Search lokasi memeriksa seluruh data");
    check(industry.matches[0]->id == "K14-002" &&
              industry.matches[1]->id == "K14-003",
          "Linear Search lokasi mempertahankan urutan data");

    const LocationSearchResult missing =
        linearSearchByLocation(records, "Taman");
    check(missing.matches.empty(), "Linear Search lokasi tanpa kecocokan");
}

void testInvalidExcluded() {
    std::vector<Record> records{
        makeRecord("K14-001", "Jalan", "Sedang", 10.0),
        makeRecord("K14-002", "Jalan", "Sedang", 20.0, RecordStatus::Invalid),
        makeRecord("K14-003", "Jalan", "Sedang", 30.0,
                   RecordStatus::DataIncomplete),
    };
    CallTrace trace;
    const std::vector<RankingEntry> ranking = buildRanking(records, trace);
    check(ranking.size() == 1 && ranking[0].record.id == "K14-001",
          "Record INVALID dan DATA_INCOMPLETE tidak masuk ranking");
}

void testCallTrace() {
    std::vector<Record> records{makeRecord("K14-001", "Jalan", "Sedang", 10.0)};
    CallTrace trace;
    std::ostringstream sink;
    showRanking(records, sink, trace, false);

    const std::vector<TraceEntry>& entries = trace.entries();
    check(entries.size() == 8, "Call Stack mencatat 8 entri masuk/keluar");
    check(entries[0].function == "showRanking" && entries[0].depth == 0 &&
              entries[0].entering,
          "Call Stack dimulai showRanking depth 0");
    check(entries[1].function == "buildRanking" && entries[1].depth == 1,
          "showRanking memanggil buildRanking depth 1");
    check(entries[2].function == "calculateScores" && entries[2].depth == 2,
          "buildRanking memanggil calculateScores depth 2");
    check(entries[3].function == "calculateStage05Priority" &&
              entries[3].depth == 3,
          "calculateScores memanggil perhitungan prioritas depth 3");
    check(entries[4].function == "calculateStage05Priority" &&
              entries[4].depth == 3 && !entries[4].entering,
          "Perhitungan prioritas keluar pada depth 3");
    check(entries[7].function == "showRanking" && entries[7].depth == 0 &&
              !entries[7].entering,
          "Call Stack ditutup kembali di showRanking depth 0");
    check(trace.depth() == 0, "Kedalaman Call Stack kembali 0");
}

void testCsvDataset() {
    const LoadResult load = loadDataset("data/dataset_synthetic.csv");
    check(load.ok, "Dataset CSV berhasil dimuat");
    check(load.errors.empty(), "Dataset CSV tanpa error muat");
    check(load.records.size() == 30, "Dataset CSV berisi 30 record");

    int valid = 0;
    for (const Record& record : load.records) {
        if (record.status == RecordStatus::Valid) {
            ++valid;
        }
    }
    check(valid == 30, "Seluruh record dataset utama VALID");

    CallTrace trace;
    const std::vector<RankingEntry> ranking = buildRanking(load.records, trace);
    check(ranking.size() == 30, "Ranking dataset utama berisi 30 record");
    check(ranking.front().record.id == "K14-011",
          "Record batas atas menjadi peringkat pertama pada kriteria Tahap 05");
    check(ranking.back().record.id == "K14-004",
          "Record batas bawah menjadi peringkat terakhir pada kriteria Tahap 05");

    std::size_t position001 = ranking.size();
    std::size_t position005 = ranking.size();
    for (std::size_t i = 0; i < ranking.size(); ++i) {
        if (ranking[i].record.id == "K14-001") {
            position001 = i;
        }
        if (ranking[i].record.id == "K14-005") {
            position005 = i;
        }
    }
    check(position001 < position005,
          "Tie pair K14-001 dan K14-005 diurutkan ID ascending");

    bool sorted = true;
    for (std::size_t i = 1; i < ranking.size(); ++i) {
        if (isHigherPriority(ranking[i], ranking[i - 1])) {
            sorted = false;
        }
    }
    check(sorted, "Seluruh ranking konsisten dengan comparator prioritas");

    const SearchResult found = linearSearchById(load.records, "K14-011");
    check(found.record != nullptr && found.record->riskCategory == "Sangat Tinggi",
          "Linear Search ID pada dataset menemukan K14-011");

    const SearchResult missing = linearSearchById(load.records, "K14-999");
    check(missing.record == nullptr, "Linear Search ID pada dataset tidak ditemukan");

    const LocationSearchResult industry =
        linearSearchByLocation(load.records, "industri");
    check(industry.matches.size() == 8,
          "Linear Search lokasi Industri menemukan 8 record");
}

} // namespace

int main() {
    std::cout << "=== Stage 05 Tests ===\n";
    testEmptySelection();
    testSingleSelection();
    testReverseSelection();
    testTieBreak();
    testAllEqualIds();
    testSearchById();
    testSearchByLocation();
    testInvalidExcluded();
    testCallTrace();
    testCsvDataset();

    std::cout << "\nTotal checks: " << checks << ", failures: " << failures
              << '\n';
    if (failures == 0) {
        std::cout << "OVERALL: PASS\n";
        return 0;
    }
    std::cout << "OVERALL: FAIL\n";
    return 1;
}
