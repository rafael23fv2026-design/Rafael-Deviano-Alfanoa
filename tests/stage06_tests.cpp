#include "dataset_loader.h"
#include "m1.h"
#include "record.h"

#include <cmath>
#include <iostream>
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

Record makeRecord(const std::string& id, const std::string& location, double a,
                  double b, RecordStatus status = RecordStatus::Valid) {
    Record record;
    record.id = id;
    record.location = location;
    record.concentrationA = a;
    record.concentrationB = b;
    record.exposureDuration = 10.0;
    record.riskCategory = "Sedang";
    record.vulnerableCount = 100;
    record.dataOrigin = "SYNTHETIC";
    record.seed = 42;
    record.status = status;
    if (status != RecordStatus::Valid) {
        record.statusReason = "fixture";
    }
    return record;
}

void testNormalization() {
    bool zero = false;
    check(almostEqual(normalizeBenefit(10.0, 10.0, 20.0, zero), 0.0) && !zero,
          "BENEFIT minimum -> 0");
    check(almostEqual(normalizeBenefit(20.0, 10.0, 20.0, zero), 100.0) && !zero,
          "BENEFIT maksimum -> 100");
    check(almostEqual(normalizeBenefit(15.0, 10.0, 20.0, zero), 50.0) && !zero,
          "BENEFIT tengah -> 50");

    check(almostEqual(normalizeCost(10.0, 10.0, 20.0, zero), 100.0) && !zero,
          "COST minimum -> 100");
    check(almostEqual(normalizeCost(20.0, 10.0, 20.0, zero), 0.0) && !zero,
          "COST maksimum -> 0");
    check(almostEqual(normalizeCost(15.0, 10.0, 20.0, zero), 50.0) && !zero,
          "COST tengah -> 50");

    check(almostEqual(normalizeUrgency(20.0, 10.0, 20.0, zero), 100.0) && !zero,
          "URGENCY mengikuti BENEFIT (maksimum)");
    check(almostEqual(normalizeUrgency(10.0, 10.0, 20.0, zero), 0.0) && !zero,
          "URGENCY mengikuti BENEFIT (minimum)");
    check(almostEqual(normalizeUrgency(5.0, 5.0, 5.0, zero), 50.0) && zero,
          "URGENCY max==min -> 50");
}

void testLocationRubric() {
    double score = -1.0;
    std::string reason;
    check(scoreLocationCategory("Jalan", score, reason) && almostEqual(score, 75.0),
          "Lokasi Jalan -> 75");
    check(scoreLocationCategory("Industri", score, reason) && almostEqual(score, 100.0),
          "Lokasi Industri -> 100");
    check(scoreLocationCategory("Permukiman", score, reason) && almostEqual(score, 60.0),
          "Lokasi Permukiman -> 60");
    check(scoreLocationCategory("Taman", score, reason) && almostEqual(score, 25.0),
          "Lokasi Taman -> 25");
    check(!scoreLocationCategory("Gudang", score, reason),
          "Lokasi tidak dikenal ditolak");
}

void testM1NormalCase() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Jalan", 100.0, 50.0));
    records.push_back(makeRecord("K14-002", "Industri", 500.0, 300.0));
    records.push_back(makeRecord("K14-003", "Taman", 0.0, 0.0));

    const M1Bounds bounds = collectM1Bounds(records);
    const M1Result mid = calculateM1(records[0], bounds);
    const M1Result top = calculateM1(records[1], bounds);
    const M1Result low = calculateM1(records[2], bounds);

    check(mid.ok && almostEqual(mid.scores.concentrationA, 20.0) &&
              almostEqual(mid.scores.concentrationB, 16.6666666667) &&
              almostEqual(mid.scores.location, 75.0),
          "M1 normal: skor indikator tengah benar");
    check(mid.ok && almostEqual(mid.m1, 30.0),
          "M1 normal: agregasi manual 0.5*20 + 0.3*16.666.. + 0.2*75 = 30");
    check(top.ok && almostEqual(top.m1, 100.0), "M1 normal: nilai maksimum -> 100");
    check(low.ok && almostEqual(low.m1, 5.0), "M1 normal: nilai minimum/lokasi taman -> 5");
}

void testZeroRange() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Jalan", 100.0, 50.0));
    records.push_back(makeRecord("K14-002", "Industri", 100.0, 80.0));
    records.push_back(makeRecord("K14-003", "Taman", 100.0, 20.0));
    const M1Bounds bounds = collectM1Bounds(records);
    const M1Result result = calculateM1(records[0], bounds);
    check(result.ok && almostEqual(result.scores.concentrationA, 50.0),
          "max==min A -> skor A 50");
    check(result.ok && almostEqual(result.scores.concentrationB, 50.0),
          "max==min bukan untuk B pada kasus ini (nilai tengah normal)");
    check(result.ok && almostEqual(result.m1, 55.0),
          "M1 zero-range A: 0.5*50 + 0.3*50 + 0.2*75 = 55");
}

void testInvalidIncompleteExcluded() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Jalan", 100.0, 50.0));
    records.push_back(makeRecord("K14-002", "Industri", 500.0, 300.0,
                                 RecordStatus::Invalid));
    records.push_back(makeRecord("K14-003", "Taman", 0.0, 0.0,
                                 RecordStatus::DataIncomplete));
    const M1Bounds bounds = collectM1Bounds(records);

    check(bounds.hasValid, "Bounds hanya memakai record VALID");
    check(almostEqual(bounds.minA, 100.0) && almostEqual(bounds.maxA, 100.0),
          "INVALID/DATA_INCOMPLETE tidak memengaruhi min/max");

    const M1Result invalid = calculateM1(records[1], bounds);
    const M1Result incomplete = calculateM1(records[2], bounds);
    check(!invalid.ok, "Record INVALID tidak dihitung M1");
    check(!incomplete.ok, "Record DATA_INCOMPLETE tidak dihitung M1");
}

void testNoValidBounds() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Jalan", 100.0, 50.0,
                                 RecordStatus::Invalid));
    const M1Bounds bounds = collectM1Bounds(records);
    check(!bounds.hasValid, "Tanpa VALID, bounds tidak aktif");
    const M1Result result = calculateM1(records[0], bounds);
    check(!result.ok, "Tanpa bounds VALID, M1 ditolak");
}

void testUnknownCategory() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Gudang", 100.0, 50.0));
    const M1Bounds bounds = collectM1Bounds(records);
    const M1Result result = calculateM1(records[0], bounds);
    check(!result.ok, "Kategori lokasi tidak dikenal tidak diberi skor default");
}

void testDatasetM1() {
    const LoadResult load = loadDataset("data/dataset_synthetic.csv");
    check(load.ok && load.records.size() == 30, "Dataset dimuat untuk uji M1");
    const M1Bounds bounds = collectM1Bounds(load.records);

    const Record* k004 = nullptr;
    const Record* k011 = nullptr;
    for (std::size_t i = 0; i < load.records.size(); ++i) {
        if (load.records[i].id == "K14-004") {
            k004 = &load.records[i];
        }
        if (load.records[i].id == "K14-011") {
            k011 = &load.records[i];
        }
    }

    check(k004 != nullptr && k011 != nullptr, "Record K14-004 dan K14-011 ada");
    if (k004 != nullptr) {
        const M1Result result = calculateM1(*k004, bounds);
        check(result.ok && almostEqual(result.scores.location, 25.0),
              "K14-004 lokasi Taman -> 25");
        check(result.ok && result.m1 < 10.0,
              "K14-004 menghasilkan M1 rendah (batas bawah dataset)");
    }
    if (k011 != nullptr) {
        const M1Result result = calculateM1(*k011, bounds);
        check(result.ok && almostEqual(result.m1, 100.0),
              "K14-011 menghasilkan M1 maksimum dataset");
    }

    int computed = 0;
    for (std::size_t i = 0; i < load.records.size(); ++i) {
        const M1Result result = calculateM1(load.records[i], bounds);
        if (result.ok) {
            ++computed;
            check(result.m1 >= 0.0 && result.m1 <= 100.0,
                  "M1 dataset dalam rentang 0-100: " + load.records[i].id);
        }
    }
    check(computed == 30, "Semua 30 record VALID menghasilkan M1");
}

} // namespace

int main() {
    std::cout << "=== Stage 06 M1 Tests ===\n";
    testNormalization();
    testLocationRubric();
    testM1NormalCase();
    testZeroRange();
    testInvalidIncompleteExcluded();
    testNoValidBounds();
    testUnknownCategory();
    testDatasetM1();
    std::cout << "Total: " << checks << ", Gagal: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
