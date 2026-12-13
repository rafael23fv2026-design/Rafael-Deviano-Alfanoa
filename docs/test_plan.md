# Test Plan — Tahap 10 Pengujian Fungsional dan Algoritma

> Kelompok K14 — Pemantauan polusi udara dan analisis risiko.
> Hasil di bawah adalah hasil aktual yang dijalankan pada 2026-12-13 UTC.
> Status `PASS` hanya ditulis jika perintah benar-benar dijalankan. Fitur yang modulnya belum ada ditandai `NOT RUN`, bukan `PASS`.

## 1. Lingkup dan prasyarat

- Implementasi yang tersedia: Tahap 03 (generator 30 data), Tahap 05 (Selection Sort, Linear Search, Call Stack), dan Tahap 09 (Stack LIFO, riwayat/undo, simpan/muat CSV transaksional).
- Belum tersedia: Tahap 04 (pointer/linked list/CRUD), Tahap 06 (M1), Tahap 07 (M2), Tahap 08 (integrasi S/ranking final), dan folder `web/`.
- Dataset uji utama: `data/dataset_synthetic.csv` (30 record, seed 42).
- Fixture `DATA_INCOMPLETE`/`INVALID` dibuat sementara oleh `tests/stage10_tests.cpp` di `logs/` dan dihapus setelah uji.
- Perintah build memakai `g++ -std=c++17 -Wall -Wextra -pedantic`.
- Log bukti:
  - `logs/stage10_build.log`
  - `logs/stage10_tests.log`
  - `logs/stage10_reproducibility.log`
  - `logs/stage10_app_smoke.log`
  - `logs/stage10_regression_sanitize.log`
  - `logs/stage10_audit.log`

## 2. Build dan lingkungan

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| TP-01 | Clean build C++17 tanpa warning | Source lengkap | `g++ -std=c++17 -Wall -Wextra -pedantic` untuk app, test, generator | Exit 0, tanpa diagnostic | App/test/stage05/stage09/generator exit 0; `stderr_bytes=0` | **PASS** |
| TP-38 | Audit larangan algoritma pengganti | Source | `grep -RInE` pola `std::sort(`, `std::find(`, `std::list<`, `std::stack<`, `CallStack` buatan | Tidak ditemukan | Tidak ditemukan pola terlarang | **PASS** |
| TP-39 | Smoke fungsional menu 1–9 | App terbangun | Menu tampil, ranking, cari ID/lokasi, Call Stack, simpan, muat, riwayat, undo, muat gagal | Semua rute berjalan tanpa crash | Exit 0; simpan/muat 30 record; undo memulihkan 30 record; muat rusak ditolak | **PASS** |
| TP-40 | Regresi dan sanitizer | Test Tahap 05/09/10 | Jalankan test + ASan/UBSan | Tidak ada regresi/temuan | 99/99, 39/39, 48/48, 69/69 PASS; sanitizer tanpa temuan | **PASS** |

## 3. Dataset dan validasi data

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| TP-02 | Jumlah record | Dataset utama | `data/dataset_synthetic.csv` | Tepat 30 record data | 30 record | **PASS** |
| TP-03 | ID unik | Dataset dimuat | 30 ID | Tidak ada duplikat | 0 duplikat | **PASS** |
| TP-04 | Rentang nilai | Dataset dimuat | A, B, durasi, kelompok rentan | A 0–500; B 0–300; durasi 0–24; rentan 0–1000 | 0 pelanggaran | **PASS** |
| TP-05 | Enum dan distribusi lokasi | Dataset dimuat | Lokasi | 4 kategori; 10 Jalan, 8 Industri, 8 Permukiman, 4 Taman | Sesuai | **PASS** |
| TP-06 | Enum dan distribusi risiko | Dataset dimuat | Kategori risiko | 5 kategori; 1/4/12/10/3 | Sesuai | **PASS** |
| TP-07 | Metadata sintetis | Dataset dimuat | `data_origin`, `seed` | Semua `SYNTHETIC`, seed 42 | 30/30 sesuai | **PASS** |
| TP-08 | Nilai batas bawah | Dataset dimuat | `K14-004` | Taman; A=8.40; B=4.75; durasi=0.60; rentan=8; Sangat Rendah | Sesuai | **PASS** |
| TP-09 | Nilai batas atas | Dataset dimuat | `K14-011` | Industri; A=496.80; B=298.20; durasi=23.90; rentan=992; Sangat Tinggi | Sesuai | **PASS** |
| TP-10 | Pasangan tie | Dataset dimuat | `K14-001`, `K14-005` | Seluruh input skor identik; ID berbeda | Identik | **PASS** |
| TP-11 | Relasi antarvariabel sintetis | Dataset dimuat | 30 record | A–B berkorelasi positif; rata-rata Jalan/Industri lebih tinggi untuk konsentrasi, durasi, risiko, rentan | Korelasi A–B = 0.929277; seluruh perbandingan kelompok terpenuhi | **PASS** |
| TP-12 | Reproduksibilitas seed 42 | Generator C++17 | Generate dua kali ke file sementara | Dua file identik dan sama dengan dataset repo | SHA-256 ketiganya `3c6d0d6a…17e28`; identik | **PASS** |
| TP-13 | Dataset utama seluruhnya VALID | Loader | Dataset utama | 30 record `VALID`, tanpa error | 30/30 `VALID`, 0 error | **PASS** |
| TP-14 | Data tidak lengkap | Fixture | Durasi kosong | `DATA_INCOMPLETE`, bukan skor 0 | `DATA_INCOMPLETE` | **PASS** |
| TP-15 | Nilai di luar rentang | Fixture | A=999 | `INVALID` | `INVALID` | **PASS** |
| TP-16 | Nilai/enum tidak valid | Fixture | `abc`; lokasi `Luar` | `INVALID` dengan alasan | Dua-duanya `INVALID` | **PASS** |
| TP-17 | ID duplikat | Fixture | Dua baris ID sama | Semua record ID tersebut `INVALID` | 2/2 `INVALID` | **PASS** |
| TP-18 | Prioritas INVALID | Fixture | Field kosong + nilai di luar rentang | `INVALID`, bukan `DATA_INCOMPLETE` | `INVALID` | **PASS** |

## 4. Algoritma sorting, searching, dan Call Stack

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| TP-19 | Batas sorting | `selectionSortRanking` | List kosong, satu elemen | Tidak crash; elemen tetap | Sesuai | **PASS** |
| TP-20 | Sorting manual | `buildRanking` | 30 record dataset + fixture skor | Urut skor menurun; peringkat 1 `K14-011`, terakhir `K14-004`; comparator konsisten | Sesuai | **PASS** |
| TP-21 | Tie-break | `selectionSortRanking` | Skor sama, ID berbeda | ID ascending | `K14-001` sebelum `K14-002` sebelum `K14-003`; `K14-001` sebelum `K14-005` | **PASS** |
| TP-22 | Searching ID | `linearSearchById` | ` K14-011 `, `K14-999` | Ditemukan pada perbandingan ke-11; tidak ditemukan setelah 30 | Sesuai | **PASS** |
| TP-23 | Searching lokasi | `linearSearchByLocation` | `industri`, `TAMAN`, data kosong | 8 dan 4 kecocokan; case-insensitive; data kosong aman | Sesuai | **PASS** |
| TP-24 | Ranking dan rubrik | `buildRanking` | Campuran valid/invalid + 5 kategori | Hanya VALID diranking; rubrik 0/25/50/75/100 | 1 valid diranking; rubrik sesuai | **PASS** |
| TP-25 | Call Stack nyata | `showRanking` | Satu record | 8 entri; `showRanking` depth 0, `buildRanking` depth 1, prioritas depth 3; depth akhir 0 | Sesuai | **PASS** |

## 5. Stack dan file handling

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| TP-26 | LIFO dasar | `HistoryStack` | push A, B, C; peek; pop | Peek C; pop C, B, A | Sesuai | **PASS** |
| TP-27 | Overflow/underflow | `HistoryStack` kapasitas 100 | Pop/peek kosong; push 101 | Pop/peek kosong ditolak; push ke-101 ditolak; ukuran tetap 100 | Sesuai | **PASS** |
| TP-28 | Round-trip simpan/muat | Dataset 30 record | Simpan ke CSV lalu muat transaksional | 30 record; seluruh field sama | 30 record; seluruh field sama | **PASS** |
| TP-29 | Muat transaksional | Fixture rusak/kosong | Field kurang; ID duplikat; file kosong; hanya header; header salah; enum invalid; field kosong; file tidak ada | Semua muat ditolak; `records` kosong; data aktif tidak diganti | 8/8 kasus ditolak, `records` kosong | **PASS** |
| TP-30 | Error tulis | `saveDatasetCsv` | Path direktori tidak ada | Gagal dan error dilaporkan | Gagal, pesan error tersedia | **PASS** |

## 6. Pointer, linked list, dan CRUD

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| TP-31 | CRUD tambah/ubah/hapus/undo | Tahap 04 | Record baru/perubahan/penghapusan | CRUD dan snapshot undo bekerja | Tambah/ubah/hapus berhasil; undo memulihkan 3 record; smoke exit 0 | **PASS** |
| TP-32 | Pointer dan linked list manual | Tahap 04 | Traversal, append, delete awal/tengah/akhir | Struktur linked list manual bekerja | 99 pemeriksaan PASS; sanitizer tanpa temuan | **PASS** |

## 7. Fitur yang belum dapat diuji (NOT RUN)

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| TP-33 | Formula M1 | Tahap 06 | 30 record valid | M1 sesuai bobot 50/30/20 dan normalisasi terpisah | Modul M1 belum ada | **NOT RUN** |
| TP-34 | Formula M2 | Tahap 07 | 30 record valid | M2 sesuai bobot 40/35/25 | Modul M2 belum ada | **NOT RUN** |
| TP-35 | Formula akhir dan ranking final | Tahap 08 | M1, M2 | `S = 0.50M1 + 0.50M2`; ranking final | Modul integrasi belum ada | **NOT RUN** |
| TP-36 | Kasus `max == min` | Tahap 06/07 | Indikator dengan nilai seragam | Skor indikator 50 dan dijelaskan | Belum ada fungsi skor indikator | **NOT RUN** |
| TP-37 | Parity web vs C++17 | Tahap 12 + `web/` | Test vector yang sama | M1, M2, S, ranking, pencarian, status sama | Folder `web/` belum ada | **NOT RUN** |

## 8. Ringkasan hasil

| Status | Jumlah |
|---|---:|
| PASS | 35 |
| FAIL | 0 |
| NOT RUN | 5 |
| **Total test case** | **40** |

- Unit test Tahap 04: **99 pemeriksaan, 0 gagal**.
- Unit test Tahap 10: **69 pemeriksaan, 0 gagal**.
- Regresi Tahap 05: **39 pemeriksaan, 0 gagal**.
- Regresi Tahap 09: **48 pemeriksaan, 0 gagal**.
- ASan+UBSan Tahap 04 dan Tahap 10: **PASS**, tanpa temuan.
- Tidak ada defect baru pada fitur yang sudah diimplementasikan.
- `NOT RUN` bukan klaim lulus; itu menandai ketergantungan pada Tahap 06–08 dan folder `web/` yang belum ada.
