#include "dataset_loader.h"
#include "m2.h"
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

Record makeRecord(const std::string& id, const std::string& risk, double a,
                  double b, double duration, int vulnerable,
                  RecordStatus status = RecordStatus::Valid) {
    Record record;
    record.id = id;
    record.location = "Jalan";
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

void testRiskRubric() {
    double score = -1.0;
    std::string reason;
    check(scoreRiskCategory("Sangat Rendah", score, reason) && almostEqual(score, 0.0),
          "Risiko Sangat Rendah -> 0");
    check(scoreRiskCategory("Rendah", score, reason) && almostEqual(score, 25.0),
          "Risiko Rendah -> 25");
    check(scoreRiskCategory("Sedang", score, reason) && almostEqual(score, 50.0),
          "Risiko Sedang -> 50");
    check(scoreRiskCategory("Tinggi", score, reason) && almostEqual(score, 75.0),
          "Risiko Tinggi -> 75");
    check(scoreRiskCategory("Sangat Tinggi", score, reason) && almostEqual(score, 100.0),
          "Risiko Sangat Tinggi -> 100");
    check(!scoreRiskCategory("Unknown", score, reason), "Kategori risiko tak dikenal ditolak");
}

void testExposureIndexFormula() {
    const double index = calculateExposureIndex(80.0, 60.0, 40.0);
    check(almostEqual(index, 55.0),
          "Indeks paparan = 0.5*((80+60)/2) + 0.5*40 = 55");
}

void testM2NormalCase() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Sedang", 100.0, 50.0, 12.0, 100));
    records.push_back(makeRecord("K14-002", "Sangat Tinggi", 500.0, 300.0, 24.0, 1000));
    records.push_back(makeRecord("K14-003", "Sangat Rendah", 0.0, 0.0, 0.0, 0));

    const M2Bounds bounds = collectM2Bounds(records);
    const M2Result mid = calculateM2(records[0], bounds);
    const M2Result top = calculateM2(records[1], bounds);
    const M2Result low = calculateM2(records[2], bounds);

    check(mid.ok && almostEqual(mid.scores.concentrationAScore, 20.0) &&
              almostEqual(mid.scores.concentrationBScore, 16.6666666667) &&
              almostEqual(mid.scores.durationScore, 50.0) &&
              almostEqual(mid.scores.vulnerable, 10.0),
          "M2 normal: skor indikator numerik benar");
    check(mid.ok && almostEqual(mid.scores.exposureIndex, 34.1666666667),
          "M2 normal: indeks paparan benar");
    check(mid.ok && almostEqual(mid.m2, 33.6666666667),
          "M2 normal: agregasi manual 0.4*34.166.. + 0.35*50 + 0.25*10");
    check(top.ok && almostEqual(top.m2, 100.0), "M2 normal: maksimum -> 100");
    check(low.ok && almostEqual(low.m2, 0.0), "M2 normal: minimum -> 0");
}

void testZeroRangeIndicators() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Sedang", 10.0, 10.0, 5.0, 100));
    records.push_back(makeRecord("K14-002", "Tinggi", 10.0, 10.0, 5.0, 100));
    const M2Bounds bounds = collectM2Bounds(records);
    const M2Result result = calculateM2(records[0], bounds);
    check(result.ok && almostEqual(result.scores.concentrationAScore, 50.0) &&
              almostEqual(result.scores.concentrationBScore, 50.0) &&
              almostEqual(result.scores.durationScore, 50.0) &&
              almostEqual(result.scores.vulnerable, 50.0),
          "max==min pada semua numerik M2 -> 50");
    check(result.ok && almostEqual(result.scores.exposureIndex, 50.0) &&
              almostEqual(result.m2, 50.0),
          "max==min M2: indeks paparan 50, M2 = 0.4*50 + 0.35*50 + 0.25*50");
}

void testInvalidIncompleteExcluded() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Sedang", 100.0, 50.0, 12.0, 100));
    records.push_back(makeRecord("K14-002", "Sangat Tinggi", 500.0, 300.0, 24.0, 1000,
                                 RecordStatus::Invalid));
    records.push_back(makeRecord("K14-003", "Sangat Rendah", 0.0, 0.0, 0.0, 0,
                                 RecordStatus::DataIncomplete));
    const M2Bounds bounds = collectM2Bounds(records);
    check(bounds.hasValid, "Bounds M2 hanya dari VALID");
    check(almostEqual(bounds.minA, 100.0) && almostEqual(bounds.maxA, 100.0),
          "INVALID/DATA_INCOMPLETE tidak memengaruhi min/max M2");

    const M2Result invalid = calculateM2(records[1], bounds);
    const M2Result incomplete = calculateM2(records[2], bounds);
    check(!invalid.ok, "Record INVALID tidak dihitung M2");
    check(!incomplete.ok, "Record DATA_INCOMPLETE tidak dihitung M2");
}

void testUnknownRisk() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Ekstrem", 100.0, 50.0, 12.0, 100));
    const M2Bounds bounds = collectM2Bounds(records);
    const M2Result result = calculateM2(records[0], bounds);
    check(!result.ok, "Kategori risiko tidak dikenal tidak diberi skor default");
}

void testNoValidBounds() {
    std::vector<Record> records;
    records.push_back(makeRecord("K14-001", "Sedang", 100.0, 50.0, 12.0, 100,
                                 RecordStatus::Invalid));
    const M2Bounds bounds = collectM2Bounds(records);
    check(!bounds.hasValid, "Tanpa VALID, bounds M2 tidak aktif");
    const M2Result result = calculateM2(records[0], bounds);
    check(!result.ok, "Tanpa bounds VALID, M2 ditolak");
}

void testDatasetM2() {
    const LoadResult load = loadDataset("data/dataset_synthetic.csv");
    check(load.ok && load.records.size() == 30, "Dataset dimuat untuk uji M2");
    const M2Bounds bounds = collectM2Bounds(load.records);

    const Record* k004 = nullptr;
    const Record* k011 = nullptr;
    for (std::size_t i = 0; i < load.records.size(); ++i) {
        if (load.records[i].id == "K14-004") k004 = &load.records[i];
        if (load.records[i].id == "K14-011") k011 = &load.records[i];
    }
    check(k004 != nullptr && k011 != nullptr, "Record K14-004 dan K14-011 ada");
    if (k004 != nullptr) {
        const M2Result result = calculateM2(*k004, bounds);
        check(result.ok && almostEqual(result.scores.riskCategory, 0.0),
              "K14-004 risiko Sangat Rendah -> 0");
        check(result.ok && result.m2 < 10.0, "K14-004 menghasilkan M2 rendah");
    }
    if (k011 != nullptr) {
        const M2Result result = calculateM2(*k011, bounds);
        check(result.ok && almostEqual(result.m2, 100.0),
              "K14-011 menghasilkan M2 maksimum dataset");
    }

    int computed = 0;
    for (std::size_t i = 0; i < load.records.size(); ++i) {
        const M2Result result = calculateM2(load.records[i], bounds);
        if (result.ok) {
            ++computed;
            check(result.m2 >= 0.0 && result.m2 <= 100.0,
                  "M2 dataset dalam rentang 0-100: " + load.records[i].id);
        }
    }
    check(computed == 30, "Semua 30 record VALID menghasilkan M2");
}

} // namespace

int main() {
    std::cout << "=== Stage 07 M2 Tests ===\n";
    testRiskRubric();
    testExposureIndexFormula();
    testM2NormalCase();
    testZeroRangeIndicators();
    testInvalidIncompleteExcluded();
    testUnknownRisk();
    testNoValidBounds();
    testDatasetM2();
    std::cout << "Total: " << checks << ", Gagal: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
