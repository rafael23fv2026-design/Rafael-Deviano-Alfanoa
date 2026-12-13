#include "candidate_list.h"
#include "dataset_loader.h"
#include "record.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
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

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

Candidate makeCandidate(const std::string& id,
                        const std::string& location = "Jalan",
                        RecordStatus status = RecordStatus::Valid) {
    Candidate candidate;
    candidate.id = id;
    candidate.location = location;
    candidate.concentrationA = 10.0;
    candidate.concentrationB = 5.0;
    candidate.exposureDuration = 2.0;
    candidate.riskCategory = "Sedang";
    candidate.vulnerableCount = 100;
    candidate.dataOrigin = "SYNTHETIC";
    candidate.seed = 42;
    candidate.status = status;
    return candidate;
}

void writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::out | std::ios::trunc);
    out << content;
}

const char* const HEADER =
    "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed\n";

const char* const VALID_ROW =
    "K14-001,Jalan,10.00,5.00,2.00,Sedang,100,SYNTHETIC,42\n";

} // namespace

int main() {
    {
        CandidateList list;
        check(list.empty(), "TP-41 list kosong: empty true");
        check(list.size() == 0, "TP-41 list kosong: size 0");
        check(list.head() == nullptr, "TP-41 list kosong: head nullptr");
        check(list.findById("K14-001") == nullptr,
              "TP-41 list kosong: find null");
        check(list.countValid() == 0, "TP-41 list kosong: valid 0");
        check(list.toRecords().empty(), "TP-41 list kosong: toRecords kosong");

        std::string position;
        std::string error;
        check(!list.removeById("K14-001", position, error),
              "TP-41 list kosong: delete gagal");
        check(contains(error, "tidak ditemukan"),
              "TP-41 list kosong: pesan not found");
        list.clear();
        check(list.empty(), "TP-41 list kosong: clear aman");
    }

    {
        CandidateList list;
        std::string error;
        check(list.insert(makeCandidate("K14-001"), error),
              "TP-42 satu node: insert berhasil");
        check(list.size() == 1, "TP-42 satu node: size 1");
        check(list.head() != nullptr, "TP-42 satu node: head ada");
        check(list.head()->next == nullptr, "TP-42 satu node: next nullptr");
        check(list.findById("K14-001") == list.head(),
              "TP-42 satu node: find alamat head");
        check(list.head()->data.location == "Jalan",
              "TP-42 satu node: data sesuai");
        check(list.countValid() == 1, "TP-42 satu node: valid 1");
        check(list.toRecords().size() == 1,
              "TP-42 satu node: toRecords 1");

        CandidateList copy(list);
        check(copy.size() == 1 && copy.head() != list.head(),
              "TP-42 copy ctor: node baru");
        copy.clear();
        check(list.size() == 1 && copy.empty(),
              "TP-42 copy ctor: independen");

        CandidateList assigned;
        assigned = list;
        check(assigned.size() == 1 && assigned.head() != list.head(),
              "TP-42 copy assign: deep copy");
        std::string updateError;
        Candidate updated = assigned.head()->data;
        updated.location = "Taman";
        check(assigned.updateById("K14-001", updated, updateError),
              "TP-42 copy assign: ubah salinan");
        check(list.head()->data.location == "Jalan",
              "TP-42 copy assign: asli tidak berubah");

        CandidateList moved(std::move(list));
        check(moved.size() == 1 && list.empty(),
              "TP-42 move ctor: kepemilikan pindah");
        CandidateList moveAssigned;
        moveAssigned = std::move(moved);
        check(moveAssigned.size() == 1 && moved.empty(),
              "TP-42 move assign: kepemilikan pindah");
    }

    {
        CandidateList list;
        std::string error;
        check(list.insert(makeCandidate("K14-001"), error),
              "TP-43 banyak node: insert A");
        check(list.insert(makeCandidate("K14-002"), error),
              "TP-43 banyak node: insert B");
        check(list.insert(makeCandidate("K14-003"), error),
              "TP-43 banyak node: insert C");
        check(list.size() == 3, "TP-43 banyak node: size 3");
        check(list.head()->next != nullptr &&
                  list.head()->next->data.id == "K14-002",
              "TP-43 banyak node: head->next B");
        check(list.head()->next->next != nullptr &&
                  list.head()->next->next->data.id == "K14-003",
              "TP-43 banyak node: head->next->next C");
        check(list.head()->next->next->next == nullptr,
              "TP-43 banyak node: tail next nullptr");
        check(list.findById("K14-002") == list.head()->next,
              "TP-43 banyak node: find B alamat benar");

        const std::size_t before = list.size();
        check(!list.insert(makeCandidate("K14-002"), error),
              "TP-43 duplikat: insert ditolak");
        check(contains(error, "duplikat"), "TP-43 duplikat: pesan duplikat");
        check(list.size() == before, "TP-43 duplikat: size tetap");
        check(!list.insert(makeCandidate(""), error),
              "TP-43 ID kosong: insert ditolak");
        check(list.findById("K14-999") == nullptr,
              "TP-43 ID tidak ditemukan: find null");

        Candidate updated = list.head()->data;
        updated.location = "Industri";
        updated.concentrationA = 20.0;
        check(list.updateById("K14-001", updated, error),
              "TP-43 update head: berhasil");
        check(list.head()->data.location == "Industri",
              "TP-43 update head: data berubah");
        check(almostEqual(list.head()->data.concentrationA, 20.0),
              "TP-43 update head: nilai A berubah");

        Node* middle = list.findById("K14-002");
        const Node* middleAddress = middle;
        Candidate middleUpdate = middle->data;
        middleUpdate.riskCategory = "Tinggi";
        check(list.updateById("K14-002", middleUpdate, error),
              "TP-43 update tengah: berhasil");
        check(list.findById("K14-002") == middleAddress,
              "TP-43 update tengah: alamat node tetap");
        check(list.findById("K14-002")->data.riskCategory == "Tinggi",
              "TP-43 update tengah: data berubah");

        Candidate renamed = list.head()->data;
        renamed.id = "K14-001A";
        check(list.updateById("K14-001", renamed, error),
              "TP-43 update ID: berhasil");
        check(list.findById("K14-001") == nullptr &&
                  list.findById("K14-001A") != nullptr,
              "TP-43 update ID: ID lama hilang");
        check(!list.updateById("K14-001A", makeCandidate("K14-002"), error),
              "TP-43 update ID duplikat: ditolak");
        check(contains(error, "duplikat"),
              "TP-43 update ID duplikat: pesan");
        check(!list.updateById("K14-999", makeCandidate("K14-999"), error),
              "TP-43 update not found: ditolak");
        check(!list.updateById("K14-002", makeCandidate(""), error),
              "TP-43 update ID kosong: ditolak");
    }

    {
        CandidateList list;
        std::string error;
        list.insert(makeCandidate("K14-001"), error);
        list.insert(makeCandidate("K14-002"), error);
        list.insert(makeCandidate("K14-003"), error);
        list.insert(makeCandidate("K14-004"), error);

        std::string position;
        check(list.removeById("K14-002", position, error),
              "TP-44 delete tengah: berhasil");
        check(position == "tengah", "TP-44 delete tengah: posisi tengah");
        check(list.size() == 3 && list.head()->next->data.id == "K14-003",
              "TP-44 delete tengah: relink benar");

        check(list.removeById("K14-001", position, error),
              "TP-44 delete awal: berhasil");
        check(position == "awal", "TP-44 delete awal: posisi awal");
        check(list.size() == 2 && list.head()->data.id == "K14-003",
              "TP-44 delete awal: head baru");

        check(list.removeById("K14-004", position, error),
              "TP-44 delete akhir: berhasil");
        check(position == "akhir", "TP-44 delete akhir: posisi akhir");
        check(list.size() == 1, "TP-44 delete akhir: size 1");

        check(list.removeById("K14-003", position, error),
              "TP-44 delete terakhir: berhasil");
        check(position == "awal (sekaligus akhir)",
              "TP-44 delete terakhir: posisi head/tail");
        check(list.empty() && list.head() == nullptr,
              "TP-44 delete terakhir: list kosong");
        check(!list.removeById("K14-002", position, error),
              "TP-44 delete not found: ditolak");
        check(contains(error, "tidak ditemukan"),
              "TP-44 delete not found: pesan");

        list.insert(makeCandidate("K14-010"), error);
        list.insert(makeCandidate("K14-011"), error);
        list.clear();
        check(list.empty() && list.size() == 0,
              "TP-44 clear banyak node: kosong");
    }

    {
        CandidateList list;
        std::string error;
        list.insert(makeCandidate("K14-001", "Jalan"), error);
        list.insert(makeCandidate("K14-002", "Taman", RecordStatus::DataIncomplete),
                    error);
        list.insert(makeCandidate("K14-003", "Industri", RecordStatus::Invalid),
                    error);
        check(list.countValid() == 1, "TP-45 countValid: hanya VALID");
        check(list.size() == 3, "TP-45 countValid: semua node dihitung");
    }

    {
        const Candidate valid = makeCandidate("K14-001");
        check(validateCandidate(valid).empty(),
              "TP-46 validasi: candidate valid diterima");

        Candidate candidate = valid;
        candidate.id.clear();
        check(contains(validateCandidate(candidate), "id kosong"),
              "TP-46 validasi: id kosong");

        candidate = valid;
        candidate.location = "Gudang";
        check(contains(validateCandidate(candidate), "lokasi tidak dikenal"),
              "TP-46 validasi: lokasi invalid");

        candidate = valid;
        candidate.concentrationA = 500.01;
        check(contains(validateCandidate(candidate), "konsentrasi_A"),
              "TP-46 validasi: A di atas batas");

        candidate = valid;
        candidate.concentrationB = -0.01;
        check(contains(validateCandidate(candidate), "konsentrasi_B"),
              "TP-46 validasi: B di bawah batas");

        candidate = valid;
        candidate.exposureDuration = 24.01;
        check(contains(validateCandidate(candidate), "durasi_paparan"),
              "TP-46 validasi: durasi di atas batas");

        candidate = valid;
        candidate.riskCategory = "Ekstrem";
        check(contains(validateCandidate(candidate), "kategori_risiko"),
              "TP-46 validasi: kategori invalid");

        candidate = valid;
        candidate.vulnerableCount = 1001;
        check(contains(validateCandidate(candidate), "kelompok_rentan"),
              "TP-46 validasi: kelompok rentan di atas batas");

        candidate = valid;
        candidate.dataOrigin = "REAL";
        check(contains(validateCandidate(candidate), "data_origin"),
              "TP-46 validasi: data origin invalid");

        candidate = valid;
        candidate.seed = -1;
        check(contains(validateCandidate(candidate), "seed"),
              "TP-46 validasi: seed negatif");

        candidate = valid;
        candidate.concentrationA = std::nan("");
        check(contains(validateCandidate(candidate), "konsentrasi_A"),
              "TP-46 validasi: NaN ditolak");

        candidate = valid;
        candidate.location.clear();
        candidate.riskCategory.clear();
        candidate.dataOrigin.clear();
        const std::string reasons = validateCandidate(candidate);
        check(contains(reasons, "lokasi kosong") &&
                  contains(reasons, "kategori_risiko kosong") &&
                  contains(reasons, "data_origin kosong"),
              "TP-46 validasi: beberapa alasan digabung");
    }

    {
        const LoadResult data = loadDataset("data/dataset_synthetic.csv");
        check(data.ok, "TP-47 dataset: load ok");
        check(data.errors.empty(), "TP-47 dataset: tanpa error");
        check(data.records.size() == 30, "TP-47 dataset: 30 record");

        CandidateList list;
        list.loadFromRecords(data.records);
        check(list.size() == 30, "TP-47 dataset: linked list 30 node");
        check(list.countValid() == 30, "TP-47 dataset: 30 VALID");
        check(list.head() != nullptr &&
                  list.head()->data.id == "K14-001",
              "TP-47 dataset: head K14-001");

        const Node* last = list.head();
        while (last != nullptr && last->next != nullptr) {
            last = last->next;
        }
        check(last != nullptr && last->data.id == "K14-030",
              "TP-47 dataset: tail K14-030");

        const std::vector<Record> roundTrip = list.toRecords();
        check(roundTrip.size() == 30, "TP-47 dataset: toRecords 30");
        check(roundTrip.front().id == data.records.front().id &&
                  roundTrip.back().id == data.records.back().id,
              "TP-47 dataset: urutan dipertahankan");
        bool allFieldsEqual = true;
        for (std::size_t i = 0; i < roundTrip.size(); ++i) {
            if (roundTrip[i].id != data.records[i].id ||
                roundTrip[i].location != data.records[i].location ||
                !almostEqual(roundTrip[i].concentrationA,
                             data.records[i].concentrationA) ||
                !almostEqual(roundTrip[i].concentrationB,
                             data.records[i].concentrationB) ||
                !almostEqual(roundTrip[i].exposureDuration,
                             data.records[i].exposureDuration) ||
                roundTrip[i].riskCategory != data.records[i].riskCategory ||
                roundTrip[i].vulnerableCount !=
                    data.records[i].vulnerableCount ||
                roundTrip[i].dataOrigin != data.records[i].dataOrigin ||
                roundTrip[i].seed != data.records[i].seed ||
                roundTrip[i].status != data.records[i].status) {
                allFieldsEqual = false;
            }
        }
        check(allFieldsEqual, "TP-47 dataset: seluruh field sama");
    }

    {
        Record record;
        record.id = "K14-900";
        record.location = "Taman";
        record.concentrationA = 12.5;
        record.concentrationB = 6.25;
        record.exposureDuration = 3.5;
        record.riskCategory = "Rendah";
        record.vulnerableCount = 75;
        record.dataOrigin = "SYNTHETIC";
        record.seed = 42;
        record.status = RecordStatus::Valid;
        record.statusReason = "ok";

        const Candidate candidate = candidateFromRecord(record);
        const Record again = recordFromCandidate(candidate);
        check(candidate.id == record.id && candidate.location == record.location &&
                  almostEqual(candidate.concentrationA,
                              record.concentrationA) &&
                  almostEqual(candidate.exposureDuration,
                              record.exposureDuration) &&
                  candidate.vulnerableCount == record.vulnerableCount &&
                  candidate.status == record.status &&
                  candidate.statusReason == record.statusReason,
              "TP-48 konversi: Record -> Candidate");
        check(again.id == record.id && again.location == record.location &&
                  almostEqual(again.concentrationA, record.concentrationA) &&
                  almostEqual(again.concentrationB, record.concentrationB) &&
                  again.riskCategory == record.riskCategory &&
                  again.seed == record.seed && again.status == record.status,
              "TP-48 konversi: Candidate -> Record");
    }

    {
        const std::string path = "logs/stage04_bad_row_tmp.csv";
        writeFile(path, std::string(HEADER) + VALID_ROW +
                            "K14-002,Jalan,10.00,5.00,Sedang,100,SYNTHETIC,42\n"
                            "K14-003,Taman,20.00,5.00,3.00,Rendah,50,"
                            "SYNTHETIC,42\n");
        const LoadResult result = loadDataset(path);
        check(result.ok, "TP-49 baris rusak: load selesai");
        check(result.records.size() == 2,
              "TP-49 baris rusak: record parsial tidak masuk");
        bool reportedLine = false;
        for (const std::string& error : result.errors) {
            if (contains(error, "Baris 3")) {
                reportedLine = true;
            }
        }
        check(reportedLine, "TP-49 baris rusak: nomor baris dilaporkan");
        bool partial = false;
        for (const Record& record : result.records) {
            if (record.id == "K14-002") {
                partial = true;
            }
        }
        check(!partial, "TP-49 baris rusak: K14-002 tidak dimasukkan");

        CandidateList list;
        list.loadFromRecords(result.records);
        check(list.size() == 2 && list.findById("K14-002") == nullptr,
              "TP-49 baris rusak: linked list bersih");
        std::remove(path.c_str());
    }

    {
        const std::string path = "logs/stage04_duplicate_tmp.csv";
        writeFile(path, std::string(HEADER) + VALID_ROW + VALID_ROW);
        const LoadResult result = loadDataset(path);
        check(result.ok && result.records.size() == 2,
              "TP-50 duplikat file: dua record terbaca");
        check(result.records[0].status == RecordStatus::Invalid &&
                  result.records[1].status == RecordStatus::Invalid,
              "TP-50 duplikat file: keduanya INVALID");
        check(contains(result.records[0].statusReason, "duplikat"),
              "TP-50 duplikat file: alasan duplikat");

        CandidateList list;
        list.loadFromRecords(result.records);
        check(list.size() == 2 && list.countValid() == 0,
              "TP-50 duplikat file: list mempertahankan status");
        std::remove(path.c_str());
    }

    std::cout << "\nTotal checks: " << checks << ", failures: " << failures
              << '\n';
    std::cout << (failures == 0 ? "OVERALL: PASS" : "OVERALL: FAIL") << '\n';
    return failures == 0 ? 0 : 1;
}
