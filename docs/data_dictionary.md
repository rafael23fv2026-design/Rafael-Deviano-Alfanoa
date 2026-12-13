# Data Dictionary — Dataset Sintetis K14

> Status: hasil **Tahap 03 — generator 30 data sintetis C++17**.
> Dataset ini fiktif dan hanya untuk simulasi UAS. Bukan data sensor, bukan data pribadi, dan bukan kategori resmi kualitas udara.
> Sumber aturan: `PROJECT_SPEC.md`, `docs/design.md`, dan `03_generator_30_data_cpp17.md`.

## 1. Identitas dataset

| Atribut | Nilai |
|---|---|
| Kelompok | K14 — Pemantauan polusi udara dan analisis risiko |
| File data | `data/dataset_synthetic.csv` |
| Generator | `tools/generate_data.cpp` |
| Bahasa generator | C++17 |
| Default seed | **42** |
| Jumlah record data | **30** baris data + 1 baris header |
| `data_origin` | **SYNTHETIC** pada setiap baris |
| `seed` | **42** pada setiap baris untuk dataset default |
| Hash SHA-256 dataset seed 42 | `3c6d0d6ad473d5439a6fd866034565007dfbbf358ba80bef6beebbdc1aa17e28` |
| Skenario | Satu dataset simulasi; belum memakai field skenario terpisah |

Dataset utama berisi 30 record yang dirancang **VALID**. Record `DATA_INCOMPLETE`/`INVALID` untuk pengujian harus dibuat sebagai test fixture terpisah pada tahap pengujian, bukan disamarkan menjadi nilai nol di dataset utama.

## 2. Struktur kolom CSV

Header aktual:

```text
id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed
```

| Kolom | Tipe | Satuan | Rentang/nilai | Wajib | Keterangan |
|---|---|---|---|---|---|
| `id` | string | — | `K14-001` sampai `K14-030`, unik | Ya | ID fiktif; bukan identitas nyata. |
| `lokasi` | enum | kategori | `Jalan`, `Industri`, `Permukiman`, `Taman` | Ya | Kategori lokasi sintetis. |
| `konsentrasi_A` | double | unit sintetis A (`unit_A`) | 0.00–500.00 | Ya | Parameter A; tidak dijumlahkan dengan B. |
| `konsentrasi_B` | double | unit sintetis B (`unit_B`) | 0.00–300.00 | Ya | Parameter B berbeda dari A; normalisasi terpisah. |
| `durasi_paparan` | double | jam sintetis | 0.0–24.0 | Ya | Bukan durasi sensor nyata. |
| `kategori_risiko` | enum | kategori | `Sangat Rendah`, `Rendah`, `Sedang`, `Tinggi`, `Sangat Tinggi` | Ya | Kategori simulasi. |
| `kelompok_rentan` | integer | orang sintetis | 0–1000 | Ya | Agregat fiktif; bukan data individu. |
| `data_origin` | string | — | `SYNTHETIC` | Ya | Menandai seluruh data sebagai sintetis. |
| `seed` | integer | — | `42` untuk dataset default | Ya | Seed generator untuk reproduksibilitas. |

Catatan format: kolom `data_origin` dan `seed` adalah metadata dataset. Logika perhitungan hanya memakai tujuh field pertama. Contoh format pada `docs/design.md` adalah format logis tujuh field; CSV aktual menambahkan dua kolom metadata sesuai ketentuan Tahap 03.

## 3. Rubrik dan satuan indikator

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Konsentrasi polutan indeks A | 50% | unit sintetis A | URGENCY | Nilai lebih tinggi = skor urgensi lebih tinggi setelah normalisasi. |
| M1 | Konsentrasi polutan indeks B | 30% | unit sintetis B | URGENCY | Normalisasi terpisah dari A. |
| M1 | Lokasi pengukuran | 20% | kategori | CATEGORY | Jalan=75; Industri=100; Permukiman=60; Taman=25. |
| M2 | Indeks paparan gabungan | 40% | skor 0–100 | URGENCY | 0.5 × rata-rata skor A/B + 0.5 × skor durasi. |
| M2 | Kategori risiko simulasi | 35% | kategori | URGENCY | Sangat Rendah=0; Rendah=25; Sedang=50; Tinggi=75; Sangat Tinggi=100. |
| M2 | Kelompok penerima rentan | 25% | jumlah sintetis | URGENCY | Jumlah lebih besar = skor lebih tinggi setelah normalisasi. |

Satuan A dan B sengaja berbeda. Jangan menjumlahkan nilai mentah A dan B. Normalisasi min–maks dilakukan pada masing-masing parameter secara terpisah dan hanya dalam dataset/skenario yang sama.

## 4. Statistik aktual dataset seed 42

Statistik berikut dihitung dari 30 baris data, bukan dari header.

| Field | Minimum | Maksimum | Catatan |
|---|---:|---:|---|
| `konsentrasi_A` | 8.40 | 496.80 | Mendekati batas bawah/atas simulasi. |
| `konsentrasi_B` | 4.75 | 298.20 | Mendekati batas bawah/atas simulasi. |
| `durasi_paparan` | 0.60 | 23.90 | Mendekati batas bawah/atas simulasi. |
| `kelompok_rentan` | 8 | 992 | Mendekati batas bawah/atas simulasi. |

Distribusi kategori lokasi:

| Lokasi | Jumlah |
|---|---:|
| Jalan | 10 |
| Industri | 8 |
| Permukiman | 8 |
| Taman | 4 |
| **Total** | **30** |

Distribusi kategori risiko:

| Kategori risiko | Jumlah |
|---|---:|
| Sangat Rendah | 1 |
| Rendah | 4 |
| Sedang | 12 |
| Tinggi | 10 |
| Sangat Tinggi | 3 |
| **Total** | **30** |

## 5. Model pembangkitan data

Generator memakai `std::mt19937` dengan seed default 42. Data tidak dibangkitkan sebagai variabel yang semuanya independen; ada faktor skenario lokasi dan tekanan polusi laten yang memengaruhi beberapa indikator.

### 5.1 Lokasi

- Kumpulan lokasi awal memiliki komposisi 10 Jalan, 8 Industri, 8 Permukiman, dan 4 Taman.
- Kumpulan tersebut diacak dengan `std::shuffle`, sehingga urutan lokasi bervariasi tetapi semua kategori pasti muncul.
- Faktor lokasi simulasi: Industri 0.88; Jalan 0.62; Permukiman 0.42; Taman 0.18.

### 5.2 Tekanan polusi laten

- `skenario` menggabungkan faktor lokasi, bilangan acak, dan noise normal kecil.
- `tekanan` menggabungkan `skenario`, faktor lokasi, bilangan acak, dan noise.
- Nilai selalu dibatasi ke rentang 0–1.

### 5.3 Konsentrasi A dan B

- Konsentrasi A: `5 + 495 × clamp(0.90 × tekanan + 0.10 × acak)`.
- Konsentrasi B: `3 + 297 × clamp(0.75 × tekanan + 0.25 × acak + noise kecil)`.
- A dan B berbagi tekanan laten, tetapi memakai komponen acak dan noise berbeda. Hubungannya positif namun tidak sempurna.
- Pembulatan file: 2 desimal. Perhitungan lanjutan memakai nilai hasil parse dari file.

### 5.4 Durasi paparan

- Durasi: `0.5 + 23 × clamp(0.40 × skenario + 0.20 × faktor lokasi + 0.40 × acak + noise kecil)`.
- Lokasi dengan tekanan lebih tinggi cenderung memiliki durasi lebih panjang, tetapi tetap ada variasi.

### 5.5 Kategori risiko

Kategori risiko diturunkan dari kombinasi nilai ternormalisasi simulatif:

```text
indeks_risiko = clamp(
    0.50 × (A / 500)
  + 0.22 × (B / 300)
  + 0.15 × (durasi / 24)
  + 0.13 × (kelompok_rentan / 1000)
  + noise kecil
)
```

Pemetaan kategori:

| Indeks risiko | Kategori |
|---|---|
| `< 0.20` | Sangat Rendah |
| `0.20–<0.40` | Rendah |
| `0.40–<0.60` | Sedang |
| `0.60–<0.80` | Tinggi |
| `>= 0.80` | Sangat Tinggi |

Pemetaan ini adalah aturan simulasi, bukan ambang resmi dan bukan diagnosis.

### 5.6 Kelompok rentan

- `indeks_rentan` menggabungkan faktor lokasi, skenario, tekanan, bilangan acak, dan noise.
- `kelompok_rentan = round(1000 × indeks_rentan)`, dibatasi 0–1000.
- Nilai adalah agregat sintetis, bukan jumlah individu nyata.

## 6. Hubungan antarvariabel yang dibangun

Hubungan berikut adalah hubungan skenario simulasi, bukan klaim kausalitas empiris:

- Industri dan Jalan cenderung memiliki tekanan polusi lebih tinggi daripada Permukiman dan Taman.
- Konsentrasi A dan B cenderung bergerak bersama karena berbagi tekanan laten, tetapi tidak identik karena noise dan komponen acak berbeda.
- Durasi paparan cenderung lebih panjang pada record dengan tekanan lebih tinggi.
- Kategori risiko cenderung lebih tinggi ketika konsentrasi, durasi, dan kelompok rentan lebih tinggi.
- Kelompok rentan cenderung lebih besar pada lokasi/tekanan yang lebih tinggi, tetapi tetap memiliki variasi acak.
- Tidak semua variabel independen; noise kecil mencegah hubungan deterministik sempurna.

## 7. Edge case dan pengujian yang disiapkan

| Keperluan uji | Record | Nilai penting |
|---|---|---|
| Batas bawah | `K14-004` | Taman; A=8.40; B=4.75; durasi=0.60; kelompok rentan=8; kategori Sangat Rendah. |
| Batas atas | `K14-011` | Industri; A=496.80; B=298.20; durasi=23.90; kelompok rentan=992; kategori Sangat Tinggi. |
| Tie-break ranking | `K14-001` dan `K14-005` | Lokasi, kategori risiko, A, B, durasi, dan kelompok rentan identik; ID berbeda. Skor M1/M2/S akan sama sehingga tie-break ID ascending dapat diuji. |
| Kategori lokasi | Seluruh dataset | Empat kategori lokasi hadir. |
| Kategori risiko | Seluruh dataset | Lima kategori risiko hadir. |
| Reproduksibilitas | Seed 42 | Dua kali generate menghasilkan file identik. |

Dataset utama tidak memuat record `DATA_INCOMPLETE`/`INVALID`. Untuk pengujian status tersebut, buat fixture terpisah pada Tahap 10 agar 30 record valid utama tetap utuh.

## 8. Cara menghasilkan dan memvalidasi

Perintah build:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
```

Perintah generate default:

```bash
./generate_data
```

Argumen opsional:

```bash
./generate_data 42 data/dataset_synthetic.csv
```

Validasi ringkas yang sudah dijalankan:

- Build `g++` dengan `-Wall -Wextra -pedantic`: **PASS**, tanpa diagnostic.
- Eksekusi generator: **PASS**, exit 0.
- Jumlah baris data: **30**.
- ID unik: **PASS**, 0 duplikat.
- Rentang A, B, durasi, dan kelompok rentan: **PASS**, 0 pelanggaran.
- `data_origin=SYNTHETIC` dan `seed=42`: **PASS**, 0 pelanggaran.
- Enum lokasi dan kategori risiko: **PASS**, 0 pelanggaran.
- Empat lokasi dan lima kategori risiko: **PASS**.
- Satu pasangan tie-break: **PASS** (`K14-001`, `K14-005`).
- Determinisme seed 42: **PASS**, file hasil dua kali run identik.

Log bukti:

- `logs/stage03_build_run.log`
- `logs/stage03_validation.log`
- `logs/stage03_notable.log`

## 9. Asumsi dan batasan

- Batas numerik mengikuti asumsi sementara `PROJECT_SPEC.md` (A-02); batas final harus dibekukan sebelum perhitungan M1/M2.
- Nilai konsentrasi, durasi, risiko, dan kelompok rentan sepenuhnya sintetis.
- Kategori risiko diturunkan dengan aturan simulasi, bukan kategori resmi kualitas udara.
- Hubungan antarvariabel adalah skenario generator, bukan bukti kausalitas.
- Dataset hanya memiliki satu skenario default; normalisasi harus tetap dilakukan dalam dataset yang sama.
- Ukuran sampel 30 record kecil dan tidak boleh dipakai untuk generalisasi statistik.
- Data tidak memuat nama, alamat, nomor identitas, atau data pribadi.
- Dataset utama tidak memuat record incomplete/invalid; fixture pengujian status dibuat terpisah.
- Jika seed diubah, isi dataset berubah; validasi pada dokumen ini khusus untuk seed 42.
