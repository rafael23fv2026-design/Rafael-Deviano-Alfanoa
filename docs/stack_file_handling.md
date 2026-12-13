# Stack, Riwayat, dan File Handling — Tahap 09

> Cakupan: Stack LIFO manual, riwayat aktivitas/undo sederhana, simpan/muat CSV, dan pemuatan transaksional.
> Implementasi C++17 ini memakai `std::vector` sebagai penyimpanan record aktif dari Tahap 05. Tahap 04 (linked list) dan Tahap 06–08 (M1/M2/S) belum diintegrasikan, sehingga tahap ini tidak mengubah data selain record CSV.

## 1. Stack LIFO manual

File: `src/history_stack.h`, `src/history_stack.cpp`.

- Stack berbasis array tetap `HistoryEntry data_[100]` dengan indeks `top_`; bukan `std::stack`.
- `top_ == -1` berarti kosong; `top_ + 1 >= kCapacity` berarti penuh.
- Operasi:
  - `push` (`src/history_stack.cpp:3`): menolak dan mengembalikan `false` bila penuh.
  - `pop` (`src/history_stack.cpp:12`): menolak dan mengembalikan `false` bila kosong.
  - `peek` (`src/history_stack.cpp:21`): membaca elemen teratas tanpa mengubah `top_`.
  - `isEmpty`, `isFull`, `size`, `capacity`, `clear`, `at`.
- Semua operasi utama O(1). `at` hanya untuk menampilkan isi dari teratas ke bawah.

## 2. Riwayat aktivitas dan undo

File: `src/main.cpp`.

- `rememberAction` (`src/main.cpp:140`) mencatat aksi ke stack; jika stack penuh, aksi terbaru tidak dicatat dan pengguna diberi pesan.
- `showHistory` (`src/main.cpp:155`) menampilkan riwayat LIFO: aksi terbaru di nomor 1.
- `undoLast` (`src/main.cpp:173`) melakukan `pop`; bila entri memiliki snapshot, data aktif dipulihkan. Bila aksi tidak mengubah data, undo hanya melaporkan hal itu.
- Aksi yang dicatat: tampilkan record, ranking, pencarian ID/lokasi, demonstrasi Call Stack, simpan, muat, dan muat gagal.
- Snapshot hanya disimpan pada aksi **muat berhasil** karena tombol itu satu-satunya aksi pada Tahap 09 yang mengganti data aktif. Undo pada muat memulihkan dataset sebelumnya.
- LIFO nyata: setelah aksi A lalu B, `showHistory` menampilkan B di atas A; `undoLast` memproses B lebih dahulu.

## 3. Format CSV dan escaping

File: `src/csv_utils.h`, `src/file_io.cpp`.

- Header tetap sama dengan dataset Tahap 03:
  ```text
  id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed
  ```
- `escapeCsvField` (`src/csv_utils.h:6`) membungkus field dengan tanda kutip bila berisi koma, tanda kutip, `\r`, atau `\n`; tanda kutip di dalam field digandakan (`""`).
- `parseCsvLine` (`src/csv_utils.h:31`) membaca field ber-kutip dan tanda kutip ganda, sehingga simpan dan muat memakai aturan yang sama.
- Nilai numerik dataset ditulis 2 desimal agar konsisten dengan generator. Presisi perhitungan internal tetap disimpan di memori; file ini adalah file dataset, bukan file skor hasil M1/M2/S.
- `saveDatasetCsv` (`src/file_io.cpp:28`) menulis header, seluruh record, melakukan `flush`, lalu memeriksa status akhir `ofstream`. Kegagalan membuka/menulis file dilaporkan dan tidak diklaim berhasil.

## 4. Pemuatan transaksional

File: `src/file_io.cpp`, `src/dataset_loader.cpp`.

`loadDatasetTransactional` (`src/file_io.cpp:59`) memakai loader yang sudah ada untuk mem-parse ke struktur sementara, lalu menolak seluruh pemuatan bila:

- file tidak ditemukan, kosong, atau header tidak sesuai;
- jumlah field suatu baris tidak sesuai;
- ada nilai yang tidak dapat diparse, di luar rentang, atau enum tidak dikenal;
- ada field wajib kosong (`DATA_INCOMPLETE`);
- ada ID duplikat.

Record hanya disalin ke `StrictLoadResult.records` bila **semua** record `VALID` dan tidak ada error struktur. `main.cpp` baru mengganti data aktif setelah `result.ok == true`; jika gagal, data lama dipertahankan dan alasannya ditampilkan.

## 5. Penanganan error

| Kondisi | Deteksi | Respons |
|---|---|---|
| File tidak ditemukan | `ifstream` gagal | Muat ditolak; data aktif tetap. |
| File kosong | Tidak ada header | Muat ditolak; pesan "File kosong". |
| Header salah | Perbandingan header | Muat ditolak; header aktual dilaporkan. |
| Field kurang/lebih | Jumlah field ≠ 9 | Muat ditolak; nomor baris dilaporkan. |
| Numerik rusak | `stod`/`stoi` gagal atau non-finite | Record `INVALID`; muat ditolak. |
| Nilai di luar rentang | Perbandingan batas | Record `INVALID`; muat ditolak. |
| Enum tidak dikenal | Pencocokan lokasi/risiko | Record `INVALID`; muat ditolak. |
| Field wajib kosong | Pemeriksaan field | `DATA_INCOMPLETE`; muat ditolak. |
| ID duplikat | Hitungan ID | Semua record ID tersebut `INVALID`; muat ditolak. |
| Tulis gagal | Status `ofstream` | Simpan dilaporkan gagal; tidak ada klaim sukses. |
| Stack kosong | `top_ == -1` | `pop`/`peek` ditolak dengan pesan. |
| Stack penuh | `top_ + 1 >= 100` | `push` ditolak; riwayat tidak bertambah. |

## 6. Bukti pengujian

Perintah dan hasil aktual tercatat di `logs/stage09_build.log`, `logs/stage09_tests.log`, `logs/stage09_app_smoke.log`, `logs/stage09_sanitize.log`, dan `logs/stage09_audit.log`.

- Build aplikasi dan test: **PASS**, tanpa diagnostic.
- Unit test Tahap 09: **48 PASS, 0 FAIL**.
- ASan+UBSan: **PASS**, tidak ada temuan.
- Round-trip `data/dataset_synthetic.csv` → simpan → muat transaksional: 30 record, seluruh field sama.
- File field kurang, ID duplikat, enum salah, numerik rusak, kosong, header salah, dan file tidak ditemukan: seluruhnya ditolak dengan `records` kosong.
- Simpan ke direktori yang tidak ada: **gagal** dan error dilaporkan.
- Smoke test menu simpan → muat → undo → riwayat → muat gagal: **PASS**, exit 0.
- Regresi test Tahap 05: **39 PASS, 0 FAIL**.
- Audit `std::sort`, `std::find`, `std::list`, `std::stack`, dan `CallStack` palsu: tidak ditemukan.

## 7. Stack data aplikasi vs Call Stack runtime

| Aspek | Stack data aplikasi (`HistoryStack`) | Call Stack runtime (`CallTrace`) |
|---|---|---|
| Tujuan | Menyimpan riwayat aksi/undo. | Mencatat jejak pemanggilan fungsi saat program berjalan. |
| Pemilik | Variabel lokal `HistoryStack history` di `main`. | Mesin/runtime C++ mengelola frame fungsi; `CallTrace` hanya mencatat log. |
| Isi | Label aksi dan snapshot record. | Nama fungsi, kedalaman, dan fase masuk/keluar. |
| Kendali | `push`/`pop`/`peek` eksplisit oleh kode aplikasi. | Otomatis oleh pemanggilan dan `return` fungsi. |
| Batas | Kapasitas tetap 100; overflow ditolak. | Mengikuti batas call stack runtime; tidak dibuat manual. |
| LIFO | Ditunjukkan oleh riwayat dan undo. | Ditunjukkan oleh urutan `[enter]`/`[exit]` fungsi bertingkat. |

`HistoryStack` **bukan** pengganti Call Stack. Bukti Call Stack tetap berasal dari pemanggilan fungsi nyata pada `showRanking → buildRanking → calculateScores → calculateStage05Priority` (`src/call_trace.cpp`), bukan dari `std::stack` atau struktur `CallStack` buatan.

## 8. Batasan tahap ini

- Tahap 04 belum dikerjakan, sehingga data aktif masih `std::vector<Record>`, bukan linked list manual.
- Tahap 06–08 belum dikerjakan, sehingga belum ada file hasil skor M1/M2/S dan undo belum mencakup perubahan skor/CRUD.
- Undo saat ini bermakna untuk aksi muat. Aksi tampilan/pencarian/simpan hanya tercatat sebagai riwayat aktivitas.
- File dataset diserialisasi 2 desimal sesuai generator; nilai internal tetap dipakai apa adanya selama proses berjalan.
