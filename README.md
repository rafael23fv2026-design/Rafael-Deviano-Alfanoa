# K14 — Pemantauan Polusi Udara dan Analisis Risiko

Program UAS simulasi kelompok K14. Implementasi utama adalah aplikasi console **C++17**; demo web statis disediakan sebagai antarmuka uji HTML/CSS/JavaScript, bukan pengganti binary C++17.

## Status jujur

| Bagian | Status |
|---|---|
| Build aplikasi C++17 | **PASS** — tanpa warning pada `-Wall -Wextra -pedantic` |
| Dataset sintetis 30 record | **PASS** — seed 42, reproducible, SHA-256 `3c6d0d6a…17e28` |
| Sorting, searching, pointer, linked list, stack, Call Stack | **PASS** — diuji dan diaudit |
| CRUD linked list, riwayat/undo, simpan/muat CSV | **PASS** — diuji dan di-smoke |
| Validasi data dan statistik | **PASS parsial** — 49 pemeriksaan PASS, 0 FAIL, 5 `NOT RUN` |
| Modul M1 dan M2 (unit test terpisah) | **PASS** — 64 dan 57 pemeriksaan; belum terintegrasi ke menu/app utama |
| Skor akhir `S` dan ranking final (app/menu) | **NOT RUN** — integrasi Tahap 08 belum ada |
| Ranking app saat ini | **PASS sebagai prioritas sementara** — rubrik kategori risiko, bukan `S` |
| Demo web statis | **SEBAGIAN** — dataset, validasi, pencarian, sorting prioritas; skor M1/M2/S belum ada |
| Parity web vs C++17 | **PARSIAL** — 15 vector subset PASS; parity skor `NOT RUN` |
| Publikasi GitHub Pages | **PUBLISH_BLOCKED** — belum ada persetujuan eksplisit; tidak ada URL yang dikarang |

Baca `PROGRESS.md` untuk status per tahap dan `TEST_PARITY.md` untuk batas parity.

## Tujuan

Memvalidasi dataset sintetis, menampilkan status data, menyusun prioritas sementara, mencari record, mengelola data dengan linked list manual, serta menyimpan/memuat CSV. Modul M1/M2 sudah diuji terpisah, tetapi integrasi `S = 0.50M1 + 0.50M2` dan ranking final di aplikasi/menu masih **belum tersedia**.

## Fitur yang dapat dicoba

- 30 record sintetis fiktif, tanpa identitas nyata.
- Status `VALID`, `DATA_INCOMPLETE`, dan `INVALID` beserta alasan.
- Tabel record, ranking prioritas sementara, dan demonstrasi Call Stack.
- Pencarian ID/lokasi dengan Linear Search manual.
- CRUD linked list manual: tambah, lihat, cari, ubah, hapus, kosongkan, pointer map.
- Riwayat aktivitas dan undo dengan Stack LIFO manual.
- Simpan/muat CSV transaksional.
- Validator C++17 untuk struktur, status, statistik, outlier, normalisasi, dan korelasi.
- Demo web statis untuk melihat dataset, validasi, pencarian, dan sorting prioritas.

## Belum tersedia

- Integrasi modul M1/M2 dan skor akhir `S` ke menu/aplikasi utama (modul unit test sudah ada).
- Ranking final berdasarkan `S` di aplikasi/menu.
- Perhitungan `max == min` pada jalur produksi terintegrasi (utility validasi sudah diuji).
- Skor M1/M2/S pada demo web dan parity skor web-vs-C++.
- Deploy GitHub Pages dan URL demo yang terverifikasi.

## Kebutuhan

- `g++` dengan dukungan C++17.
- Terminal Linux/Codespaces.
- Browser modern untuk demo web.
- `node` hanya untuk harness parity pengembangan; aplikasi C++ dan demo web tidak membutuhkan Node saat runtime.
- Tidak ada dependency eksternal, layanan berbayar, database, atau jaringan saat runtime.

## Build dan jalankan

Dari root repository:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  src/call_trace.cpp src/candidate_list.cpp src/dataset_loader.cpp \
  src/file_io.cpp src/history_stack.cpp src/ranking.cpp src/search.cpp \
  src/stage05.cpp src/main.cpp -o app
./app
```

Modul M1/M2 tersedia sebagai unit test terpisah (`tests/stage06_tests.cpp`, `tests/stage07_tests.cpp`) tetapi belum terhubung ke menu `app`.

Dataset default: `data/dataset_synthetic.csv`. Jalankan dengan path lain bila diperlukan:

```bash
./app data/dataset_synthetic.csv
```

Menu utama:

```text
1. Tampilkan semua record
2. Urutkan dan tampilkan ranking prioritas sementara (Selection Sort)
3. Cari berdasarkan ID (Linear Search)
4. Cari berdasarkan lokasi (Linear Search)
5. Demonstrasi Call Stack
6. Simpan dataset ke CSV
7. Muat dataset dari CSV (transaksional)
8. Tampilkan riwayat aktivitas (Stack LIFO)
9. Undo aksi terakhir
10. Kelola data (CRUD Linked List manual)
0. Keluar
```

Menu 2 **bukan** ranking final: skor yang ditampilkan adalah rubrik kategori risiko 0/25/50/75/100.

## Build generator dan validator

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data 42 data/dataset_synthetic.csv

g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  src/dataset_loader.cpp tools/validate_data.cpp -o validate_data
./validate_data
```

Buat dataset ke path sementara lebih dahulu bila hanya ingin memeriksa reproduksibilitas:

```bash
./generate_data 42 /tmp/k14_regen.csv
sha256sum data/dataset_synthetic.csv /tmp/k14_regen.csv
```

## Test

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/candidate_list.cpp \
  src/dataset_loader.cpp tests/stage04_tests.cpp -o stage04_tests
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp \
  src/dataset_loader.cpp src/ranking.cpp src/search.cpp src/stage05.cpp \
  tests/stage05_tests.cpp -o stage05_tests
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/dataset_loader.cpp \
  src/file_io.cpp src/history_stack.cpp tests/stage09_tests.cpp -o stage09_tests
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp \
  src/dataset_loader.cpp src/file_io.cpp src/history_stack.cpp \
  src/ranking.cpp src/search.cpp src/stage05.cpp \
  tests/stage10_tests.cpp -o stage10_tests
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/dataset_loader.cpp src/m1.cpp tests/stage06_tests.cpp -o stage06_tests
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/dataset_loader.cpp src/m1.cpp src/m2.cpp tests/stage07_tests.cpp -o stage07_tests

./stage04_tests
./stage05_tests
./stage09_tests
./stage10_tests
./stage06_tests
./stage07_tests
```

Hasil terakhir: 99, 39, 48, 69, 64, dan 57 pemeriksaan PASS pada harness terpisah. Test plan Tahap 10 mencatat 35 PASS, 5 `NOT RUN`, 0 FAIL. Validator Tahap 11 mencatat 49 PASS, 0 FAIL, 5 `NOT RUN`. Lihat `logs/stage12_build_test.log`, `logs/stage06_tests.log`, `logs/stage07_tests.log`, `TEST_PARITY.md`, dan log tahap sebelumnya.

## Dataset

- File utama: `data/dataset_synthetic.csv`.
- 30 record; seluruhnya `VALID` pada dataset default.
- Seed default 42; `SYNTHETIC`.
- Header: `id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed`.
- Salinan untuk demo web: `web/dataset_synthetic.csv` (hash harus sama dengan file utama).
- Semua nilai fiktif; bukan data sensor, pasien, warga, atau pelanggan nyata.
- Batas numerik masih asumsi desain sementara dan bukan ambang keselamatan resmi.

## Struktur folder

```text
src/                 source C++17 aplikasi
tests/               harness C++17 dan harness parity JavaScript
tools/               generator dataset dan validator
data/                dataset sintetis 30 record
docs/                desain, data dictionary, laporan, panduan, mapping RPS, salinan Pages
web/                 demo statis index.html, style.css, app.js, dataset
logs/                bukti build/test/audit
app                  binary hasil build
PROJECT_SPEC.md      spesifikasi proyek
PROGRESS.md          status per tahap dan bukti
TEST_PARITY.md       hasil parity web vs C++17
WEB_DEMO_URL.txt     status URL demo (belum diverifikasi)
```

## Demo web

File: `web/index.html`, `web/style.css`, `web/app.js`, `web/dataset_synthetic.csv`. Salinan untuk skema GitHub Pages `/docs`: `docs/index.html`, `docs/style.css`, `docs/app.js`, `docs/dataset_synthetic.csv`.

Jalankan server HTTP lokal dari root:

```bash
python3 -m http.server 8000 --directory web
```

Buka `http://localhost:8000/`. Membuka `index.html` langsung dengan `file://` dapat gagal karena browser memblokir `fetch` file lokal.

Fitur demo: tabel 30 record, status validasi, pencarian ID/lokasi, Selection Sort prioritas sementara, dan laboratorium validasi input. Demo **tidak** menghitung M1/M2/S dan tidak memiliki backend C++.

## Enam materi RPS

Pemetaan lengkap: `docs/rps_mapping.md`.

| Materi | Bukti utama |
|---|---|
| Sorting manual | `src/ranking.cpp` — Selection Sort |
| Searching manual | `src/search.cpp` — Linear Search |
| Pointer | `src/candidate_list.*` — `Node*`, `head_`, `tail_`, pointer map |
| Linked List manual | `src/candidate_list.*` — insert/update/remove/traverse |
| Stack LIFO manual | `src/history_stack.*` — push/pop/peek, riwayat/undo |
| Call Stack | `src/call_trace.*` dan rantai fungsi di `src/stage05.cpp` |

## Troubleshooting

| Gejala | Tindakan |
|---|---|
| `Tidak dapat membuka file` | Pastikan berada di root repo dan `data/dataset_synthetic.csv` ada. |
| Build gagal | Periksa `g++ --version`; jalankan perintah build lengkap dari README. |
| Dataset tidak 30/ada nilai invalid | Jalankan `./validate_data`; jangan mengedit CSV secara manual tanpa validasi. |
| Muat CSV ditolak | Loader transaksional menolak file rusak/duplikat; data lama dipertahankan. Lihat pesan error. |
| Web kosong | Jalankan server HTTP lokal; jangan buka via `file://`. |
| Web tidak menghitung skor | `S` belum terintegrasi di menu/demo; modul M1/M2 hanya unit test dan parity skor `NOT RUN`. |
| URL demo belum ada | Lihat `WEB_DEMO_URL.txt`; tidak ada deployment yang diklaim. |

## Publikasi

Repository belum dipublikasikan melalui tindakan OpenCode dan GitHub Pages belum diaktifkan. Publikasi memerlukan persetujuan eksplisit pemilik/kelompok serta pemeriksaan secret. Status saat ini: `PUBLISH_BLOCKED`. Jangan mengarang URL.

## Dokumen terkait

- `PROJECT_SPEC.md` — masalah, kebutuhan, formula, batas, acceptance criteria.
- `docs/design.md` — IPO, struktur data, pseudocode, flowchart, kompleksitas.
- `docs/data_dictionary.md` — definisi field, generator, statistik, edge case.
- `docs/technical_report.md` — laporan teknis Tahap 12.
- `docs/demo_guide.md` — panduan demo 8–12 menit.
- `docs/rps_mapping.md` — pemetaan enam materi RPS.
- `docs/validation_report.md` — validasi dan statistik Tahap 11.
- `TEST_PARITY.md` — parity web vs C++17.
- `PROGRESS.md` — status aktual dan masalah tersisa.

> Catatan: seluruh skor, kategori, dan hubungan dalam proyek ini adalah simulasi UAS. Tidak ada klaim validitas empiris, fairness, diagnosis, keselamatan, atau standar profesional.
