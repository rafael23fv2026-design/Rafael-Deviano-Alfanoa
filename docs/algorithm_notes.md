# Algorithm Notes — Tahap 05 Sorting, Searching, dan Call Stack

> Cakupan: implementasi Selection Sort manual, Linear Search manual, dan jejak Call Stack nyata.
> Dataset: `data/dataset_synthetic.csv` (30 record, seed 42).
> Status: hasil aktual Tahap 05; M1/M2/skor akhir final belum diimplementasikan.

## 1. Batas tahap dan kriteria prioritas

Tahap 05 belum menghitung M1, M2, atau skor akhir `S`; itu tugas Tahap 06–08. Karena itu ranking Tahap 05 memakai **kriteria prioritas sementara** yang ditetapkan eksplisit:

1. `priorityScore` menurun, yaitu skor ordinal kategori risiko: Sangat Rendah=0, Rendah=25, Sedang=50, Tinggi=75, Sangat Tinggi=100.
2. Jika sama, `id` menaik.

Prompt 05 memberi tie-break default skor menurun → M1 menurun → ID menaik, tetapi mengizinkan aturan berbeda bila spesifikasi resmi proyek menetapkan lain. `PROJECT_SPEC.md` FR-07 dan asumsi A-04 menetapkan **skor akhir menurun → ID ascending**. Implementasi mengikuti spesifikasi resmi tersebut; M1 tidak dipakai sebagai tie-break pada Tahap 05.

Tahap 06–08 wajib mengganti `priorityScore` dengan skor akhir aktual tanpa mengubah aturan ID ascending. Ranking Tahap 05 bukan ranking akhir proyek.

Catatan integrasi: Tahap 04 belum dikerjakan, sehingga modul ini memakai `std::vector<Record>` dan menukar seluruh `RankingEntry` (berisi salinan `Record`). Integrasi linked list/pointer snapshot dijadwalkan pada tahap integrasi.

## 2. Selection Sort manual

### 2.1 Aturan

- Seluruh record yang diranking harus berstatus `VALID`.
- Membandingkan seluruh record, bukan hanya menukar nilai skor.
- Setiap iterasi memilih elemen paling prioritas pada sisa data, lalu menukar seluruh `RankingEntry`.
- Tidak memakai `std::sort`.

### 2.2 Pseudocode

```text
FUNGSI isHigherPriority(kiri, kanan)
    JIKA kiri.priorityScore != kanan.priorityScore MAKA
        KEMBALIKAN kiri.priorityScore > kanan.priorityScore
    AKHIR JIKA
    KEMBALIKAN kiri.record.id < kanan.record.id
AKHIR FUNGSI

PROSEDUR selectionSortRanking(entries)
    JIKA jumlah entries < 2 MAKA KEMBALIKAN
    UNTUK i = 0 SAMPAI jumlah entries - 2
        best = i
        UNTUK j = i + 1 SAMPAI jumlah entries - 1
            JIKA isHigherPriority(entries[j], entries[best]) MAKA
                best = j
            AKHIR JIKA
        AKHIR UNTUK
        JIKA best != i MAKA
            tukar seluruh entries[i] dan entries[best]
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR
```

### 2.3 Trace contoh

Data awal:

```text
[K14-003 (50), K14-001 (50), K14-002 (50), K14-009 (60)]
```

| i | Kandidat terpilih | Aksi | Hasil |
|---:|---|---|---|
| 0 | K14-009 (60) | tukar indeks 0 dan 3 | `[009, 001, 002, 003]` |
| 1 | K14-001 (50) | sudah di indeks 1 | `[009, 001, 002, 003]` |
| 2 | K14-002 (50) | sudah di indeks 2 | `[009, 001, 002, 003]` |

Hasil akhir: `K14-009`, `K14-001`, `K14-002`, `K14-003`.

### 2.4 Kompleksitas

| Aspek | Nilai | Catatan |
|---|---:|---|
| Perbandingan | O(n²) | Sekitar n(n−1)/2. |
| Pertukaran | O(n) | Maksimal satu tukar per iterasi. |
| Ruang tambahan | O(1) | Sorting in-place pada vector. |
| Stabilitas | Tidak stabil | Urutan tie ditentukan ID ascending, bukan posisi awal. |

## 3. Linear Search manual

### 3.1 Pencarian ID

```text
FUNGSI linearSearchById(records, id)
    target = trim(id)
    comparisons = 0
    UNTUK setiap record DALAM records
        comparisons = comparisons + 1
        JIKA trim(record.id) == target MAKA
            KEMBALIKAN record dan comparisons
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN tidak ditemukan dan comparisons
AKHIR FUNGSI
```

ID unik pada dataset utama, sehingga pencarian berhenti pada kecocokan pertama. Input di-trim; perbandingan ID bersifat exact.

### 3.2 Pencarian lokasi

```text
FUNGSI linearSearchByLocation(records, lokasi)
    target = lowercase(trim(lokasi))
    hasil = kosong
    comparisons = 0
    UNTUK setiap record DALAM records
        comparisons = comparisons + 1
        JIKA lowercase(trim(record.lokasi)) == target MAKA
            tambahkan pointer record ke hasil
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN hasil dan comparisons
AKHIR FUNGSI
```

Pencarian lokasi tidak berhenti pada kecocokan pertama dan mempertahankan urutan dataset.

### 3.3 Kompleksitas

| Pencarian | Waktu | Ruang tambahan | Catatan |
|---|---:|---:|---|
| ID | O(n) | O(1) | Berhenti saat cocok. |
| Lokasi | O(n) | O(k) | k = jumlah kecocokan. |

Tidak memakai `std::find`.

## 4. Call Stack nyata

### 4.1 Rantai pemanggilan

Saat menu ranking dijalankan:

```text
showRanking(depth 0)
  buildRanking(depth 1)
    calculateScores(depth 2)
      calculateStage05Priority(depth 3)
```

`mainMenu` memanggil `showRanking`; `showRanking` memanggil `buildRanking`; `buildRanking` memanggil `calculateScores`; `calculateScores` memanggil fungsi perhitungan. Semua adalah pemanggilan fungsi C++ nyata.

### 4.2 Cara pencatatan

- `TraceScope` mencatat nama fungsi, kedalaman, dan fase masuk/keluar.
- Kedalaman bertambah di konstruktor dan berkurang di destruktor, mengikuti masa hidup objek scope.
- `CallTrace` hanya menyimpan log; ia tidak menggantikan call stack mesin.
- Tidak ada `std::stack` atau `struct CallStack` buatan.
- Menu 5 menjalankan satu record `VALID` dan menampilkan jejak.

### 4.3 Trace aktual

```text
[enter] showRanking (depth 0)
[enter] buildRanking (depth 1)
[enter] calculateScores (depth 2)
[enter] calculateStage05Priority (depth 3)
[exit ] calculateStage05Priority (depth 3)
[exit ] calculateScores (depth 2)
[exit ] buildRanking (depth 1)
[exit ] showRanking (depth 0)
```

## 5. Lokasi kode

| Materi | File:baris | Fungsi |
|---|---|---|
| Comparator prioritas | `src/ranking.cpp:5` | `isHigherPriority` |
| Selection Sort manual | `src/ranking.cpp:12` | `selectionSortRanking` |
| Linear Search ID | `src/search.cpp:5` | `linearSearchById` |
| Linear Search lokasi | `src/search.cpp:19` | `linearSearchByLocation` |
| Skor prioritas sementara | `src/stage05.cpp:30` | `calculateStage05Priority` |
| Perhitungan skor | `src/stage05.cpp:35` | `calculateScores` |
| Ranking snapshot | `src/stage05.cpp:42` | `buildRanking` |
| Tampilan ranking | `src/stage05.cpp:59` | `showRanking` |
| Demonstrasi Call Stack | `src/stage05.cpp:139` | `runCallStackDemo` |
| Scope jejak | `src/call_trace.cpp:30` | `TraceScope` constructor |
| Penutupan scope | `src/call_trace.cpp:36` | `TraceScope` destructor |
| Loader dan validasi | `src/dataset_loader.cpp:72` | `loadDataset` |
| Menu | `src/main.cpp:125` | `main` |
| Unit test | `tests/stage05_tests.cpp` | 39 pemeriksaan |

## 6. Bukti pengujian

Perintah:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/dataset_loader.cpp src/ranking.cpp src/search.cpp src/stage05.cpp src/main.cpp -o app
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/call_trace.cpp src/dataset_loader.cpp src/ranking.cpp src/search.cpp src/stage05.cpp tests/stage05_tests.cpp -o stage05_tests
./stage05_tests
```

Hasil:

- Build app dan test: **PASS**, tanpa diagnostic.
- Unit test: **39 PASS, 0 FAIL**.
- Sanitizer ASan+UBSan: **PASS**.
- Smoke test menu ranking, cari ID ditemukan/tidak ditemukan, cari lokasi, Call Stack: **PASS**.
- Dataset utama: 30 record, seluruhnya `VALID`.
- Ranking dataset: 30 record; `K14-011` teratas pada kriteria sementara, `K14-004` terbawah; tie `K14-001`/`K14-005` mengikuti ID ascending.
- Linear Search lokasi `industri`: 8 kecocokan.
- Audit `std::sort`, `std::find`, `std::list`, `std::stack`, dan `CallStack` palsu: **PASS**.

Log:

- `logs/stage05_build.log`
- `logs/stage05_tests.log`
- `logs/stage05_sanitize.log`
- `logs/stage05_app_smoke.log`
- `logs/stage05_audit.log`

## 7. Keterbatasan

- `priorityScore` masih sementara; ranking belum memakai M1/M2/S final.
- M1 tidak dipakai sebagai tie-break karena `PROJECT_SPEC.md` FR-07/A-04 menetapkan ID ascending.
- Tahap 04 belum dikerjakan, sehingga belum ada linked list dan snapshot pointer.
- Ranking hanya berlaku dalam dataset/skenario ini.
- Record `DATA_INCOMPLETE`/`INVALID` hanya diuji dengan fixture internal, bukan dataset utama.
- Batas validasi numerik masih mengikuti asumsi A-02.
