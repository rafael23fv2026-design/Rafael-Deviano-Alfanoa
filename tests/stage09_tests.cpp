#include "csv_utils.h"
#include "dataset_loader.h"
#include "file_io.h"
#include "history_stack.h"
#include "record.h"

#include <cmath>
#include <cstdio>
#include <fstream>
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

bool almostEqual(double left, double right) {
    return std::fabs(left - right) < 1e-9;
}

bool sameRecord(const Record& left, const Record& right) {
    return left.id == right.id && left.location == right.location &&
           almostEqual(left.concentrationA, right.concentrationA) &&
           almostEqual(left.concentrationB, right.concentrationB) &&
           almostEqual(left.exposureDuration, right.exposureDuration) &&
           left.riskCategory == right.riskCategory &&
           left.vulnerableCount == right.vulnerableCount &&
           left.dataOrigin == right.dataOrigin && left.seed == right.seed &&
           left.status == right.status;
}

void writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::out | std::ios::trunc);
    out << content;
}

void removeFile(const std::string& path) {
    std::remove(path.c_str());
}

void testStackBasic() {
    HistoryStack stack;
    HistoryEntry out;

    check(stack.isEmpty(), "Stack baru kosong");
    check(!stack.isFull(), "Stack baru belum penuh");
    check(stack.size() == 0, "Ukuran stack baru 0");
    check(!stack.pop(out), "Pop pada stack kosong ditolak");
    check(!stack.peek(out), "Peek pada stack kosong ditolak");

    HistoryEntry a;
    a.label = "A";
    HistoryEntry b;
    b.label = "B";
    HistoryEntry c;
    c.label = "C";
    check(stack.push(a) && stack.push(b) && stack.push(c),
          "Push tiga aksi berhasil");
    check(stack.size() == 3, "Ukuran stack menjadi 3");
    check(!stack.isEmpty(), "Stack tidak kosong setelah push");

    HistoryEntry peeked;
    check(stack.peek(peeked) && peeked.label == "C",
          "Peek mengembalikan elemen terakhir tanpa pop");
    check(stack.size() == 3, "Peek tidak mengubah ukuran stack");

    check(stack.pop(out) && out.label == "C", "Pop LIFO mengembalikan C");
    check(stack.pop(out) && out.label == "B", "Pop LIFO mengembalikan B");
    check(stack.pop(out) && out.label == "A", "Pop LIFO mengembalikan A");
    check(stack.pop(out) == false, "Pop setelah kosong ditolak");
}

void testStackOverflow() {
    HistoryStack stack;
    bool allPushed = true;
    for (int i = 0; i < HistoryStack::kCapacity; ++i) {
        HistoryEntry entry;
        entry.label = "aksi-" + std::to_string(i);
        if (!stack.push(entry)) {
            allPushed = false;
        }
    }

    check(allPushed, "Push sampai kapasitas berhasil");
    check(stack.isFull(), "Stack penuh pada kapasitas tetap");
    check(stack.size() == HistoryStack::kCapacity,
          "Ukuran sama dengan kapasitas");
    check(stack.at(0).label == "aksi-" + std::to_string(HistoryStack::kCapacity - 1),
          "Elemen teratas adalah aksi terakhir");

    HistoryEntry overflow;
    overflow.label = "overflow";
    check(!stack.push(overflow), "Push saat penuh ditolak");
    check(stack.size() == HistoryStack::kCapacity,
          "Push yang ditolak tidak mengubah ukuran");

    HistoryEntry popped;
    check(stack.pop(popped) && popped.label == "aksi-" +
              std::to_string(HistoryStack::kCapacity - 1),
          "Pop mengembalikan aksi terakhir");
    check(!stack.isFull(), "Stack tidak penuh setelah satu pop");
}

void testStackSnapshot() {
    std::vector<Record> snapshot;
    Record record;
    record.id = "K14-001";
    record.location = "Jalan";
    record.riskCategory = "Sedang";
    record.dataOrigin = "SYNTHETIC";
    record.seed = 42;
    record.status = RecordStatus::Valid;
    snapshot.push_back(record);

    HistoryEntry entry;
    entry.label = "Muat: contoh.csv";
    entry.hasSnapshot = true;
    entry.snapshot = snapshot;

    HistoryStack stack;
    check(stack.push(entry), "Push aksi dengan snapshot berhasil");

    HistoryEntry popped;
    check(stack.pop(popped), "Pop aksi dengan snapshot berhasil");
    check(popped.hasSnapshot && popped.snapshot.size() == 1 &&
              popped.snapshot[0].id == "K14-001",
          "Snapshot record ikut tersimpan di stack");
}

void testCsvEscaping() {
    check(escapeCsvField("Jalan") == "Jalan",
          "Field tanpa karakter khusus tidak diubah");
    check(escapeCsvField("a,b") == "\"a,b\"",
          "Field berkoma diberi tanda kutip");
    check(escapeCsvField("a\"b") == "\"a\"\"b\"",
          "Tanda kutip di dalam field digandakan");
    check(escapeCsvField("a\nb") == "\"a\nb\"",
          "Field berbaris baru diberi tanda kutip");

    const std::vector<std::string> comma = parseCsvLine("\"a,b\",c");
    check(comma.size() == 2 && comma[0] == "a,b" && comma[1] == "c",
          "Parser CSV mengembalikan field berkoma");

    const std::vector<std::string> quote = parseCsvLine("\"a\"\"b\",c");
    check(quote.size() == 2 && quote[0] == "a\"b",
          "Parser CSV mengembalikan tanda kutip ganda");

    const std::string tricky = "a,b\"c\nd";
    const std::vector<std::string> roundTrip =
        parseCsvLine(escapeCsvField(tricky));
    check(roundTrip.size() == 1 && roundTrip[0] == tricky,
          "Escape dan parse CSV bolak-balik konsisten");
}

void testSaveLoadRoundTrip() {
    const LoadResult original = loadDataset("data/dataset_synthetic.csv");
    check(original.ok && original.records.size() == 30,
          "Dataset awal berisi 30 record");

    const std::string path = "logs/stage09_roundtrip_tmp.csv";
    const SaveResult saved = saveDatasetCsv(original.records, path);
    check(saved.ok, "Simpan dataset ke CSV berhasil");

    const StrictLoadResult loaded = loadDatasetTransactional(path);
    check(loaded.ok, "Muat transaksional file hasil simpan berhasil");
    check(loaded.records.size() == original.records.size(),
          "Jumlah record sama setelah round-trip");

    bool identical = loaded.records.size() == original.records.size();
    for (std::size_t i = 0; identical && i < loaded.records.size(); ++i) {
        if (!sameRecord(loaded.records[i], original.records[i])) {
            identical = false;
        }
    }
    check(identical, "Seluruh field record sama setelah round-trip");

    removeFile(path);
}

void testTransactionalRejects() {
    const std::string prefix = "logs/stage09_bad_";
    const std::string header =
        "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed\n";

    const std::string missingPath = prefix + "missing_field.csv";
    writeFile(missingPath,
              header + "K14-001,Jalan,10.00,5.00,2.00,Sedang,100,SYNTHETIC\n");
    const StrictLoadResult missing = loadDatasetTransactional(missingPath);
    check(!missing.ok && missing.records.empty(),
          "Field kurang menolak muat dan tidak mengembalikan record");
    removeFile(missingPath);

    const std::string duplicatePath = prefix + "duplicate_id.csv";
    writeFile(duplicatePath,
              header +
                  "K14-001,Jalan,10.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n"
                  "K14-001,Taman,9.00,4.00,3.00,Rendah,50,SYNTHETIC,42\n");
    const StrictLoadResult duplicate =
        loadDatasetTransactional(duplicatePath);
    check(!duplicate.ok && duplicate.records.empty(),
          "ID duplikat menolak muat dan tidak mengembalikan record");
    removeFile(duplicatePath);

    const std::string enumPath = prefix + "bad_enum.csv";
    writeFile(enumPath,
              header + "K14-001,Luar,10.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n");
    const StrictLoadResult badEnum = loadDatasetTransactional(enumPath);
    check(!badEnum.ok && badEnum.records.empty(),
          "Enum tidak dikenal menolak muat");
    removeFile(enumPath);

    const std::string numericPath = prefix + "bad_number.csv";
    writeFile(numericPath,
              header + "K14-001,Jalan,abc,5.00,2.00,Sedang,100,SYNTHETIC,42\n");
    const StrictLoadResult badNumber = loadDatasetTransactional(numericPath);
    check(!badNumber.ok && badNumber.records.empty(),
          "Nilai tidak dapat diparse menolak muat");
    removeFile(numericPath);

    const std::string emptyPath = prefix + "empty.csv";
    writeFile(emptyPath, "");
    const StrictLoadResult empty = loadDatasetTransactional(emptyPath);
    check(!empty.ok && empty.records.empty(), "File kosong menolak muat");
    removeFile(emptyPath);

    const std::string headerPath = prefix + "bad_header.csv";
    writeFile(headerPath, "versi,salah\nK14-001,Jalan\n");
    const StrictLoadResult badHeader = loadDatasetTransactional(headerPath);
    check(!badHeader.ok && badHeader.records.empty(),
          "Header salah menolak muat");
    removeFile(headerPath);

    const StrictLoadResult missingFile =
        loadDatasetTransactional(prefix + "tidak_ada.csv");
    check(!missingFile.ok && missingFile.records.empty(),
          "File tidak ditemukan menolak muat");
}

void testQuotedFileLoad() {
    const std::string path = "logs/stage09_quoted_tmp.csv";
    writeFile(path,
              "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,"
              "kategori_risiko,kelompok_rentan,data_origin,seed\n"
              "\"K14-001\",\"Jalan\",\"10.00\",\"5.00\",\"2.00\","
              "\"Sedang\",\"100\",\"SYNTHETIC\",\"42\"\n");

    const StrictLoadResult loaded = loadDatasetTransactional(path);
    check(loaded.ok && loaded.records.size() == 1,
          "File CSV ber-kutip dapat dimuat transaksional");
    check(loaded.ok && loaded.records[0].location == "Jalan" &&
              loaded.records[0].riskCategory == "Sedang",
          "Nilai ber-kutip dilepas tanpa tanda kutip");
    removeFile(path);
}

void testWriteError() {
    const std::vector<Record> empty;
    const SaveResult failed =
        saveDatasetCsv(empty, "/tmp/opencode/k14_missing_dir/out.csv");
    check(!failed.ok, "Simpan ke direktori tidak ada gagal");
    check(!failed.error.empty(), "Kegagalan tulis dilaporkan");
}

} // namespace

int main() {
    std::cout << "=== Stage 09 Tests ===\n";
    testStackBasic();
    testStackOverflow();
    testStackSnapshot();
    testCsvEscaping();
    testSaveLoadRoundTrip();
    testTransactionalRejects();
    testQuotedFileLoad();
    testWriteError();

    std::cout << "\nTotal checks: " << checks << ", failures: " << failures
              << '\n';
    if (failures == 0) {
        std::cout << "OVERALL: PASS\n";
        return 0;
    }
    std::cout << "OVERALL: FAIL\n";
    return 1;
}
