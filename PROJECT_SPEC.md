# PROJECT_SPEC — K14 Pemantauan Polusi Udara dan Analisis Risiko

> Status dokumen: hasil Tahap 01 (analisis kebutuhan dan spesifikasi). Belum ada kode fitur yang dibuat.
> Dokumen ini adalah rancangan simulasi UAS, bukan kebijakan resmi, standar keselamatan, diagnosis, rekomendasi klinis/agronomi, atau bukti empiris.

## 1. Identitas dan pencocokan kelompok

| Atribut | Nilai |
|---|---|
| Kode kelompok | **K14** |
| Tema | **Pemantauan polusi udara dan analisis risiko** |
| Modul | **M1-Konsentrasi** dan **M2-Risiko** |
| Formula akhir | **`S = 0.50M1 + 0.50M2`** |
| Bahasa implementasi utama | **C++17**, compiler `g++`, standard library |
| Dataset | Tepat **30 record sintetis**, default seed **42** |

### 1.1 Sumber dan bukti pencocokan

| Sumber yang diperiksa | Isi yang dicocokkan | Hasil |
|---|---|---|
| `00_README (1).md` | Kode kelompok K14, tema pemantauan polusi udara dan analisis risiko | Cocok |
| `01_analisis_spesifikasi.md` | Kode K14, modul M1/M2, formula `S`, indikator, bobot, rubrik | Cocok |
| Dokumen sumber pembagian kelompok lain | Pencarian di workspace/repository tidak menemukan file terpisah | **Tidak ditemukan** |
| Workbook data dictionary (`.xlsx`, `.csv`, atau sejenis) | Pencarian di workspace/repository tidak menemukan workbook | **Tidak ditemukan** |

**Kesimpulan:** kode **K14** dan tema **Pemantauan polusi udara dan analisis risiko** konsisten antara README dan spesifikasi Prompt 01. Karena dokumen pembagian kelompok dan workbook data dictionary tidak tersedia di workspace, definisi pada `01_analisis_spesifikasi.md` dijadikan sumber otoritatif untuk Tahap 01. Tahap 03 wajib mencocokkan kembali definisi ini dengan data dictionary generator dan mencatat setiap perbedaan.

Catatan: README di repository bernama `00_README (1).md`; dokumen tersebut diperlakukan sebagai `00_README.md` pada instruksi kerja.

## 2. Masalah

Pemantauan polusi udara mensimulasikan banyak record pengukuran dengan dua parameter konsentrasi berbeda satuan, lokasi pengukuran, durasi paparan, kategori risiko, dan jumlah kelompok penerima rentan. Data mentah tidak dapat langsung dibandingkan karena satuan dan arah skor berbeda. Diperlukan aplikasi console yang:

1. Menyimpan tepat 30 record sintetis yang reproducible.
2. Memvalidasi kelengkapan dan rentang data sebelum perhitungan.
3. Menghitung skor indikator M1 dan M2 secara terpisah dan transparan.
4. Menggabungkan skor menjadi nilai akhir dan ranking yang dapat diaudit.
5. Mendemonstrasikan enam materi algoritma secara manual, bukan melalui pengganti dari standard library.

## 3. Tujuan

- Menyediakan aplikasi console C++17 modular untuk mengelola dataset polusi udara sintetis.
- Menghitung skor M1, M2, dan skor akhir `S` sesuai bobot yang ditetapkan tanpa mengubah bobot.
- Menampilkan ranking hanya dari record berstatus `VALID`.
- Mendemonstrasikan Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, dan Call Stack melalui fungsi aplikasi nyata.
- Menyediakan bukti pengujian, dokumentasi, dan audit yang jujur serta dapat direproduksi.

## 4. Aktor

| Aktor | Peran |
|---|---|
| Operator aplikasi (mahasiswa/pengguna console) | Menjalankan menu, menghasilkan atau memuat dataset, mengelola record, menghitung skor, mencari, mengurutkan, melihat ranking, dan menyimpan hasil. |
| Dosen/auditor | Memeriksa source C++17, dokumentasi, log pengujian, kesesuaian bobot, penggunaan algoritma manual, dan bukti hasil. |
| Pengembang/tim K14 | Mengimplementasikan, menguji, dan mendokumentasikan aplikasi secara bertahap sesuai urutan Prompt 01–12. |

## 5. Ruang lingkup

### 5.1 Termasuk dalam ruang lingkup

- Aplikasi console/menu teks C++17 yang dapat dikompilasi dengan `g++`.
- Dataset sintetis tepat 30 record, default seed 42, seluruhnya fiktif.
- Validasi status record: `VALID`, `DATA_INCOMPLETE`, dan `INVALID`.
- Perhitungan skor indikator M1 dan M2, agregasi modul, skor akhir, dan ranking.
- Sorting manual (Selection Sort) dan Searching manual (Linear Search).
- Pointer eksplisit, Linked List manual untuk data/CRUD, Stack LIFO manual untuk riwayat, dan Call Stack melalui pemanggilan fungsi bertingkat.
- File handling untuk menyimpan/memuat dataset dan hasil.
- Dokumentasi Markdown, `PROGRESS.md`, log pengujian, `TEST_PARITY.md`, dan demo web statis pada tahap akhir.

### 5.2 Tidak termasuk dalam ruang lingkup

- Data sensor nyata, koneksi API kualitas udara, atau data warga/pasien/pelanggan nyata.
- Klaim standar kualitas udara resmi, diagnosis kesehatan, rekomendasi klinis, atau kebijakan keselamatan.
- Layanan berbayar, API key berbayar, database/hosting berbayar, atau aktivasi billing.
- Autentikasi pengguna, multi-user server, GUI desktop, aplikasi mobile, atau backend web.
- Machine learning, model prediksi eksternal, atau AI provider selain Big Pickle melalui OpenCode untuk proses pengerjaan.
- Penggunaan `std::sort`, `std::find`, `std::list`, atau `std::stack` sebagai pengganti implementasi manual.
- Publikasi repository/pages tanpa persetujuan eksplisit pengguna.

## 6. Fitur inti

| Kode | Fitur inti | Ringkasan |
|---|---|---|
| FI-01 | Dataset sintetis 30 record | Generator C++17 menghasilkan tepat 30 record fiktif dengan seed default 42 dan hasil reproducible. |
| FI-02 | Validasi record | Menetapkan `VALID`, `DATA_INCOMPLETE`, atau `INVALID` sebelum perhitungan. |
| FI-03 | Perhitungan M1 | Menghitung skor konsentrasi A, konsentrasi B, lokasi, lalu agregasi M1. |
| FI-04 | Perhitungan M2 | Menghitung indeks paparan gabungan, kategori risiko, kelompok rentan, lalu agregasi M2. |
| FI-05 | Skor akhir dan ranking | Menghitung `S = 0.50M1 + 0.50M2`; hanya record `VALID` yang diranking. |
| FI-06 | Sorting manual | Selection Sort manual untuk ranking skor akhir. |
| FI-07 | Searching manual | Linear Search manual untuk pencarian record berdasarkan ID atau kriteria yang ditetapkan. |
| FI-08 | Linked List dan CRUD | Tambah, baca, ubah, hapus, dan traversal record menggunakan linked list manual. |
| FI-09 | Stack LIFO dan riwayat | Riwayat aksi/undo menggunakan stack manual berbasis array atau pointer. |
| FI-10 | File handling | Simpan/muat dataset, status, skor, dan ranking ke file teks. |
| FI-11 | Menu console | Menu teks terintegrasi untuk seluruh fitur utama. |
| FI-12 | Call Stack | Perhitungan bertingkat dengan pencatatan kedalaman/urutan pemanggilan fungsi. |

## 7. Non-fitur

- Tidak ada integrasi sensor atau API eksternal.
- Tidak ada penyimpanan data pribadi, identitas nyata, atau data sensitif.
- Tidak ada rekomendasi medis/agronomi resmi atau klaim keselamatan.
- Tidak ada penggunaan layanan berbayar atau ketergantungan pada kredensial.
- Tidak ada pemanggilan provider/model AI lain saat pengerjaan.
- Tidak ada penggunaan algoritma pengganti dari standard library untuk kebutuhan materi wajib.
- Tidak ada pembulatan skor indikator sebelum agregasi.
- Tidak ada record `DATA_INCOMPLETE` atau `INVALID` di ranking akhir.

## 8. Kebutuhan fungsional

| Kode | Kebutuhan fungsional | Kriteria dapat diuji |
|---|---|---|
| FR-01 | Program menyediakan menu console teks. | Pengguna dapat memilih seluruh fitur utama tanpa mengedit source. |
| FR-02 | Program menghasilkan tepat 30 record sintetis dengan seed default 42. | Dua kali generate dengan seed sama menghasilkan dataset identik; jumlah record selalu 30. |
| FR-03 | Program memvalidasi setiap record sebelum perhitungan. | Setiap record memiliki status `VALID`, `DATA_INCOMPLETE`, atau `INVALID` beserta alasan singkat. |
| FR-04 | Program menghitung skor indikator M1. | Skor A, B, lokasi, dan M1 ditampilkan; bobot 50/30/20 digunakan. |
| FR-05 | Program menghitung indeks paparan gabungan dan skor M2. | Indeks paparan memakai 0.5 rata-rata skor A/B + 0.5 skor durasi; bobot 40/35/25 digunakan. |
| FR-06 | Program menghitung skor akhir `S`. | `S = 0.50M1 + 0.50M2` diterapkan hanya untuk record `VALID`. |
| FR-07 | Program membuat ranking dengan Selection Sort manual. | Ranking urut skor akhir menurun; tie-break ID ascending; tidak memakai `std::sort`. |
| FR-08 | Program mencari record dengan Linear Search manual. | Pencarian ID/kriteria mengembalikan record yang tepat atau pesan tidak ditemukan; tidak memakai `std::find`. |
| FR-09 | Program mengelola record melalui Linked List manual dan CRUD. | Create, read, update, delete, dan traversal berjalan serta node dialokasikan/dibebaskan dengan benar. |
| FR-10 | Program menyimpan riwayat aksi dengan Stack LIFO manual. | Operasi push/pop/peek mengikuti LIFO; riwayat dapat ditampilkan; tidak memakai `std::stack`. |
| FR-11 | Program menyimpan dan memuat data dari file. | Dataset/status/skor dapat disimpan lalu dimuat kembali tanpa kehilangan struktur penting. |
| FR-12 | Program mendemonstrasikan Call Stack melalui fungsi bertingkat. | Jejak pemanggilan menunjukkan urutan masuk/keluar dan kedalaman fungsi perhitungan. |
| FR-13 | Presisi internal dipertahankan dan tampilan skor 2 desimal. | Perhitungan memakai nilai presisi internal; hanya tampilan yang diformat 2 desimal. |
| FR-14 | Program menampilkan alasan pengecualian record. | Record `DATA_INCOMPLETE`/`INVALID` tidak dihitung dan tidak masuk ranking, dengan alasan yang dapat dibaca. |
| FR-15 | Program reproducible dan deterministik. | Seed sama, algoritma sama, dan input sama menghasilkan urutan/skor yang sama. |

## 9. Kebutuhan nonfungsional

| Kode | Kebutuhan nonfungsional |
|---|---|
| NFR-01 | Implementasi utama C++17, dikompilasi dengan `g++`, hanya memakai standard library. |
| NFR-02 | Sorting, searching, linked list, dan stack diimplementasikan manual; dilarang menggantinya dengan `std::sort`, `std::find`, `std::list`, atau `std::stack`. |
| NFR-03 | Dataset tepat 30 record sintetis; tidak ada data nyata; seed default 42; reproducible. |
| NFR-04 | Struktur kode modular, mudah dibaca, dikompilasi, dijalankan, diuji, dan didemonstrasikan. |
| NFR-05 | Tidak ada token, password, API key, secret, atau kredensial di source, konfigurasi, dokumentasi, commit, atau repository. |
| NFR-06 | Tidak bergantung pada layanan berbayar atau koneksi jaringan saat runtime. |
| NFR-07 | Presisi internal tidak dibulatkan sebelum agregasi; tampilan skor memakai 2 desimal. |
| NFR-08 | Kompleksitas Selection Sort O(n²) dan Linear Search O(n) dapat dijelaskan; dengan n=30 kinerja memadai. |
| NFR-09 | Setiap hasil build/test dicatat aktual sebagai `PASS`, `FAIL`, atau `NOT RUN`; tidak boleh dikarang. |
| NFR-10 | Dokumentasi dan bukti pengujian tersedia untuk audit dosen. |
| NFR-11 | Pekerjaan mengikuti batas gratis; jika Big Pickle/kuota Codespaces bermasalah, lakukan FULL STOP. |
| NFR-12 | Perubahan dilakukan bertahap; baca file sebelum mengubah dan perbarui `PROGRESS.md` berdasarkan bukti aktual. |

## 10. Input, proses, dan output

| Tahap | Uraian |
|---|---|
| **Input** | Perintah menu; dataset sintetis 30 record (ID, lokasi, konsentrasi A, konsentrasi B, durasi paparan, kategori risiko, jumlah kelompok rentan); kata kunci pencarian; data CRUD; nama file simpan/muat. |
| **Proses** | Validasi status record → pemisahan record valid → normalisasi min–maks per indikator → perhitungan skor indikator → agregasi M1/M2 → skor akhir `S` → ranking Selection Sort → pencarian Linear Search → pencatatan riwayat Stack → penyimpanan file → pencatatan Call Stack. |
| **Output** | Menu dan tabel console; status serta alasan record; skor indikator dan modul; skor akhir; ranking record `VALID`; hasil pencarian; riwayat aksi; file dataset/hasil; jejak pemanggilan fungsi; log pengujian. |

## 11. Definisi indikator, satuan, bobot, arah, dan formula

### 11.1 Tabel indikator (disalin dari spesifikasi K14; bobot tidak diubah)

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Konsentrasi polutan indeks A | 50% | unit sintetis | URGENCY | Konsentrasi lebih tinggi mendapat skor urgensi lebih tinggi; satuan/parameter A didefinisikan. |
| M1 | Konsentrasi polutan indeks B | 30% | unit sintetis | URGENCY | Parameter B berbeda dari A; normalisasi terpisah. |
| M1 | Lokasi pengukuran | 20% | kategori | CATEGORY | Jalan=75; industri=100; permukiman=60; taman=25; bobot skenario. |
| M2 | Indeks paparan gabungan | 40% | skor 0–100 | URGENCY | Formula terpisah; asumsi generator: 0.5×rata-rata skor konsentrasi A/B + 0.5×skor durasi paparan. |
| M2 | Kategori risiko simulasi | 35% | kategori | URGENCY | Sangat rendah=0; rendah=25; sedang=50; tinggi=75; sangat tinggi=100. |
| M2 | Kelompok penerima rentan | 25% | jumlah sintetis | URGENCY | Jumlah lebih besar mendapat skor lebih tinggi; bukan data individu nyata. |

### 11.2 Total bobot

| Modul | Perhitungan | Total |
|---|---|---:|
| M1 | 50% + 30% + 20% | **100%** |
| M2 | 40% + 35% + 25% | **100%** |

### 11.3 Formula agregasi

Untuk setiap modul:

```text
M = Σ((bobot indikator / 100) × skor indikator 0–100)
```

Perhitungan K14:

```text
M1 = 0.50 × S_A + 0.30 × S_B + 0.20 × S_lokasi
I_paparan = 0.50 × ((S_A + S_B) / 2) + 0.50 × S_durasi
M2 = 0.40 × I_paparan + 0.35 × S_risiko + 0.25 × S_rentan
S = 0.50 × M1 + 0.50 × M2
```

Keterangan:

- `S_A`: skor konsentrasi polutan indeks A setelah normalisasi URGENCY.
- `S_B`: skor konsentrasi polutan indeks B setelah normalisasi URGENCY terpisah.
- `S_lokasi`: skor rubrik kategori lokasi, langsung 0–100.
- `I_paparan`: indeks paparan gabungan 0–100.
- `S_durasi`: skor durasi paparan setelah normalisasi URGENCY.
- `S_risiko`: skor rubrik kategori risiko simulasi, langsung 0–100.
- `S_rentan`: skor jumlah kelompok penerima rentan setelah normalisasi URGENCY.
- `M1`, `M2`, `S`: nilai 0–100 dengan presisi internal dipertahankan.

### 11.4 Aturan konversi dan normalisasi

- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: diperlakukan seperti BENEFIT untuk tingkat urgensi; nilai lebih besar = prioritas lebih tinggi.
- Jika `max == min`, skor indikator tersebut ditetapkan **50** untuk seluruh record dan alasannya dijelaskan.
- Ordinal urgency level 0–4 dipetakan ke `0, 25, 50, 75, 100`.
- Ordinal cost level 0–4 dipetakan ke `100, 75, 50, 25, 0` (K14 tidak memiliki indikator COST, aturan ini hanya dicatat untuk kepatuhan).
- Normalisasi min–maks dilakukan di antara record dalam satu dataset dan satu skenario yang sama; tidak membandingkan skor lintas kelompok.
- Normalisasi parameter A dan B dilakukan terpisah karena satuan/parameter berbeda.
- Tidak menjumlahkan konsentrasi beda satuan.
- Kategori memakai rubrik eksplisit: lokasi `Jalan=75, Industri=100, Permukiman=60, Taman=25`; risiko `Sangat Rendah=0, Rendah=25, Sedang=50, Tinggi=75, Sangat Tinggi=100`.

## 12. Data dictionary minimum dan batas validasi

Dataset Tahap 03 wajib memuat field berikut. Satuan A dan B adalah unit sintetis yang berbeda; keduanya tidak dikonversi atau dijumlahkan secara langsung.

| Field | Tipe | Nilai/rentang | Wajib | Catatan |
|---|---|---:|---|---|
| `id` | string | `K14-001` sampai `K14-030`, unik | Ya | Identitas record fiktif. |
| `lokasi` | enum | `Jalan`, `Industri`, `Permukiman`, `Taman` | Ya | Skor rubrik langsung. |
| `konsentrasi_A` | double | 0.00–500.00 unit_A | Ya | Parameter A; batas simulasi sementara. |
| `konsentrasi_B` | double | 0.00–300.00 unit_B | Ya | Parameter B; batas simulasi sementara. |
| `durasi_paparan` | double | 0.0–24.0 jam sintetis | Ya | Bukan durasi sensor nyata. |
| `kategori_risiko` | enum | `Sangat Rendah`, `Rendah`, `Sedang`, `Tinggi`, `Sangat Tinggi` | Ya | Kategori simulasi, bukan kategori resmi kualitas udara. |
| `kelompok_rentan` | integer | 0–1000 orang sintetis | Ya | Agregat sintetis, bukan data individu nyata. |

Batas numerik di atas adalah asumsi desain sementara karena workbook data dictionary tidak tersedia. Tahap 03 wajib membekukan batas final dan mencatatnya. Batas tersebut tidak boleh diklaim sebagai ambang keselamatan atau standar resmi.

## 13. Status record dan aturan pengecualian

| Status | Definisi | Contoh | Perlakuan |
|---|---|---|---|
| `VALID` | Semua field wajib ada, dapat diparse, enum dikenali, nilai dalam rentang, dan ID unik. | Semua field lengkap dan masuk akal. | Dihitung, dinormalisasi, diagregasi, dan dapat diranking. |
| `DATA_INCOMPLETE` | Ada field wajib yang kosong, tidak diketahui, atau tidak tersedia, tetapi tidak melanggar aturan parsing/rentang. | Konsentrasi B kosong atau `unknown`. | Tidak dihitung dan tidak diranking; alasan ditampilkan. |
| `INVALID` | Field tidak dapat diparse, di luar rentang, enum tidak dikenal, ID duplikat, atau nilai mustahil. | Konsentrasi negatif, durasi 30 jam, lokasi `Gudang`. | Tidak dihitung dan tidak diranking; alasan ditampilkan. |

Aturan evaluasi:

1. Periksa struktur, tipe, enum, rentang, dan keunikan ID.
2. Jika ada pelanggaran parsing/rentang/enum/duplikasi, status `INVALID`.
3. Jika tidak ada pelanggaran tetapi ada field wajib yang missing/unknown, status `DATA_INCOMPLETE`.
4. Jika tidak ada masalah, status `VALID`.
5. Jika sebuah record sekaligus tidak lengkap dan invalid, `INVALID` diprioritaskan karena pelanggaran lebih berat.
6. Data kosong/tidak diketahui **bukan** nilai 0.
7. Hanya record `VALID` yang boleh masuk normalisasi, perhitungan, ranking, dan statistik akhir.
8. Record `DATA_INCOMPLETE`/`INVALID` tetap boleh ditampilkan pada daftar data beserta status dan alasannya, tetapi dikeluarkan dari ranking.

## 14. Pemetaan enam materi RPS ke fungsi aplikasi

| Materi RPS | Implementasi nyata dalam aplikasi | Fungsi target (nama dapat disesuaikan saat implementasi) | Bukti yang akan diuji |
|---|---|---|---|
| **Sorting manual** | Selection Sort manual mengurutkan ranking berdasarkan skor akhir menurun; tie-break ID ascending. | `selectionSortRanking(RankingItem* arr, int n)` | Urutan benar untuk data normal, duplikat skor, dan data kosong; source tidak memakai `std::sort`. |
| **Searching manual** | Linear Search manual mencari record berdasarkan ID dan/atau kategori lokasi. | `linearSearchById(const Record* data, int n, const string& id)`, `linearSearchByLocation(...)` | Record ditemukan/tidak ditemukan dengan indeks benar; source tidak memakai `std::find`. |
| **Pointer** | Pointer eksplisit menunjuk record, node linked list, dan parameter perhitungan; traversal serta alokasi/dealokasi memakai pointer. | `Record*`, `RecordNode*`, `pushStack(...)` dengan pointer | Operasi pointer aman; tidak ada dereference node kosong; hasil sama dengan akses non-pointer. |
| **Linked List manual** | Singly linked list menyimpan data utama dan mendukung traversal serta CRUD. | `struct RecordNode { Record data; RecordNode* next; }`, `tambahRecord(...)`, `cariNode(...)`, `ubahRecord(...)`, `hapusRecord(...)`, `tampilkanList(...)` | Create/read/update/delete dan traversal benar; node dibebaskan; source tidak memakai `std::list`. |
| **Stack LIFO manual** | Stack berbasis array/pointer menyimpan riwayat aksi CRUD/perhitungan dan mendukung undo. | `pushRiwayat(...)`, `popRiwayat(...)`, `peekRiwayat(...)`, `tampilkanRiwayat(...)` | Urutan LIFO benar, stack kosong/penuh ditangani, undo mengembalikan aksi terakhir; source tidak memakai `std::stack`. |
| **Call Stack** | Pemanggilan fungsi bertingkat nyata untuk perhitungan skor dan pencatatan kedalaman/urutan return. | `hitungSkorAkhir()` → `hitungM2()` → `hitungIndeksPaparan()` → `normalisasiUrgensi()`, dengan `callDepth`/jejak | Jejak menunjukkan urutan pemanggilan masuk dan keluar, termasuk kedalaman; bukan simulasi struktur data stack. |

Pembagian tahap implementasi: materi Pointer dan Linked List pada Tahap 04; Sorting, Searching, dan Call Stack pada Tahap 05; Stack dan file handling pada Tahap 09.

## 15. Risiko dan mitigasi

| Risiko | Dampak | Mitigasi |
|---|---|---|
| Workbook data dictionary/pembagian kelompok tidak ditemukan | Definisi field/rentang dapat berbeda dari sumber dosen | Catat gap pada Tahap 01; gunakan spesifikasi Prompt 01; cocokkan dan bekukan saat Tahap 03; minta koreksi pengguna bila ada. |
| Salah menafsirkan cakupan normalisasi saat ada record invalid | Skor dapat bergeser | Tetapkan aturan eksplisit: hanya record `VALID` yang masuk normalisasi dan ranking; jika seluruh 30 record valid, cakupan efektif adalah 30 record. |
| Record invalid/incomplete ikut teranking | Hasil tidak sah | Validasi status sebelum perhitungan; ranking hanya menerima `VALID`; tampilkan alasan pengecualian. |
| Pembulatan terlalu awal | Skor agregat tidak akurat | Simpan `double` presisi internal; format 2 desimal hanya saat menampilkan. |
| Penggunaan `std::sort`/`find`/`list`/`stack` | Tidak memenuhi materi wajib | Implementasi manual; audit source dan pengujian grep pada tahap pengujian. |
| Data sintetis tidak reproducible | Bukti tidak dapat diulang | Gunakan seed default 42 dan algoritma generator deterministik; uji dua kali generate. |
| Data terlihat seperti data nyata | Pelanggaran etika/privasi | Gunakan ID fiktif, tidak memakai nama/alamat/identitas nyata; dokumentasikan bahwa data sintetis. |
| Batas gratis/kuota habis | Pekerjaan tidak dapat dilanjutkan | FULL STOP sesuai README; simpan progres; jangan pindah provider atau mengaktifkan biaya. |
| Secret/kredensial masuk repository | Kebocoran keamanan | Jangan menyimpan token/password/API key; audit sebelum commit/push. |
| Publikasi tanpa izin | Pelanggaran kebijakan | Jangan push/publikasikan/ubah visibility tanpa persetujuan eksplisit; catat `PUBLISH_BLOCKED` bila perlu. |
| Scope creep antar tahap | Pekerjaan tidak sesuai urutan | Satu prompt per tahap; hanya ubah file yang diperlukan; perbarui `PROGRESS.md` berdasarkan bukti. |

## 16. Batasan

- Pengerjaan hanya dengan Big Pickle melalui OpenCode selama akses gratis tersedia; dilarang memakai provider/model lain atau fallback.
- Gunakan hanya GitHub repository, Codespaces, dan layanan dalam kuota gratis; dilarang meminta kartu kredit atau mengaktifkan billing.
- Implementasi utama wajib C++17 dengan `g++`; Python tidak boleh menjadi implementasi/generator/validator utama.
- Dataset tepat 30 record fiktif, default seed 42.
- Bobot indikator tidak boleh diubah dari spesifikasi K14.
- Enam materi wajib harus tampil pada source dan bukti demonstrasi.
- Formula, bobot, dan rubrik adalah rancangan simulasi UAS, bukan kebijakan resmi atau bukti empiris.
- Jangan mengklaim build/test berhasil tanpa menjalankannya dan mencatat bukti.
- Jangan melakukan commit, push, atau publikasi tanpa permintaan/persetujuan eksplisit.

## 17. Acceptance criteria

### 17.1 Acceptance criteria Tahap 01

- [x] `PROJECT_SPEC.md` mencakup masalah, tujuan, aktor, ruang lingkup, fitur inti, non-fitur, kebutuhan fungsional/nonfungsional, input-proses-output, status data, risiko, batasan, dan acceptance criteria.
- [x] Definisi indikator, satuan, bobot, arah, formula, dan catatan khusus K14 disalin tanpa mengubah bobot.
- [x] Total bobot M1 = 100% dan M2 = 100%; formula akhir `S = 0.50M1 + 0.50M2`.
- [x] Tabel pemetaan enam materi RPS ke fungsi aplikasi nyata tersedia.
- [x] Status `VALID`, `DATA_INCOMPLETE`, dan `INVALID` didefinisikan; hanya `VALID` dapat dihitung dan diranking.
- [x] `AGENTS.md` dan `PROGRESS.md` berisi 12 tahap tersedia.
- [x] Tidak ada kode fitur C++ yang dibuat pada tahap ini.
- [x] Bias sumber (workbook tidak ditemukan) dicatat sebagai risiko, bukan diklaim tersedia.

### 17.2 Acceptance criteria produk akhir

- [ ] Tepat 30 record sintetis dihasilkan secara reproducible dengan seed 42; tidak ada identitas nyata.
- [ ] Program C++17 berhasil dikompilasi dengan `g++` dan dijalankan.
- [ ] Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, dan Call Stack terbukti pada source dan demonstrasi.
- [ ] Bobot M1/M2 tetap sesuai spesifikasi; skor hanya dihitung untuk record `VALID`.
- [ ] Skor internal presisi dan tampilan 2 desimal.
- [ ] Build, test fungsional, test algoritma, dan validasi sensitivitas dijalankan; status `PASS`/`FAIL`/`NOT RUN` dicatat dengan bukti.
- [ ] `TEST_PARITY.md` memuat minimal 5 test vector pembanding dengan hasil aktual.
- [ ] Dokumentasi, `PROGRESS.md`, dan demo web tersedia sesuai tahap akhir.
- [ ] Tidak ada token/password/API key/secret/data pribadi di repository.
- [ ] Publikasi hanya dilakukan setelah persetujuan eksplisit; `WEB_DEMO_URL.txt` hanya menyatakan URL yang sudah diuji tanpa login.

## 18. Asumsi desain yang perlu dikonfirmasi

Asumsi berikut dicatat terbuka dan bukan keputusan diam-diam. Pengguna/dosen dapat mengoreksi sebelum implementasi perhitungan dimulai.

| Kode | Asumsi | Dampak bila berubah |
|---|---|---|
| A-01 | Spesifikasi Prompt 01 menjadi sumber otoritatif karena workbook data dictionary tidak ditemukan. | Definisi field/rentang dapat disesuaikan saat workbook tersedia. |
| A-02 | Batas numerik field pada Bagian 12 bersifat sementara. | Tahap 03 wajib membekukan batas final dan memperbarui dokumen. |
| A-03 | Min–maks dihitung atas record `VALID` dalam dataset/skenario yang sama; bila semua 30 valid, cakupannya 30 record. | Jika dosen mewajibkan seluruh 30 termasuk invalid sebagai cakupan min–maks, aturan harus diubah sebelum Tahap 06. |
| A-04 | Tie-break ranking memakai ID ascending. | Urutan record dengan skor sama dapat berubah. |
| A-05 | Durasi memakai satuan jam sintetis dan kelompok rentan memakai jumlah agregat sintetis. | Satuan tampilan/validasi dapat berubah. |
| A-06 | Dataset default memakai satu skenario simulasi (`S1`); jika ada skenario lain, normalisasi dihitung terpisah per skenario. | Perlu field skenario eksplisit. |
| A-07 | K14 tidak memiliki indikator COST; aturan cost hanya dicatat dari spesifikasi umum. | Tidak ada perubahan selama tidak ada indikator cost baru. |
