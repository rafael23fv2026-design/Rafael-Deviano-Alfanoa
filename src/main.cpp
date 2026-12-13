#include "call_trace.h"
#include "dataset_loader.h"
#include "record.h"
#include "search.h"
#include "stage05.h"
#include "text_utils.h"

#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

void showMenu(std::ostream& out) {
    out << "\n=== K14 Tahap 05: Sorting, Searching, Call Stack ===\n";
    out << "1. Tampilkan semua record\n";
    out << "2. Urutkan dan tampilkan ranking (Selection Sort)\n";
    out << "3. Cari berdasarkan ID (Linear Search)\n";
    out << "4. Cari berdasarkan lokasi (Linear Search)\n";
    out << "5. Demonstrasi Call Stack\n";
    out << "0. Keluar\n";
    out << "Pilih menu: ";
}

bool readLine(std::istream& in, std::string& value) {
    if (!std::getline(in, value)) {
        return false;
    }
    value = trim(value);
    return true;
}

bool readChoice(std::istream& in, int& choice) {
    std::string line;
    if (!readLine(in, line)) {
        return false;
    }
    if (line.empty()) {
        choice = -1;
        return true;
    }
    try {
        std::size_t parsed = 0;
        const int value = std::stoi(line, &parsed);
        if (parsed != line.size()) {
            choice = -1;
            return true;
        }
        choice = value;
        return true;
    } catch (const std::exception&) {
        choice = -1;
        return true;
    }
}

void printRecordDetail(const Record& record, std::ostream& out) {
    out << "ID              : " << record.id << '\n';
    out << "Lokasi          : " << record.location << '\n';
    out << std::fixed << std::setprecision(2);
    out << "Konsentrasi A   : " << record.concentrationA << " unit_A\n";
    out << "Konsentrasi B   : " << record.concentrationB << " unit_B\n";
    out << "Durasi paparan  : " << record.exposureDuration << " jam\n";
    out << "Kategori risiko : " << record.riskCategory << '\n';
    out << "Kelompok rentan : " << record.vulnerableCount << '\n';
    out << "Status          : " << statusText(record.status) << '\n';
    if (!record.statusReason.empty()) {
        out << "Alasan          : " << record.statusReason << '\n';
    }
}

bool searchById(const std::vector<Record>& records, std::istream& in,
                std::ostream& out) {
    std::string id;
    out << "Masukkan ID: ";
    if (!readLine(in, id)) {
        return false;
    }
    if (id.empty()) {
        out << "ID kosong; pencarian dibatalkan.\n";
        return true;
    }

    const SearchResult result = linearSearchById(records, id);
    out << "Jumlah perbandingan: " << result.comparisons << '\n';
    if (result.record == nullptr) {
        out << "ID tidak ditemukan.\n";
        return true;
    }
    printRecordDetail(*result.record, out);
    return true;
}

bool searchByLocation(const std::vector<Record>& records, std::istream& in,
                      std::ostream& out) {
    std::string location;
    out << "Masukkan lokasi (Jalan/Industri/Permukiman/Taman): ";
    if (!readLine(in, location)) {
        return false;
    }
    if (location.empty()) {
        out << "Lokasi kosong; pencarian dibatalkan.\n";
        return true;
    }

    const LocationSearchResult result = linearSearchByLocation(records, location);
    out << "Jumlah perbandingan: " << result.comparisons << '\n';
    if (result.matches.empty()) {
        out << "Tidak ada record dengan lokasi tersebut.\n";
        return true;
    }

    out << "Ditemukan " << result.matches.size() << " record:\n";
    for (const Record* record : result.matches) {
        out << '\n';
        printRecordDetail(*record, out);
    }
    return true;
}

} // namespace

int main(int argc, char** argv) {
    const std::string path =
        argc > 1 ? argv[1] : "data/dataset_synthetic.csv";
    const LoadResult load = loadDataset(path);
    if (!load.ok) {
        std::cout << "Gagal memuat dataset.\n";
        for (const std::string& error : load.errors) {
            std::cout << "- " << error << '\n';
        }
        return 1;
    }

    std::size_t validCount = 0;
    for (const Record& record : load.records) {
        if (record.status == RecordStatus::Valid) {
            ++validCount;
        }
    }

    std::cout << "Dataset: " << path << '\n';
    std::cout << "Total record: " << load.records.size()
              << ", VALID: " << validCount << '\n';
    if (!load.errors.empty()) {
        std::cout << "Peringatan muat data:\n";
        for (const std::string& error : load.errors) {
            std::cout << "- " << error << '\n';
        }
    }

    bool running = true;
    while (running) {
        showMenu(std::cout);
        int choice = -1;
        if (!readChoice(std::cin, choice)) {
            std::cout << "\nEOF; keluar.\n";
            break;
        }

        switch (choice) {
        case 1:
            showAllRecords(load.records, std::cout);
            break;
        case 2: {
            CallTrace trace;
            showRanking(load.records, std::cout, trace);
            break;
        }
        case 3:
            if (!searchById(load.records, std::cin, std::cout)) {
                running = false;
            }
            break;
        case 4:
            if (!searchByLocation(load.records, std::cin, std::cout)) {
                running = false;
            }
            break;
        case 5:
            runCallStackDemo(load.records, std::cout);
            break;
        case 0:
            running = false;
            break;
        default:
            std::cout << "Pilihan tidak valid; ulangi.\n";
            break;
        }
    }

    return 0;
}
