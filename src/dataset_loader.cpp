#include "dataset_loader.h"

#include "text_utils.h"

#include <cmath>
#include <exception>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>

namespace {

const char* const EXPECTED_HEADER =
    "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed";

std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
        const std::size_t comma = line.find(',', start);
        if (comma == std::string::npos) {
            fields.push_back(line.substr(start));
            break;
        }
        fields.push_back(line.substr(start, comma - start));
        start = comma + 1;
    }
    return fields;
}

bool parseDouble(const std::string& text, double& value) {
    try {
        std::size_t parsed = 0;
        const double candidate = std::stod(text, &parsed);
        if (parsed != text.size() || !std::isfinite(candidate)) {
            return false;
        }
        value = candidate;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseInt(const std::string& text, int& value) {
    try {
        std::size_t parsed = 0;
        const int candidate = std::stoi(text, &parsed);
        if (parsed != text.size()) {
            return false;
        }
        value = candidate;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool isValidLocation(const std::string& value) {
    return value == "Jalan" || value == "Industri" || value == "Permukiman" ||
           value == "Taman";
}

bool isValidRiskCategory(const std::string& value) {
    return value == "Sangat Rendah" || value == "Rendah" || value == "Sedang" ||
           value == "Tinggi" || value == "Sangat Tinggi";
}

} // namespace

LoadResult loadDataset(const std::string& path) {
    LoadResult result;
    std::ifstream file(path);
    if (!file) {
        result.errors.push_back("Tidak dapat membuka file: " + path);
        return result;
    }

    std::string line;
    if (!std::getline(file, line)) {
        result.errors.push_back("File kosong: " + path);
        return result;
    }
    if (trim(line) != EXPECTED_HEADER) {
        result.errors.push_back("Header tidak sesuai: " + trim(line));
        return result;
    }

    int lineNumber = 1;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (trim(line).empty()) {
            continue;
        }

        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() != 9) {
            result.errors.push_back("Baris " + std::to_string(lineNumber) +
                                    ": jumlah field " +
                                    std::to_string(fields.size()) +
                                    ", seharusnya 9");
            continue;
        }
        for (std::string& field : fields) {
            field = trim(field);
        }

        Record record;
        record.id = fields[0];
        record.location = fields[1];
        record.riskCategory = fields[5];
        record.dataOrigin = fields[7];

        bool incomplete = false;
        bool invalid = false;
        std::ostringstream reasons;

        auto addReason = [&](const std::string& reason) {
            if (reasons.tellp() > 0) {
                reasons << "; ";
            }
            reasons << reason;
        };

        auto parseDoubleField = [&](const std::string& text, double& target,
                                    const char* name, double minimum,
                                    double maximum) {
            if (text.empty()) {
                incomplete = true;
                addReason(std::string(name) + " kosong");
                return;
            }
            double value = 0.0;
            if (!parseDouble(text, value)) {
                invalid = true;
                addReason(std::string(name) + " tidak dapat diparse");
                return;
            }
            target = value;
            if (value < minimum || value > maximum) {
                invalid = true;
                addReason(std::string(name) + " di luar rentang");
            }
        };

        auto parseIntField = [&](const std::string& text, int& target,
                                 const char* name, int minimum, int maximum) {
            if (text.empty()) {
                incomplete = true;
                addReason(std::string(name) + " kosong");
                return;
            }
            int value = 0;
            if (!parseInt(text, value)) {
                invalid = true;
                addReason(std::string(name) + " tidak dapat diparse");
                return;
            }
            target = value;
            if (value < minimum || value > maximum) {
                invalid = true;
                addReason(std::string(name) + " di luar rentang");
            }
        };

        if (record.id.empty()) {
            incomplete = true;
            addReason("id kosong");
        }
        if (record.location.empty()) {
            incomplete = true;
            addReason("lokasi kosong");
        } else if (!isValidLocation(record.location)) {
            invalid = true;
            addReason("lokasi tidak dikenal");
        }

        parseDoubleField(fields[2], record.concentrationA, "konsentrasi_A", 0.0,
                         500.0);
        parseDoubleField(fields[3], record.concentrationB, "konsentrasi_B", 0.0,
                         300.0);
        parseDoubleField(fields[4], record.exposureDuration, "durasi_paparan", 0.0,
                         24.0);

        if (record.riskCategory.empty()) {
            incomplete = true;
            addReason("kategori_risiko kosong");
        } else if (!isValidRiskCategory(record.riskCategory)) {
            invalid = true;
            addReason("kategori_risiko tidak dikenal");
        }

        parseIntField(fields[6], record.vulnerableCount, "kelompok_rentan", 0,
                      1000);

        if (record.dataOrigin.empty()) {
            incomplete = true;
            addReason("data_origin kosong");
        } else if (record.dataOrigin != "SYNTHETIC") {
            invalid = true;
            addReason("data_origin bukan SYNTHETIC");
        }

        parseIntField(fields[8], record.seed, "seed", 0, 2147483647);

        if (invalid) {
            record.status = RecordStatus::Invalid;
        } else if (incomplete) {
            record.status = RecordStatus::DataIncomplete;
        } else {
            record.status = RecordStatus::Valid;
        }
        record.statusReason = reasons.str();
        result.records.push_back(record);
    }

    std::unordered_map<std::string, int> idCounts;
    for (const Record& record : result.records) {
        if (!record.id.empty()) {
            ++idCounts[record.id];
        }
    }
    for (Record& record : result.records) {
        if (!record.id.empty() && idCounts[record.id] > 1) {
            record.status = RecordStatus::Invalid;
            if (!record.statusReason.empty()) {
                record.statusReason += "; ";
            }
            record.statusReason += "ID duplikat";
        }
    }

    result.ok = true;
    return result;
}
