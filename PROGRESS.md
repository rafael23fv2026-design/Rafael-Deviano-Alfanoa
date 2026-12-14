# PROGRESS — K14 Pemantauan Polusi Udara dan Analisis Risiko

> Diperbarui berdasarkan bukti aktual. Tidak ada klaim build/test tanpa log.
> Tahap aktif: **Tahap 12 (dokumentasi/demo/audit final; sebagian, menunggu persetujuan publikasi)**. Modul M1/M2 lolos unit test terpisah; integrasi `S`/ranking final Tahap 08 belum ada, sehingga parity skor dan URL Pages tetap `NOT RUN`/`PUBLISH_BLOCKED`.
> FULL STOP berlaku jika Big Pickle/kuota gratis bermasalah.

## 1. Ringkasan status

| Item | Status | Bukti/catatan |
|---|---|---|
| Tahap 01 — analisis dan spesifikasi | **SELESAI (dokumentasi saja)** | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`, `logs/stage01_checks.log` |
| Tahap 02 — desain IPO/flowchart | **SELESAI (dokumentasi/desain)** | `docs/design.md`, 6 flowchart Mermaid, `logs/stage02_checks.log`; renderer Mermaid `NOT RUN` |
| Tahap 03 — generator 30 data sintetis | **SELESAI** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv`, `docs/data_dictionary.md`, log Tahap 03 |
| Tahap 04 — pointer/linked list/CRUD | **SELESAI** | `src/candidate_list.*`, `src/data_rules.h`, menu CRUD 10, `tests/stage04_tests.cpp`; 99 test PASS, sanitizer bersih; lihat `docs/pointer_linked_list.md`. |
| Tahap 05 — sorting/searching/call stack | **SELESAI (modul mandiri)** | `src/`, `tests/stage05_tests.cpp`, `docs/algorithm_notes.md`; 39 test PASS; ranking masih sementara. |
| Tahap 06 — implementasi M1 | **SELESAI (modul + test)** | `src/m1.h`, `src/m1.cpp`, `tests/stage06_tests.cpp`, `docs/m1_method.md`; 64 test PASS; belum integrasi menu. |
| Tahap 07 — implementasi M2 | **SELESAI (modul + test)** | `src/m2.h`, `src/m2.cpp`, `tests/stage07_tests.cpp`, `docs/m2_method.md`; 57 test PASS; belum integrasi menu. |
| Tahap 09 — stack/riwayat/file handling | **SELESAI** | `src/history_stack.*`, `src/csv_utils.h`, `src/file_io.*`, menu simpan/muat/riwayat/undo, `tests/stage09_tests.cpp`, `docs/stack_file_handling.md`; 48 test PASS. |
| Tahap 10 — pengujian fungsional/algoritma | **SELESAI (35 PASS, 5 NOT RUN, 0 FAIL)** | `docs/test_plan.md`, `tests/stage10_tests.cpp`; 69 pemeriksaan PASS; CRUD/pointer kini PASS lewat Tahap 04; M1/M2/S/web masih `NOT RUN`. |
| Tahap 11 — validasi, statistik, sensitivitas | **SELESAI PARSIAL (49 PASS, 0 FAIL, 5 NOT RUN)** | `tools/validate_data.cpp`, `docs/validation_report.md`, log Tahap 11; validasi/statistik/korelasi/outlier PASS; M1/M2/S dan WHAT-IF `NOT RUN`. |
| Aplikasi utama C++17 | **SEBAGIAN (Tahap 04 + 05 + 09)** | Menu sorting/searching/call stack, CRUD linked list, simpan/muat CSV transaksional, riwayat Stack LIFO, dan undo; M1/M2/S masih belum ada. |
| Build generator C++ | **PASS** | `g++ -std=c++17 -Wall -Wextra -pedantic` exit 0, tanpa diagnostic; lihat `logs/stage03_checks.log`, `logs/stage10_build.log` |
| Build aplikasi Tahap 04 + 05 + 09 | **PASS** | `logs/stage04_build.log`, `logs/stage05_build.log`, `logs/stage09_build.log`, `logs/stage11_build.log`; app dan semua test exit 0 tanpa diagnostic. |
| Uji fungsional aplikasi | **SEBAGIAN** | Smoke Tahap 04/05/09/10 PASS; modul M1 (64 PASS) dan M2 (57 PASS) lulus unit test terpisah; integrasi menu/S Tahap 08 `NOT RUN`. |
| Validasi dataset generator | **PASS** | 30 baris, ID unik, rentang/enum valid, 4 lokasi, 5 kategori risiko, tie pair, reproducible; lihat log. |
| Unit test Tahap 05 | **PASS** | 39 pemeriksaan, 0 gagal; ASan+UBSan PASS; lihat `logs/stage05_tests.log` dan `logs/stage05_sanitize.log`. |
| Unit test Tahap 09 | **PASS** | 48 pemeriksaan, 0 gagal; ASan+UBSan PASS; lihat `logs/stage09_tests.log` dan `logs/stage09_sanitize.log`. |
| Unit test Tahap 10 | **PASS** | 69 pemeriksaan, 0 gagal; ASan+UBSan PASS; lihat `logs/stage10_tests.log`, `logs/stage10_regression_sanitize.log`. |
| Validator data Tahap 11 | **PASS (partial)** | 49 pemeriksaan PASS, 0 FAIL, 5 `NOT RUN`; 3 fixture negatif ditolak; ASan+UBSan bersih; lihat `logs/stage11_validation.log`, `logs/stage11_negative_tests.log`, `logs/stage11_regression_sanitizer.log`. |
| Test plan Tahap 10 | **PASS (dengan NOT RUN tercatat)** | 35 PASS, 5 NOT RUN, 0 FAIL; `docs/test_plan.md`; `NOT RUN` hanya untuk M1/M2/S/parity web. |
| Unit test Tahap 06 (M1) | **PASS** | 64 pemeriksaan, 0 gagal; `logs/stage06_tests.log`. |
| Unit test Tahap 07 (M2) | **PASS** | 57 pemeriksaan, 0 gagal; `logs/stage07_tests.log`. |
| Parity subset web vs C++17 | **PASS (parsial)** | 15 vektor subset PASS; skor M1/M2/S dan ranking final `NOT RUN`; `TEST_PARITY.md`, `logs/stage12_parity_cpp.log`, `logs/stage12_parity_js.log`. |
| Audit secret final | **PASS** | Tidak ada pola token/API key/private key pada file teks proyek; `logs/stage12_secret_scan.log`. |
| Audit dependency/free-tier | **PASS** | C++17 standard library + HTML/CSS/JS statis; tidak ada dependency/layanan berbayar. |
| Publikasi repository/pages | **PUBLISH_BLOCKED** | Belum ada persetujuan eksplisit pengguna; tidak ada push/commit/aktivasi Pages; `WEB_DEMO_URL.txt` = `NOT VERIFIED`. |

## 2. Status 12 tahap

| No | Tahap | Status | Deliverable/bukti |
|---:|---|---|---|
| 01 | Analisis kebutuhan dan spesifikasi | **Selesai** | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`, log pemeriksaan dokumen. Tidak ada kode fitur. |
| 02 | Desain IPO, pseudocode, flowchart, dan kompleksitas | **Selesai** | `docs/design.md`; 6 flowchart Mermaid; `logs/stage02_checks.log`, `logs/stage02_recheck.log`. Renderer Mermaid `NOT RUN`; tidak ada kode aplikasi. |
| 03 | Generator 30 data sintetis C++17 | **Selesai** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv` (30 baris), `docs/data_dictionary.md`, log build/validasi/reproduksibilitas. |
| 04 | Pointer, Linked List, dan CRUD | **Selesai** | `src/candidate_list.*`, `src/data_rules.h`, menu 10, `tests/stage04_tests.cpp`; 99 PASS; `docs/pointer_linked_list.md`. |
| 05 | Sorting, Searching, dan Call Stack | **Selesai (modul mandiri)** | `src/`, `tests/stage05_tests.cpp`, `docs/algorithm_notes.md`; 39 PASS; ranking sementara; data aktif disinkronkan dari linked list. |
| 06 | Implementasi formula M1 | **Selesai** | `src/m1.h`, `src/m1.cpp`, `tests/stage06_tests.cpp`, `docs/m1_method.md`, `logs/stage06_build.log`, `logs/stage06_tests.log`; 64 PASS, 0 FAIL. Belum integrasi menu (Tahap 08). |
| 07 | Implementasi formula M2 | **Selesai** | `src/m2.h`, `src/m2.cpp`, `tests/stage07_tests.cpp`, `docs/m2_method.md`, `logs/stage07_build.log`, `logs/stage07_tests.log`; 57 PASS, 0 FAIL. Belum integrasi menu (Tahap 08). |
| 08 | Integrasi M1/M2, skor akhir, dan menu | Belum dimulai | Menunggu instruksi pengguna. |
| 09 | Stack, riwayat, dan file handling | **Selesai** | `src/history_stack.*`, `src/csv_utils.h`, `src/file_io.*`, menu 6–9, `tests/stage09_tests.cpp`, `docs/stack_file_handling.md`; 48 PASS. Catatan: file I/O memakai vector mirror yang disinkronkan dengan linked list; M1/M2 belum ada. |
| 10 | Pengujian fungsional dan algoritma | **Selesai** | `docs/test_plan.md` (40 test case: 35 PASS, 5 NOT RUN, 0 FAIL), `tests/stage10_tests.cpp` (69 PASS), build/reproducibility/smoke/audit logs Tahap 10. `NOT RUN` menandai M1, M2, S, dan parity web yang modulnya belum ada. |
| 11 | Validasi data, statistik, dan sensitivitas | **Selesai parsial** | `tools/validate_data.cpp`, `docs/validation_report.md`; 49 PASS, 0 FAIL, 5 `NOT RUN`; M1/M2/S dan WHAT-IF menunggu Tahap 06–08. |
| 12 | Dokumentasi, demo, dan audit final | **Selesai parsial** | `README.md` diperbarui; `docs/technical_report.md`, `docs/demo_guide.md`, `docs/rps_mapping.md`, `TEST_PARITY.md`, `docs/index.html`/`app.js`/`style.css`/`dataset_synthetic.csv`; audit secret/STL/free-tier; build+test+parity+HTTP statis dijalankan. `S`/ranking final/parity skor & Pages `NOT RUN`/`PUBLISH_BLOCKED`. |

## 3. Pekerjaan Tahap 01

### 3.1 File yang dibuat

| File | Isi |
|---|---|
| `PROJECT_SPEC.md` | Masalah, tujuan, aktor, ruang lingkup, fitur/non-fitur, kebutuhan fungsional/nonfungsional, IPO, indikator dan bobot, data dictionary minimum, status data, pemetaan enam materi RPS, risiko, batasan, acceptance criteria, dan asumsi. |
| `AGENTS.md` | Aturan kerja OpenCode: batas provider/biaya, disiplin tahap, C++17, larangan algoritma pengganti, data, status, kode, file handling, git/publikasi, dan pelaporan. |
| `PROGRESS.md` | Status 12 tahap dan bukti aktual. |
| `logs/stage01_checks.log` | Log ringkas pemeriksaan dokumen Tahap 01. |

### 3.2 Sumber yang diperiksa

- `00_README (1).md` — dibaca; kode K14 dan tema cocok.
- `01_analisis_spesifikasi.md` — dibaca; definisi K14, bobot, formula, dan aturan disalin.
- Dokumen pembagian kelompok terpisah dan workbook data dictionary — **tidak ditemukan** di workspace/repository. Gap dicatat pada `PROJECT_SPEC.md` Bagian 1 dan 15.
- `02_...` sampai `12_...` — saat Tahap 01, hanya judul yang diperiksa; Tahap 02 dan 03 kemudian dikerjakan pada bagian terpisah di bawah.

### 3.3 Hasil pemeriksaan dokumen

Perintah utama yang dijalankan: pemeriksaan inline Bash yang mencatat hasil ke `logs/stage01_checks.log` pada `2026-12-13T01:39:43Z`.

Ringkasan hasil aktual:

- File deliverable `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`: **PASS**.
- Total bobot yang diparse dari tabel indikator: M1 = **100**, M2 = **100**: **PASS**.
- Formula `S = 0.50M1 + 0.50M2`, aturan `max == min` = 50, normalisasi A/B terpisah, dan tampilan 2 desimal: **PASS**.
- Status `VALID`, `DATA_INCOMPLETE`, `INVALID`, serta aturan hanya `VALID` diranking: **PASS**.
- Enam materi RPS dan 14 heading wajib pada `PROJECT_SPEC.md`: **PASS**.
- Aturan `Big Pickle`, `FULL STOP`, larangan `std::sort`, dan 12 baris tahap di `PROGRESS.md`: **PASS**.
- Tidak ada file source C/C++ pada Tahap 01: **PASS** (0 file).
- Hasil keseluruhan pemeriksaan dokumen: **OVERALL: PASS**.

**Status build/test program:** `NOT RUN` — belum ada kode fitur, sesuai batas Tahap 01.

## 4. Pekerjaan Tahap 02

### 4.1 File yang dibuat

| File | Isi |
|---|---|
| `docs/design.md` | IPO keseluruhan, IPO M1/M2, pseudocode, `Candidate`/`Node`, linked list, stack, menu, validasi, error handling, aturan ranking, 6 flowchart Mermaid, dan analisis kompleksitas. |
| `logs/stage02_checks.log` | Pemeriksaan statis desain Tahap 02. |

### 4.2 Hasil aktual

- `docs/design.md` tersedia dan memuat IPO, pseudocode, menu, validasi, error handling, ranking, struktur `Candidate`/`Node`, serta kompleksitas: **PASS**.
- Enam blok Mermaid dengan header `flowchart TD`: **PASS** (statis).
- Renderer Mermaid: **NOT RUN** karena `mmdc` tidak tersedia; tidak ada klaim visual render berhasil.
- Tidak ada source aplikasi `src/` pada Tahap 02: **PASS**.
- Build/test aplikasi: **NOT RUN** (belum ada aplikasi).

## 5. Pekerjaan Tahap 03

### 5.1 File yang dibuat

| File | Isi |
|---|---|
| `tools/generate_data.cpp` | Generator C++17 30 record sintetis dengan `std::mt19937`, seed default 42, relasi skenario lokasi/tekanan laten, nilai edge case, dan pasangan tie-break. |
| `data/dataset_synthetic.csv` | 30 baris data + header; `data_origin=SYNTHETIC`; `seed=42`; 9 kolom CSV. |
| `docs/data_dictionary.md` | Definisi kolom, satuan, rentang, distribusi, hubungan, seed, asumsi, batasan, edge case, dan bukti validasi. |
| `logs/stage03_build_run.log` | Log build/run generator. |
| `logs/stage03_validation.log` | Log validasi dataset dan reproduksibilitas. |
| `logs/stage03_notable.log` | Log record edge/tie-break. |
| `logs/stage03_checks.log` | Pemeriksaan Tahap 03 lengkap. |

Binary `generate_data` di root adalah artefak build lokal dan bukan source deliverable; tidak di-commit/push.

### 5.2 Ringkasan implementasi

- Bahasa C++17, standard library, compiler `g++`; header yang diminta (`<random>`, `<vector>`, `<fstream>`, `<iomanip>`, `<string>`) digunakan.
- Menghasilkan tepat 30 record, ID `K14-001` sampai `K14-030`.
- Lokasi: 10 Jalan, 8 Industri, 8 Permukiman, 4 Taman, diacak.
- Nilai dibangun dari faktor lokasi + tekanan laten + noise; A dan B berbagi tekanan tetapi memakai komponen acak berbeda.
- Kategori risiko diturunkan dari kombinasi simulatif A, B, durasi, dan kelompok rentan, bukan ambang resmi.
- Edge case: `K14-004` (batas bawah/Taman) dan `K14-011` (batas atas/Industri).
- Tie-break: `K14-001` dan `K14-005` identik pada semua input skor, berbeda ID.
- Dataset utama seluruhnya dirancang `VALID`; fixture `DATA_INCOMPLETE`/`INVALID` akan dibuat terpisah pada tahap pengujian.

### 5.3 Perintah dan hasil aktual

Perintah build:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
```

Perintah run:

```bash
./generate_data
```

Hasil:

- Build: **PASS**, exit 0, tanpa diagnostic (`build_stderr_bytes=0`).
- Run: **PASS**, exit 0; laporan ringkas 30 record, seed 42, output `data/dataset_synthetic.csv`.
- Jumlah baris data: **30**.
- ID unik dan format ID: **PASS** (0 duplikat, 0 format salah).
- Rentang A/B/durasi/kelompok rentan: **PASS** (0 pelanggaran).
- Enum lokasi/kategori risiko dan metadata `data_origin`/`seed`: **PASS** (0 pelanggaran).
- Variasi: 4 lokasi, 5 kategori risiko, 1 pasangan tie-break; edge bawah/atas terverifikasi: **PASS**.
- Reproduksibilitas seed 42: **PASS**; dua run identik; SHA-256 `3c6d0d6ad473d5439a6fd866034565007dfbbf358ba80bef6beebbdc1aa17e28`.
- Audit generator terhadap `std::sort`/`std::find`/`std::list`/`std::stack`: **PASS** (tidak ditemukan).
- Build/uji fungsional aplikasi utama: **NOT RUN** karena aplikasi utama belum dibuat.
- Keseluruhan pemeriksaan Tahap 03: **OVERALL: PASS**.

### 5.4 Catatan data

- `data_origin` dan `seed` adalah kolom metadata; logika skor hanya memakai tujuh field indikator.
- Nilai file dibulatkan 2 desimal untuk keterbacaan; perhitungan tahap berikutnya memakai hasil parse.
- Hash dan statistik validasi khusus untuk dataset default seed 42.
- Dataset tidak memuat data pribadi atau identitas nyata.

## 6. Pekerjaan Tahap 05

### 6.1 File yang dibuat

| File | Isi |
|---|---|
| `src/record.h` | `Record`, `RecordStatus`, dan teks status. |
| `src/text_utils.h` | Trim, lowercase, dan perbandingan case-insensitive. |
| `src/ranking.h`, `src/ranking.cpp` | `RankingEntry`, comparator prioritas, Selection Sort manual. |
| `src/search.h`, `src/search.cpp` | Linear Search manual untuk ID dan lokasi. |
| `src/call_trace.h`, `src/call_trace.cpp` | `CallTrace` dan `TraceScope` untuk jejak fungsi masuk/keluar. |
| `src/dataset_loader.h`, `src/dataset_loader.cpp` | Loader CSV, validasi field/enum/rentang, status, dan ID duplikat. |
| `src/stage05.h`, `src/stage05.cpp` | Ranking, skor prioritas sementara, tampilan, dan demonstrasi Call Stack. |
| `src/main.cpp` | Menu console Tahap 05. |
| `tests/stage05_tests.cpp` | Unit test manual untuk sorting, searching, ranking, Call Stack, dan dataset. |
| `docs/algorithm_notes.md` | Pseudocode, trace, kompleksitas, lokasi kode, bukti uji, dan batasan. |
| `logs/stage05_build.log` | Log build app dan test. |
| `logs/stage05_tests.log` | Output 39 pemeriksaan. |
| `logs/stage05_sanitize.log` | Build/run ASan+UBSan. |
| `logs/stage05_app_smoke.log` | Smoke test menu. |
| `logs/stage05_audit.log` | Audit larangan STL dan CallStack palsu. |

Binary `app` dan `stage05_tests` adalah artefak build lokal; tidak di-commit/push.

### 6.2 Implementasi

- **Selection Sort manual** di `src/ranking.cpp:12`; comparator `src/ranking.cpp:5` memakai skor prioritas menurun lalu ID menaik. Pertukaran menukar seluruh `RankingEntry` yang memuat `Record`.
- **Keputusan tie-break**: Prompt 05 default meminta skor → M1 → ID, tetapi `PROJECT_SPEC.md` FR-07/A-04 (spesifikasi resmi proyek) menetapkan skor → ID ascending. Sesuai klausa pengecualian Prompt 05, implementasi memakai skor → ID; M1 tidak dipakai sebagai tie-break Tahap 05.
- **Linear Search manual** untuk ID di `src/search.cpp:5` dan lokasi di `src/search.cpp:19`; tidak memakai `std::find`.
- **Call Stack nyata**: `showRanking -> buildRanking -> calculateScores -> calculateStage05Priority`; `TraceScope` mencatat masuk/keluar dan kedalaman. Tidak ada `std::stack` atau `struct CallStack` pengganti.
- **Loader** memuat CSV 9 kolom, memvalidasi ID/lokasi/enum/rentang/metadata, dan hanya record `VALID` yang masuk ranking.
- **Menu** menyediakan tampil data, ranking, cari ID, cari lokasi, demonstrasi Call Stack, dan keluar.

### 6.3 Perintah dan hasil aktual

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/dataset_loader.cpp src/ranking.cpp src/search.cpp src/stage05.cpp src/main.cpp -o app
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/dataset_loader.cpp src/ranking.cpp src/search.cpp src/stage05.cpp tests/stage05_tests.cpp -o stage05_tests
./stage05_tests
```

Hasil:

- Build app dan test: **PASS**, exit 0, tanpa diagnostic.
- Unit test: **39 PASS, 0 FAIL**.
- Sanitizer ASan+UBSan: **PASS**, tanpa laporan runtime.
- Smoke test menu ranking, cari ID ditemukan/tidak ditemukan, cari lokasi, dan Call Stack: **PASS**, exit 0.
- Dataset utama: 30 record, seluruhnya `VALID`.
- Ranking dataset: 30 record; `K14-011` peringkat pertama pada kriteria sementara, `K14-004` terakhir; tie `K14-001`/`K14-005` mengikuti ID ascending.
- Linear Search lokasi `industri`: 8 record, 30 perbandingan.
- Audit kode `std::sort`, `std::find`, `std::list`, `std::stack`, dan `CallStack` palsu: **PASS** (false positive awal hanya teks pesan, bukan pemanggilan kode).
- Uji end-to-end seluruh aplikasi: **NOT RUN** karena Tahap 04, 06–09 belum diimplementasikan.
- Integrasi linked list/pointer snapshot: **NOT RUN**.
- Perhitungan M1/M2/S final: **NOT RUN**; ranking Tahap 05 masih sementara.

### 6.4 Catatan dan batasan

- Ranking Tahap 05 memakai skor kategori risiko sebagai prioritas sementara; M1/M2/S final belum ada.
- Tahap 04 belum dikerjakan, sehingga penyimpanan sementara memakai `std::vector<Record>`, bukan linked list.
- Comparator sudah berbentuk `skor akhir -> ID`; Tahap 06–08 harus mengisi skor akhir aktual tanpa mengubah aturan ID ascending. M1 tidak dipakai sebagai tie-break sesuai `PROJECT_SPEC.md` FR-07/A-04.
- Tidak ada commit/push.

## 7. Pekerjaan Tahap 09

### 7.1 File yang dibuat/diubah

| File | Isi |
|---|---|
| `src/csv_utils.h` | `escapeCsvField` dan `parseCsvLine` untuk format CSV konsisten (kutip, koma, kutip ganda, baris baru). |
| `src/history_stack.h`, `src/history_stack.cpp` | Stack LIFO manual berbasis array tetap 100 elemen: push, pop, peek, isEmpty, isFull, size, clear, at. |
| `src/file_io.h`, `src/file_io.cpp` | Simpan CSV dan muat transaksional; hasil muat hanya berisi record bila seluruh file valid. |
| `src/dataset_loader.cpp` | Memakai `parseCsvLine` bersama; validasi record tetap sama. |
| `src/main.cpp` | Menu 6 simpan, 7 muat transaksional, 8 riwayat Stack, 9 undo; snapshot data lama saat muat berhasil. |
| `tests/stage09_tests.cpp` | 48 pemeriksaan stack, overflow/underflow, escaping, round-trip, error transaksional, dan error tulis. |
| `docs/stack_file_handling.md` | Desain stack, riwayat/undo, format CSV, aturan transaksional, error handling, bukti, dan perbedaan Stack data vs Call Stack. |
| `logs/stage09_build.log` | Build aplikasi dan test. |
| `logs/stage09_tests.log` | Output 48 pemeriksaan. |
| `logs/stage09_sanitize.log` | Build/run ASan+UBSan. |
| `logs/stage09_app_smoke.log` | Smoke menu simpan/muat/undo/riwayat/muat gagal. |
| `logs/stage09_regression.log` | Regresi test Tahap 05. |
| `logs/stage09_audit.log` | Audit larangan STL dan CallStack palsu. |

Binary `app`, `stage05_tests`, dan `stage09_tests` adalah artefak build lokal; bukan source deliverable.

### 7.2 Implementasi

- **Stack manual**: array tetap `HistoryEntry data_[100]` dengan indeks `top_`; `push` menolak saat penuh, `pop`/`peek` menolak saat kosong (`src/history_stack.cpp:3`). Tidak memakai `std::stack`.
- **Riwayat LIFO**: `rememberAction` mencatat aksi; `showHistory` menampilkan aksi terbaru lebih dulu; `undoLast` mem-pop dan memulihkan snapshot bila ada (`src/main.cpp:140`, `src/main.cpp:155`, `src/main.cpp:173`).
- **Undo sederhana**: aksi `muat` menyimpan snapshot dataset sebelumnya; undo memulihkan snapshot tersebut. Aksi tampilan/pencarian/simpan hanya tercatat sebagai riwayat.
- **Simpan CSV**: header 9 kolom sama dengan dataset Tahap 03; field teks di-escape; status tulis diperiksa setelah `flush` (`src/file_io.cpp:28`).
- **Muat transaksional**: parse ke struktur sementara, tolak seluruh muat bila ada error struktur, record non-`VALID`, atau ID duplikat; data aktif baru diganti setelah `ok` (`src/file_io.cpp:59`).
- **Escaping/parsing**: aturan kutip dipakai bersama oleh save dan load (`src/csv_utils.h:6`, `src/csv_utils.h:31`).

### 7.3 Perintah dan hasil aktual

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/dataset_loader.cpp src/file_io.cpp src/history_stack.cpp src/ranking.cpp src/search.cpp src/stage05.cpp src/main.cpp -o app
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/dataset_loader.cpp src/file_io.cpp src/history_stack.cpp tests/stage09_tests.cpp -o stage09_tests
./stage09_tests
```

Hasil:

- Build aplikasi dan test: **PASS**, exit 0, tanpa diagnostic.
- Unit test Tahap 09: **48 PASS, 0 FAIL**.
- ASan+UBSan Tahap 09: **PASS**, tanpa temuan.
- Round-trip `data/dataset_synthetic.csv`: 30 record, seluruh field sama setelah simpan/muat.
- Penolakan transaksional: field kurang, ID duplikat, enum salah, numerik rusak, file kosong, header salah, dan file tidak ditemukan semuanya **PASS** (muat ditolak, `records` kosong).
- Error tulis ke direktori tidak ada: **PASS** (gagal dilaporkan).
- Smoke menu simpan → muat → undo → riwayat → muat gagal: **PASS**, exit 0.
- Regresi test Tahap 05: **39 PASS, 0 FAIL**.
- Audit `std::sort`, `std::find`, `std::list`, `std::stack`, dan `CallStack` palsu: **PASS** (tidak ditemukan).

### 7.4 Catatan dan batasan

- Data aktif masih `std::vector<Record>` karena Tahap 04 belum dikerjakan; integrasi linked list/pointer belum ada.
- Tahap 06–08 belum dikerjakan, sehingga file skor M1/M2/S belum ada dan undo belum mencakup CRUD/skor.
- File dataset ditulis 2 desimal agar konsisten dengan generator; presisi perhitungan internal tetap di memori dan belum dideserialisasi dari file skor.
- Belum ada commit/push.

## 8. Pekerjaan Tahap 10

### 8.1 File yang dibuat

| File | Isi |
|---|---|
| `docs/test_plan.md` | 40 test case dengan ID, tujuan, prasyarat, input, expected, actual, dan status; ringkasan 35 PASS, 5 NOT RUN, 0 FAIL setelah Tahap 04. |
| `tests/stage10_tests.cpp` | Harness 69 pemeriksaan: dataset, validasi, fixture status, sorting, searching, ranking, Call Stack, Stack, simpan/muat. |
| `logs/stage10_build.log` | Clean build app, test Tahap 10, regresi Tahap 05/09, dan generator. |
| `logs/stage10_tests.log` | Output 69 pemeriksaan. |
| `logs/stage10_reproducibility.log` | Dua run generator seed 42 dan perbandingan SHA-256. |
| `logs/stage10_app_smoke.log` | Smoke menu 1–9 termasuk muat file rusak. |
| `logs/stage10_regression_sanitize.log` | Regresi Tahap 05/09 dan ASan+UBSan Tahap 10. |
| `logs/stage10_audit.log` | Audit larangan STL, CallStack palsu, modul yang belum ada, dan folder web. |

### 8.2 Cakupan dan hasil aktual

- **Test case**: 35 **PASS**, 5 **NOT RUN**, 0 **FAIL** (TP-31/TP-32 dipindah ke PASS setelah Tahap 04).
- **Harness Tahap 10**: 69 pemeriksaan, 0 gagal.
- **Dataset**: 30 record, ID unik, seluruh rentang/enum valid, distribusi lokasi 10/8/8/4, distribusi risiko 1/4/12/10/3, metadata `SYNTHETIC` seed 42.
- **Edge/tie**: `K14-004` batas bawah, `K14-011` batas atas, dan input `K14-001`=`K14-005` terverifikasi.
- **Relasi sintetis**: korelasi A–B `0.929277`; rata-rata konsentrasi, durasi, skor risiko, dan kelompok rentan lebih tinggi pada Jalan/Industri.
- **Reproduksibilitas**: dua run generator seed 42 identik dan sama dengan dataset repo; SHA-256 `3c6d0d6ad473d5439a6fd866034565007dfbbf358ba80bef6beebbdc1aa17e28`.
- **Validasi**: fixture `DATA_INCOMPLETE`, `INVALID` rentang/enum/parse, ID duplikat, prioritas INVALID, file kosong, file hanya header, header salah, dan file tidak ditemukan semuanya sesuai; muat transaksional menolak 8/8 kasus.
- **Algoritma**: Selection Sort manual, tie-break ID ascending, Linear Search ID/lokasi, pengecualian record tidak valid, dan Call Stack nyata PASS.
- **Stack/file**: LIFO, overflow/underflow, round-trip 30 record, penolakan transaksional, dan error tulis PASS.
- **Build**: app/test/Tahap 05/Tahap 09/generator exit 0, tanpa diagnostic `-Wall -Wextra -pedantic`.
- **Sanitizer**: ASan+UBSan PASS tanpa temuan.
- **Smoke aplikasi**: seluruh menu 1–9 berjalan; muat file 8 field ditolak dan data aktif tetap.
- **NOT RUN**: TP-33 M1, TP-34 M2, TP-35 S/ranking final, TP-36 `max == min`, TP-37 parity web. Alasannya modul Tahap 06–08 dan folder `web/` belum ada; bukan klaim lulus. TP-31/TP-32 kini PASS berdasarkan harness dan smoke Tahap 04.

### 8.3 Perintah yang dijalankan

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/dataset_loader.cpp src/file_io.cpp src/history_stack.cpp src/ranking.cpp src/search.cpp src/stage05.cpp src/main.cpp -o app
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/dataset_loader.cpp src/file_io.cpp src/history_stack.cpp src/ranking.cpp src/search.cpp src/stage05.cpp tests/stage10_tests.cpp -o stage10_tests
./stage10_tests
./stage05_tests
./stage09_tests
/tmp/opencode/generate_data_stage10 42 /tmp/opencode/k14_seed42_run1.csv
/tmp/opencode/generate_data_stage10 42 /tmp/opencode/k14_seed42_run2.csv
sha256sum /tmp/opencode/k14_seed42_run1.csv /tmp/opencode/k14_seed42_run2.csv data/dataset_synthetic.csv
```

### 8.4 Catatan dan batasan

- Tidak ada formula yang diubah pada tahap ini.
- Tidak ditemukan defect pada fitur yang sudah diimplementasikan.
- `NOT RUN` tidak boleh dibaca sebagai lulus; pengujian M1/M2/S harus dijalankan setelah Tahap 06–08 tersedia.
- Folder `web/` belum ada, sehingga `TEST_PARITY.md` belum dibuat dan parity web belum diuji.
- Tidak ada commit/push.

## 9. Pekerjaan Tahap 04

### 9.1 File yang dibuat/diubah

| File | Isi |
|---|---|
| `src/candidate_list.h` | `struct Candidate`, `struct Node`, dan antarmuka `CandidateList`. |
| `src/candidate_list.cpp` | Insert, traverse, find, update, delete awal/tengah/akhir, count, clear, destructor, copy/move, konversi, dan validasi CRUD. |
| `src/data_rules.h` | Batas numerik dan enum bersama untuk loader CSV dan CRUD. |
| `src/dataset_loader.cpp` | Memakai `data_rules.h` tanpa mengubah perilaku validasi. |
| `src/main.cpp` | Menu 10 CRUD linked list, sinkronisasi data aktif, snapshot undo, dan peta pointer. |
| `tests/stage04_tests.cpp` | Harness 99 pemeriksaan linked list, CRUD, validasi, loader, dan konversi. |
| `docs/pointer_linked_list.md` | Dokumentasi pointer, alamat konseptual, traversal, operasi, kompleksitas, memori, dan bukti uji. |
| `logs/stage04_build.log` | Clean build app dan seluruh test. |
| `logs/stage04_tests.log` | Ringkasan unit test dan sanitizer. |
| `logs/stage04_tests_detail.log` | Output lengkap 99 pemeriksaan. |
| `logs/stage04_app_crud_smoke.log` | Smoke CRUD tambah/ubah/cari/hapus awal-tengah-akhir/clear/peta pointer. |
| `logs/stage04_app_undo.log` | Smoke undo untuk tambah/ubah/hapus. |
| `logs/stage04_app_default.log` | Konfirmasi 30 node dari dataset default. |
| `logs/stage04_audit.log` | Audit larangan STL dan kelengkapan operasi linked list. |

### 9.2 Hasil aktual

- **Harness Tahap 04**: 99 pemeriksaan, 0 gagal.
- **Regresi**: Tahap 05 39 PASS, Tahap 09 48 PASS, Tahap 10 69 PASS.
- **Build**: app dan seluruh test exit 0 tanpa diagnostic `-Wall -Wextra -pedantic`.
- **ASan+UBSan**: PASS, tanpa kebocoran/double free/runtime error.
- **Smoke CRUD**: tambah, ubah, cari, hapus awal/tengah/akhir, peta pointer, clear, dan count berjalan; exit 0.
- **Undo CRUD**: tambah/ubah/hapus menghasilkan snapshot dan undo memulihkan 3 record; exit 0.
- **Dataset default**: 30 node, 30 VALID; urutan head `K14-001`, tail `K14-030`.
- **Baris CSV rusak**: baris dengan 8 field dilewati, nomor baris dilaporkan, dan tidak ada record parsial.
- **ID duplikat**: insert/update CRUD ditolak; loader menandai record duplikat `INVALID`.
- **Audit**: tidak ditemukan `std::sort`, `std::find`, `std::list`, atau `std::stack`; linked list memakai `Node*`, `head_`, `tail_`, dan `next` manual.
- **Sinkronisasi**: setiap mutasi CRUD memperbarui vector mirror; muat CSV dan undo membangun ulang linked list.

### 9.3 Perintah yang dijalankan

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/candidate_list.cpp src/dataset_loader.cpp src/file_io.cpp src/history_stack.cpp src/ranking.cpp src/search.cpp src/stage05.cpp src/main.cpp -o app
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/candidate_list.cpp src/dataset_loader.cpp tests/stage04_tests.cpp -o stage04_tests
./stage04_tests
./stage05_tests
./stage09_tests
./stage10_tests
./app /tmp/opencode/k14_stage04_smoke.csv
```

### 9.4 Catatan dan batasan

- CRUD hanya menerima record lengkap dan valid; record `DATA_INCOMPLETE`/`INVALID` dari CSV tetap ditampilkan dengan statusnya.
- Data aktif untuk sorting/searching/file handling masih berupa vector mirror; linked list adalah struktur CRUD dan sumber sinkronisasi.
- M1/M2/S belum dihitung pada tahap ini.
- Tidak ada commit/push.

## 10. Pekerjaan Tahap 11

### 10.1 File yang dibuat

| File | Isi |
|---|---|
| `tools/validate_data.cpp` | Validator C++17: header/jumlah record/ID/status, rentang/enum/metadata, distribusi/edge/tie, statistik deskriptif, outlier IQR, normalisasi utility, korelasi, rata-rata lokasi, dan jumlah bobot baseline. |
| `docs/validation_report.md` | Laporan hasil aktual, statistik, korelasi, outlier, batas, dan rencana sensitivitas yang belum dijalankan. |
| `logs/stage11_build.log` | Clean build validator dan app tanpa diagnostic. |
| `logs/stage11_validation.log` | Output lengkap 49 pemeriksaan, statistik, dan SHA-256 dataset. |
| `logs/stage11_negative_tests.log` | Fixture 29 record, ID duplikat, dan nilai di luar rentang; ketiganya ditolak. |
| `logs/stage11_regression_sanitizer.log` | ASan+UBSan validator dan regresi Tahap 04/05/09/10. |
| `logs/stage11_audit.log` | Audit larangan STL, sorting manual, penjumlahan A+B, dan file Python. |

### 10.2 Hasil aktual

- **Validator**: 49 pemeriksaan **PASS**, 0 **FAIL**, 5 **NOT RUN**; exit 0; keseluruhan `PASS (PARTIAL)`.
- **Dataset**: 30 record, seluruhnya `VALID`, ID unik/berurutan, header 9 kolom, metadata `SYNTHETIC`/seed 42; SHA-256 `3c6d0d6ad473d5439a6fd866034565007dfbbf358ba80bef6beebbdc1aa17e28`.
- **Distribusi**: lokasi 10 Jalan/8 Industri/8 Permukiman/4 Taman; risiko 1/4/12/10/3.
- **Edge/tie**: `K14-004`, `K14-011`, dan pasangan `K14-001`/`K14-005` sesuai data dictionary.
- **Statistik**: semua field finite; mean/median/Q1/Q3/stddev dan 5 outlier IQR dilaporkan di `docs/validation_report.md`.
- **Korelasi**: A–B `0.929277`; risiko–A `0.959739`; risiko–rentan `0.959122`; hubungan positif kuat sesuai karakteristik sintetis.
- **Normalisasi**: utility 0/50/100; `max == min` menghasilkan 50 tanpa pembagian nol; A/B dinormalisasi terpisah; tidak ada penjumlahan mentah A+B.
- **Negative test**: fixture 29 record, ID duplikat, dan `konsentrasi_A=600` masing-masing menghasilkan exit 1 dengan pemeriksaan spesifik `FAIL`.
- **ASan+UBSan**: validator bersih, tanpa temuan.
- **Regresi**: Tahap 04 99 PASS, Tahap 05 39 PASS, Tahap 09 48 PASS, Tahap 10 69 PASS.
- **Audit**: tidak ditemukan `std::sort`, `std::find`, `std::list`, `std::stack`, file Python, atau penjumlahan mentah A+B pada source/tools/tests.
- **`NOT RUN`**: konsistensi turunan M1/M2/S, ringkasan M1, ringkasan M2, ringkasan S, dan WHAT-IF sensitivitas. Penyebab: Tahap 06–08 belum ada; tidak ada skor yang dikarang.

### 10.3 Perintah yang dijalankan

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/dataset_loader.cpp tools/validate_data.cpp -o validate_data
./validate_data
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/dataset_loader.cpp tools/validate_data.cpp -o /tmp/opencode/validate_data_san
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/validate_data_san
./stage04_tests && ./stage05_tests && ./stage09_tests && ./stage10_tests
```

### 10.4 Catatan dan batasan

- Sensitivitas bobot belum dijalankan karena skor M1/M2/S belum tersedia; rencana skenario hanya ada di `docs/validation_report.md` dan bukan hasil.
- Outlier IQR berasal dari record edge yang disengaja, bukan kesalahan data; tidak ada record yang dihapus.
- Korelasi dan perbedaan lokasi adalah karakteristik dataset sintetis, bukan bukti empiris/kausal.
- Batas numerik final (A-02) dan cakupan min–maks (A-03) masih menunggu keputusan sebelum Tahap 06.
- Tidak ada commit/push.

## 11. Masalah tersisa dan keputusan yang menunggu

| No | Masalah/keputusan | Status | Dampak |
|---:|---|---|---|
| 1 | Workbook data dictionary dan dokumen pembagian kelompok tidak ada di workspace. | Terbuka | Definisi memakai Prompt 01; belum ada sumber dosen tambahan untuk dicocokkan. |
| 2 | Batas numerik field masih sementara (asumsi A-02). | Terbuka; generator memakai batas sementara | Batas final perlu dibekukan sebelum perhitungan M1/M2. |
| 3 | Cakupan min–maks saat ada record invalid (asumsi A-03). | Menunggu konfirmasi | Ditetapkan hanya record `VALID`; perlu persetujuan sebelum Tahap 06. |
| 4 | Renderer Mermaid belum dijalankan. | `NOT RUN` | Flowchart diperiksa statis; render visual memerlukan alat tambahan atau pemeriksaan manual. |
| 5 | Kebutuhan pointer, linked list, dan CRUD. | **Selesai** | Linked list/CRUD tersedia dan disinkronkan dengan data aktif; lihat `docs/pointer_linked_list.md`. |
| 6 | Ranking Tahap 05 memakai prioritas sementara. | Terbuka | M1/M2 sudah lolos unit test, tetapi `S` belum terintegrasi; Tahap 08 harus mengisi skor akhir di app/menu; tie-break tetap skor → ID sesuai `PROJECT_SPEC.md`. |
| 7 | Persetujuan publikasi repository/pages belum ada. | `PUBLISH_BLOCKED` | Tidak ada commit/push/publikasi. |
| 8 | Tahap 09 belum terintegrasi dengan skor M1/M2/S. | Terbuka | File I/O memakai vector mirror yang disinkronkan dengan linked list; integrasi skor menunggu Tahap 06–08. |
| 9 | Undo Tahap 09 baru bermakna untuk muat dan CRUD. | Diterima sementara | Undo kini mencakup tambah/ubah/hapus/kosongkan linked list dan muat CSV; perhitungan skor belum ada. |
| 10 | 5 test case Tahap 10 berstatus `NOT RUN`. | Terbuka sebagian | M1/M2 sudah diuji terpisah; `S`, `max == min` pada produksi, ranking final, dan parity skor masih menunggu Tahap 08. |
| 11 | `TEST_PARITY.md` belum dibuat. | **Selesai parsial** | `TEST_PARITY.md` tersedia; 15 vektor subset web-vs-C++ PASS; parity skor M1/M2/S `NOT RUN`. |
| 12 | Sensitivitas bobot dan konsistensi turunan M1/M2/S belum dijalankan. | `NOT RUN` | Validator dan statistik Tahap 11 PASS parsial; analisis WHAT-IF harus dijalankan setelah Tahap 08. |
| 13 | `S`/ranking final belum terintegrasi ke app/menu dan web. | Terbuka | Diperlukan Tahap 08 sebelum proyek dinyatakan final. |
| 14 | GitHub Pages belum aktif/URL belum terverifikasi. | `PUBLISH_BLOCKED` | Perlu persetujuan eksplisit, audit secret ulang, commit/push, deploy, dan uji tanpa login. |

## 12. Pekerjaan Tahap 12

### 12.1 File yang dibuat/diubah

| File | Isi |
|---|---|
| `README.md` | Status aktual, tujuan, fitur, kebutuhan C++17, build/run Codespaces, struktur folder, dataset, demo web, test, troubleshooting, publikasi. Status M1/M2 diperbaiki menjadi unit test PASS tetapi belum integrasi menu. |
| `docs/technical_report.md` | Laporan teknis: masalah, kebutuhan, desain IPO/flowchart, struktur data, formula, generator, enam materi, implementasi, pengujian, validasi, keterbatasan. Status M1/M2/S disesuaikan dengan bukti. |
| `docs/demo_guide.md` | Panduan demo 8–12 menit yang jujur: build, load 30 data, CRUD, searching, sorting prioritas, pointer/linked list, stack/call stack, save/load, demo web, batas `S`. |
| `docs/rps_mapping.md` | Pemetaan enam materi RPS ke file/fungsi/bukti dan audit larangan STL. |
| `TEST_PARITY.md` | 15 test vector subset C++17 vs web/JS (PASS) dan 5 item skor/ranking final `NOT RUN`. |
| `docs/index.html`, `docs/style.css`, `docs/app.js`, `docs/dataset_synthetic.csv` | Salinan demo statis untuk skema GitHub Pages `/docs`. |
| `logs/stage12_build_test.log` | Build app + test + validator aktual. |
| `logs/stage12_parity_cpp.log`, `logs/stage12_parity_js.log`, `logs/stage12_parity_cpp_harness.log`, `logs/stage12_parity_js_harness.log` | Output parity subset C++17 dan JS. |
| `logs/stage12_audit_stl.log` | Audit `std::sort`/`std::find`/`std::list`/`std::stack`: 0 temuan. |
| `logs/stage12_secret_scan.log` | Audit secret: 0 temuan pola token/API key/private key. |
| `logs/stage12_web_http.log` | Uji HTTP statis lokal: index/app/css/csv status 200. |

### 12.2 Perintah dan hasil aktual

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  src/call_trace.cpp src/candidate_list.cpp src/dataset_loader.cpp \
  src/file_io.cpp src/history_stack.cpp src/ranking.cpp src/search.cpp \
  src/stage05.cpp src/main.cpp -o app
./stage04_tests && ./stage05_tests && ./stage09_tests && ./stage10_tests
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/dataset_loader.cpp tools/validate_data.cpp -o validate_data
./validate_data
node tests/stage12_parity.js (dijalankan sebagai harness inline Node terhadap `web/app.js`; output disimpan di `logs/stage12_parity_js.log`)
python3 -m http.server 8013 --directory web
curl http://127.0.0.1:8013/index.html ; curl .../app.js ; curl .../style.css ; curl .../dataset_synthetic.csv
git remote -v
gh auth status
```

Catatan: `node tests/stage12_parity.js`, `logs/stage12_sanitizer.log`, `logs/stage12_app_smoke.log`, dan `logs/stage12_parity.log` yang disebut di dokumen lama adalah rencana/nama lama; bukti aktual Tahap 12 adalah file log yang tercantum di 12.1. `gh auth status` hanya dicek untuk mengetahui akun; token tidak dicatat/ditampilkan.

Hasil:

- Build app C++17: **PASS**, exit 0, tanpa diagnostic.
- Test Tahap 04/05/09/10: **PASS** — 99, 39, 48, dan 69 pemeriksaan, 0 gagal.
- Unit test M1/M2 Tahap 06/07: **PASS** — 64 dan 57 pemeriksaan, 0 gagal (log tahap 06/07).
- Validator: **PASS (partial)** — 49 PASS, 0 FAIL, 5 `NOT RUN`.
- Parity subset: **PASS** — 15/15 vektor sama; C++ dan JS setuju untuk load 30/30 VALID, ID ditemukan 11 perbandingan, ID tidak ada 30, lokasi industri 8/30, rank1 `K14-011`, rank terakhir `K14-004`, tie `K14-001` posisi 14 sebelum `K14-005` posisi 17, dan status validasi negatif.
- Parity skor M1/M2/S + ranking final: **NOT RUN** karena integrasi/menu Tahap 08 belum ada.
- Audit STL: **PASS** — 0 pola `std::sort`, `std::find`, `std::list`, `std::stack` pada source.
- Audit secret: **PASS** — 0 temuan pola kredensial.
- Audit free-tier: **PASS** — standard library dan file statis; tidak ada dependency berbayar/layanan eksternal runtime.
- HTTP statis lokal: **PASS** — index.html, app.js, style.css, dataset_synthetic.csv HTTP 200.
- Rendering visual browser: **NOT RUN** (tidak ada uji browser otomatis).
- GitHub Pages deploy/URL: **NOT RUN / NOT VERIFIED**; tidak ada persetujuan publikasi eksplisit, tidak ada commit/push, tidak ada URL dikarang.
- Keseluruhan Tahap 12: **SELESAI PARSIAL** (dokumentasi/demo/audit selesai; publish dan parity skor menunggu Tahap 08/persetujuan).

### 12.3 Status publikasi/autentikasi

- Remote: repository kelompok `Rafael-Deviano-Alfanoa` (dicek dengan `git remote -v`).
- `gh auth status`: akun GitHub terautentikasi; token tidak dicatat atau ditampilkan.
- Persetujuan eksplisit publikasi: **belum ada**.
- Commit/push/aktivasi Pages: **tidak dilakukan**.
- Status: `PUBLISH_BLOCKED`; `WEB_DEMO_URL.txt` tetap `NOT VERIFIED`.

## 13. Aturan kelanjutan

- Jangan lanjut ke tahap berikutnya sebelum pengguna memeriksa laporan Tahap 11.
- Tahap 08 masih terbuka; M1/M2 sudah teruji terpisah, tetapi `S`, ranking final, integrasi menu, dan sensitivitas belum.
- Test case `NOT RUN` harus dijalankan setelah dependensinya tersedia; jangan mengubahnya menjadi PASS tanpa bukti.
- Setiap tahap berikutnya harus memperbarui file ini dengan status `PASS`/`FAIL`/`NOT RUN` dan log aktual.
- Jika Big Pickle/kuota gratis bermasalah: FULL STOP, simpan progres, perbarui file ini dengan alasan berhenti, dan tunggu keputusan pengguna.
