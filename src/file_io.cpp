#include "file_io.h"

#include "csv_utils.h"
#include "dataset_loader.h"

#include <fstream>
#include <iomanip>
#include <sstream>

namespace {

const char* const EXPECTED_HEADER =
    "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed";

std::string joinErrors(const std::vector<std::string>& errors) {
    std::ostringstream out;
    for (std::size_t i = 0; i < errors.size(); ++i) {
        if (i > 0) {
            out << "; ";
        }
        out << errors[i];
    }
    return out.str();
}

} // namespace

SaveResult saveDatasetCsv(const std::vector<Record>& records,
                          const std::string& path) {
    SaveResult result;

    std::ofstream file(path, std::ios::out | std::ios::trunc);
    if (!file) {
        result.error = "Tidak dapat membuka file untuk menulis: " + path;
        return result;
    }

    file << EXPECTED_HEADER << '\n';
    file << std::fixed << std::setprecision(2);
    for (const Record& record : records) {
        file << escapeCsvField(record.id) << ','
             << escapeCsvField(record.location) << ',' << record.concentrationA
             << ',' << record.concentrationB << ',' << record.exposureDuration
             << ',' << escapeCsvField(record.riskCategory) << ','
             << record.vulnerableCount << ','
             << escapeCsvField(record.dataOrigin) << ',' << record.seed << '\n';
    }
    file.flush();

    if (!file) {
        result.error = "Gagal menulis seluruh data ke: " + path;
        return result;
    }

    result.ok = true;
    return result;
}

StrictLoadResult loadDatasetTransactional(const std::string& path) {
    StrictLoadResult result;

    const LoadResult loaded = loadDataset(path);
    if (!loaded.ok) {
        result.errors = loaded.errors;
        if (result.errors.empty()) {
            result.errors.push_back("File tidak dapat dimuat: " + path);
        }
        return result;
    }

    if (!loaded.errors.empty()) {
        result.errors.push_back("Struktur file tidak valid: " + joinErrors(loaded.errors));
        return result;
    }

    if (loaded.records.empty()) {
        result.errors.push_back("File tidak berisi record data: " + path);
        return result;
    }

    bool hasProblem = false;
    for (const Record& record : loaded.records) {
        if (record.status == RecordStatus::Valid) {
            continue;
        }
        hasProblem = true;
        result.errors.push_back(
            (record.id.empty() ? std::string("(id kosong)") : record.id) + " | " +
            statusText(record.status) + " | " + record.statusReason);
    }

    if (hasProblem) {
        return result;
    }

    result.records = loaded.records;
    result.ok = true;
    return result;
}
