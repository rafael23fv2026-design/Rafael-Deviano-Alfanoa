# PROGRESS — K14 Pemantauan Polusi Udara dan Analisis Risiko

> Diperbarui berdasarkan bukti aktual. Tidak ada klaim build/test tanpa log.
> Tahap aktif: **Tahap 05 (selesai, menunggu pemeriksaan pengguna)**. Tahap 04 belum dikerjakan; modul Tahap 05 memakai vector sementara.
> FULL STOP berlaku jika Big Pickle/kuota gratis bermasalah.

## 1. Ringkasan status

| Item | Status | Bukti/catatan |
|---|---|---|
| Tahap 01 — analisis dan spesifikasi | **SELESAI (dokumentasi saja)** | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`, `logs/stage01_checks.log` |
| Tahap 02 — desain IPO/flowchart | **SELESAI (dokumentasi/desain)** | `docs/design.md`, 6 flowchart Mermaid, `logs/stage02_checks.log`; renderer Mermaid `NOT RUN` |
| Tahap 03 — generator 30 data sintetis | **SELESAI** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv`, `docs/data_dictionary.md`, log Tahap 03 |
| Tahap 04 — pointer/linked list/CRUD | **BELUM DIKERJAKAN** | Tidak ada linked list/CRUD; integrasi ditunda. |
| Tahap 05 — sorting/searching/call stack | **SELESAI (modul mandiri)** | `src/`, `tests/stage05_tests.cpp`, `docs/algorithm_notes.md`; 39 test PASS; ranking masih sementara. |
| Aplikasi utama C++17 | **SEBAGIAN (Tahap 05)** | Menu sorting/searching/call stack; CRUD/M1/M2/stack/file belum ada. |
| Build generator C++ | **PASS** | `g++ -std=c++17 -Wall -Wextra -pedantic` exit 0, tanpa diagnostic; lihat `logs/stage03_checks.log` |
| Build aplikasi Tahap 05 | **PASS** | `logs/stage05_build.log`; app dan test exit 0 tanpa diagnostic. |
| Uji fungsional aplikasi | **SEBAGIAN** | Menu Tahap 05 smoke PASS; fitur tahap lain `NOT RUN`. |
| Validasi dataset generator | **PASS** | 30 baris, ID unik, rentang/enum valid, 4 lokasi, 5 kategori risiko, tie pair, reproducible; lihat log. |
| Unit test Tahap 05 | **PASS** | 39 pemeriksaan, 0 gagal; ASan+UBSan PASS; lihat `logs/stage05_tests.log` dan `logs/stage05_sanitize.log`. |
| Publikasi repository/pages | **PUBLISH_BLOCKED** | Belum ada persetujuan eksplisit pengguna; tidak ada push/commit. |

## 2. Status 12 tahap

| No | Tahap | Status | Deliverable/bukti |
|---:|---|---|---|
| 01 | Analisis kebutuhan dan spesifikasi | **Selesai** | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`, log pemeriksaan dokumen. Tidak ada kode fitur. |
| 02 | Desain IPO, pseudocode, flowchart, dan kompleksitas | **Selesai** | `docs/design.md`; 6 flowchart Mermaid; `logs/stage02_checks.log`. Renderer Mermaid `NOT RUN`; tidak ada kode aplikasi. |
| 03 | Generator 30 data sintetis C++17 | **Selesai** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv` (30 baris), `docs/data_dictionary.md`, log build/validasi/reproduksibilitas. |
| 04 | Pointer, Linked List, dan CRUD | Belum dimulai | Tidak ada implementasi; integrasi dengan Tahap 05 masih tertunda. |
| 05 | Sorting, Searching, dan Call Stack | **Selesai (modul mandiri)** | `src/`, `tests/stage05_tests.cpp`, `docs/algorithm_notes.md`; 39 PASS; ranking sementara; linked list belum terintegrasi. |
| 06 | Implementasi formula M1 | Belum dimulai | Menunggu instruksi pengguna. |
| 07 | Implementasi formula M2 | Belum dimulai | Menunggu instruksi pengguna. |
| 08 | Integrasi M1/M2, skor akhir, dan menu | Belum dimulai | Menunggu instruksi pengguna. |
| 09 | Stack, riwayat, dan file handling | Belum dimulai | Menunggu instruksi pengguna. |
| 10 | Pengujian fungsional dan algoritma | Belum dimulai | Menunggu instruksi pengguna. |
| 11 | Validasi data, statistik, dan sensitivitas | Belum dimulai | Menunggu instruksi pengguna. |
| 12 | Dokumentasi, demo, dan audit final | Belum dimulai | Menunggu instruksi pengguna. |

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

## 7. Masalah tersisa dan keputusan yang menunggu

| No | Masalah/keputusan | Status | Dampak |
|---:|---|---|---|
| 1 | Workbook data dictionary dan dokumen pembagian kelompok tidak ada di workspace. | Terbuka | Definisi memakai Prompt 01; belum ada sumber dosen tambahan untuk dicocokkan. |
| 2 | Batas numerik field masih sementara (asumsi A-02). | Terbuka; generator memakai batas sementara | Batas final perlu dibekukan sebelum perhitungan M1/M2. |
| 3 | Cakupan min–maks saat ada record invalid (asumsi A-03). | Menunggu konfirmasi | Ditetapkan hanya record `VALID`; perlu persetujuan sebelum Tahap 06. |
| 4 | Renderer Mermaid belum dijalankan. | `NOT RUN` | Flowchart diperiksa statis; render visual memerlukan alat tambahan atau pemeriksaan manual. |
| 5 | Tahap 04 (pointer, linked list, CRUD) belum dikerjakan. | Terbuka | Tahap 05 memakai vector sementara; integrasi linked list/pointer snapshot belum ada. |
| 6 | Ranking Tahap 05 memakai prioritas sementara. | Terbuka | M1/M2/S final belum dihitung; Tahap 06–08 harus mengisi skor akhir; tie-break tetap skor → ID sesuai `PROJECT_SPEC.md`. |
| 7 | Persetujuan publikasi repository/pages belum ada. | `PUBLISH_BLOCKED` | Tidak ada commit/push/publikasi. |

## 8. Aturan kelanjutan

- Jangan lanjut ke tahap berikutnya sebelum pengguna memeriksa laporan Tahap 05.
- Tahap 04 masih terbuka; jangan menganggap integrasi linked list sudah selesai.
- Setiap tahap berikutnya harus memperbarui file ini dengan status `PASS`/`FAIL`/`NOT RUN` dan log aktual.
- Jika Big Pickle/kuota gratis bermasalah: FULL STOP, simpan progres, perbarui file ini dengan alasan berhenti, dan tunggu keputusan pengguna.
