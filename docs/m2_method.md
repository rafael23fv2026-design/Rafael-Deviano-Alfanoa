# Metode M2 — K14 Pemantauan Polusi Udara dan Analisis Risiko

> Status: hasil Tahap 07. Modul M2 diimplementasikan sebagai fungsi C++17 terpisah; belum diintegrasikan ke menu akhir (Tahap 08).

## 1. Tujuan modul

Modul M2 menghitung skor risiko/paparan dari record `VALID` pada dataset/skenario yang sama. Record `DATA_INCOMPLETE` dan `INVALID` tidak dinormalisasi, tidak dihitung, dan tidak masuk ranking.

## 2. Indikator, bobot, satuan, arah

| Indikator | Bobot | Satuan | Arah | Sumber/rumus |
|---|---:|---|---|---|
| Indeks paparan gabungan | 40% | skor 0–100 | URGENCY | Turunan: `0.5*((S_A + S_B)/2) + 0.5*S_durasi` |
| Kategori risiko simulasi | 35% | kategori | URGENCY | Rubrik kategori risiko |
| Kelompok penerima rentan | 25% | jumlah sintetis | URGENCY | `kelompok_rentan` dinormalisasi URGENCY |

Total bobot M2 = 40% + 35% + 25% = **100%**.

Bobot tidak diubah dari spesifikasi K14.

## 3. Rumus

### 3.1 Normalisasi numerik

URGENCY (nilai lebih besar = prioritas lebih tinggi):

```text
score = 100 * (x - min) / (max - min)
jika max == min maka score = 50
```

Normalisasi min–maks dilakukan hanya di antara record `VALID` dalam dataset/skenario yang sama.

### 3.2 Indeks paparan gabungan

Sumber: skor A (`S_A`), skor B (`S_B`), dan skor durasi (`S_durasi`) yang masing-masing dinormalisasi URGENCY terpisah.

```text
S_A = normalizeUrgency(konsentrasi_A, minA, maxA)
S_B = normalizeUrgency(konsentrasi_B, minB, maxB)
S_durasi = normalizeUrgency(durasi_paparan, minDurasi, maxDurasi)
I_paparan = 0.50 * ((S_A + S_B) / 2) + 0.50 * S_durasi
```

Satuan A dan B tetap terpisah saat normalisasi; yang dirata-ratakan adalah skor 0–100, bukan nilai mentah.

### 3.3 Rubrik kategori risiko simulasi

| Kategori | Skor |
|---|---:|
| Sangat Rendah | 0 |
| Rendah | 25 |
| Sedang | 50 |
| Tinggi | 75 |
| Sangat Tinggi | 100 |

Kategori di luar rubrik ditolak (tanpa angka default).

### 3.4 Kelompok penerima rentan

```text
S_rentan = normalizeUrgency(kelompok_rentan, minRentan, maxRentan)
```

`kelompok_rentan` adalah agregat sintetis, bukan data individu nyata.

### 3.5 Agregasi M2

```text
M2 = 0.40 * I_paparan + 0.35 * S_risiko + 0.25 * S_rentan
```

Presisi internal `double`; tampilan 2 desimal.

## 4. Contoh perhitungan manual

Contoh dari dataset `data/dataset_synthetic.csv` (seed 42, 30 record VALID).

Bounds:

- A: min 8.40, max 496.80
- B: min 4.75, max 298.20
- durasi: min 0.60, max 23.90
- rentan: min 8, max 992

### 4.1 K14-011 (batas atas)

Input: A=496.80, B=298.20, durasi=23.90, risiko=Sangat Tinggi, rentan=992.

```text
S_A = 100
S_B = 100
S_durasi = 100
I_paparan = 0.5*((100+100)/2) + 0.5*100 = 100
S_risiko = 100
S_rentan = 100
M2 = 0.40*100 + 0.35*100 + 0.25*100 = 100.00
```

### 4.2 K14-004 (batas bawah)

Input: A=8.40, B=4.75, durasi=0.60, risiko=Sangat Rendah, rentan=8.

```text
S_A = 0
S_B = 0
S_durasi = 0
I_paparan = 0
S_risiko = 0
S_rentan = 0
M2 = 0.00
```

### 4.3 K14-001 (contoh tengah)

Input: A=311.08, B=178.65, durasi=15.71, risiko=Tinggi, rentan=612.

```text
S_A = 100*(311.08-8.40)/(496.80-8.40) = 61.9672131148
S_B = 100*(178.65-4.75)/(298.20-4.75) = 59.2706422018
S_durasi = 100*(15.71-0.60)/(23.90-0.60) = 64.8497854077
I_paparan = 0.5*((61.9672131148+59.2706422018)/2) + 0.5*64.8497854077
          = 0.5*60.6189276583 + 32.4248927039
          = 62.7343565330
S_risiko = 75
S_rentan = 100*(612-8)/(992-8) = 61.3821138211
M2 = 0.40*62.7343565330 + 0.35*75 + 0.25*61.3821138211
   = 25.0937426132 + 26.25 + 15.3455284553
   = 66.6892710685
```

Tampilan: `66.69` (2 desimal), nilai internal presisi penuh.

## 5. Pengecualian data

- `VALID`: dihitung.
- `DATA_INCOMPLETE`/`INVALID`: ditolak (`ok=false`) dan tidak memengaruhi bounds.
- Kategori risiko tidak dikenal: ditolak.
- Jika semua numerik identik (`max==min`), skor numerik menjadi 50 dan indeks paparan/M2 mengikuti aturan tersebut.

## 6. Implementasi

| Fungsi | Lokasi | Tanggung jawab |
|---|---|---|
| `scoreRiskCategory` | `src/m2.cpp` | Rubrik risiko eksplisit; kategori tak dikenal ditolak. |
| `calculateExposureIndex` | `src/m2.cpp` | `0.5*((S_A+S_B)/2)+0.5*S_durasi`. |
| `collectM2Bounds` | `src/m2.cpp` | Min/max A, B, durasi, rentan dari record VALID saja. |
| `calculateM2` | `src/m2.cpp` | Hitung skor indikator dan M2 untuk satu record VALID. |
| `normalizeUrgency` | `src/m1.cpp` | Dipakai ulang untuk normalisasi URGENCY (max==min=50). |

## 7. Bukti uji

Uji otomatis: `tests/stage07_tests.cpp`.

Kasus:

- Rubrik risiko 5 kategori + kategori tak dikenal.
- Rumus indeks paparan.
- Perhitungan M2 normal (min/maks/tengah) dengan nilai manual.
- `max==min` untuk semua indikator numerik.
- INVALID/DATA_INCOMPLETE tidak dihitung dan tidak memengaruhi bounds.
- Bounds kosong ditolak.
- Dataset aktual: K14-004 M2 rendah, K14-011 M2 = 100.00, semua 30 record VALID menghasilkan M2 0–100.

Hasil eksekusi: `logs/stage07_build.log`, `logs/stage07_tests.log`.

## 8. Asumsi dan keterbatasan

- Semua nilai adalah sintetis simulasi, bukan hasil sensor atau kategori resmi kualitas udara.
- Indeks paparan adalah formula simulasi yang ditetapkan spesifikasi; bukan model epidemiologi.
- Kategori risiko adalah label simulasi; bukan diagnosis/rekomendasi klinis.
- Normalisasi hanya berlaku dalam dataset/skenario yang sama.
- M2 belum diintegrasikan ke skor akhir `S = 0.50*M1 + 0.50*M2` (Tahap 08).
