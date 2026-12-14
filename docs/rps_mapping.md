# Pemetaan Enam Materi RPS — K14

> Status: pemetaan berdasarkan source aktual. Hasil pengujian lihat `docs/test_plan.md`, `docs/validation_report.md`, `TEST_PARITY.md`, dan log `logs/stage12_*.log`.
> Catatan: M1/M2/S belum diimplementasikan; ranking yang ada adalah prioritas sementara Tahap 05.

| Materi RPS | Lokasi file/fungsi | Peran nyata | Bukti aktual | Status |
|---|---|---|---|---|
| Sorting manual (Selection Sort) | `src/ranking.cpp` — `selectionSortRanking(...)`, `isHigherPriority(...)`; dipakai oleh `src/stage05.cpp::buildRanking(...)`; menu 2 di `src/main.cpp` | Mengurutkan ranking berdasarkan skor prioritas menurun, tie-break ID ascending. Menukar seluruh `RankingEntry` (bukan indeks saja). | `tests/stage04/05/10` lulus; TP-19/20/21 PASS; audit `std::sort` tidak ditemukan. | **PASS (prioritas sementara)** |
| Searching manual (Linear Search) | `src/search.cpp` — `linearSearchById(...)`, `linearSearchByLocation(...)`; menu 3/4 di `src/main.cpp` | Mencari ID secara linear (stop saat ketemu) dan mencari semua record berdasarkan lokasi (scan penuh, case-insensitive). | TP-22/23 PASS; C++ vs web parity: ID ditemukan 11 perbandingan, ID tidak ada 30, lokasi industri 8 match/30 perbandingan. | **PASS** |
| Pointer | `src/candidate_list.h/.cpp` — `Node* next`, `CandidateList::head_`, `tail_`, `findNode(...)`, pointer map di `src/main.cpp` (`showPointerMap`); juga pointer hasil pencarian `const Record*` | Traversal/insert/update/delete node lewat pointer; alamat node ditampilkan untuk audit; ownership/dealokasi manual. | `tests/stage04_tests.cpp` 99 PASS; ASan+UBSan PASS; menu 10 opsi 8 menampilkan head/next/nullptr. | **PASS** |
| Linked List manual (singly) | `src/candidate_list.h/.cpp` — `insertBack`, `updateById`, `removeById`, `clear`, `toVector`, copy/move ctor/assign, destructor | Penyimpanan utama CRUD record. Append O(1) via `tail_`; cari/update/hapus O(n). | TP-31/32 PASS; 99 pemeriksaan PASS; sanitizer bersih. | **PASS** |
| Stack LIFO manual | `src/history_stack.h/.cpp` — array tetap `data_[100]`, `top_`, `push/pop/peek/isEmpty/isFull/clear/at`; riwayat/undo di `src/main.cpp` | Menyimpan riwayat aksi dan snapshot untuk undo; LIFO murni. | TP-26/27/28/30 PASS; `tests/stage09_tests.cpp` 48 PASS; sanitizer bersih. | **PASS** |
| Call Stack (pemanggilan fungsi nyata) | `src/call_trace.h/.cpp` — `TraceScope` RAII; rantai nyata `src/stage05.cpp`: `showRanking -> buildRanking -> calculateScores -> calculateStage05Priority`; demo menu 5 | Merekam masuk/keluar fungsi dan kedalaman runtime nyata. Bukan struktur data stack buatan. | TP-25 PASS (8 entri, depth 0–3–0); smoke menu 5 PASS. | **PASS** |

## Audit larangan pengganti

Pemeriksaan source (`src/`, `tests/`, `tools/`, `*.cpp/*.h`): `std::sort(`, `std::find(`, `std::list<`, `std::stack<` = **tidak ditemukan** (log: `logs/stage12_audit_stl.log`).

## Catatan batas

- Ranking final berbasis `S = 0.50M1 + 0.50M2` **NOT RUN** (M1/M2/S belum ada).
- Demo web mereplikasi logika subset (validasi/pencarian/sorting prioritas) di JavaScript; bukan eksekusi binary C++.
- Semua data sintetis, seed 42.
