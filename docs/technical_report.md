# Laporan Teknis — K14 Pemantauan Polusi Udara dan Analisis Risiko

> Status Tahap 12: **SEBAGIAN / PUBLISH_BLOCKED**. Dokumentasi, audit, build/test, dan demo web statis sudah dibuat. Modul M1/M2 lolos unit test terpisah, tetapi belum terintegrasi ke menu/aplikasi; ranking final, parity skor web-vs-C++, dan deployment GitHub Pages belum selesai.
> Semua data dan kategori adalah simulasi UAS, bukan data sensor, diagnosis, kebijakan resmi, atau bukti empiris.

## 1. Masalah dan kebutuhan

### 1.1 Masalah

Pemantauan polusi udara membutuhkan cara yang konsisten untuk:

1. Menyimpan dan memvalidasi data pengukuran sintetis.
2. Memisahkan record `VALID`, `DATA_INCOMPLETE`, dan `INVALID`.
3. Menghitung indikator M1 dan M2 secara transparan.
4. Menggabungkan skor menjadi `S = 0.50M1 + 0.50M2`.
5. Menyusun ranking hanya dari record `VALID`.
6. Menyediakan pencarian, CRUD, riwayat, dan penyimpanan data yang dapat diaudit.
7. Mendemonstrasikan enam materi algoritma RPS: Sorting, Searching, Pointer, Linked List, Stack LIFO, dan Call Stack.

### 1.2 Kebutuhan utama

| Kode | Kebutuhan | Status implementasi |
|---|---|---|
| FR-01 | Menu console C++17 | **PASS** |
| FR-02 | Dataset 30 record seed 42 | **PASS** |
| FR-03 | Validasi status record | **PASS** |
| FR-04 | Perhitungan M1 | **PASS pada unit test modul (`tests/stage06_tests.cpp` 64/64); belum terintegrasi menu** |
| FR-05 | Perhitungan M2 | **PASS pada unit test modul (`tests/stage07_tests.cpp` 57/57); belum terintegrasi menu** |
| FR-06 | Skor akhir `S` | **NOT RUN** pada aplikasi/menu (integrasi Tahap 08 belum ada) |
| FR-07 | Sorting manual dan ranking | **PASS untuk prioritas sementara; ranking final `S` NOT RUN** |
| FR-08 | Searching manual | **PASS** |
| FR-09 | Linked list dan CRUD | **PASS** |
| FR-10 | Stack LIFO dan riwayat | **PASS** |
| FR-11 | File handling CSV | **PASS** |
| FR-12 | Call Stack | **PASS** |
| FR-13 | Presisi internal dan tampilan 2 desimal | **PASS pada fitur yang ada** |
| FR-14 | Alasan record dikecualikan | **PASS** |
| FR-15 | Determinisme seed | **PASS** |

## 2. Desain IPO dan flowchart

Dokumen lengkap: `docs/design.md`.

### 2.1 IPO keseluruhan

| Tahap | Uraian |
|---|---|
| Input | Perintah menu; dataset CSV; kata kunci pencarian; data CRUD; path simpan/muat. |
| Proses | Parse CSV → validasi status → tampilkan/pencarian/CRUD → ranking prioritas sementara → riwayat Stack → simpan/muat → jejak Call Stack. |
| Output | Tabel record, status dan alasan, hasil pencarian, ranking prioritas, riwayat, file CSV, jejak fungsi. |

### 2.2 IPO M1 dan M2 (modul teruji terpisah; belum terintegrasi menu)

```text
M1 = 0.50 × S_A + 0.30 × S_B + 0.20 × S_lokasi

I_paparan = 0.50 × ((S_A + S_B) / 2) + 0.50 × S_durasi
M2 = 0.40 × I_paparan + 0.35 × S_risiko + 0.25 × S_rentan

S = 0.50 × M1 + 0.50 × M2
```

`S_A`, `S_B`, `S_durasi`, dan `S_rentan` memakai normalisasi URGENCY 0–100. A dan B dinormalisasi terpisah karena satuannya berbeda; keduanya tidak dijumlahkan mentah. `S_lokasi` dan `S_risiko` memakai rubrik kategori. Jika `max == min`, skor indikator ditetapkan 50 dan alasannya dijelaskan.

Flowchart Mermaid tersedia di `docs/design.md` bagian 16: alur utama, input/validasi, perhitungan skor, sorting/ranking, searching, dan simpan/muat. Renderer Mermaid tidak dijalankan; pemeriksaan flowchart bersifat statis (`NOT RUN` untuk render visual).

## 3. Struktur data

| Struktur | Lokasi | Peran |
|---|---|---|
| `Record` dan `RecordStatus` | `src/record.h` | Model record dan status. |
| `Candidate` | `src/candidate_list.h` | Salinan record untuk linked list/CRUD. |
| `Node { Candidate data; Node* next; }` | `src/candidate_list.h` | Node singly linked list manual. |
| `CandidateList` | `src/candidate_list.h`, `.cpp` | `head_`, `tail_`, insert, update, remove, traverse, copy/move, dealokasi. |
| `HistoryEntry` dan `HistoryStack` | `src/history_stack.h`, `.cpp` | Stack array tetap kapasitas 100 untuk riwayat/undo. |
| `TraceEntry`, `CallTrace`, `TraceScope` | `src/call_trace.h`, `.cpp` | Log kedalaman pemanggilan fungsi nyata. |
| `RankingEntry` | `src/ranking.h` | Record dan `priorityScore` untuk Selection Sort. |
| `SearchResult`, `LocationSearchResult` | `src/search.h` | Hasil Linear Search ID/lokasi. |

Linked list memakai alokasi `new Node` dan dealokasi bertahap; destructor, `clear`, copy assignment, dan move diuji dengan sanitizer. `HistoryStack` bukan pengganti Call Stack.

## 4. Formula dan aturan skor

| Komponen | Bobot | Rubrik/metode | Status |
|---|---:|---|---|
| M1 — Konsentrasi A | 50% | Normalisasi URGENCY terpisah | **PASS (unit test)** |
| M1 — Konsentrasi B | 30% | Normalisasi URGENCY terpisah | **PASS (unit test)** |
| M1 — Lokasi | 20% | Jalan 75; Industri 100; Permukiman 60; Taman 25 | **PASS (unit test)** |
| M2 — Indeks paparan | 40% | 0.5 rata-rata skor A/B + 0.5 skor durasi | **PASS (unit test)** |
| M2 — Kategori risiko | 35% | 0/25/50/75/100 | **PASS (unit test)** |
| M2 — Kelompok rentan | 25% | Normalisasi URGENCY | **PASS (unit test)** |
| Skor akhir | — | `S = 0.50M1 + 0.50M2` | **NOT RUN** pada app/menu |

Jumlah bobot M1 = 100%, M2 = 100%, dan bobot akhir = 100%. Batas numerik masih asumsi desain sementara (A-02); cakupan normalisasi hanya record `VALID` masih menunggu konfirmasi (A-03).

Modul M1 dan M2 tersedia sebagai source/unit test terpisah (`src/m1.*`, `src/m2.*`, `tests/stage06_tests.cpp`, `tests/stage07_tests.cpp`) dengan 64 dan 57 pemeriksaan PASS. Namun menu/aplikasi utama saat ini masih hanya memiliki prioritas sementara Tahap 05: nilai ordinal kategori risiko (0/25/50/75/100) dan tie-break ID menaik. Nilai prioritas ini **bukan** M1, M2, atau `S`.

## 5. Generator data

- File: `tools/generate_data.cpp`.
- Jumlah: tepat 30 record.
- Seed default: 42; argumen `generate_data [seed] [output]`.
- Semua record memakai `data_origin=SYNTHETIC`.
- Distribusi lokasi: 10 Jalan, 8 Industri, 8 Permukiman, 4 Taman.
- Distribusi risiko: 1 Sangat Rendah, 4 Rendah, 12 Sedang, 10 Tinggi, 3 Sangat Tinggi.
- Edge bawah: `K14-004` (Taman; A 8.40; B 4.75; durasi 0.60; rentan 8; Sangat Rendah).
- Edge atas: `K14-011` (Industri; A 496.80; B 298.20; durasi 23.90; rentan 992; Sangat Tinggi).
- Pasangan tie: `K14-001` dan `K14-005` memiliki input skor identik.
- Reproduksibilitas: generate ulang seed 42 menghasilkan SHA-256 yang sama, `3c6d0d6ad473d5439a6fd866034565007dfbbf358ba80bef6beebbdc1aa17e28`.

Detail pembangkitan, korelasi, dan statistik ada di `docs/data_dictionary.md` dan `docs/validation_report.md`.

## 6. Implementasi modul

| Modul | File | Isi |
|---|---|---|
| Loader dan validasi | `src/dataset_loader.*`, `src/data_rules.h`, `src/record.h` | Parse CSV, header, enum, rentang, status, alasan, ID duplikat. |
| Linked list/CRUD | `src/candidate_list.*` | Pointer, `head_`, `tail_`, insert/update/remove/traverse, copy/move, dealokasi. |
| Sorting | `src/ranking.*` | Selection Sort manual dan tie-break ID. |
| Searching | `src/search.*` | Linear Search ID dan lokasi, case-insensitive untuk lokasi. |
| Prioritas sementara | `src/stage05.*` | Ranking rubrik risiko; secara eksplisit bukan M1/M2/S. |
| Call Stack | `src/call_trace.*` | `TraceScope` mencatat masuk/keluar dan kedalaman. |
| Stack/riwayat | `src/history_stack.*`, `src/main.cpp` | Push/pop/peek, riwayat LIFO, undo snapshot. |
| File handling | `src/file_io.*`, `src/csv_utils.h` | CSV escaping, simpan, muat transaksional. |
| Menu/controller | `src/main.cpp` | Menu 0–10, CRUD, pencarian, riwayat, pointer map, smoke flow. |
| Validator | `tools/validate_data.cpp` | Struktur, status, statistik, outlier, normalisasi, korelasi, bobot. |
| Demo web | `web/index.html`, `style.css`, `app.js` | Dataset, validasi, pencarian, sorting prioritas; skor belum ada. |

## 7. Enam materi RPS

Pemetaan rinci dan bukti: `docs/rps_mapping.md`.

| Materi | Implementasi | Bukti |
|---|---|---|
| Sorting manual | `selectionSortRanking` di `src/ranking.cpp` | Test batas, 30 record, duplikat skor; audit tanpa `std::sort`. |
| Searching manual | `linearSearchById`, `linearSearchByLocation` di `src/search.cpp` | Perbandingan ke-11 untuk `K14-011`, 30 untuk tidak ditemukan; audit tanpa `std::find`. |
| Pointer | `Node* next`, `head_`, `tail_`, traversal, pointer map | Test linked list 99 PASS; ASan tanpa temuan; menu 10 opsi 8. |
| Linked List manual | `src/candidate_list.*` | Insert awal/tengah/akhir, update, remove, clear, copy/move; 99 PASS. |
| Stack LIFO manual | `src/history_stack.*` | Push/peek/pop, overflow/underflow, undo; 48 PASS. |
| Call Stack | `src/call_trace.*`, rantai `showRanking → buildRanking → calculateScores → calculateStage05Priority` | Jejak 8 entri, depth 0/1/2/3; test TP-25. |

## 8. Pengujian aktual

Log utama: `logs/stage12_build_test.log`, `logs/stage12_sanitizer.log`, `logs/stage12_app_smoke.log`, `logs/stage12_parity.log`.

| Build/test | Hasil |
|---|---|
| Build app C++17 `-Wall -Wextra -pedantic` | **PASS**, exit 0, stderr 0 |
| Build stage04/05/09/10/parity/generator/validator | **PASS**, exit 0, tanpa warning |
| Harness Tahap 04 | **99 PASS, 0 FAIL** |
| Harness Tahap 05 | **39 PASS, 0 FAIL** |
| Harness Tahap 06 (M1) | **64 PASS, 0 FAIL** |
| Harness Tahap 07 (M2) | **57 PASS, 0 FAIL** |
| Harness Tahap 09 | **48 PASS, 0 FAIL** |
| Harness Tahap 10 | **69 PASS, 0 FAIL** |
| Test plan Tahap 10 | **35 PASS, 5 NOT RUN, 0 FAIL** |
| Validator Tahap 11 | **49 PASS, 0 FAIL, 5 NOT RUN** |
| Parity subset web-vs-C++ | **15 vektor sama, diff 0** |
| ASan+UBSan app/parity | **PASS**, tanpa temuan |
| Smoke menu 1–9 | **PASS**, exit 0; simpan/muat 30 record; undo berjalan |
| Reproduksibilitas generator | **PASS**; dua hash identik |
| Audit STL terlarang | **PASS**; tidak ada `std::sort`, `std::find`, `std::list`, `std::stack` |
| Audit secret | **PASS**; tidak ada pola kredensial |
| Audit free-tier | **PASS**; hanya standard library, tanpa dependency/layanan berbayar |
| HTTP serve demo statis | **PASS**; index/style/app/dataset dapat diambil |
| Rendering browser visual | **NOT RUN**; tidak ada uji browser otomatis |
| Skor akhir `S` dan parity skor M1/M2/S | **NOT RUN**; belum terintegrasi di app/menu dan demo web |

`NOT RUN` bukan klaim lulus. TP-33/34/35/36/37 Tahap 10 tetap `NOT RUN`; TP-37 parity skor juga belum terpenuhi.

## 9. Validasi data

Ringkasan `docs/validation_report.md`:

- 30 record, seluruhnya `VALID`, ID unik/berurutan.
- Header 9 kolom dan metadata `SYNTHETIC`/seed 42 sesuai.
- Rentang, enum, edge case, dan tie pair sesuai.
- Statistik: A mean 277.7353; B mean 164.4500; durasi mean 12.6183; rentan mean 554.8000; skor risiko ordinal mean 58.3333.
- Korelasi A–B 0.929277; risiko–A 0.959739; risiko–rentan 0.959122.
- Outlier IQR teridentifikasi dan dijelaskan sebagai record edge yang disengaja.
- Normalisasi utility 0/50/100; `max == min` menghasilkan 50 tanpa pembagian nol.
- Negative test validator: 29 record, ID duplikat, dan A=600 ditolak dengan exit 1.

Korelasi dan perbedaan lokasi adalah karakteristik sintetis, bukan bukti empiris atau kausal.

## 10. Demo web dan parity

- Demo: `web/index.html`, `web/style.css`, `web/app.js`, `web/dataset_synthetic.csv`.
- Demo statis; tidak menjalankan binary C++17 dan tidak memiliki backend.
- Fitur: tabel 30 record, status, pencarian ID/lokasi, Selection Sort prioritas, validasi input.
- Skor M1/M2/S **tidak dihitung** di web karena integrasi/ranking final belum ada pada jalur aplikasi.
- `TEST_PARITY.md` mencatat 15 vector subset yang sama (dataset/status/pencarian/sorting prioritas) dengan diff 0; parity skor **NOT RUN**.
- `WEB_DEMO_URL.txt` berisi `NOT VERIFIED`; tidak ada URL palsu.
- Status publikasi: `PUBLISH_BLOCKED`; belum ada persetujuan eksplisit, commit, push, atau aktivasi Pages.

## 11. Keterbatasan

1. `S` belum terintegrasi ke app/menu; ranking final belum ada (M1/M2 hanya unit test terpisah).
2. Demo web belum memenuhi syarat perhitungan skor dan parity skor.
3. Batas numerik final dan cakupan normalisasi masih menunggu keputusan.
4. Dataset hanya satu skenario seed 42 dengan 30 record; tidak untuk generalisasi statistik.
5. Semua data sintetis; tidak ada klaim empiris, fairness, diagnosis, keselamatan, atau standar profesional.
6. Rendering flowchart Mermaid dan rendering visual browser belum dijalankan.
7. GitHub Pages belum aktif/terverifikasi; tidak ada URL demo.

## 12. Rekomendasi

1. Selesaikan Tahap 08 (integrasi `S`/ranking final dari modul M1/M2 yang sudah teruji) sebelum menyatakan proyek final.
2. Bekukan batas numerik dan cakupan normalisasi sebelum integrasi skor.
3. Setelah `S` tersedia di app/menu, tambahkan perhitungan yang sama ke `web/app.js`, perluas `TEST_PARITY.md`, dan jalankan minimal 5 vector skor/ranking.
4. Jalankan render Mermaid dan uji browser visual.
5. Minta persetujuan publikasi eksplisit, audit secret ulang, lalu commit/push dan aktifkan Pages hanya bila aman dan gratis.
6. Isi `WEB_DEMO_URL.txt` hanya setelah URL benar-benar aktif dan diuji tanpa login.

## 13. Bukti dan dokumen terkait

- `PROGRESS.md` — status 12 tahap dan masalah tersisa.
- `docs/design.md` — IPO, pseudocode, flowchart, kompleksitas.
- `docs/data_dictionary.md` — definisi field, generator, statistik.
- `docs/validation_report.md` — hasil validasi Tahap 11.
- `docs/test_plan.md` — 40 test case Tahap 10.
- `docs/rps_mapping.md` — pemetaan enam materi RPS.
- `docs/demo_guide.md` — panduan demo 8–12 menit.
- `TEST_PARITY.md` — hasil parity subset dan batasnya.
- `logs/stage12_*.log` — build, test, sanitizer, smoke, audit, web HTTP, parity.
