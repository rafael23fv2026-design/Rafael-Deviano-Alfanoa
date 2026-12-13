# Desain Sistem — K14 Pemantauan Polusi Udara dan Analisis Risiko

> Status: hasil **Tahap 02 — desain IPO, pseudocode, flowchart, dan kompleksitas**.
> Dokumen ini adalah rancangan. **Belum ada source code aplikasi yang dibuat.**
> Sumber utama: `PROJECT_SPEC.md`, `00_README (1).md`, `01_analisis_spesifikasi.md`, dan `AGENTS.md`.
> Formula/bobot/rubrik adalah simulasi UAS, bukan kebijakan resmi atau standar keselamatan.

## 1. Tujuan dan batas desain

Dokumen ini menerjemahkan spesifikasi K14 menjadi rencana implementasi yang dapat diaudit:

- IPO keseluruhan dan IPO terpisah untuk M1 dan M2.
- Struktur data `Candidate`, `Node`, linked list manual, stack LIFO manual, dan snapshot ranking.
- Pseudocode validasi, perhitungan, sorting, searching, ranking, riwayat, dan file handling.
- Menu console, aturan input, error handling, dan aturan ranking.
- Flowchart Mermaid untuk alur utama, validasi, perhitungan, ranking, searching, dan penyimpanan.
- Analisis kompleksitas Selection Sort, Linear Search, traversal linked list, dan operasi stack.

Batas tahap:

- Tidak menulis file `.cpp`/`.hpp` atau kode aplikasi.
- Tidak mengubah bobot: M1 = 50/30/20 dan M2 = 40/35/25.
- Tidak mengubah formula `S = 0.50M1 + 0.50M2`.
- Hanya record `VALID` yang boleh dihitung dan diranking.
- Implementasi akhir wajib C++17 dengan `g++`, tanpa `std::sort`, `std::find`, `std::list`, atau `std::stack` untuk materi wajib.
- Asumsi A-02 (batas numerik sementara) dan A-03 (normalisasi hanya record `VALID`) masih perlu dikonfirmasi sebelum Tahap 06.

## 2. Ringkasan arsitektur logis

| Lapisan/modul | Tanggung jawab | Artefak rencana |
|---|---|---|
| Model data | Menyimpan record mentah, hasil parse, status, alasan, dan skor. | `Candidate`, `FieldInfo`, `Skor`, enum status |
| Master data | Menyimpan seluruh record dengan singly linked list manual. | `Node`, `RecordList`, operasi CRUD |
| Validasi | Menentukan `VALID`, `DATA_INCOMPLETE`, atau `INVALID`. | `validasiRecord`, `validasiDataset` |
| Perhitungan M1 | Normalisasi A/B, rubrik lokasi, agregasi M1. | `hitungM1`, `normalisasiUrgensi` |
| Perhitungan M2 | Indeks paparan, rubrik risiko, normalisasi kelompok rentan, agregasi M2. | `hitungIndeksPaparan`, `hitungM2` |
| Ranking | Mengambil snapshot pointer record `VALID`, Selection Sort, tie-break ID. | `susunRanking`, `selectionSortRanking` |
| Pencarian | Linear Search manual pada linked list. | `cariById`, `cariByLokasi` |
| Riwayat | Stack LIFO manual untuk aksi CRUD/perhitungan/undo. | `ActionStack`, `pushRiwayat`, `popRiwayat` |
| Persistence | Simpan/muat dataset dan hasil dengan validasi format. | `simpanDataset`, `muatDataset`, `simpanHasil` |
| Menu/controller | Menghubungkan input pengguna dengan modul lain. | `tampilkanMenu`, `prosesPilihan` |
| Call Stack | Pemanggilan fungsi bertingkat nyata dengan jejak kedalaman. | `hitungSkorAkhir`, `hitungM1`, `hitungM2`, `catatJejak` |
| Utility tampilan | Format angka 2 desimal dan tabel console. | `formatSkor`, `cetakRecord` |

Rencana pemisahan file source pada tahap implementasi (belum dibuat):

```text
src/main.cpp
src/model.hpp
src/validation.cpp
src/scoring.cpp
src/ranking.cpp
src/linked_list.cpp
src/stack.cpp
src/file_io.cpp
src/menu.cpp
```

Pemisahan file dapat disesuaikan selama modularitas dan batas materi tetap terjaga.

## 3. Struktur data

### 3.1 Enum status dan kategori

```cpp
enum class DataStatus {
    VALID,
    DATA_INCOMPLETE,
    INVALID
};

enum class Lokasi {
    JALAN,
    INDUSTRI,
    PERMUKIMAN,
    TAMAN,
    TIDAK_DIKENAL
};

enum class KategoriRisiko {
    SANGAT_RENDAH,
    RENDAH,
    SEDANG,
    TINGGI,
    SANGAT_TINGGI,
    TIDAK_DIKENAL
};
```

Nilai `TIDAK_DIKENAL` dipakai untuk input yang tidak dikenali dan harus menghasilkan status `INVALID`, bukan skor kategori.

### 3.2 `FieldInfo`

`FieldInfo` memisahkan keberadaan field, keberhasilan parsing, dan validitas rentang. Pemisahan ini mencegah data kosong diperlakukan sebagai nilai 0.

```cpp
struct FieldInfo {
    bool ada;
    bool parseOk;
    bool rangeOk;
};
```

Arti:

| Kondisi | Makna |
|---|---|
| `ada == false` | Field wajib kosong/tidak diketahui. |
| `ada == true`, `parseOk == false` | Teks ada tetapi tidak dapat diparse. |
| `ada == true`, `parseOk == true`, `rangeOk == false` | Nilai dapat diparse tetapi di luar rentang/enum. |
| Semua `true` | Field lengkap, dapat diparse, dan dalam rentang. |

### 3.3 `Candidate`

`Candidate` adalah satu record polusi udara sintetis. Field teks mentah dipertahankan agar record `INVALID`/`DATA_INCOMPLETE` dapat ditampilkan dan disimpan tanpa mengubah data asli.

```cpp
struct Skor {
    double a;
    double b;
    double lokasi;
    double durasi;
    double indeksPaparan;
    double risiko;
    double rentan;
    double m1;
    double m2;
    double akhir;
};

struct Candidate {
    std::string id;
    std::string lokasiTeks;
    std::string konsentrasiATeks;
    std::string konsentrasiBTeks;
    std::string durasiTeks;
    std::string kategoriRisikoTeks;
    std::string kelompokRentanTeks;

    Lokasi lokasi;
    KategoriRisiko kategoriRisiko;
    double konsentrasiA;
    double konsentrasiB;
    double durasiPaparan;
    int kelompokRentan;

    FieldInfo infoId;
    FieldInfo infoLokasi;
    FieldInfo infoA;
    FieldInfo infoB;
    FieldInfo infoDurasi;
    FieldInfo infoRisiko;
    FieldInfo infoRentan;

    DataStatus status;
    std::string alasanStatus;
    bool dihitung;
    Skor skor;
};
```

Aturan:

- Nilai numerik default 0 hanya nilai sementara; status field tetap ditentukan `FieldInfo`, bukan angka 0.
- `status` dan `alasanStatus` dihitung ulang setiap kali record diubah atau dimuat.
- `dihitung == true` hanya untuk record `VALID`.
- Skor internal memakai `double`; pembulatan hanya terjadi saat menampilkan.
- `id` wajib unik dalam satu dataset.

### 3.4 `Node` dan linked list manual

Data utama disimpan dalam singly linked list manual. `Node` memiliki pointer `next`; `RecordList` menyimpan `head`, `tail`, dan `size`.

```cpp
struct Node {
    Candidate data;
    Node* next;
};

struct RecordList {
    Node* head;
    Node* tail;
    int size;
};
```

Penggunaan pointer dan aturan kepemilikan:

- `head` menunjuk node pertama; `tail` menunjuk node terakhir untuk append O(1).
- `next` node terakhir bernilai `nullptr`.
- Append mengalokasikan node dengan `new`, lalu menyambungkan `tail->next = node`.
- Traversal memakai `Node* cur = list.head; while (cur != nullptr) { ... cur = cur->next; }`.
- Update memakai pointer ke node hasil pencarian; data lama diganti setelah validasi berhasil.
- Delete harus menemukan node sebelumnya, memperbaiki `next`, membebaskan node dengan `delete`, dan memperbarui `head`/`tail` bila perlu.
- Semua node dibebaskan saat program keluar atau dataset diganti.
- Pointer tidak boleh menunjuk ke variabel lokal yang sudah keluar dari scope.
- Ranking memakai snapshot `std::vector<Candidate*>` yang menunjuk node milik linked list; linked list tidak diubah selama proses sorting.
- Pointer `Candidate*` dipakai untuk perhitungan dan mutasi; `const Candidate*` dipakai untuk tampilan/pencarian read-only.

Kompleksitas linked list:

| Operasi | Kompleksitas | Catatan |
|---|---:|---|
| Traversal seluruh list | O(n) | Setiap node dikunjungi sekali. |
| Append di akhir | O(1) | Karena ada pointer `tail`. |
| Cari berdasarkan ID/lokasi | O(n) | Traversal linear. |
| Update setelah node ditemukan | O(1) | Selain biaya pencarian O(n). |
| Delete setelah node sebelumnya ditemukan | O(1) | Selain biaya pencarian O(n). |
| Bebaskan semua node | O(n) | Setiap node dihapus sekali. |

### 3.5 Stack LIFO manual

Riwayat aksi memakai stack manual berbasis array tetap. Tidak memakai `std::stack`.

```cpp
constexpr int MAX_RIWAYAT = 100;

enum class JenisAksi {
    TAMBAH,
    UBAH,
    HAPUS,
    HITUNG,
    MUAT
};

struct Aksi {
    JenisAksi jenis;
    std::string idTarget;
    Candidate snapshot;
};

struct ActionStack {
    Aksi data[MAX_RIWAYAT];
    int top;
};
```

Aturan:

- `top == -1` berarti stack kosong.
- `top == MAX_RIWAYAT - 1` berarti stack penuh.
- `push` menaikkan `top`, menyimpan aksi, dan menolak dengan pesan bila penuh.
- `pop` mengembalikan aksi terakhir dan menurunkan `top`; menolak bila kosong.
- `peek` membaca aksi terakhir tanpa mengubah `top`.
- Operasi push/pop/peek O(1).
- Snapshot dipakai untuk undo perubahan record; aksi hapus menyimpan salinan record sebelum dihapus.

### 3.6 Snapshot ranking

```cpp
std::vector<Candidate*> snapshot;
```

Snapshot hanya berisi pointer ke record `VALID`. Selection Sort mengurutkan pointer pada snapshot, bukan memindahkan node linked list. Hal ini menjaga integritas master data dan tetap mendemonstrasikan pointer secara eksplisit.

## 4. IPO keseluruhan

| Tahap | Uraian |
|---|---|
| **Input** | Perintah menu; dataset 30 record sintetis; field record; kata kunci pencarian; pilihan simpan/muat; seed default 42. |
| **Proses** | Muat/generate data → validasi seluruh record → tandai `VALID`/`DATA_INCOMPLETE`/`INVALID` → hitung statistik min/max record valid → normalisasi indikator → hitung M1 → hitung M2 → hitung `S` → snapshot record valid → Selection Sort → tampilkan ranking → Linear Search → catat riwayat Stack → simpan/muat file → catat Call Stack. |
| **Output** | Menu dan tabel console; status serta alasan tiap record; skor indikator, M1, M2, dan `S` dengan tampilan 2 desimal; ranking record valid; hasil pencarian; riwayat aksi; file dataset/hasil; jejak Call Stack; pesan error yang dapat dibaca. |

Alur data tingkat tinggi:

```text
Dataset mentah
  -> validasi dan status
  -> kumpulan record VALID
  -> min/max per indikator numerik
  -> skor indikator
  -> M1 dan M2
  -> skor akhir S
  -> snapshot pointer
  -> Selection Sort
  -> ranking
  -> tampilan / pencarian / simpan
```

## 5. IPO M1 — Konsentrasi

**Input M1:**

- `konsentrasi_A` (unit sintetis A).
- `konsentrasi_B` (unit sintetis B, satuan berbeda dari A).
- `lokasi` kategori: `Jalan`, `Industri`, `Permukiman`, `Taman`.

**Proses M1:**

1. Hitung min/max A dan min/max B dari record `VALID` pada dataset/skenario yang sama.
2. Normalisasi A dan B terpisah dengan arah URGENCY:
   `S = 100 * (x - min) / (max - min)`.
3. Jika `max == min` untuk suatu indikator, beri skor 50 untuk indikator itu dan catat alasannya.
4. Skor lokasi memakai rubrik langsung: `Jalan=75`, `Industri=100`, `Permukiman=60`, `Taman=25`.
5. Agregasi: `M1 = 0.50*S_A + 0.30*S_B + 0.20*S_lokasi`.

**Output M1:**

- `S_A`, `S_B`, `S_lokasi`, dan `M1` dengan presisi internal.
- Tampilan 2 desimal.
- Alasan bila `max == min`.

Catatan: konsentrasi A dan B tidak dijumlahkan langsung karena satuannya berbeda.

## 6. IPO M2 — Risiko

**Input M2:**

- Skor konsentrasi A dan B hasil normalisasi M1 (`S_A`, `S_B`).
- `durasi_paparan` (jam sintetis).
- `kategori_risiko` simulasi: `Sangat Rendah`, `Rendah`, `Sedang`, `Tinggi`, `Sangat Tinggi`.
- `kelompok_rentan` (jumlah agregat sintetis).

**Proses M2:**

1. Hitung min/max durasi paparan dari record `VALID`, lalu normalisasi URGENCY menjadi `S_durasi`.
2. Hitung min/max kelompok rentan dari record `VALID`, lalu normalisasi URGENCY menjadi `S_rentan`.
3. Jika `max == min`, beri skor 50 untuk indikator tersebut dan jelaskan.
4. Skor kategori risiko memakai rubrik langsung:
   `Sangat Rendah=0`, `Rendah=25`, `Sedang=50`, `Tinggi=75`, `Sangat Tinggi=100`.
5. Hitung indeks paparan gabungan:
   `I_paparan = 0.50 * ((S_A + S_B) / 2) + 0.50 * S_durasi`.
6. Agregasi: `M2 = 0.40*I_paparan + 0.35*S_risiko + 0.25*S_rentan`.

**Output M2:**

- `S_durasi`, `S_risiko`, `S_rentan`, `I_paparan`, dan `M2`.
- Tampilan 2 desimal.
- Alasan bila `max == min`.

Catatan: M2 memakai skor A/B hasil normalisasi yang sama dengan M1, tetapi agregasi M1 dan M2 tetap dihitung terpisah.

## 7. Formula akhir

```text
M1 = 0.50*S_A + 0.30*S_B + 0.20*S_lokasi
I_paparan = 0.50*((S_A + S_B)/2) + 0.50*S_durasi
M2 = 0.40*I_paparan + 0.35*S_risiko + 0.25*S_rentan
S = 0.50*M1 + 0.50*M2
```

Aturan presisi:

- Simpan semua skor internal sebagai `double`.
- Jangan membulatkan `S_A`, `S_B`, `I_paparan`, `M1`, atau `M2` sebelum agregasi berikutnya.
- Format 2 desimal hanya pada output console/file laporan.
- Ranking memakai nilai internal, bukan nilai yang sudah diformat.

## 8. Validasi data

### 8.1 Urutan validasi record

1. Trim spasi pada field teks.
2. Tentukan keberadaan field wajib. Token kosong/`-`/`unknown`/`N/A`/`null` dianggap tidak ada.
3. Parse ID dan enum yang ada.
4. Parse nilai numerik yang ada; parsing harus memakai seluruh teks dan menghasilkan nilai finite.
5. Periksa enum lokasi dan kategori risiko.
6. Periksa rentang numerik.
7. Periksa keunikan ID pada dataset.
8. Tetapkan status:
   - Ada pelanggaran parse/enum/rentang/duplikasi → `INVALID`.
   - Tidak ada pelanggaran, tetapi ada field wajib tidak ada → `DATA_INCOMPLETE`.
   - Semua field wajib lengkap, parse berhasil, enum/rentang valid, ID unik → `VALID`.
9. `INVALID` diprioritaskan bila record sekaligus tidak lengkap dan invalid.
10. Hanya `VALID` yang boleh dihitung dan diranking.

### 8.2 Rentang validasi (mengikuti asumsi sementara `PROJECT_SPEC.md`)

| Field | Aturan |
|---|---|
| `id` | Tidak kosong; unik dalam dataset. |
| `lokasi` | `Jalan`, `Industri`, `Permukiman`, atau `Taman` (setelah trim, case-insensitive). |
| `konsentrasi_A` | 0.00–500.00 unit_A; finite. |
| `konsentrasi_B` | 0.00–300.00 unit_B; finite. |
| `durasi_paparan` | 0.0–24.0 jam sintetis; finite. |
| `kategori_risiko` | `Sangat Rendah`, `Rendah`, `Sedang`, `Tinggi`, `Sangat Tinggi` (setelah trim, case-insensitive). |
| `kelompok_rentan` | Bilangan bulat 0–1000; bukan pecahan. |

Batas numerik ini masih sementara (A-02) dan wajib dibekukan pada Tahap 03. Batas bukan ambang resmi atau standar keselamatan.

### 8.3 Pseudocode validasi

```text
FUNGSI validasiRecord(Candidate* c, himpunan_id)
    c.infoId = periksaField(c.id)
    c.infoLokasi = periksaField(c.lokasiTeks)
    c.infoA = periksaField(c.konsentrasiATeks)
    c.infoB = periksaField(c.konsentrasiBTeks)
    c.infoDurasi = periksaField(c.durasiTeks)
    c.infoRisiko = periksaField(c.kategoriRisikoTeks)
    c.infoRentan = periksaField(c.kelompokRentanTeks)

    JIKA ada field yang ada tetapi gagal parse ATAU enum/rentang salah MAKA
        c.status = INVALID
        c.alasanStatus = alasan pelanggaran pertama
        KEMBALIKAN
    AKHIR JIKA

    JIKA id sudah ada di himpunan_id MAKA
        c.status = INVALID
        c.alasanStatus = "ID duplikat"
        KEMBALIKAN
    AKHIR JIKA

    JIKA ada field wajib yang tidak ada MAKA
        c.status = DATA_INCOMPLETE
        c.alasanStatus = daftar field yang tidak lengkap
        KEMBALIKAN
    AKHIR JIKA

    c.status = VALID
    c.alasanStatus = ""
    tambahkan c.id ke himpunan_id
AKHIR FUNGSI
```

Catatan: untuk record dengan duplikasi ID, seluruh record yang berbagi ID tersebut ditandai `INVALID` agar keputusan deterministik.

### 8.4 Validasi dataset

- Dataset harus berisi tepat 30 record untuk dataset utama.
- ID duplikat dihitung setelah seluruh record dibaca.
- Jika file berisi jumlah field tidak sesuai format, baris tersebut menjadi `INVALID` dan dilaporkan.
- Jika tidak ada record `VALID`, perhitungan dan ranking tidak dijalankan; program menampilkan pesan.
- Setelah CRUD atau pemuatan file, validasi dataset dijalankan ulang.

## 9. Pseudocode perhitungan skor

### 9.1 Normalisasi

```text
FUNGSI normalisasiUrgensi(x, min, max, jejak)
    catatJejak("normalisasiUrgensi", jejak)
    JIKA max == min MAKA
        KEMBALIKAN 50.0
    AKHIR JIKA
    KEMBALIKAN 100.0 * (x - min) / (max - min)
AKHIR FUNGSI
```

`normalisasiUrgensi` hanya menerima record `VALID`; pemanggil wajib memastikan `max >= min`.

### 9.2 Statistik min/max

```text
PROSEDUR hitungStatistik(recordValid[], jumlah, Statistik* stat)
    stat.minA = stat.maxA = recordValid[0].konsentrasiA
    stat.minB = stat.maxB = recordValid[0].konsentrasiB
    stat.minDurasi = stat.maxDurasi = recordValid[0].durasiPaparan
    stat.minRentan = stat.maxRentan = recordValid[0].kelompokRentan

    UNTUK i = 1 SAMPAI jumlah - 1
        perbarui nilai minimum dan maksimum setiap indikator
    AKHIR UNTUK
AKHIR PROSEDUR
```

### 9.3 Skor M1

```text
FUNGSI hitungM1(Candidate* c, Statistik* stat, Jejak* jejak)
    catatJejak("hitungM1", jejak)
    c.skor.a = normalisasiUrgensi(c.konsentrasiA, stat.minA, stat.maxA, jejak)
    c.skor.b = normalisasiUrgensi(c.konsentrasiB, stat.minB, stat.maxB, jejak)
    c.skor.lokasi = skorLokasi(c.lokasi)
    c.skor.m1 = 0.50 * c.skor.a + 0.30 * c.skor.b + 0.20 * c.skor.lokasi
    KEMBALIKAN c.skor.m1
AKHIR FUNGSI
```

### 9.4 Skor M2

```text
FUNGSI hitungIndeksPaparan(Candidate* c, Statistik* stat, Jejak* jejak)
    catatJejak("hitungIndeksPaparan", jejak)
    c.skor.durasi = normalisasiUrgensi(c.durasiPaparan, stat.minDurasi, stat.maxDurasi, jejak)
    c.skor.indeksPaparan = 0.50 * ((c.skor.a + c.skor.b) / 2.0) + 0.50 * c.skor.durasi
    KEMBALIKAN c.skor.indeksPaparan
AKHIR FUNGSI

FUNGSI hitungM2(Candidate* c, Statistik* stat, Jejak* jejak)
    catatJejak("hitungM2", jejak)
    hitungIndeksPaparan(c, stat, jejak)
    c.skor.risiko = skorKategoriRisiko(c.kategoriRisiko)
    c.skor.rentan = normalisasiUrgensi(c.kelompokRentan, stat.minRentan, stat.maxRentan, jejak)
    c.skor.m2 = 0.40 * c.skor.indeksPaparan + 0.35 * c.skor.risiko + 0.25 * c.skor.rentan
    KEMBALIKAN c.skor.m2
AKHIR FUNGSI
```

### 9.5 Skor akhir dan Call Stack

```text
FUNGSI hitungSkorAkhir(Candidate* c, Statistik* stat, Jejak* jejak)
    catatJejak("hitungSkorAkhir", jejak)

    JIKA c.status != VALID MAKA
        c.dihitung = false
        KEMBALIKAN false
    AKHIR JIKA

    hitungM1(c, stat, jejak)
    hitungM2(c, stat, jejak)
    c.skor.akhir = 0.50 * c.skor.m1 + 0.50 * c.skor.m2
    c.dihitung = true
    KEMBALIKAN true
AKHIR FUNGSI
```

Jejak Call Stack dihasilkan oleh pemanggilan fungsi bertingkat nyata. `catatJejak` mencatat nama fungsi, kedalaman, dan fase masuk/keluar. Ini bukan simulasi dengan `std::stack`.

## 10. Aturan ranking dan Selection Sort manual

### 10.1 Kelayakan ranking

- Hanya record `VALID` dengan `dihitung == true`.
- Record `DATA_INCOMPLETE` dan `INVALID` ditampilkan terpisah beserta alasannya, tidak diberi nomor ranking.
- Jika tidak ada record valid, ranking kosong dan program menampilkan pesan.
- Ranking memakai skor akhir internal, bukan skor yang sudah diformat 2 desimal.

### 10.2 Urutan prioritas

1. Skor akhir lebih besar lebih tinggi.
2. Jika skor akhir sama, ID lebih kecil lebih tinggi (`ID ascending`).
3. Tidak ada urutan acak tambahan.

### 10.3 Pseudocode

```text
FUNGSI lebihPrioritas(Candidate* kiri, Candidate* kanan)
    JIKA kiri.skor.akhir > kanan.skor.akhir MAKA
        KEMBALIKAN true
    AKHIR JIKA
    JIKA kiri.skor.akhir < kanan.skor.akhir MAKA
        KEMBALIKAN false
    AKHIR JIKA
    KEMBALIKAN kiri.id < kanan.id
AKHIR FUNGSI

PROSEDUR selectionSortRanking(Candidate* data[], int n)
    UNTUK i = 0 SAMPAI n - 2
        indeksMin = i
        UNTUK j = i + 1 SAMPAI n - 1
            JIKA lebihPrioritas(data[j], data[indeksMin]) MAKA
                indeksMin = j
            AKHIR JIKA
        AKHIR UNTUK
        JIKA indeksMin != i MAKA
            tukar pointer data[i] dan data[indeksMin]
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR
```

### 10.4 Output ranking

- Nomor ranking, ID, lokasi, skor akhir 2 desimal, M1, M2.
- Daftar record yang dikecualikan beserta status dan alasan.
- Catatan bahwa ranking hanya berlaku dalam dataset/skenario yang sama dan bukan perbandingan lintas kelompok.

## 11. Searching manual

### 11.1 Pencarian berdasarkan ID

- Traversal linked list dari `head`.
- Bandingkan ID secara exact setelah trim.
- ID unik, sehingga pencarian berhenti pada kecocokan pertama.
- Kompleksitas waktu O(n), ruang tambahan O(1).

### 11.2 Pencarian berdasarkan lokasi

- Traversal linked list dari `head`.
- Normalisasi input dan data ke enum lokasi.
- Kumpulkan semua record yang cocok; pencarian tidak berhenti pada kecocokan pertama.
- Tampilkan status dan skor bila sudah dihitung.
- Kompleksitas waktu O(n), ruang tambahan O(k) untuk hasil.

### 11.3 Pseudocode

```text
FUNGSI cariById(RecordList* list, string id)
    cur = list.head
    SELAMA cur != nullptr
        JIKA trim(cur.data.id) == trim(id) MAKA
            KEMBALIKAN cur
        AKHIR JIKA
        cur = cur.next
    AKHIR SELAMA
    KEMBALIKAN nullptr
AKHIR FUNGSI

FUNGSI cariByLokasi(RecordList* list, Lokasi lokasi, Hasil* hasil)
    cur = list.head
    SELAMA cur != nullptr
        JIKA cur.data.lokasi == lokasi MAKA
            tambahkan pointer cur ke hasil
        AKHIR JIKA
        cur = cur.next
    AKHIR SELAMA
    KEMBALIKAN jumlah hasil
AKHIR FUNGSI
```

Tidak boleh memakai `std::find` untuk menggantikan pencarian manual ini.

## 12. Menu aplikasi

| No | Menu | Perilaku |
|---:|---|---|
| 1 | Muat dataset dari file | Membaca file, memvalidasi format, mempertahankan data lama bila gagal. |
| 2 | Generate dataset sintetis | Menghasilkan tepat 30 record, seed default 42, lalu validasi. |
| 3 | Tampilkan semua record | Menampilkan tabel record, status, dan alasan pengecualian. |
| 4 | Tambah record | Input field, validasi, append linked list, catat riwayat. |
| 5 | Ubah record | Cari ID, tampilkan data lama, input baru, validasi, update, catat riwayat. |
| 6 | Hapus record | Cari ID, simpan snapshot, hapus node, catat riwayat. |
| 7 | Cari berdasarkan ID | Linear Search manual dan tampilkan hasil. |
| 8 | Cari berdasarkan lokasi | Linear Search manual, tampilkan semua kecocokan. |
| 9 | Hitung skor M1, M2, dan S | Statistik record valid, hitung skor, tampilkan 2 desimal. |
| 10 | Tampilkan ranking | Snapshot record valid, Selection Sort, tampilkan ranking dan pengecualian. |
| 11 | Riwayat dan undo | Tampilkan stack LIFO; undo aksi terakhir bila memungkinkan. |
| 12 | Simpan dataset dan hasil | Tulis dataset dan hasil ke file teks dengan validasi I/O. |
| 13 | Demonstrasi Call Stack | Jalankan perhitungan untuk satu record valid dan tampilkan jejak fungsi. |
| 0 | Keluar | Bebaskan linked list, tampilkan pesan, keluar. |

Aturan input menu:

- Gunakan `std::getline` untuk membaca baris; hindari sisa newline dari input sebelumnya.
- Pilihan menu harus bilangan bulat dalam rentang; input tidak valid tidak mengubah state.
- Input teks di-trim; input kosong pada field wajib menghasilkan `DATA_INCOMPLETE` atau pembatalan sesuai konteks CRUD.
- Operasi CRUD tidak mengubah data aktif bila validasi gagal.
- Setiap aksi berhasil dicatat ke riwayat sebelum atau sesudah perubahan secara konsisten.
- Pesan error tidak boleh menampilkan data sensitif; dataset sepenuhnya sintetis.

## 13. Error handling

| Kondisi | Deteksi | Respons |
|---|---|---|
| File tidak ditemukan | Pembukaan file gagal | Pesan jelas; data aktif tidak berubah. |
| File kosong | Tidak ada header/baris data | Tolak muat; data aktif dipertahankan. |
| Format header salah | Header tidak sesuai versi | Tolak muat dan tampilkan baris bermasalah. |
| Jumlah field salah | Kolom baris tidak sesuai | Tandai baris `INVALID` atau tolak file sesuai aturan Tahap 09; laporkan. |
| Numerik tidak dapat diparse | Parsing gagal/non-finite | Record `INVALID` dengan alasan. |
| Nilai di luar rentang | Perbandingan batas | Record `INVALID` dengan alasan. |
| Enum tidak dikenal | Pencocokan enum | Record `INVALID` dengan alasan. |
| Field wajib kosong/unknown | Pemeriksaan keberadaan | Record `DATA_INCOMPLETE`, bukan nilai 0. |
| ID duplikat | Pemeriksaan himpunan ID | Semua record dengan ID tersebut `INVALID`. |
| Tidak ada record valid | Hitung jumlah valid | Tidak menghitung/menranking; tampilkan pesan. |
| `max == min` | Perbandingan min/max | Skor indikator = 50 dan alasan ditampilkan. |
| Linked list kosong | `head == nullptr` | Tampilkan pesan; operasi cari/hapus/ubah tidak crash. |
| Node tidak ditemukan | Hasil pencarian `nullptr` | Tampilkan pesan; tidak ada perubahan. |
| Stack kosong | `top == -1` | Tolak pop/peek dan tampilkan pesan. |
| Stack penuh | `top == MAX_RIWAYAT - 1` | Tolak push dan tampilkan pesan. |
| Alokasi memori gagal | `std::bad_alloc` | Tangkap di controller, bebaskan sumber daya, tampilkan pesan, keluar aman. |
| Input menu tidak valid | Parsing/rentang pilihan | Ulangi tanpa mengubah state. |
| Penulisan file gagal | Status `ofstream` gagal | Tampilkan error; jangan mengklaim simpan berhasil. |
| File hasil parsial | Strategi tulis sementara | Gunakan file sementara lalu rename bila didukung; jika tidak, laporkan kegagalan. |

Prinsip umum: kegagalan validasi atau I/O tidak boleh merusak data aktif; data lama dipertahankan sampai operasi baru terbukti valid.

## 14. File handling dan format data

### 14.1 Format dataset

```text
K14_DATASET_V1
id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan
K14-001,Jalan,123.45,67.89,8.5,Sedang,125
K14-002,Industri,210.10,95.30,11.0,Tinggi,240
```

Aturan:

- Baris pertama adalah versi format.
- Baris kedua adalah header kolom tetap.
- Baris berikutnya adalah data; baris kosong diabaikan.
- Koma tidak boleh muncul di nilai field; enum menggunakan teks tanpa koma.
- Nilai teks mentah dipertahankan di `Candidate` untuk audit.
- Dataset utama wajib berisi tepat 30 record setelah pemuatan yang sukses.
- Pemuatan memvalidasi seluruh file terlebih dahulu; data aktif baru diganti jika validasi struktur berhasil.

### 14.2 Format hasil

```text
K14_RESULTS_V1
id,status,skor_A,skor_B,skor_lokasi,indeks_paparan,skor_risiko,skor_rentan,M1,M2,S
K14-001,VALID,45.20,60.10,75.00,55.30,50.00,62.50,58.40,55.90,57.15
```

- Skor di file hasil ditulis 2 desimal untuk keterbacaan.
- Perhitungan internal tetap memakai presisi penuh.
- Record tidak valid dapat disertakan dengan status dan alasan pada file laporan terpisah bila diperlukan.

### 14.3 Pseudocode simpan/muat

```text
PROSEDUR simpanDataset(RecordList* list, string namaFile)
    buka file tujuan untuk menulis
    JIKA gagal MAKA
        laporkan error
        KEMBALIKAN
    AKHIR JIKA
    tulis "K14_DATASET_V1"
    tulis header kolom
    cur = list.head
    SELAMA cur != nullptr
        tulis field mentah record
        cur = cur.next
    AKHIR SELAMA
    periksa status akhir file
    laporkan berhasil atau gagal
AKHIR PROSEDUR

PROSEDUR muatDataset(string namaFile, RecordList* tujuan)
    buka file untuk membaca
    JIKA gagal MAKA laporkan error dan KEMBALIKAN
    baca versi dan header
    JIKA format salah MAKA laporkan error dan KEMBALIKAN
    siapkan list sementara
    SELAMA ada baris
        parse kolom dan validasi record
        tambahkan ke list sementara
    AKHIR SELAMA
    JIKA struktur file tidak valid MAKA
        bebaskan list sementara
        laporkan error
        KEMBALIKAN
    AKHIR JIKA
    bebaskan list lama
    tujuan = list sementara
AKHIR PROSEDUR
```

## 15. Desain Call Stack

Rantai pemanggilan nyata:

```text
hitungSkorAkhir(depth 0)
  hitungM1(depth 1)
    normalisasiUrgensi A(depth 2)
    normalisasiUrgensi B(depth 2)
  hitungM2(depth 1)
    hitungIndeksPaparan(depth 2)
      normalisasiUrgensi durasi(depth 3)
    normalisasiUrgensi kelompok rentan(depth 2)
```

Aturan:

- `Jejak` mencatat nama fungsi, kedalaman, dan fase masuk/keluar.
- Kedalaman bertambah saat fungsi memanggil fungsi lain dan berkurang saat return.
- Jejak berasal dari pemanggilan fungsi C++ nyata, bukan `std::stack` atau simulasi array stack.
- Menu 13 menjalankan satu record `VALID` dan menampilkan jejak untuk demonstrasi.
- Jika record tidak valid, fungsi menolak perhitungan dan jejak mencatat alasan penolakan.

## 16. Flowchart Mermaid

### 16.1 Alur utama aplikasi

```mermaid
flowchart TD
    A["Mulai aplikasi"] --> B["Muat dataset atau generate seed 42"]
    B --> C{"Data berhasil disiapkan?"}
    C -- Tidak --> D["Tampilkan pesan dan mulai dengan data kosong"]
    C -- Ya --> E["Tampilkan menu utama"]
    D --> E
    E --> F{"Pilihan menu"}
    F -- "Data" --> G["Tampilkan, tambah, ubah, atau hapus record"]
    F -- "Cari" --> H["Linear Search berdasarkan ID atau lokasi"]
    F -- "Hitung" --> I["Hitung M1, M2, dan S"]
    F -- "Ranking" --> J["Selection Sort dan tampilkan ranking"]
    F -- "Riwayat" --> K["Tampilkan stack atau undo"]
    F -- "Simpan" --> L["Simpan dataset dan hasil"]
    F -- "Call Stack" --> M["Demonstrasi jejak pemanggilan"]
    F -- "Keluar" --> N["Bebaskan linked list dan keluar"]
    G --> E
    H --> E
    I --> E
    J --> E
    K --> E
    L --> E
    M --> E
    N --> O["Selesai"]
```

### 16.2 Input dan validasi record

```mermaid
flowchart TD
    A["Mulai validasi record"] --> B{"Field yang ada gagal diparse?"}
    B -- Ya --> C["Set INVALID"]
    B -- Tidak --> D{"Enum atau rentang salah?"}
    D -- Ya --> C
    D -- Tidak --> E{"ID duplikat?"}
    E -- Ya --> C
    E -- Tidak --> F{"Field wajib ada yang kosong?"}
    F -- Ya --> G["Set DATA_INCOMPLETE"]
    F -- Tidak --> H["Set VALID"]
    C --> I["Simpan status dan alasan"]
    G --> I
    H --> I
    I --> J["Hanya VALID masuk perhitungan dan ranking"]
    J --> K["Selesai validasi"]
```

### 16.3 Perhitungan skor

```mermaid
flowchart TD
    A["Mulai hitung skor"] --> B["Ambil record VALID"]
    B --> C{"Ada record VALID?"}
    C -- Tidak --> D["Tampilkan pesan tidak ada data valid"]
    D --> Z["Selesai"]
    C -- Ya --> E["Hitung min dan max indikator numerik dari record VALID"]
    E --> F["Untuk setiap record VALID hitung skor indikator"]
    F --> G{"max sama dengan min?"}
    G -- Ya --> H["Skor indikator = 50"]
    G -- Tidak --> I["Skor URGENCY = 100 * (x - min) / (max - min)"]
    H --> J["Skor lokasi dan kategori risiko sesuai rubrik"]
    I --> J
    J --> K["Hitung indeks paparan gabungan"]
    K --> L["Hitung M1"]
    L --> M["Hitung M2"]
    M --> N["Hitung S = 0.50M1 + 0.50M2"]
    N --> O["Simpan presisi internal dan tampilkan 2 desimal"]
    O --> Z
```

### 16.4 Sorting dan ranking

```mermaid
flowchart TD
    A["Mulai ranking"] --> B["Kumpulkan pointer record VALID"]
    B --> C{"Jumlah record kurang dari 2?"}
    C -- Ya --> D["Gunakan urutan yang ada"]
    C -- Tidak --> E["Selection Sort pada snapshot pointer"]
    E --> F["Bandingkan skor akhir"]
    F --> G{"Skor akhir sama?"}
    G -- Ya --> H["Bandingkan ID ascending"]
    G -- Tidak --> I["Pilih skor akhir lebih besar"]
    H --> J["Tukar pointer bila perlu"]
    I --> J
    J --> K{"Masih ada pass?"}
    K -- Ya --> E
    K -- Tidak --> D
    D --> L["Tampilkan ranking 1 sampai n"]
    L --> M["Tampilkan record yang dikecualikan dan alasannya"]
    M --> N["Selesai ranking"]
```

### 16.5 Searching

```mermaid
flowchart TD
    A["Mulai pencarian"] --> B["Input kata kunci ID atau lokasi"]
    B --> C{"Input kosong?"}
    C -- Ya --> D["Tampilkan pesan input tidak valid"]
    D --> Z["Selesai"]
    C -- Tidak --> E{"Linked list kosong?"}
    E -- Ya --> F["Tampilkan tidak ditemukan"]
    F --> Z
    E -- Tidak --> G["cur = head"]
    G --> H{"cur sama dengan nullptr?"}
    H -- Ya --> F
    H -- Tidak --> I{"Data cocok?"}
    I -- Ya --> J["Tampilkan record dan status"]
    I -- Tidak --> K["cur = cur.next"]
    J --> L{"Cari lagi?"}
    K --> H
    L -- Ya --> H
    L -- Tidak --> Z
```

### 16.6 Penyimpanan dan pemuatan

```mermaid
flowchart TD
    A["Mulai operasi file"] --> B{"Pilih operasi"}
    B -- Simpan --> C["Buka file tujuan"]
    B -- Muat --> D{"File ada dan dapat dibuka?"}
    D -- Tidak --> E["Tampilkan error file"]
    D -- Ya --> F["Baca versi dan header"]
    F --> G{"Format dan jumlah kolom valid?"}
    G -- Tidak --> E
    G -- Ya --> H["Parse dan validasi setiap record"]
    H --> I{"Struktur file valid?"}
    I -- Tidak --> E
    I -- Ya --> J["Ganti data aktif setelah validasi selesai"]
    C --> K{"Pembukaan file berhasil?"}
    K -- Tidak --> E
    K -- Ya --> L["Tulis dataset atau hasil"]
    L --> M{"Penulisan berhasil?"}
    M -- Tidak --> E
    M -- Ya --> N["Konfirmasi simpan"]
    J --> O["Konfirmasi muat"]
    E --> Z["Selesai"]
    N --> Z
    O --> Z
```

## 17. Analisis kompleksitas

| Algoritma/operasi | Waktu | Ruang tambahan | Penjelasan |
|---|---|---|---|
| Selection Sort ranking | O(n²) | O(n) untuk snapshot pointer | Dua loop bersarang; jumlah perbandingan sekitar n(n-1)/2. |
| Linear Search ID | O(n) | O(1) | Satu traversal linked list; berhenti saat cocok. |
| Linear Search lokasi | O(n) | O(k) | Menyimpan k hasil yang cocok. |
| Traversal linked list | O(n) | O(1) | Setiap node dikunjungi sekali. |
| Append linked list | O(1) | O(1) | Memakai pointer `tail`. |
| Delete linked list | O(n) | O(1) | Perlu mencari node sebelumnya; dealokasi O(1). |
| Push stack | O(1) | O(1) | Menulis satu elemen pada indeks `top`. |
| Pop stack | O(1) | O(1) | Membaca dan menurunkan `top`. |
| Peek stack | O(1) | O(1) | Membaca elemen `top`. |
| Validasi satu record | O(1) | O(1) | Jumlah field tetap. |
| Validasi duplikasi ID dataset | O(n) rata-rata | O(n) | Hash set; alternatif manual O(n²). |
| Statistik min/max | O(n) | O(1) | Satu pass atas record valid. |
| Perhitungan M1/M2/S per record | O(1) | O(1) | Operasi aritmetika tetap. |
| Perhitungan seluruh record valid | O(n) | O(n) | Menyimpan skor pada record/snapshot. |
| Simpan/muat file | O(n) | O(n) untuk data sementara | Pemrosesan per baris. |

Dominasi biaya saat menampilkan ranking adalah Selection Sort O(n²). Dengan n = 30, biaya ini kecil dan masih sesuai untuk demonstrasi manual. Jika n bertambah besar, Selection Sort tidak efisien; namun kebutuhan tugas menetapkan sorting manual.

## 18. Keterkaitan desain dengan kebutuhan

| Kebutuhan | Bagian desain |
|---|---|
| FR-01 menu console | Bagian 12 |
| FR-02 dataset 30 record seed 42 | Bagian 4, 12, 14 |
| FR-03 validasi status | Bagian 8, 16.2 |
| FR-04 M1 | Bagian 5, 9.3, 16.3 |
| FR-05 M2 | Bagian 6, 9.4, 16.3 |
| FR-06 skor akhir | Bagian 7, 9.5, 16.3 |
| FR-07 Selection Sort | Bagian 10, 16.4, 17 |
| FR-08 Linear Search | Bagian 11, 16.5, 17 |
| FR-09 linked list dan CRUD | Bagian 3.4, 12 |
| FR-10 stack LIFO | Bagian 3.5, 12 |
| FR-11 file handling | Bagian 14, 16.6 |
| FR-12 Call Stack | Bagian 9.5, 15 |
| FR-13 presisi 2 desimal | Bagian 7, 9, 10 |
| FR-14 alasan pengecualian | Bagian 8, 10.4, 13 |
| FR-15 determinisme | Bagian 4, 14; seed 42 di Tahap 03 |

## 19. Keputusan yang masih terbuka

| Kode | Keputusan | Status |
|---|---|---|
| A-02 | Batas numerik final field dataset | Sementara; dibekukan Tahap 03. |
| A-03 | Normalisasi hanya atas record `VALID` | Perlu konfirmasi sebelum Tahap 06. |
| A-04 | Tie-break ranking ID ascending | Ditetapkan pada desain; dapat dikoreksi. |
| A-06 | Satu skenario default `S1` | Ditetapkan pada desain; perlu field eksplisit bila ada skenario lain. |

## 20. Verifikasi desain Tahap 02

Pemeriksaan yang akan dijalankan pada tahap ini:

- Keberadaan `docs/design.md` dan bagian wajib: IPO, pseudocode, menu, validasi, error handling, ranking, struktur `Candidate`/`Node`, kompleksitas.
- Enam blok Mermaid dengan header `flowchart TD`.
- Tidak ada file source C/C++.
- `PROGRESS.md` diperbarui.
- Validasi renderer Mermaid: **NOT RUN** bila `mmdc` tidak tersedia; validasi struktur source dilakukan dengan pemeriksaan statis. Hasil renderer tidak boleh diklaim PASS tanpa menjalankannya.

**Status build/test program:** `NOT RUN` — Tahap 02 hanya desain, belum ada aplikasi.
