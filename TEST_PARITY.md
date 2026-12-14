# TEST_PARITY — K14 (Web vs C++17)

> Tujuan: membuktikan parity logika antara demo web (`web/app.js`) dan implementasi C++17 untuk subset fitur yang **sudah ada**.
> Batas penting: modul M1/M2/S belum diimplementasikan di C++17, sehingga **parity skor M1/M2/S/ranking final = NOT RUN**. Dokumen ini tidak mengklaim parity penuh.

## Lingkungan uji aktual

- Tanggal (UTC): 2026-12-14
- C++: `g++` C++17 (`-Wall -Wextra -pedantic`), build PASS
- JS: Node.js (untuk harness parity), file diuji `web/app.js` + `data/dataset_synthetic.csv`
- Dataset: `data/dataset_synthetic.csv` (SHA-256 sama dengan web copy)
- Log: `logs/stage12_parity.log` (harness resmi C++ vs JS, diff kosong), `logs/stage12_parity_cpp.log`, `logs/stage12_parity_js.log`

## Vektor yang sama (C++17 vs Web/JS)

| # | Vektor input | Expected | C++17 actual | Web/JS actual | Status |
|---:|---|---|---|---|---|
| 1 | Muat `data/dataset_synthetic.csv` | 30 record, semua VALID | load_ok=true, count=30, valid=30, incomplete=0, invalid=0 | load_ok=true, count=30, valid=30, incomplete=0, invalid=0 | **PASS** |
| 2 | Cari ID `K14-011` | ditemukan, 11 perbandingan | found=true, comparisons=11 | found=true, comparisons=11 | **PASS** |
| 3 | Cari ID `K14-999` | tidak ditemukan, 30 perbandingan | found=false, comparisons=30 | found=false, comparisons=30 | **PASS** |
| 4 | Cari lokasi `industri` (case-insensitive) | 8 kecocokan, 30 perbandingan | matches=8, comparisons=30 | matches=8, comparisons=30 | **PASS** |
| 5 | Ranking prioritas sementara (Selection Sort) | 30 record VALID masuk ranking; rank1 `K14-011` skor 100.00; rank terakhir `K14-004` skor 0.00 | rank1=K14-011 100.00, rank_last=K14-004 0.00, count=30 | rank1=K14-011 100.00, rank_last=K14-004 0.00, count=30 | **PASS** |
| 6 | Tie-break `K14-001` vs `K14-005` (skor sama) | ID ascending: `K14-001` sebelum `K14-005` | pos_K14-001=14, pos_K14-005=17 | pos_K14-001=14, pos_K14-005=17 | **PASS** |
| 7 | Validasi field kosong (durasi kosong) | `DATA_INCOMPLETE` (bukan 0) | Loader/validator: DATA_INCOMPLETE untuk field kosong (lihat TP-14/validator) | classifyRaw -> DATA_INCOMPLETE, alasan "durasi kosong" | **PASS** |
| 8 | Validasi nilai di luar rentang (A=600) | `INVALID` | Validator negative test: A=600 ditolak | classifyRaw -> INVALID, alasan rentang A | **PASS** |
| 9 | Validasi ID duplikat (`K14-001`) | `INVALID` | Validator negative test: duplikat ditolak | classifyRaw dengan duplicateIds -> INVALID "ID duplikat" | **PASS** |
| 10 | Validasi enum lokasi tidak dikenal (`Luar`) | `INVALID` | Loader/validator menolak enum tidak dikenal (TP-16) | classifyRaw -> INVALID "lokasi tidak dikenal" | **PASS** |
| 11 | Validasi numerik tidak valid (`abc` pada A) | `INVALID` | TP-16 PASS | classifyRaw -> INVALID | **PASS** |
| 12 | Metadata bukan SYNTHETIC | `INVALID` | Dataset loader/validator menegakkan metadata | parseDataset/classifyRaw menolak metadata | **PASS** |
| 13 | Seed bukan 42 | `INVALID` | Dataset loader/validator menegakkan seed | parseDataset menolak seed | **PASS** |
| 14 | Record lengkap valid (K14-031 contoh) | `VALID` | Aturan data sama dengan loader (rentang/enum) | classifyRaw -> VALID | **PASS** |
| 15 | Perbandingan lokasi case-insensitive (`TAMAN`/`industri`) | cocok tanpa peka huruf besar/kecil | linearSearchByLocation normalisasi case-insensitive (TP-23) | linearSearchByLocation normalisasi case-insensitive | **PASS** |

**Ringkasan subset ini: 15/15 PASS, 0 FAIL, 0 NOT RUN (untuk fitur subset).** Harness resmi `tests/stage12_parity_tests.cpp` vs `tests/stage12_parity.js` juga menghasilkan output identik dengan `diff_exit=0` pada 2026-12-14 (`logs/stage12_parity.log` dan verifikasi ulang lokal).

## NOT RUN (belum bisa diuji parity)

| Item | Alasan | Status |
|---|---|---|
| Skor indikator M1 (A/B/lokasi, normalisasi terpisah, max==min=50) | Modul M1 belum diimplementasikan di C++17 (Tahap 06) | **NOT RUN** |
| Indeks paparan gabungan dan M2 | Modul M2 belum diimplementasikan di C++17 (Tahap 07) | **NOT RUN** |
| Skor akhir `S = 0.50M1 + 0.50M2` | Integrasi belum ada (Tahap 08) | **NOT RUN** |
| Ranking final berbasis `S` | Bergantung M1/M2/S | **NOT RUN** |
| Parity tampilan 2 desimal skor M1/M2/S | Bergantung M1/M2/S | **NOT RUN** |

## Kesimpulan jujur

- Parity **lulus untuk subset** yang diimplementasikan: load dataset, status validasi, pencarian ID/lokasi, sorting prioritas sementara, tie-break ID.
- Parity **belum lulus/belum diuji** untuk skor M1/M2/S dan ranking final karena fitur C++17-nya belum ada.
- Demo web tidak menjalankan binary C++; ini parity logika JS terhadap perilaku C++ yang ada.
