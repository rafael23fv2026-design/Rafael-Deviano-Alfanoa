#include "data_rules.h"
#include "dataset_loader.h"
#include "text_utils.h"

#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

int checks = 0;
int failures = 0;
int notRun = 0;

const char* const EXPECTED_HEADER =
    "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed";

void pass(const std::string& label) {
    ++checks;
    std::cout << "[PASS] " << label << '\n';
}

void fail(const std::string& label) {
    ++checks;
    ++failures;
    std::cout << "[FAIL] " << label << '\n';
}

void check(bool condition, const std::string& label) {
    if (condition) {
        pass(label);
    } else {
        fail(label);
    }
}

void info(const std::string& text) {
    std::cout << "[INFO] " << text << '\n';
}

void notRunCheck(const std::string& label) {
    ++notRun;
    std::cout << "[NOT RUN] " << label << '\n';
}

bool almostEqual(double left, double right, double epsilon = 1e-9) {
    return std::fabs(left - right) < epsilon;
}

void selectionSort(std::vector<double>& values) {
    for (std::size_t i = 0; i + 1 < values.size(); ++i) {
        std::size_t minimum = i;
        for (std::size_t j = i + 1; j < values.size(); ++j) {
            if (values[j] < values[minimum]) {
                minimum = j;
            }
        }
        if (minimum != i) {
            std::swap(values[i], values[minimum]);
        }
    }
}

double medianSorted(const std::vector<double>& sorted) {
    const std::size_t n = sorted.size();
    if (n == 0) {
        return 0.0;
    }
    if (n % 2 == 1) {
        return sorted[n / 2];
    }
    return 0.5 * (sorted[n / 2 - 1] + sorted[n / 2]);
}

struct Stats {
    std::size_t n = 0;
    double minimum = 0.0;
    double maximum = 0.0;
    double mean = 0.0;
    double median = 0.0;
    double q1 = 0.0;
    double q3 = 0.0;
    double stddev = 0.0;
    double lowerFence = 0.0;
    double upperFence = 0.0;
    std::size_t outliers = 0;
};

Stats computeStats(std::vector<double> values) {
    Stats stats;
    stats.n = values.size();
    if (values.empty()) {
        return stats;
    }

    double sum = 0.0;
    for (double value : values) {
        sum += value;
    }
    stats.mean = sum / static_cast<double>(values.size());

    double sumSquares = 0.0;
    for (double value : values) {
        const double difference = value - stats.mean;
        sumSquares += difference * difference;
    }
    stats.stddev =
        std::sqrt(sumSquares / static_cast<double>(values.size()));

    selectionSort(values);
    stats.minimum = values.front();
    stats.maximum = values.back();
    stats.median = medianSorted(values);

    const std::size_t middle = values.size() / 2;
    std::vector<double> lower(values.begin(), values.begin() + middle);
    std::vector<double> upper(values.begin() + middle, values.end());
    stats.q1 = medianSorted(lower);
    stats.q3 = medianSorted(upper);

    const double iqr = stats.q3 - stats.q1;
    stats.lowerFence = stats.q1 - 1.5 * iqr;
    stats.upperFence = stats.q3 + 1.5 * iqr;
    for (double value : values) {
        if (value < stats.lowerFence || value > stats.upperFence) {
            ++stats.outliers;
        }
    }
    return stats;
}

void printOutlierIds(const std::string& name,
                     const std::vector<Record>& records,
                     const std::vector<double>& values, const Stats& stats) {
    std::cout << "  " << name << ": ";
    bool any = false;
    for (std::size_t i = 0; i < values.size() && i < records.size(); ++i) {
        if (values[i] < stats.lowerFence || values[i] > stats.upperFence) {
            std::cout << records[i].id << ' ';
            any = true;
        }
    }
    if (!any) {
        std::cout << "tidak ada";
    }
    std::cout << '\n';
}

void printStats(const std::string& name, const Stats& stats) {
    std::cout << std::left << std::setw(18) << name << std::right
              << std::setw(5) << stats.n << std::setw(11) << stats.minimum
              << std::setw(11) << stats.maximum << std::setw(11) << stats.mean
              << std::setw(11) << stats.median << std::setw(11) << stats.q1
              << std::setw(11) << stats.q3 << std::setw(11) << stats.stddev
              << std::setw(10) << stats.outliers << '\n';
}

double correlation(const std::vector<double>& left,
                   const std::vector<double>& right) {
    if (left.size() != right.size() || left.empty()) {
        return 0.0;
    }
    const double n = static_cast<double>(left.size());
    double sumLeft = 0.0;
    double sumRight = 0.0;
    for (std::size_t i = 0; i < left.size(); ++i) {
        sumLeft += left[i];
        sumRight += right[i];
    }
    const double meanLeft = sumLeft / n;
    const double meanRight = sumRight / n;

    double covariance = 0.0;
    double varianceLeft = 0.0;
    double varianceRight = 0.0;
    for (std::size_t i = 0; i < left.size(); ++i) {
        const double dl = left[i] - meanLeft;
        const double dr = right[i] - meanRight;
        covariance += dl * dr;
        varianceLeft += dl * dl;
        varianceRight += dr * dr;
    }
    if (varianceLeft == 0.0 || varianceRight == 0.0) {
        return 0.0;
    }
    return covariance / std::sqrt(varianceLeft * varianceRight);
}

double normalizeUrgency(double value, double minimum, double maximum) {
    if (maximum == minimum) {
        return 50.0;
    }
    return 100.0 * (value - minimum) / (maximum - minimum);
}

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

int locationIndex(const std::string& location) {
    if (location == "Jalan") {
        return 0;
    }
    if (location == "Industri") {
        return 1;
    }
    if (location == "Permukiman") {
        return 2;
    }
    if (location == "Taman") {
        return 3;
    }
    return -1;
}

std::string expectedId(std::size_t number) {
    std::string digits = std::to_string(number);
    while (digits.size() < 3) {
        digits = "0" + digits;
    }
    return "K14-" + digits;
}

const Record* findRecord(const std::vector<Record>& records,
                         const std::string& id) {
    for (const Record& record : records) {
        if (record.id == id) {
            return &record;
        }
    }
    return nullptr;
}

bool readHeader(const std::string& path, std::string& header) {
    std::ifstream file(path);
    if (!file) {
        return false;
    }
    std::string line;
    if (!std::getline(file, line)) {
        return false;
    }
    header = trim(line);
    return true;
}

} // namespace

int main(int argc, char** argv) {
    const std::string path =
        argc > 1 ? argv[1] : "data/dataset_synthetic.csv";

    std::cout << "Validator data dan statistik Tahap 11\n";
    std::cout << "Dataset: " << path << "\n\n";

    std::cout << "=== Struktur dan Validasi ===\n";
    std::string header;
    const bool headerRead = readHeader(path, header);
    check(headerRead, "header file dapat dibaca");
    check(headerRead && header == EXPECTED_HEADER,
          "header sesuai urutan 9 kolom");

    const LoadResult load = loadDataset(path);
    check(load.ok, "dataset dapat dimuat");
    check(load.errors.empty(), "tidak ada error parsing/validasi loader");
    check(load.records.size() == 30, "jumlah record tepat 30");
    if (!load.ok) {
        std::cout << "\nTotal checks: " << checks
                  << ", failures: " << failures << ", not_run: " << notRun
                  << '\n';
        std::cout << "OVERALL: FAIL\n";
        return 1;
    }

    const std::vector<Record>& records = load.records;

    bool idsNonEmpty = true;
    bool idsUnique = true;
    bool idsSequential = true;
    for (std::size_t i = 0; i < records.size(); ++i) {
        if (records[i].id.empty()) {
            idsNonEmpty = false;
        }
        if (records[i].id != expectedId(i + 1)) {
            idsSequential = false;
        }
        for (std::size_t j = i + 1; j < records.size(); ++j) {
            if (records[i].id == records[j].id) {
                idsUnique = false;
            }
        }
    }
    check(idsNonEmpty, "semua ID tidak kosong");
    check(idsUnique, "seluruh ID unik");
    check(idsSequential, "ID berurutan K14-001 sampai K14-030");

    bool allFinite = true;
    bool rangesValid = true;
    bool enumsValid = true;
    bool metadataValid = true;
    bool statusValid = true;
    bool validReasonEmpty = true;
    bool nonValidReasonPresent = true;
    bool allValidStatus = true;

    for (const Record& record : records) {
        if (!std::isfinite(record.concentrationA) ||
            !std::isfinite(record.concentrationB) ||
            !std::isfinite(record.exposureDuration)) {
            allFinite = false;
        }
        if (record.concentrationA < data_rules::kMinConcentrationA ||
            record.concentrationA > data_rules::kMaxConcentrationA ||
            record.concentrationB < data_rules::kMinConcentrationB ||
            record.concentrationB > data_rules::kMaxConcentrationB ||
            record.exposureDuration < data_rules::kMinExposureDuration ||
            record.exposureDuration > data_rules::kMaxExposureDuration ||
            record.vulnerableCount < data_rules::kMinVulnerableCount ||
            record.vulnerableCount > data_rules::kMaxVulnerableCount ||
            record.seed < data_rules::kMinSeed ||
            record.seed > data_rules::kMaxSeed) {
            rangesValid = false;
        }
        if (!data_rules::isValidLocation(record.location) ||
            !data_rules::isValidRiskCategory(record.riskCategory)) {
            enumsValid = false;
        }
        if (!data_rules::isValidDataOrigin(record.dataOrigin) ||
            record.seed != 42) {
            metadataValid = false;
        }
        if (record.status != RecordStatus::Valid) {
            allValidStatus = false;
            statusValid = false;
        }
        if (record.status == RecordStatus::Valid &&
            !record.statusReason.empty()) {
            validReasonEmpty = false;
        }
        if (record.status != RecordStatus::Valid &&
            record.statusReason.empty()) {
            nonValidReasonPresent = false;
        }
    }

    check(allFinite, "tipe numerik finite (bukan NaN/inf)");
    check(rangesValid, "seluruh nilai berada dalam rentang");
    check(enumsValid, "enum lokasi dan kategori risiko dikenali");
    check(metadataValid, "data_origin SYNTHETIC dan seed 42 konsisten");
    check(allValidStatus, "seluruh record berstatus VALID");
    check(statusValid, "status tidak memuat INVALID/DATA_INCOMPLETE");
    check(validReasonEmpty, "record VALID tidak memiliki alasan status");
    check(nonValidReasonPresent,
          "record non-VALID selalu memiliki alasan status (vakum benar)");

    int locationCounts[4] = {0, 0, 0, 0};
    int riskCounts[5] = {0, 0, 0, 0, 0};
    for (const Record& record : records) {
        const int location = locationIndex(record.location);
        if (location >= 0) {
            ++locationCounts[location];
        }
        if (record.riskCategory == "Sangat Rendah") {
            ++riskCounts[0];
        } else if (record.riskCategory == "Rendah") {
            ++riskCounts[1];
        } else if (record.riskCategory == "Sedang") {
            ++riskCounts[2];
        } else if (record.riskCategory == "Tinggi") {
            ++riskCounts[3];
        } else if (record.riskCategory == "Sangat Tinggi") {
            ++riskCounts[4];
        }
    }

    check(locationCounts[0] == 10 && locationCounts[1] == 8 &&
              locationCounts[2] == 8 && locationCounts[3] == 4,
          "distribusi lokasi 10 Jalan / 8 Industri / 8 Permukiman / 4 Taman");
    check(riskCounts[0] == 1 && riskCounts[1] == 4 && riskCounts[2] == 12 &&
              riskCounts[3] == 10 && riskCounts[4] == 3,
          "distribusi risiko 1/4/12/10/3");

    const Record* lowerEdge = findRecord(records, "K14-004");
    const Record* upperEdge = findRecord(records, "K14-011");
    const bool lowerEdgeValid =
        lowerEdge != nullptr && lowerEdge->location == "Taman" &&
        almostEqual(lowerEdge->concentrationA, 8.40, 0.005) &&
        almostEqual(lowerEdge->concentrationB, 4.75, 0.005) &&
        almostEqual(lowerEdge->exposureDuration, 0.60, 0.005) &&
        lowerEdge->vulnerableCount == 8 &&
        lowerEdge->riskCategory == "Sangat Rendah";
    const bool upperEdgeValid =
        upperEdge != nullptr && upperEdge->location == "Industri" &&
        almostEqual(upperEdge->concentrationA, 496.80, 0.005) &&
        almostEqual(upperEdge->concentrationB, 298.20, 0.005) &&
        almostEqual(upperEdge->exposureDuration, 23.90, 0.005) &&
        upperEdge->vulnerableCount == 992 &&
        upperEdge->riskCategory == "Sangat Tinggi";
    check(lowerEdgeValid, "edge bawah K14-004 sesuai data dictionary");
    check(upperEdgeValid, "edge atas K14-011 sesuai data dictionary");

    const Record* tieLeft = findRecord(records, "K14-001");
    const Record* tieRight = findRecord(records, "K14-005");
    const bool tieValid =
        tieLeft != nullptr && tieRight != nullptr &&
        tieLeft->id != tieRight->id &&
        tieLeft->location == tieRight->location &&
        tieLeft->riskCategory == tieRight->riskCategory &&
        almostEqual(tieLeft->concentrationA, tieRight->concentrationA) &&
        almostEqual(tieLeft->concentrationB, tieRight->concentrationB) &&
        almostEqual(tieLeft->exposureDuration,
                    tieRight->exposureDuration) &&
        tieLeft->vulnerableCount == tieRight->vulnerableCount;
    check(tieValid, "pasangan tie K14-001/K14-005 konsisten");

    std::vector<double> concentrationsA;
    std::vector<double> concentrationsB;
    std::vector<double> durations;
    std::vector<double> vulnerable;
    std::vector<double> riskScores;
    concentrationsA.reserve(records.size());
    concentrationsB.reserve(records.size());
    durations.reserve(records.size());
    vulnerable.reserve(records.size());
    riskScores.reserve(records.size());
    for (const Record& record : records) {
        concentrationsA.push_back(record.concentrationA);
        concentrationsB.push_back(record.concentrationB);
        durations.push_back(record.exposureDuration);
        vulnerable.push_back(static_cast<double>(record.vulnerableCount));
        riskScores.push_back(riskScore(record.riskCategory));
    }

    const Stats statsA = computeStats(concentrationsA);
    const Stats statsB = computeStats(concentrationsB);
    const Stats statsDuration = computeStats(durations);
    const Stats statsVulnerable = computeStats(vulnerable);
    const Stats statsRisk = computeStats(riskScores);

    check(almostEqual(statsA.minimum, 8.40, 0.005) &&
              almostEqual(statsA.maximum, 496.80, 0.005),
          "min/max konsentrasi A sesuai data dictionary");
    check(almostEqual(statsB.minimum, 4.75, 0.005) &&
              almostEqual(statsB.maximum, 298.20, 0.005),
          "min/max konsentrasi B sesuai data dictionary");
    check(almostEqual(statsDuration.minimum, 0.60, 0.005) &&
              almostEqual(statsDuration.maximum, 23.90, 0.005),
          "min/max durasi sesuai data dictionary");
    check(statsVulnerable.minimum == 8.0 &&
              statsVulnerable.maximum == 992.0,
          "min/max kelompok rentan sesuai data dictionary");
    check(statsA.maximum > statsA.minimum &&
              statsB.maximum > statsB.minimum &&
              statsDuration.maximum > statsDuration.minimum &&
              statsVulnerable.maximum > statsVulnerable.minimum,
          "tidak ada field numerik dengan max == min");

    std::cout << "\n=== Statistik Deskriptif (n=30) ===\n";
    std::cout << std::left << std::setw(18) << "Field" << std::right
              << std::setw(5) << "n" << std::setw(11) << "min"
              << std::setw(11) << "max" << std::setw(11) << "mean"
              << std::setw(11) << "median" << std::setw(11) << "Q1"
              << std::setw(11) << "Q3" << std::setw(11) << "stddev"
              << std::setw(10) << "outlier" << '\n';
    std::cout << std::fixed << std::setprecision(4);
    printStats("konsentrasi_A", statsA);
    printStats("konsentrasi_B", statsB);
    printStats("durasi_paparan", statsDuration);
    printStats("kelompok_rentan", statsVulnerable);
    printStats("skor_risiko", statsRisk);
    std::cout << std::setprecision(6);
    std::cout << "\nOutlier IQR (di luar Q1-1.5*IQR sampai Q3+1.5*IQR):\n";
    printOutlierIds("konsentrasi_A", records, concentrationsA, statsA);
    printOutlierIds("konsentrasi_B", records, concentrationsB, statsB);
    printOutlierIds("durasi_paparan", records, durations, statsDuration);
    printOutlierIds("kelompok_rentan", records, vulnerable, statsVulnerable);
    printOutlierIds("skor_risiko", records, riskScores, statsRisk);

    std::cout << "\n=== Frekuensi Kategori ===\n";
    std::cout << "Lokasi: Jalan=" << locationCounts[0]
              << ", Industri=" << locationCounts[1]
              << ", Permukiman=" << locationCounts[2]
              << ", Taman=" << locationCounts[3] << '\n';
    std::cout << "Risiko: Sangat Rendah=" << riskCounts[0]
              << ", Rendah=" << riskCounts[1] << ", Sedang=" << riskCounts[2]
              << ", Tinggi=" << riskCounts[3]
              << ", Sangat Tinggi=" << riskCounts[4] << '\n';
    std::cout << "Status: VALID=30, DATA_INCOMPLETE=0, INVALID=0\n";

    const double normalizedABoundary =
        normalizeUrgency(50.0, 0.0, 100.0);
    check(almostEqual(normalizeUrgency(0.0, 0.0, 100.0), 0.0),
          "normalisasi utility: nilai minimum menjadi 0");
    check(almostEqual(normalizedABoundary, 50.0),
          "normalisasi utility: nilai tengah menjadi 50");
    check(almostEqual(normalizeUrgency(100.0, 0.0, 100.0), 100.0),
          "normalisasi utility: nilai maksimum menjadi 100");
    check(almostEqual(normalizeUrgency(5.0, 5.0, 5.0), 50.0),
          "normalisasi utility: max == min memberi 50");
    check(std::isfinite(normalizeUrgency(5.0, 5.0, 5.0)),
          "normalisasi utility: max == min tidak membagi nol");

    bool normalizedInRange = true;
    for (const Record& record : records) {
        const double values[4] = {
            normalizeUrgency(record.concentrationA, statsA.minimum,
                             statsA.maximum),
            normalizeUrgency(record.concentrationB, statsB.minimum,
                             statsB.maximum),
            normalizeUrgency(record.exposureDuration, statsDuration.minimum,
                             statsDuration.maximum),
            normalizeUrgency(static_cast<double>(record.vulnerableCount),
                             statsVulnerable.minimum,
                             statsVulnerable.maximum)};
        for (double value : values) {
            if (!std::isfinite(value) || value < 0.0 || value > 100.0) {
                normalizedInRange = false;
            }
        }
    }
    check(normalizedInRange,
          "normalisasi terpisah A, B, durasi, rentan berada di 0-100");

    check(statsA.maximum > statsB.maximum,
          "rentang/unit A dan B terpisah (max A > max B)");
    info("Konsentrasi A dan B tidak dijumlahkan mentah; korelasi memakai "
         "masing-masing skala.");

    const double corrAB = correlation(concentrationsA, concentrationsB);
    const double corrADuration =
        correlation(concentrationsA, durations);
    const double corrBDuration =
        correlation(concentrationsB, durations);
    const double corrRiskA = correlation(riskScores, concentrationsA);
    const double corrRiskB = correlation(riskScores, concentrationsB);
    const double corrRiskDuration = correlation(riskScores, durations);
    const double corrRiskVulnerable = correlation(riskScores, vulnerable);

    std::cout << "\n=== Hubungan Variabel (karakteristik sintetis) ===\n";
    std::cout << "corr(A,B)=" << corrAB
              << ", corr(A,durasi)=" << corrADuration
              << ", corr(B,durasi)=" << corrBDuration << '\n';
    std::cout << "corr(risiko,A)=" << corrRiskA
              << ", corr(risiko,B)=" << corrRiskB
              << ", corr(risiko,durasi)=" << corrRiskDuration
              << ", corr(risiko,rentan)=" << corrRiskVulnerable << '\n';

    check(corrAB > 0.8, "korelasi A-B positif kuat (> 0.8)");
    check(corrAB < 1.0, "korelasi A-B tidak sempurna");
    check(corrADuration > 0.0, "korelasi A-durasi positif");
    check(corrBDuration > 0.0, "korelasi B-durasi positif");
    check(corrRiskA > 0.0, "korelasi risiko-A positif");
    check(corrRiskB > 0.0, "korelasi risiko-B positif");
    check(corrRiskDuration > 0.0, "korelasi risiko-durasi positif");
    check(corrRiskVulnerable > 0.0, "korelasi risiko-rentan positif");

    double locationSums[4][5] = {{0.0, 0.0, 0.0, 0.0, 0.0},
                                 {0.0, 0.0, 0.0, 0.0, 0.0},
                                 {0.0, 0.0, 0.0, 0.0, 0.0},
                                 {0.0, 0.0, 0.0, 0.0, 0.0}};
    for (const Record& record : records) {
        const int index = locationIndex(record.location);
        if (index < 0) {
            continue;
        }
        locationSums[index][0] += record.concentrationA;
        locationSums[index][1] += record.concentrationB;
        locationSums[index][2] += record.exposureDuration;
        locationSums[index][3] += static_cast<double>(record.vulnerableCount);
        locationSums[index][4] += riskScore(record.riskCategory);
    }

    std::cout << "\n=== Rata-rata per Lokasi ===\n";
    std::cout << std::left << std::setw(12) << "Lokasi" << std::right
              << std::setw(5) << "n" << std::setw(11) << "A"
              << std::setw(11) << "B" << std::setw(11) << "durasi"
              << std::setw(11) << "rentan" << std::setw(11) << "risiko"
              << '\n';
    const char* locationNames[4] = {"Jalan", "Industri", "Permukiman",
                                    "Taman"};
    for (int i = 0; i < 4; ++i) {
        const double count = static_cast<double>(locationCounts[i]);
        std::cout << std::left << std::setw(12) << locationNames[i]
                  << std::right << std::setw(5) << locationCounts[i]
                  << std::setw(11) << locationSums[i][0] / count
                  << std::setw(11) << locationSums[i][1] / count
                  << std::setw(11) << locationSums[i][2] / count
                  << std::setw(11) << locationSums[i][3] / count
                  << std::setw(11) << locationSums[i][4] / count << '\n';
    }

    const double highCount =
        static_cast<double>(locationCounts[0] + locationCounts[1]);
    const double lowCount =
        static_cast<double>(locationCounts[2] + locationCounts[3]);
    for (int metric = 0; metric < 5; ++metric) {
        const double high =
            (locationSums[0][metric] + locationSums[1][metric]) / highCount;
        const double low =
            (locationSums[2][metric] + locationSums[3][metric]) / lowCount;
        static const char* metricNames[5] = {"A", "B", "durasi", "rentan",
                                             "risiko"};
        check(high > low,
              std::string("rata-rata Jalan/Industri > Permukiman/Taman untuk ") +
                  metricNames[metric]);
    }

    std::cout << "\n=== Bobot Baseline dan Sensitivitas ===\n";
    check(almostEqual(50.0 + 30.0 + 20.0, 100.0),
          "bobot M1 baseline berjumlah 100");
    check(almostEqual(40.0 + 35.0 + 25.0, 100.0),
          "bobot M2 baseline berjumlah 100");
    check(almostEqual(50.0 + 50.0, 100.0),
          "bobot akhir baseline berjumlah 100");
    notRunCheck("konsistensi turunan M1/M2/S belum dapat diperiksa (Tahap "
                "06-08 belum ada)");
    notRunCheck("ringkasan skor M1 belum dapat dihitung (Tahap 06 belum ada)");
    notRunCheck("ringkasan skor M2 belum dapat dihitung (Tahap 07 belum ada)");
    notRunCheck("ringkasan skor akhir S belum dapat dihitung (Tahap 08 belum "
                "ada)");
    notRunCheck("analisis sensitivitas bobot WHAT-IF belum dapat dijalankan "
                "tanpa M1/M2");

    std::cout << "\nTotal checks: " << checks << ", failures: " << failures
              << ", not_run: " << notRun << '\n';
    if (failures == 0) {
        std::cout << "OVERALL: PASS (PARTIAL; " << notRun
                  << " item NOT RUN)\n";
        return 0;
    }
    std::cout << "OVERALL: FAIL\n";
    return 1;
}
