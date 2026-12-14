# Metode M1 — K14 Pemantauan Polusi Udara dan Analisis Risiko

> Status: hasil Tahap 06. Modul M1 diimplementasikan sebagai fungsi C++17 terpisah; belum diintegrasikan ke menu akhir (Tahap 08).

## 1. Tujuan modul

Modul M1 menghitung skor konsentrasi/lokasi dari record `VALID` pada dataset/skenario yang sama. Record `DATA_INCOMPLETE` dan `INVALID` tidak dinormalisasi, tidak dihitung, dan tidak masuk ranking.

## 2. Indikator, bobot, satuan, arah

| Indikator | Bobot | Satuan | Arah | Sumber nilai |
|---|---:|---|---|---|
| Konsentrasi polutan indeks A | 50% | unit sintetis A (`unit_A`) | URGENCY | `konsentrasi_A` dari record |
| Konsentrasi polutan indeks B | 30% | unit sintetis B (`unit_B`) | URGENCY | `konsentrasi_B` dari record |
| Lokasi pengukuran | 20% | kategori | CATEGORY | `lokasi` dari record |

Total bobot M1 = 50% + 30% + 20% = **100%**.

Bobot tidak diubah dari spesifikasi K14.

## 3. Rumus

### 3.1 Normalisasi numerik

Untuk indikator URGENCY (diperlakukan seperti BENEFIT; nilai lebih besar = prioritas lebih tinggi):

```text
score = 100 * (x - min) / (max - min)
```

Untuk indikator COST (tidak dipakai M1, tetapi fungsi disediakan agar konsisten):

```text
score = 100 * (max - x) / (max - min)
```

Aturan rentang nol:

```text
jika max == min maka score = 50
```

Normalisasi min–maks dilakukan hanya di antara record `VALID` dalam dataset/skenario yang sama. Nilai A dan B dinormalisasi terpisah karena satuannya berbeda; tidak ada penjumlahan mentah A+B.

### 3.2 Rubrik kategori lokasi

| Lokasi | Skor |
|---|---:|
| Jalan | 75 |
| Industri | 100 |
| Permukiman | 60 |
| Taman | 25 |

Kategori lokasi di luar rubrik tidak diberi angka default. Fungsi mengembalikan gagal sehingga record diperlakukan sebagai data bermasalah (bukan skor diam-diam).

### 3.3 Agregasi M1

```text
M1 = 0.50 * S_A + 0.30 * S_B + 0.20 * S_lokasi
```

`S_A`, `S_B`, dan `S_lokasi` disimpan sebagai `double` (presisi internal). Pembulatan hanya dilakukan saat tampilan (2 desimal).

## 4. Contoh perhitungan manual

Contoh dari dataset `data/dataset_synthetic.csv` (seed 42, 30 record VALID).

Bounds dari seluruh record VALID:

- `min(A)=8.40`, `max(A)=496.80`
- `min(B)=4.75`, `max(B)=298.20`

### 4.1 K14-011 (batas atas)

Input: `A=496.80`, `B=298.20`, `lokasi=Industri`.

```text
S_A = 100 * (496.80 - 8.40) / (496.80 - 8.40) = 100.00
S_B = 100 * (298.20 - 4.75) / (298.20 - 4.75) = 100.00
S_lokasi = 100.00
M1 = 0.50*100 + 0.30*100 + 0.20*100 = 100.00
```

### 4.2 K14-004 (batas bawah)

Input: `A=8.40`, `B=4.75`, `lokasi=Taman`.

```text
S_A = 100 * (8.40 - 8.40) / (496.80 - 8.40) = 0.00
S_B = 100 * (4.75 - 4.75) / (298.20 - 4.75) = 0.00
S_lokasi = 25.00
M1 = 0.50*0 + 0.30*0 + 0.20*25 = 5.00
```

### 4.3 K14-001 (nilai tengah contoh)

Input: `A=311.08`, `B=178.65`, `lokasi=Industri`.

```text
S_A = 100 * (311.08 - 8.40) / (496.80 - 8.40) = 61.9672131148
S_B = 100 * (178.65 - 4.75) / (298.20 - 4.75) = 59.2706422018
S_lokasi = 100.00
M1 = 0.50*61.9672131148 + 0.30*59.2706422018 + 0.20*100
   = 30.9836065574 + 17.7811926605 + 20
   = 68.7647992179
```

Tampilan: `M1 = 68.76` (2 desimal), tetapi nilai internal tetap presisi penuh.

## 5. Pengecualian data

- `VALID`: dihitung.
- `DATA_INCOMPLETE`: ditolak oleh `calculateM1` (`ok=false`).
- `INVALID`: ditolak oleh `calculateM1` (`ok=false`).
- Record non-VALID tidak ikut `collectM1Bounds`, sehingga tidak memengaruhi min/max.
- Lokasi tidak dikenal: fungsi rubrik gagal, M1 tidak dihitung.

## 6. Implementasi

| Fungsi | Lokasi | Tanggung jawab |
|---|---|---|
| `normalizeBenefit` | `src/m1.cpp` | Normalisasi BENEFIT; max==min -> 50. |
| `normalizeCost` | `src/m1.cpp` | Normalisasi COST; max==min -> 50. |
| `normalizeUrgency` | `src/m1.cpp` | Alias URGENCY = BENEFIT. |
| `scoreLocationCategory` | `src/m1.cpp` | Rubrik lokasi eksplisit; kategori tak dikenal ditolak. |
| `collectM1Bounds` | `src/m1.cpp` | Min/max A dan B dari record VALID saja. |
| `calculateM1` | `src/m1.cpp` | Hitung skor indikator dan M1 untuk satu record VALID. |

## 7. Bukti uji

Uji otomatis: `tests/stage06_tests.cpp`.

Kasus yang dicakup:

- BENEFIT/COST/URGENCY min, max, tengah.
- `max==min` mengembalikan 50.
- Rubrik lokasi Jalan/Industri/Permukiman/Taman.
- Lokasi tidak dikenal ditolak.
- Perhitungan M1 normal dengan hasil manual.
- Record `INVALID` dan `DATA_INCOMPLETE` tidak dihitung dan tidak memengaruhi bounds.
- Tanpa record VALID, bounds/M1 ditolak.
- Dataset aktual: K14-004 M1 rendah, K14-011 M1 = 100.00, semua 30 record VALID menghasilkan M1 dalam rentang 0–100.

Hasil eksekusi dicatat pada `logs/stage06_build.log` dan `logs/stage06_tests.log`.

## 8. Asumsi dan keterbatasan

- Nilai A/B adalah unit sintetis berbeda, bukan konsentrasi sensor nyata.
- Rubrik lokasi adalah bobot skenario simulasi, bukan standar keselamatan.
- M1 hanya satu komponen; skor akhir proyek adalah `S = 0.50*M1 + 0.50*M2` (M2/Tahap 07 belum diimplementasikan).
- Normalisasi hanya berlaku untuk dataset/skenario yang sama; jangan bandingkan lintas kelompok.
- `calculateM1` saat ini bergantung pada `Record.status` sebagai gerbang; validasi field tetap menjadi tanggung jawab loader/validator data.
