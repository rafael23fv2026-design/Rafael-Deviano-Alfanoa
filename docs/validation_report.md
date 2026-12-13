# Laporan Validasi Data, Statistik, dan Sensitivitas — K14

> Status Tahap 11: **PASS untuk validasi dan statistik yang dapat dijalankan; PARTIAL karena 5 item `NOT RUN`**.
> Penyebab: modul M1 (Tahap 06), M2 (Tahap 07), dan skor akhir/ranking final (Tahap 08) belum ada. Tidak ada skor M1/M2/S atau hasil sensitivitas yang dikarang.
> Dataset: `data/dataset_synthetic.csv`, 30 record, seed 42, SHA-256 `3c6d0d6ad473d5439a6fd866034565007dfbbf358ba80bef6beebbdc1aa17e28`.

## 1. Ruang lingkup dan alat

Validator C++17: `tools/validate_data.cpp`.

Perintah:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/dataset_loader.cpp tools/validate_data.cpp -o validate_data
./validate_data
```

Validator memeriksa:

- header dan jumlah kolom;
- tepat 30 record;
- ID tidak kosong, unik, dan berurutan;
- tipe numerik finite dan rentang setiap field;
- enum lokasi dan kategori risiko;
- metadata `SYNTHETIC` dan seed 42;
- status `VALID`/`DATA_INCOMPLETE`/`INVALID` beserta alasan status;
- distribusi lokasi dan risiko;
- edge case bawah/atas dan pasangan tie;
- min/max yang terdokumentasi;
- normalisasi terpisah dan aturan `max == min`;
- outlier dengan pagar IQR Tukey;
- korelasi Pearson dan rata-rata per lokasi;
- jumlah bobot baseline.

Sorting untuk median/kuartil memakai Selection Sort manual. Tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` pada source yang diaudit.

## 2. Hasil validasi

| Pemeriksaan | Hasil |
|---|---|
| Build validator `-Wall -Wextra -pedantic` | **PASS**, exit 0, tanpa diagnostic |
| Jumlah record | **30** |
| Header 9 kolom | **PASS** |
| ID unik dan berurutan `K14-001`–`K14-030` | **PASS** |
| Tipe finite dan rentang | **PASS** |
| Enum lokasi/risiko | **PASS** |
| Metadata `SYNTHETIC`, seed 42 | **PASS** |
| Status seluruh record | **VALID 30**, `DATA_INCOMPLETE` 0, `INVALID` 0 |
| Distribusi lokasi | Jalan 10, Industri 8, Permukiman 8, Taman 4 |
| Distribusi risiko | Sangat Rendah 1, Rendah 4, Sedang 12, Tinggi 10, Sangat Tinggi 3 |
| Edge `K14-004` | **PASS** (Taman; A 8.40; B 4.75; durasi 0.60; rentan 8; Sangat Rendah) |
| Edge `K14-011` | **PASS** (Industri; A 496.80; B 298.20; durasi 23.90; rentan 992; Sangat Tinggi) |
| Tie `K14-001`/`K14-005` | **PASS** (enam field data identik, ID berbeda) |
| Jumlah pemeriksaan | **49 PASS, 0 FAIL, 5 NOT RUN** |

Negative test validator:

| Fixture | Hasil |
|---|---|
| 29 record | **FAIL terdeteksi**: jumlah record dan distribusi tidak sesuai |
| ID duplikat | **FAIL terdeteksi**: ID tidak unik/berurutan dan status tidak seluruhnya VALID |
| `konsentrasi_A=600` | **FAIL terdeteksi**: rentang, status, tie, dan min/max tidak sesuai |

Validator mengembalikan exit 1 pada ketiga fixture tersebut. Fixture sementara dihapus setelah pengujian.

## 3. Statistik deskriptif

n = 30. Median dan kuartil dihitung setelah Selection Sort manual. Outlier memakai pagar `Q1 - 1.5*IQR` dan `Q3 + 1.5*IQR`.

| Field | Min | Max | Mean | Median | Q1 | Q3 | Stddev | Outlier |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `konsentrasi_A` | 8.4000 | 496.8000 | 277.7353 | 273.3500 | 230.5500 | 345.9800 | 96.9522 | 1 |
| `konsentrasi_B` | 4.7500 | 298.2000 | 164.4500 | 165.8350 | 108.5900 | 208.2400 | 64.2877 | 0 |
| `durasi_paparan` | 0.6000 | 23.9000 | 12.6183 | 13.4550 | 9.5900 | 14.6600 | 4.8747 | 2 |
| `kelompok_rentan` | 8.0000 | 992.0000 | 554.8000 | 530.0000 | 462.0000 | 684.0000 | 196.6966 | 1 |
| `skor_risiko` (ordinal 0–100) | 0.0000 | 100.0000 | 58.3333 | 50.0000 | 50.0000 | 75.0000 | 23.5702 | 1 |

Outlier IQR:

- `konsentrasi_A`: `K14-004`
- `konsentrasi_B`: tidak ada
- `durasi_paparan`: `K14-004`, `K14-011`
- `kelompok_rentan`: `K14-004`
- `skor_risiko`: `K14-004`

Outlier tersebut berasal dari record edge yang memang disengaja di generator, bukan bukti data rusak atau kesalahan sensor.

## 4. Hubungan variabel

Korelasi Pearson pada nilai hasil parse:

| Pasangan | Korelasi |
|---|---:|
| A–B | 0.929277 |
| A–durasi | 0.810973 |
| B–durasi | 0.792762 |
| risiko–A | 0.959739 |
| risiko–B | 0.881990 |
| risiko–durasi | 0.830867 |
| risiko–rentan | 0.959122 |

Rata-rata per lokasi:

| Lokasi | n | A | B | Durasi | Rentan | Skor risiko |
|---|---:|---:|---:|---:|---:|---:|
| Jalan | 10 | 291.0970 | 173.1170 | 12.8770 | 561.6000 | 60.0000 |
| Industri | 8 | 360.7525 | 221.5288 | 16.2050 | 733.3750 | 78.1250 |
| Permukiman | 8 | 243.1713 | 140.9463 | 12.1763 | 505.2500 | 53.1250 |
| Taman | 4 | 147.4250 | 75.6325 | 5.6825 | 279.7500 | 25.0000 |

Rata-rata gabungan Jalan/Industri lebih tinggi daripada Permukiman/Taman untuk A, B, durasi, kelompok rentan, dan skor risiko. Semua hubungan ini adalah **karakteristik skenario sintetis**, bukan bukti empiris atau kausal.

## 5. Normalisasi, pembagian nol, outlier, dan satuan

- Normalisasi utility diuji terpisah: minimum menjadi 0, tengah 50, maksimum 100.
- `max == min` menghasilkan 50 dan tidak membagi nol; dataset aktual tidak memiliki field dengan `max == min`.
- Normalisasi A, B, durasi, dan kelompok rentan dilakukan terpisah; nilai hasil berada pada 0–100.
- A dan B memiliki rentang/satuan berbeda (`max A` 496.80, `max B` 298.20). Tidak ada penjumlahan mentah A+B pada validator.
- Korelasi memakai masing-masing skala dan tidak memerlukan penjumlahan mentah.
- Outlier dilaporkan, bukan dihapus otomatis. Dataset utama tetap 30 record.

## 6. Bobot dan sensitivitas

Bobot baseline tidak diubah:

- M1: 50% + 30% + 20% = 100%.
- M2: 40% + 35% + 25% = 100%.
- Akhir: 50% + 50% = 100%.

Status analisis sensitivitas: **NOT RUN**.

Alasannya, skor indikator M1/M2 belum diimplementasikan, sehingga skor modul, skor akhir, dan perubahan ranking tidak dapat dihitung. Menghitung WHAT-IF sekarang akan memerlukan formula pengganti di luar Tahap 06–08; itu tidak dilakukan.

Rencana skenario WHAT-IF setelah M1/M2/S tersedia, tanpa mengubah baseline:

| Skenario | M1 (A/B/lokasi) | M2 (paparan/risiko/rentan) | Akhir (M1/M2) |
|---|---|---|---|
| Baseline | 50/30/20 | 40/35/25 | 50/50 |
| Konsentrasi lebih dominan | 60/25/15 | 40/35/25 | 50/50 |
| Risiko lebih dominan | 50/30/20 | 30/40/30 | 50/50 |
| M1 lebih dominan | 50/30/20 | 40/35/25 | 60/40 |
| M2 lebih dominan | 50/30/20 | 40/35/25 | 40/60 |

Skenario di atas baru berupa rencana. Tidak ada nilai skor atau ranking yang diklaim untuk skenario tersebut.

## 7. Temuan dan rekomendasi

Temuan:

- Dataset default konsisten dengan data dictionary: 30 record, ID unik/berurutan, rentang dan enum valid, metadata benar, seluruhnya `VALID`.
- Distribusi kategori, edge case, dan pasangan tie sesuai rancangan.
- Korelasi positif kuat dan perbedaan rata-rata lokasi sesuai hubungan yang sengaja dibangun generator.
- Outlier IQR dapat dijelaskan oleh record edge yang disengaja.
- Validator menolak fixture dengan jumlah record salah, ID duplikat, dan nilai di luar rentang.

Keterbatasan:

- Hanya satu dataset/skenario seed 42 dengan 30 record; tidak boleh dipakai untuk generalisasi statistik.
- Semua nilai sintetis; bukan data sensor, bukan kategori resmi, bukan diagnosis, dan bukan bukti kausal.
- M1, M2, S, dan sensitivitas bobot belum dapat diverifikasi karena Tahap 06–08 belum ada.
- "Konsistensi turunan" baru mencakup status, distribusi, edge, tie, dan metadata; konsistensi turunan skor M1/M2/S masih `NOT RUN`.

Rekomendasi:

1. Bekukan batas numerik final sebelum Tahap 06 (masalah A-02 masih terbuka).
2. Implementasikan M1/M2/S pada Tahap 06–08, lalu jalankan ulang validator dan lengkapi ringkasan skor.
3. Setelah skor tersedia, jalankan skenario WHAT-IF di atas dan bandingkan skor serta posisi ranking; laporkan stabilitas peringkat, bukan hanya perubahan skor.
4. Jangan mengubah bobot baseline pada data dictionary; seluruh WHAT-IF harus diberi label skenario terpisah.
5. Jangan menafsirkan korelasi, outlier, atau perbedaan lokasi sebagai bukti empiris, kausalitas, fairness, diagnosis, atau standar profesional.

## 8. Bukti

- `logs/stage11_build.log` — clean build validator dan app.
- `logs/stage11_validation.log` — output lengkap 49 pemeriksaan dan statistik.
- `logs/stage11_negative_tests.log` — tiga fixture negatif dan exit code.
- `logs/stage11_regression_sanitizer.log` — ASan+UBSan validator dan regresi Tahap 04/05/09/10.
- `logs/stage11_audit.log` — audit larangan STL, sorting manual, dan penjumlahan A+B.
