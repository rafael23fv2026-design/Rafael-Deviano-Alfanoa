#include "call_trace.h"
#include "candidate_list.h"
#include "dataset_loader.h"
#include "file_io.h"
#include "history_stack.h"
#include "record.h"
#include "search.h"
#include "stage05.h"
#include "text_utils.h"

#include <cmath>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

void showMenu(std::ostream& out) {
    out << "\n=== K14 Console: Sorting, Searching, Stack, File Handling ===\n";
    out << "1. Tampilkan semua record\n";
    out << "2. Urutkan dan tampilkan ranking (Selection Sort)\n";
    out << "3. Cari berdasarkan ID (Linear Search)\n";
    out << "4. Cari berdasarkan lokasi (Linear Search)\n";
    out << "5. Demonstrasi Call Stack\n";
    out << "6. Simpan dataset ke CSV\n";
    out << "7. Muat dataset dari CSV (transaksional)\n";
    out << "8. Tampilkan riwayat aktivitas (Stack LIFO)\n";
    out << "9. Undo aksi terakhir\n";
    out << "10. Kelola data (CRUD Linked List manual)\n";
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

std::size_t countValid(const std::vector<Record>& records) {
    std::size_t valid = 0;
    for (const Record& record : records) {
        if (record.status == RecordStatus::Valid) {
            ++valid;
        }
    }
    return valid;
}

void rememberAction(HistoryStack& history, std::string label,
                    const std::vector<Record>& records, bool withSnapshot,
                    std::ostream& out) {
    HistoryEntry entry;
    entry.label = std::move(label);
    entry.hasSnapshot = withSnapshot;
    if (withSnapshot) {
        entry.snapshot = records;
    }
    if (!history.push(entry)) {
        out << "Riwayat penuh (kapasitas " << history.capacity()
            << "); aksi terbaru tidak dicatat.\n";
    }
}

void showHistory(const HistoryStack& history, std::ostream& out) {
    out << "\n=== Riwayat Aktivitas (Stack LIFO manual) ===\n";
    out << "Kapasitas: " << history.size() << '/' << history.capacity()
        << "; aksi terbaru di posisi teratas.\n";
    if (history.isEmpty()) {
        out << "Riwayat kosong.\n";
        return;
    }
    for (int i = 0; i < history.size(); ++i) {
        const HistoryEntry& entry = history.at(i);
        out << (i + 1) << ". " << entry.label;
        if (entry.hasSnapshot) {
            out << " [snapshot " << entry.snapshot.size() << " record]";
        }
        out << '\n';
    }
}

void undoLast(HistoryStack& history, std::vector<Record>& records,
              std::ostream& out) {
    HistoryEntry entry;
    if (!history.pop(entry)) {
        out << "Tidak ada aksi untuk di-undo (stack kosong).\n";
        return;
    }
    out << "Undo aksi terakhir: " << entry.label << '\n';
    if (entry.hasSnapshot) {
        records = entry.snapshot;
        out << "Data aktif dipulihkan (" << records.size() << " record).\n";
    } else {
        out << "Aksi ini tidak mengubah data; tidak ada perubahan.\n";
    }
}

void showCrudMenu(std::ostream& out) {
    out << "\n=== CRUD Data (Singly Linked List manual) ===\n";
    out << "1. Tampilkan semua node (traverse)\n";
    out << "2. Tambah record (insert di akhir)\n";
    out << "3. Cari record berdasarkan ID\n";
    out << "4. Ubah record berdasarkan ID\n";
    out << "5. Hapus record berdasarkan ID (awal/tengah/akhir)\n";
    out << "6. Hitung jumlah node\n";
    out << "7. Kosongkan list\n";
    out << "8. Tampilkan peta pointer (head/next/address)\n";
    out << "0. Kembali\n";
    out << "Pilih menu: ";
}

void printCandidateRow(const Candidate& candidate, std::ostream& out) {
    out << std::left << std::setw(9) << candidate.id << std::setw(12)
        << candidate.location << std::right << std::fixed
        << std::setprecision(2) << std::setw(7) << candidate.concentrationA
        << std::setw(7) << candidate.concentrationB << std::setw(8)
        << candidate.exposureDuration << "  " << std::left << std::setw(14)
        << candidate.riskCategory << std::right << std::setw(8)
        << candidate.vulnerableCount << "  " << std::left << std::setw(16)
        << statusText(candidate.status);
    if (!candidate.statusReason.empty()) {
        out << " (" << candidate.statusReason << ")";
    }
    out << '\n';
}

enum class FieldRead { Ok, Eof };

FieldRead readStringField(std::istream& in, std::ostream& out,
                          const std::string& label, std::string& value,
                          bool blankKeeps) {
    out << label << ": ";
    std::string line;
    if (!readLine(in, line)) {
        return FieldRead::Eof;
    }
    if (!(blankKeeps && line.empty())) {
        value = line;
    }
    return FieldRead::Ok;
}

FieldRead readDoubleField(std::istream& in, std::ostream& out,
                          const std::string& label, double& value,
                          bool blankKeeps) {
    while (true) {
        out << label << ": ";
        std::string line;
        if (!readLine(in, line)) {
            return FieldRead::Eof;
        }
        if (line.empty()) {
            if (blankKeeps) {
                return FieldRead::Ok;
            }
            out << "Nilai wajib diisi.\n";
            continue;
        }
        try {
            std::size_t parsed = 0;
            const double candidate = std::stod(line, &parsed);
            if (parsed != line.size() || !std::isfinite(candidate)) {
                out << "Nilai tidak valid.\n";
                continue;
            }
            value = candidate;
            return FieldRead::Ok;
        } catch (const std::exception&) {
            out << "Nilai tidak valid.\n";
        }
    }
}

FieldRead readIntField(std::istream& in, std::ostream& out,
                       const std::string& label, int& value, bool blankKeeps) {
    while (true) {
        out << label << ": ";
        std::string line;
        if (!readLine(in, line)) {
            return FieldRead::Eof;
        }
        if (line.empty()) {
            if (blankKeeps) {
                return FieldRead::Ok;
            }
            out << "Nilai wajib diisi.\n";
            continue;
        }
        try {
            std::size_t parsed = 0;
            const int candidate = std::stoi(line, &parsed);
            if (parsed != line.size()) {
                out << "Nilai tidak valid.\n";
                continue;
            }
            value = candidate;
            return FieldRead::Ok;
        } catch (const std::exception&) {
            out << "Nilai tidak valid.\n";
        }
    }
}

FieldRead readCandidateFields(Candidate& candidate, bool blankKeeps,
                              std::istream& in, std::ostream& out) {
    if (blankKeeps) {
        out << "Kosongkan input untuk mempertahankan nilai lama.\n";
    }
    if (readStringField(in, out, "ID", candidate.id, blankKeeps) ==
            FieldRead::Eof ||
        readStringField(in, out, "Lokasi (Jalan/Industri/Permukiman/Taman)",
                        candidate.location, blankKeeps) == FieldRead::Eof ||
        readDoubleField(in, out, "Konsentrasi A (0-500)",
                        candidate.concentrationA, blankKeeps) ==
            FieldRead::Eof ||
        readDoubleField(in, out, "Konsentrasi B (0-300)",
                        candidate.concentrationB, blankKeeps) ==
            FieldRead::Eof ||
        readDoubleField(in, out, "Durasi paparan jam (0-24)",
                        candidate.exposureDuration, blankKeeps) ==
            FieldRead::Eof ||
        readStringField(in, out,
                        "Kategori risiko (Sangat Rendah/Rendah/Sedang/Tinggi/"
                        "Sangat Tinggi)",
                        candidate.riskCategory, blankKeeps) == FieldRead::Eof ||
        readIntField(in, out, "Kelompok rentan (0-1000)",
                     candidate.vulnerableCount, blankKeeps) == FieldRead::Eof ||
        readStringField(in, out, "Data origin (SYNTHETIC)",
                        candidate.dataOrigin, blankKeeps) == FieldRead::Eof ||
        readIntField(in, out, "Seed (0-2147483647)", candidate.seed,
                     blankKeeps) == FieldRead::Eof) {
        return FieldRead::Eof;
    }
    return FieldRead::Ok;
}

void showPointerMap(const CandidateList& list, std::ostream& out) {
    out << "\n=== Peta Pointer Linked List ===\n";
    out << "head = " << static_cast<const void*>(list.head()) << '\n';
    std::size_t index = 1;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        out << index++ << ". node=" << static_cast<const void*>(node)
            << " id=" << node->data.id
            << " next=" << static_cast<const void*>(node->next) << '\n';
    }
    out << "nullptr ditampilkan sebagai 0\n";
}

bool runCrudMenu(CandidateList& list, std::vector<Record>& records,
                 HistoryStack& history, std::istream& in, std::ostream& out) {
    out << "List aktif: " << list.size() << " node, VALID: "
        << list.countValid() << ".\n";
    while (true) {
        showCrudMenu(out);
        int choice = -1;
        if (!readChoice(in, choice)) {
            return false;
        }

        switch (choice) {
        case 1:
            if (list.empty()) {
                out << "List kosong.\n";
            } else {
                out << "ID       Lokasi           A      B  Durasi  Risiko         "
                       " Rentan  Status\n";
                list.traverse(
                    [&](const Candidate& candidate) {
                        printCandidateRow(candidate, out);
                    });
                out << "Total node: " << list.size() << ".\n";
            }
            break;
        case 2: {
            Candidate candidate;
            if (readCandidateFields(candidate, false, in, out) ==
                FieldRead::Eof) {
                return false;
            }
            const std::string error = validateCandidate(candidate);
            if (!error.empty()) {
                out << "Tambah ditolak: " << error << ".\n";
                break;
            }
            candidate.status = RecordStatus::Valid;
            candidate.statusReason.clear();
            std::string insertError;
            const std::vector<Record> before = records;
            if (!list.insert(candidate, insertError)) {
                out << "Tambah gagal: " << insertError << ".\n";
                break;
            }
            records = list.toRecords();
            rememberAction(history, "Tambah linked list: " + candidate.id,
                           before, true, out);
            out << "Record " << candidate.id
                << " ditambahkan di akhir; total node " << list.size()
                << ".\n";
            break;
        }
        case 3: {
            std::string id;
            if (readStringField(in, out, "ID yang dicari", id, false) ==
                FieldRead::Eof) {
                return false;
            }
            if (id.empty()) {
                out << "ID kosong; pencarian dibatalkan.\n";
                break;
            }
            const Node* node = list.findById(id);
            if (node == nullptr) {
                out << "ID tidak ditemukan.\n";
                break;
            }
            printRecordDetail(recordFromCandidate(node->data), out);
            out << "Alamat node     : " << static_cast<const void*>(node)
                << '\n';
            break;
        }
        case 4: {
            std::string id;
            if (readStringField(in, out, "ID yang diubah", id, false) ==
                FieldRead::Eof) {
                return false;
            }
            if (id.empty()) {
                out << "ID kosong; perubahan dibatalkan.\n";
                break;
            }
            const Node* node = list.findById(id);
            if (node == nullptr) {
                out << "ID tidak ditemukan.\n";
                break;
            }
            out << "Data saat ini:\n";
            printRecordDetail(recordFromCandidate(node->data), out);
            Candidate updated = node->data;
            if (readCandidateFields(updated, true, in, out) ==
                FieldRead::Eof) {
                return false;
            }
            const std::string validation = validateCandidate(updated);
            if (!validation.empty()) {
                out << "Ubah ditolak: " << validation << ".\n";
                break;
            }
            updated.status = RecordStatus::Valid;
            updated.statusReason.clear();
            std::string updateError;
            const std::vector<Record> before = records;
            if (!list.updateById(id, updated, updateError)) {
                out << "Ubah gagal: " << updateError << ".\n";
                break;
            }
            records = list.toRecords();
            rememberAction(history, "Ubah linked list: " + id, before, true,
                           out);
            out << "Record " << id << " diperbarui menjadi " << updated.id
                << ".\n";
            break;
        }
        case 5: {
            std::string id;
            if (readStringField(in, out, "ID yang dihapus", id, false) ==
                FieldRead::Eof) {
                return false;
            }
            if (id.empty()) {
                out << "ID kosong; penghapusan dibatalkan.\n";
                break;
            }
            std::string position;
            std::string removeError;
            const std::vector<Record> before = records;
            if (!list.removeById(id, position, removeError)) {
                out << "Hapus gagal: " << removeError << ".\n";
                break;
            }
            records = list.toRecords();
            rememberAction(history, "Hapus linked list: " + id, before, true,
                           out);
            out << "Record " << id << " dihapus dari posisi " << position
                << "; total node " << list.size() << ".\n";
            break;
        }
        case 6:
            out << "Jumlah node: " << list.size()
                << ", VALID: " << list.countValid() << ".\n";
            break;
        case 7: {
            std::string confirmation;
            if (readStringField(in, out,
                                "Ketik YA untuk mengosongkan list", confirmation,
                                false) == FieldRead::Eof) {
                return false;
            }
            if (confirmation != "YA") {
                out << "Kosongkan list dibatalkan.\n";
                break;
            }
            if (list.empty()) {
                out << "List sudah kosong.\n";
                break;
            }
            const std::size_t removed = list.size();
            const std::vector<Record> before = records;
            list.clear();
            records.clear();
            rememberAction(history, "Kosongkan linked list", before, true, out);
            out << removed << " node dihapus; list kosong.\n";
            break;
        }
        case 8:
            showPointerMap(list, out);
            break;
        case 0:
            return true;
        default:
            out << "Pilihan tidak valid; ulangi.\n";
            break;
        }
    }
}

struct SaveOutcome {
    bool continueInput = true;
    bool saved = false;
    std::string path;
    std::string error;
};

SaveOutcome promptAndSave(const std::vector<Record>& records, std::istream& in,
                          std::ostream& out) {
    SaveOutcome outcome;
    out << "Nama file tujuan [default: data/dataset_saved.csv]: ";
    std::string path;
    if (!readLine(in, path)) {
        outcome.continueInput = false;
        return outcome;
    }
    if (path.empty()) {
        path = "data/dataset_saved.csv";
    }
    outcome.path = path;

    const SaveResult saved = saveDatasetCsv(records, path);
    outcome.saved = saved.ok;
    outcome.error = saved.error;
    if (saved.ok) {
        out << "Berhasil menyimpan " << records.size() << " record ke " << path
            << ".\n";
    } else {
        out << "Gagal menyimpan: " << saved.error << '\n';
    }
    return outcome;
}

struct LoadOutcome {
    bool continueInput = true;
    bool loaded = false;
    std::string path;
    StrictLoadResult result;
};

LoadOutcome promptAndLoad(std::istream& in, std::ostream& out) {
    LoadOutcome outcome;
    out << "Nama file CSV yang dimuat [default: data/dataset_saved.csv]: ";
    std::string path;
    if (!readLine(in, path)) {
        outcome.continueInput = false;
        return outcome;
    }
    if (path.empty()) {
        path = "data/dataset_saved.csv";
    }
    outcome.path = path;
    outcome.result = loadDatasetTransactional(path);
    outcome.loaded = outcome.result.ok;

    if (!outcome.result.ok) {
        out << "Muat dibatalkan; data aktif tidak berubah.\n";
        for (const std::string& error : outcome.result.errors) {
            out << "- " << error << '\n';
        }
    } else {
        out << "Berhasil memuat " << outcome.result.records.size()
            << " record dari " << path << ".\n";
    }
    return outcome;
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

    std::vector<Record> records = load.records;
    HistoryStack history;
    CandidateList candidates;
    candidates.loadFromRecords(records);

    std::cout << "Dataset: " << path << '\n';
    std::cout << "Total record: " << records.size()
              << ", VALID: " << countValid(records) << '\n';
    std::cout << "Linked list: " << candidates.size() << " node, VALID: "
              << candidates.countValid() << '\n';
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
            showAllRecords(records, std::cout);
            rememberAction(history, "Tampilkan semua record", records, false,
                           std::cout);
            break;
        case 2: {
            CallTrace trace;
            showRanking(records, std::cout, trace);
            rememberAction(history, "Ranking Selection Sort", records, false,
                           std::cout);
            break;
        }
        case 3:
            if (!searchById(records, std::cin, std::cout)) {
                running = false;
            } else {
                rememberAction(history, "Cari berdasarkan ID", records, false,
                               std::cout);
            }
            break;
        case 4:
            if (!searchByLocation(records, std::cin, std::cout)) {
                running = false;
            } else {
                rememberAction(history, "Cari berdasarkan lokasi", records,
                               false, std::cout);
            }
            break;
        case 5:
            runCallStackDemo(records, std::cout);
            rememberAction(history, "Demonstrasi Call Stack", records, false,
                           std::cout);
            break;
        case 6: {
            const SaveOutcome outcome =
                promptAndSave(records, std::cin, std::cout);
            if (!outcome.continueInput) {
                running = false;
            } else {
                rememberAction(history,
                               std::string(outcome.saved ? "Simpan: "
                                                         : "Simpan gagal: ") +
                                   outcome.path,
                               records, false, std::cout);
            }
            break;
        }
        case 7: {
            const LoadOutcome outcome = promptAndLoad(std::cin, std::cout);
            if (!outcome.continueInput) {
                running = false;
            } else if (outcome.loaded) {
                rememberAction(history, "Muat: " + outcome.path, records, true,
                               std::cout);
                records = outcome.result.records;
                candidates.loadFromRecords(records);
                std::cout << "Data aktif sekarang: " << records.size()
                          << " record, VALID: " << countValid(records) << ".\n";
            } else {
                rememberAction(history, "Muat gagal: " + outcome.path, records,
                               false, std::cout);
            }
            break;
        }
        case 8:
            showHistory(history, std::cout);
            break;
        case 9:
            undoLast(history, records, std::cout);
            candidates.loadFromRecords(records);
            break;
        case 10:
            if (!runCrudMenu(candidates, records, history, std::cin,
                             std::cout)) {
                running = false;
            }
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
