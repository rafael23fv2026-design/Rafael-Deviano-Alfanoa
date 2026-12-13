#include "call_trace.h"
#include "dataset_loader.h"
#include "file_io.h"
#include "history_stack.h"
#include "ranking.h"
#include "record.h"
#include "search.h"
#include "stage05.h"

#include <cmath>
#include <cstdio>
#include <fstream>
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

bool almostEqual(double left, double right, double epsilon = 1e-9) {
    return std::fabs(left - right) < epsilon;
}

Record makeRecord(const std::string& id, const std::string& location,
                  const std::string& risk, double a, double b, double duration,
                  int vulnerable, RecordStatus status = RecordStatus::Valid) {
    Record record;
    record.id = id;
    record.location = location;
    record.concentrationA = a;
    record.concentrationB = b;
    record.exposureDuration = duration;
    record.riskCategory = risk;
    record.vulnerableCount = vulnerable;
    record.dataOrigin = "SYNTHETIC";
    record.seed = 42;
    record.status = status;
    if (status != RecordStatus::Valid) {
        record.statusReason = "fixture";
    }
    return record;
}

void writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::out | std::ios::trunc);
    out << content;
}

void removeFile(const std::string& path) {
    std::remove(path.c_str());
}

const char* const HEADER =
    "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed\n";

double riskScore(const std::string& category) {
    if (category == "Sangat Rendah") {
        return 0.0;
    }
    if (category == "Rendah") {
        return 25.0;
    }
    if (category == "Sedang") {
        return 50.0;
    }
    if (category == "Tinggi") {
        return 75.0;
    }
    if (category == "Sangat Tinggi") {
        return 100.0;
    }
    return -1.0;
}

void testDatasetProperties() {
    const LoadResult load = loadDataset("data/dataset_synthetic.csv");
    check(load.ok, "TP-02/13 dataset dapat dimuat");
    check(load.errors.empty(), "TP-02/13 dataset tanpa error muat");
    check(load.records.size() == 30, "TP-02 dataset tepat 30 record");

    bool allValid = true;
    for (const Record& record : load.records) {
        if (record.status != RecordStatus::Valid) {
            allValid = false;
        }
    }
    check(allValid, "TP-13 seluruh record dataset utama VALID");

    bool unique = true;
    for (std::size_t i = 0; i < load.records.size(); ++i) {
        for (std::size_t j = i + 1; j < load.records.size(); ++j) {
            if (load.records[i].id == load.records[j].id) {
                unique = false;
            }
        }
    }
    check(unique, "TP-03 seluruh ID unik");

    bool rangesOk = true;
    bool enumsOk = true;
    bool metadataOk = true;
    for (const Record& record : load.records) {
        if (record.concentrationA < 0.0 || record.concentrationA > 500.0 ||
            record.concentrationB < 0.0 || record.concentrationB > 300.0 ||
            record.exposureDuration < 0.0 || record.exposureDuration > 24.0 ||
            record.vulnerableCount < 0 || record.vulnerableCount > 1000) {
            rangesOk = false;
        }
        if (riskScore(record.riskCategory) < 0.0) {
            enumsOk = false;
        }
        if (record.location != "Jalan" && record.location != "Industri" &&
            record.location != "Permukiman" && record.location != "Taman") {
            enumsOk = false;
        }
        if (record.dataOrigin != "SYNTHETIC" || record.seed != 42) {
            metadataOk = false;
        }
    }
    check(rangesOk, "TP-04 seluruh nilai berada dalam rentang");
    check(enumsOk, "TP-05/06 seluruh enum lokasi dan risiko dikenal");
    check(metadataOk, "TP-07 metadata SYNTHETIC dan seed 42 konsisten");

    int jalan = 0;
    int industri = 0;
    int permukiman = 0;
    int taman = 0;
    int sangatRendah = 0;
    int rendah = 0;
    int sedang = 0;
    int tinggi = 0;
    int sangatTinggi = 0;
    for (const Record& record : load.records) {
        if (record.location == "Jalan") {
            ++jalan;
        } else if (record.location == "Industri") {
            ++industri;
        } else if (record.location == "Permukiman") {
            ++permukiman;
        } else if (record.location == "Taman") {
            ++taman;
        }

        if (record.riskCategory == "Sangat Rendah") {
            ++sangatRendah;
        } else if (record.riskCategory == "Rendah") {
            ++rendah;
        } else if (record.riskCategory == "Sedang") {
            ++sedang;
        } else if (record.riskCategory == "Tinggi") {
            ++tinggi;
        } else if (record.riskCategory == "Sangat Tinggi") {
            ++sangatTinggi;
        }
    }
    check(jalan == 10 && industri == 8 && permukiman == 8 && taman == 4,
          "TP-05 distribusi lokasi 10/8/8/4");
    check(sangatRendah == 1 && rendah == 4 && sedang == 12 && tinggi == 10 &&
              sangatTinggi == 3,
          "TP-06 distribusi kategori risiko 1/4/12/10/3");
}

void testEdgeAndTieRecords() {
    const LoadResult load = loadDataset("data/dataset_synthetic.csv");
    const Record* lower = nullptr;
    const Record* upper = nullptr;
    const Record* tie001 = nullptr;
    const Record* tie005 = nullptr;
    for (const Record& record : load.records) {
        if (record.id == "K14-004") {
            lower = &record;
        } else if (record.id == "K14-011") {
            upper = &record;
        } else if (record.id == "K14-001") {
            tie001 = &record;
        } else if (record.id == "K14-005") {
            tie005 = &record;
        }
    }

    check(lower != nullptr, "TP-08 record batas bawah K14-004 ada");
    check(lower != nullptr && lower->location == "Taman" &&
              almostEqual(lower->concentrationA, 8.40) &&
              almostEqual(lower->concentrationB, 4.75) &&
              almostEqual(lower->exposureDuration, 0.60) &&
              lower->vulnerableCount == 8 &&
              lower->riskCategory == "Sangat Rendah",
          "TP-08 nilai batas bawah K14-004 sesuai data dictionary");

    check(upper != nullptr, "TP-09 record batas atas K14-011 ada");
    check(upper != nullptr && upper->location == "Industri" &&
              almostEqual(upper->concentrationA, 496.80) &&
              almostEqual(upper->concentrationB, 298.20) &&
              almostEqual(upper->exposureDuration, 23.90) &&
              upper->vulnerableCount == 992 &&
              upper->riskCategory == "Sangat Tinggi",
          "TP-09 nilai batas atas K14-011 sesuai data dictionary");

    check(tie001 != nullptr && tie005 != nullptr,
          "TP-10 pasangan tie K14-001 dan K14-005 ada");
    check(tie001 != nullptr && tie005 != nullptr &&
              tie001->location == tie005->location &&
              tie001->riskCategory == tie005->riskCategory &&
              almostEqual(tie001->concentrationA, tie005->concentrationA) &&
              almostEqual(tie001->concentrationB, tie005->concentrationB) &&
              almostEqual(tie001->exposureDuration,
                          tie005->exposureDuration) &&
              tie001->vulnerableCount == tie005->vulnerableCount,
          "TP-10 input skor K14-001 dan K14-005 identik");
}

void testSyntheticRelations() {
    const LoadResult load = loadDataset("data/dataset_synthetic.csv");
    double sumA = 0.0;
    double sumB = 0.0;
    double sumAA = 0.0;
    double sumBB = 0.0;
    double sumAB = 0.0;
    int highCount = 0;
    int lowCount = 0;
    double highA = 0.0;
    double lowA = 0.0;
    double highB = 0.0;
    double lowB = 0.0;
    double highDuration = 0.0;
    double lowDuration = 0.0;
    double highRisk = 0.0;
    double lowRisk = 0.0;
    double highVulnerable = 0.0;
    double lowVulnerable = 0.0;

    for (const Record& record : load.records) {
        sumA += record.concentrationA;
        sumB += record.concentrationB;
        sumAA += record.concentrationA * record.concentrationA;
        sumBB += record.concentrationB * record.concentrationB;
        sumAB += record.concentrationA * record.concentrationB;

        const bool high = record.location == "Jalan" ||
                          record.location == "Industri";
        if (high) {
            ++highCount;
            highA += record.concentrationA;
            highB += record.concentrationB;
            highDuration += record.exposureDuration;
            highRisk += riskScore(record.riskCategory);
            highVulnerable += record.vulnerableCount;
        } else {
            ++lowCount;
            lowA += record.concentrationA;
            lowB += record.concentrationB;
            lowDuration += record.exposureDuration;
            lowRisk += riskScore(record.riskCategory);
            lowVulnerable += record.vulnerableCount;
        }
    }

    const double n = static_cast<double>(load.records.size());
    const double meanA = sumA / n;
    const double meanB = sumB / n;
    const double covariance = sumAB / n - meanA * meanB;
    const double varianceA = sumAA / n - meanA * meanA;
    const double varianceB = sumBB / n - meanB * meanB;
    const double correlation = covariance / std::sqrt(varianceA * varianceB);

    std::cout << "[INFO] korelasi A-B = " << correlation << '\n';
    check(correlation > 0.5,
          "TP-11 korelasi positif konsentrasi A dan B");
    check(highA / highCount > lowA / lowCount &&
              highB / highCount > lowB / lowCount,
          "TP-11 rata-rata konsentrasi Jalan/Industri lebih tinggi");
    check(highDuration / highCount > lowDuration / lowCount,
          "TP-11 rata-rata durasi Jalan/Industri lebih tinggi");
    check(highRisk / highCount > lowRisk / lowCount,
          "TP-11 rata-rata skor risiko Jalan/Industri lebih tinggi");
    check(highVulnerable / highCount > lowVulnerable / lowCount,
          "TP-11 rata-rata kelompok rentan Jalan/Industri lebih tinggi");
}

void testLoaderStatuses() {
    const std::string prefix = "logs/stage10_fixture_";

    const std::string incompletePath = prefix + "incomplete.csv";
    writeFile(incompletePath,
              std::string(HEADER) +
                  "K14-901,Jalan,10.00,5.00,,Sedang,100,SYNTHETIC,42\n");
    const LoadResult incomplete = loadDataset(incompletePath);
    check(incomplete.ok && incomplete.records.size() == 1 &&
              incomplete.records[0].status == RecordStatus::DataIncomplete,
          "TP-14 field kosong menghasilkan DATA_INCOMPLETE");
    removeFile(incompletePath);

    const std::string rangePath = prefix + "range.csv";
    writeFile(rangePath,
              std::string(HEADER) +
                  "K14-902,Jalan,999.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n");
    const LoadResult range = loadDataset(rangePath);
    check(range.ok && range.records.size() == 1 &&
              range.records[0].status == RecordStatus::Invalid,
          "TP-15 nilai di luar rentang menghasilkan INVALID");
    removeFile(rangePath);

    const std::string enumPath = prefix + "enum.csv";
    writeFile(enumPath,
              std::string(HEADER) +
                  "K14-903,Luar,10.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n");
    const LoadResult enumResult = loadDataset(enumPath);
    check(enumResult.ok && enumResult.records.size() == 1 &&
              enumResult.records[0].status == RecordStatus::Invalid,
          "TP-16 enum tidak dikenal menghasilkan INVALID");
    removeFile(enumPath);

    const std::string parsePath = prefix + "parse.csv";
    writeFile(parsePath,
              std::string(HEADER) +
                  "K14-904,Jalan,abc,5.00,2.00,Sedang,100,SYNTHETIC,42\n");
    const LoadResult parse = loadDataset(parsePath);
    check(parse.ok && parse.records.size() == 1 &&
              parse.records[0].status == RecordStatus::Invalid,
          "TP-16 nilai tidak dapat diparse menghasilkan INVALID");
    removeFile(parsePath);

    const std::string duplicatePath = prefix + "duplicate.csv";
    writeFile(duplicatePath,
              std::string(HEADER) +
                  "K14-905,Jalan,10.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n"
                  "K14-905,Taman,9.00,4.00,3.00,Rendah,50,SYNTHETIC,42\n");
    const LoadResult duplicate = loadDataset(duplicatePath);
    bool duplicatesInvalid = duplicate.records.size() == 2;
    for (const Record& record : duplicate.records) {
        if (record.status != RecordStatus::Invalid) {
            duplicatesInvalid = false;
        }
    }
    check(duplicatesInvalid, "TP-17 ID duplikat menandai semua record INVALID");
    removeFile(duplicatePath);

    const std::string mixedPath = prefix + "mixed.csv";
    writeFile(mixedPath,
              std::string(HEADER) +
                  "K14-906,,999.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n");
    const LoadResult mixed = loadDataset(mixedPath);
    check(mixed.ok && mixed.records.size() == 1 &&
              mixed.records[0].status == RecordStatus::Invalid,
          "TP-18 incomplete dan invalid sekaligus diprioritaskan INVALID");
    removeFile(mixedPath);
}

void testSortingAndRanking() {
    std::vector<RankingEntry> empty;
    selectionSortRanking(empty);
    check(empty.empty(), "TP-19 Selection Sort data kosong aman");

    std::vector<RankingEntry> single;
    RankingEntry one;
    one.record = makeRecord("K14-001", "Jalan", "Sedang", 10.0, 5.0, 2.0, 10);
    one.priorityScore = 10.0;
    single.push_back(one);
    selectionSortRanking(single);
    check(single.size() == 1 && single[0].record.id == "K14-001",
          "TP-19 Selection Sort satu elemen tetap");

    std::vector<RankingEntry> entries;
    const char* ids[] = {"K14-003", "K14-001", "K14-002", "K14-009"};
    const double scores[] = {50.0, 50.0, 50.0, 60.0};
    for (int i = 0; i < 4; ++i) {
        RankingEntry entry;
        entry.record = makeRecord(ids[i], "Jalan", "Sedang", 10.0, 5.0, 2.0, 10);
        entry.priorityScore = scores[i];
        entries.push_back(entry);
    }
    selectionSortRanking(entries);
    check(entries[0].record.id == "K14-009", "TP-20 skor lebih tinggi di atas");
    check(entries[1].record.id == "K14-001" &&
              entries[2].record.id == "K14-002" &&
              entries[3].record.id == "K14-003",
          "TP-21 tie skor diurutkan ID ascending");

    const LoadResult load = loadDataset("data/dataset_synthetic.csv");
    CallTrace trace;
    const std::vector<RankingEntry> ranking = buildRanking(load.records, trace);
    check(ranking.size() == 30, "TP-24/20 ranking dataset berisi 30 record");
    check(ranking.front().record.id == "K14-011",
          "TP-20/09 peringkat pertama K14-011");
    check(ranking.back().record.id == "K14-004",
          "TP-20/08 peringkat terakhir K14-004");

    bool comparatorOk = true;
    for (std::size_t i = 1; i < ranking.size(); ++i) {
        if (isHigherPriority(ranking[i], ranking[i - 1])) {
            comparatorOk = false;
        }
    }
    check(comparatorOk, "TP-20 ranking konsisten dengan comparator");

    std::size_t position001 = ranking.size();
    std::size_t position005 = ranking.size();
    for (std::size_t i = 0; i < ranking.size(); ++i) {
        if (ranking[i].record.id == "K14-001") {
            position001 = i;
        } else if (ranking[i].record.id == "K14-005") {
            position005 = i;
        }
    }
    check(position001 < position005, "TP-10/21 tie K14-001 sebelum K14-005");
}

void testSortingExcludesInvalid() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Jalan", "Sedang", 10.0, 5.0, 2.0, 10));
    records.push_back(makeRecord("K14-002", "Jalan", "Sedang", 20.0, 10.0, 2.0,
                                 10, RecordStatus::Invalid));
    records.push_back(makeRecord("K14-003", "Jalan", "Sedang", 30.0, 15.0, 2.0,
                                 10, RecordStatus::DataIncomplete));
    CallTrace trace;
    const std::vector<RankingEntry> ranking = buildRanking(records, trace);
    check(ranking.size() == 1 && ranking[0].record.id == "K14-001",
          "TP-24 ranking mengecualikan INVALID dan DATA_INCOMPLETE");
}

void testSearching() {
    const LoadResult load = loadDataset("data/dataset_synthetic.csv");

    const SearchResult found = linearSearchById(load.records, " K14-011 ");
    check(found.record != nullptr && found.record->id == "K14-011",
          "TP-22 pencarian ID ditemukan setelah trim");
    check(found.comparisons == 11,
          "TP-22 pencarian ID berhenti pada kecocokan pertama");

    const SearchResult missing = linearSearchById(load.records, "K14-999");
    check(missing.record == nullptr && missing.comparisons == 30,
          "TP-22 pencarian ID tidak ditemukan memeriksa 30 record");

    const LocationSearchResult industri =
        linearSearchByLocation(load.records, "industri");
    check(industri.matches.size() == 8 &&
              industri.comparisons == 30,
          "TP-23 pencarian lokasi Industri menemukan 8 record");

    const LocationSearchResult taman =
        linearSearchByLocation(load.records, "TAMAN");
    check(taman.matches.size() == 4,
          "TP-23 pencarian lokasi Taman case-insensitive");

    const std::vector<Record> empty;
    const SearchResult none = linearSearchById(empty, "K14-001");
    check(none.record == nullptr && none.comparisons == 0,
          "TP-23 pencarian pada data kosong aman");
}

void testCallStackAndPriority() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Jalan", "Sedang", 10.0, 5.0, 2.0, 10));

    CallTrace priorityTrace;
    const char* categories[] = {"Sangat Rendah", "Rendah", "Sedang", "Tinggi",
                                "Sangat Tinggi"};
    const double expected[] = {0.0, 25.0, 50.0, 75.0, 100.0};
    bool rubricOk = true;
    for (int i = 0; i < 5; ++i) {
        Record record = makeRecord("K14-001", "Jalan", categories[i], 10.0, 5.0,
                                   2.0, 10);
        const double score = calculateStage05Priority(record, priorityTrace);
        if (!almostEqual(score, expected[i])) {
            rubricOk = false;
        }
    }
    check(rubricOk, "TP-24 rubrik kategori risiko 0/25/50/75/100");

    CallTrace trace;
    std::ostringstream sink;
    showRanking(records, sink, trace, false);
    const std::vector<TraceEntry>& entries = trace.entries();
    check(entries.size() == 8, "TP-25 Call Stack mencatat 8 entri");
    check(entries[0].function == "showRanking" && entries[0].depth == 0 &&
              entries[0].entering,
          "TP-25 Call Stack dimulai showRanking depth 0");
    check(entries[1].function == "buildRanking" && entries[1].depth == 1,
          "TP-25 buildRanking depth 1");
    check(entries[3].function == "calculateStage05Priority" &&
              entries[3].depth == 3,
          "TP-25 perhitungan prioritas depth 3");
    check(trace.depth() == 0, "TP-25 kedalaman Call Stack kembali 0");
}

void testHistoryStack() {
    HistoryStack stack;
    HistoryEntry out;
    check(stack.isEmpty() && stack.size() == 0,
          "TP-26 stack baru kosong");
    check(!stack.pop(out) && !stack.peek(out),
          "TP-27 pop/peek stack kosong ditolak");

    HistoryEntry first;
    first.label = "pertama";
    HistoryEntry second;
    second.label = "kedua";
    HistoryEntry third;
    third.label = "ketiga";
    check(stack.push(first) && stack.push(second) && stack.push(third),
          "TP-26 push tiga aksi berhasil");
    check(stack.peek(out) && out.label == "ketiga" && stack.size() == 3,
          "TP-26 peek mengembalikan aksi terakhir");
    check(stack.pop(out) && out.label == "ketiga" &&
              stack.pop(out) && out.label == "kedua" &&
              stack.pop(out) && out.label == "pertama",
          "TP-26 pop mengikuti urutan LIFO");

    bool allPushed = true;
    for (int i = 0; i < HistoryStack::kCapacity; ++i) {
        HistoryEntry entry;
        entry.label = "aksi";
        if (!stack.push(entry)) {
            allPushed = false;
        }
    }
    check(allPushed && stack.isFull() &&
              stack.size() == HistoryStack::kCapacity,
          "TP-27 push sampai kapasitas berhasil");
    check(!stack.push(first), "TP-27 push saat penuh ditolak");
    check(stack.size() == HistoryStack::kCapacity,
          "TP-27 push yang ditolak tidak menambah ukuran");
}

void testSaveLoad() {
    const LoadResult original = loadDataset("data/dataset_synthetic.csv");
    const std::string path = "logs/stage10_roundtrip_tmp.csv";
    const SaveResult saved = saveDatasetCsv(original.records, path);
    check(saved.ok, "TP-28 simpan dataset berhasil");

    const StrictLoadResult loaded = loadDatasetTransactional(path);
    check(loaded.ok && loaded.records.size() == 30,
          "TP-28 muat transaksional berhasil dengan 30 record");

    bool same = loaded.records.size() == original.records.size();
    for (std::size_t i = 0; same && i < loaded.records.size(); ++i) {
        const Record& left = loaded.records[i];
        const Record& right = original.records[i];
        if (left.id != right.id || left.location != right.location ||
            !almostEqual(left.concentrationA, right.concentrationA) ||
            !almostEqual(left.concentrationB, right.concentrationB) ||
            !almostEqual(left.exposureDuration, right.exposureDuration) ||
            left.riskCategory != right.riskCategory ||
            left.vulnerableCount != right.vulnerableCount ||
            left.dataOrigin != right.dataOrigin || left.seed != right.seed ||
            left.status != right.status) {
            same = false;
        }
    }
    check(same, "TP-28 seluruh field sama setelah round-trip");
    removeFile(path);

    const std::string malformed = "logs/stage10_reject_tmp.csv";
    writeFile(malformed,
              std::string(HEADER) +
                  "K14-001,Jalan,10.00,5.00,2.00,Sedang,100,SYNTHETIC\n");
    const StrictLoadResult rejected = loadDatasetTransactional(malformed);
    check(!rejected.ok && rejected.records.empty(),
          "TP-29 field kurang menolak muat transaksional");
    removeFile(malformed);

    const std::string duplicate = "logs/stage10_duplicate_tmp.csv";
    writeFile(duplicate,
              std::string(HEADER) +
                  "K14-001,Jalan,10.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n"
                  "K14-001,Taman,9.00,4.00,3.00,Rendah,50,SYNTHETIC,42\n");
    const StrictLoadResult duplicateLoad = loadDatasetTransactional(duplicate);
    check(!duplicateLoad.ok && duplicateLoad.records.empty(),
          "TP-29 ID duplikat menolak muat transaksional");
    removeFile(duplicate);

    const std::string emptyFile = "logs/stage10_empty_tmp.csv";
    writeFile(emptyFile, "");
    const StrictLoadResult emptyLoad = loadDatasetTransactional(emptyFile);
    check(!emptyLoad.ok && emptyLoad.records.empty(),
          "TP-29 file kosong menolak muat transaksional");
    removeFile(emptyFile);

    const std::string headerOnly = "logs/stage10_header_only_tmp.csv";
    writeFile(headerOnly, HEADER);
    const StrictLoadResult headerOnlyLoad =
        loadDatasetTransactional(headerOnly);
    check(!headerOnlyLoad.ok && headerOnlyLoad.records.empty(),
          "TP-29 file hanya header menolak muat transaksional");
    removeFile(headerOnly);

    const std::string badHeader = "logs/stage10_bad_header_tmp.csv";
    writeFile(badHeader, "versi,salah\n");
    const StrictLoadResult badHeaderLoad = loadDatasetTransactional(badHeader);
    check(!badHeaderLoad.ok && badHeaderLoad.records.empty(),
          "TP-29 header salah menolak muat transaksional");
    removeFile(badHeader);

    const std::string invalidEnum = "logs/stage10_invalid_enum_tmp.csv";
    writeFile(invalidEnum,
              std::string(HEADER) +
                  "K14-001,Luar,10.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n");
    const StrictLoadResult invalidEnumLoad =
        loadDatasetTransactional(invalidEnum);
    check(!invalidEnumLoad.ok && invalidEnumLoad.records.empty(),
          "TP-29 record INVALID menolak muat transaksional");
    removeFile(invalidEnum);

    const std::string incomplete = "logs/stage10_incomplete_tmp.csv";
    writeFile(incomplete,
              std::string(HEADER) +
                  "K14-001,Jalan,10.00,5.00,,Sedang,100,SYNTHETIC,42\n");
    const StrictLoadResult incompleteLoad =
        loadDatasetTransactional(incomplete);
    check(!incompleteLoad.ok && incompleteLoad.records.empty(),
          "TP-29 record DATA_INCOMPLETE menolak muat transaksional");
    removeFile(incomplete);

    const StrictLoadResult missingFile =
        loadDatasetTransactional("logs/stage10_tidak_ada.csv");
    check(!missingFile.ok && missingFile.records.empty(),
          "TP-29 file tidak ditemukan menolak muat transaksional");

    const std::vector<Record> empty;
    const SaveResult writeError =
        saveDatasetCsv(empty, "/tmp/opencode/k14_stage10_missing/out.csv");
    check(!writeError.ok && !writeError.error.empty(),
          "TP-30 error tulis dilaporkan");
}

} // namespace

int main() {
    std::cout << "=== Stage 10 Tests ===\n";
    testDatasetProperties();
    testEdgeAndTieRecords();
    testSyntheticRelations();
    testLoaderStatuses();
    testSortingAndRanking();
    testSortingExcludesInvalid();
    testSearching();
    testCallStackAndPriority();
    testHistoryStack();
    testSaveLoad();

    std::cout << "\nTotal checks: " << checks << ", failures: " << failures
              << '\n';
    if (failures == 0) {
        std::cout << "OVERALL: PASS\n";
        return 0;
    }
    std::cout << "OVERALL: FAIL\n";
    return 1;
}
