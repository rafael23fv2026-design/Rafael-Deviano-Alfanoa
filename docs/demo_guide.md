# Panduan Demo 8–12 Menit — K14

> Demo memperlihatkan fitur yang benar-benar ada. `S` dan ranking final belum terintegrasi di menu; modul M1/M2 hanya tersedia sebagai unit test terpisah. Jangan menampilkan angka skor yang tidak dihitung di app/menu/demo web.
> Semua data sintetis. Tidak ada identitas nyata, token, atau kredensial dalam demo.

## Persiapan (sebelum waktu demo)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  src/call_trace.cpp src/candidate_list.cpp src/dataset_loader.cpp \
  src/file_io.cpp src/history_stack.cpp src/ranking.cpp src/search.cpp \
  src/stage05.cpp src/main.cpp -o app
./validate_data
```

Pastikan `data/dataset_synthetic.csv` ada dan `./app` dapat dibuka. Siapkan terminal dengan font cukup besar. Demo web opsional; siapkan server lokal:

```bash
python3 -m http.server 8000 --directory web
```

## Alokasi waktu

| Waktu | Bagian | Bukti yang ditunjukkan |
|---|---|---|
| 0:00–0:45 | Pembukaan dan status | Tujuan, dataset 30, batas M1/M2/S |
| 0:45–1:45 | Build dan load | Build C++17, 30 record, 30 VALID |
| 1:45–2:30 | Validasi/status | Tabel record, alasan status, validator |
| 2:30–4:00 | CRUD linked list | Tambah/lihat/ubah/hapus, pointer map |
| 4:00–5:00 | Searching | Cari ID dan lokasi, jumlah perbandingan |
| 5:00–6:00 | Sorting/ranking prioritas | Selection Sort, tie-break ID |
| 6:00–7:00 | Call Stack | Jejak masuk/keluar dan kedalaman |
| 7:00–8:00 | Stack LIFO/undo | Riwayat, undo, snapshot |
| 8:00–9:00 | Simpan/muat | Round-trip 30 record, muat rusak ditolak |
| 9:00–10:30 | Demo web | Tabel, validasi, search, sorting prioritas |
| 10:30–12:00 | Batas dan penutup | M1/M2/S NOT RUN, parity parsial, publish blocked |

## 1. Pembukaan (0:00–0:45)

Ucapkan:

- Proyek K14 memakai dataset sintetis 30 record, seed 42.
- Implementasi utama C++17; demo web statis bukan pengganti C++.
- Modul M1/M2 lolos unit test terpisah, tetapi `S` belum terintegrasi ke menu; ranking yang ditampilkan adalah prioritas sementara.

Jangan mengklaim skor akhir atau validitas empiris.

## 2. Build dan load (0:45–1:45)

Jalankan build dari README, lalu:

```bash
./app
```

Tunjukkan header:

```text
Dataset: data/dataset_synthetic.csv
Total record: 30, VALID: 30
Linked list: 30 node, VALID: 30
```

Pilih menu `1` untuk tabel semua record. Tekankan kolom status dan alasan bila ada.

## 3. Validasi (1:45–2:30)

Jalankan:

```bash
./validate_data
```

Tunjukkan ringkasan:

- 30 record, seluruhnya VALID.
- 49 pemeriksaan PASS, 0 FAIL, 5 `NOT RUN`.
- Edge `K14-004`, `K14-011`, tie `K14-001`/`K14-005`.
- Outlier IQR dijelaskan sebagai edge yang disengaja.

Sebutkan bahwa 5 `NOT RUN` adalah ringkasan `S`/sensitivitas dan integrasi M1/M2 pada validator lama, bukan kegagalan tersembunyi. Modul M1/M2 sudah punya unit test terpisah (64 dan 57 PASS).

## 4. CRUD linked list (2:30–4:00)

Pilih menu `10`, lalu:

1. `1` — tampilkan semua node.
2. `8` — tampilkan peta pointer `head`, `node`, `next`, dan `nullptr`.
3. `3` — cari `K14-011`; tunjukkan alamat node.
4. `2` — tambah record contoh:
   - ID `K14-031`
   - Lokasi `Jalan`
   - A `200.00`
   - B `100.00`
   - Durasi `10.00`
   - Risiko `Sedang`
   - Rentan `400`
   - Data origin `SYNTHETIC`
   - Seed `42`
5. `4` — ubah `K14-031`, misalnya durasi menjadi `11.00`.
6. `5` — hapus `K14-031`; jelaskan posisi node.
7. `0` — kembali.

Tunjukkan bahwa node baru dialokasikan dan dihapus tanpa crash. Jangan menekankan data tambahan sebagai data utama; dataset default tetap 30.

## 5. Searching (4:00–5:00)

Pilih menu `3`, cari `K14-011`. Tunjukkan:

- Ditemukan.
- Jumlah perbandingan 11.

Pilih menu `3` lagi, cari `K14-999`. Tunjukkan tidak ditemukan, 30 perbandingan.

Pilih menu `4`, cari `industri` (huruf kecil). Tunjukkan 8 kecocokan dan pencarian case-insensitive.

## 6. Sorting dan ranking prioritas (5:00–6:00)

Pilih menu `2`. Jelaskan:

- Selection Sort manual, bukan `std::sort`.
- Urutan prioritas menurun, tie-break ID menaik.
- Peringkat 1 `K14-011`; peringkat terakhir `K14-004` pada dataset ini.
- Skor 100/50/0 adalah rubrik kategori risiko, **bukan** M1/M2/S.

Jangan menyebut ini ranking final.

## 7. Call Stack (6:00–7:00)

Pilih menu `5`. Tunjukkan jejak:

```text
[enter] showRanking (depth 0)
[enter] buildRanking (depth 1)
[enter] calculateScores (depth 2)
[enter] calculateStage05Priority (depth 3)
[exit ] calculateStage05Priority (depth 3)
...
```

Jelaskan bahwa ini pemanggilan fungsi C++ nyata, bukan `std::stack` atau simulasi `CallStack`.

## 8. Stack LIFO dan undo (7:00–8:00)

Lakukan beberapa aksi, misalnya menu `1`, `3` (cari ID), lalu `8` untuk riwayat. Tunjukkan aksi terbaru di atas.

Pilih `9` untuk undo. Jelaskan:

- Riwayat memakai `HistoryStack` array kapasitas 100.
- Undo hanya mengubah data jika entri memiliki snapshot (misalnya muat berhasil atau CRUD).
- Stack LIFO berbeda dari Call Stack runtime.

## 9. Simpan/muat (8:00–9:00)

Pilih menu `6`, simpan ke:

```text
/tmp/opencode/k14_demo_saved.csv
```

Pilih menu `7`, muat file yang sama. Tunjukkan:

```text
Berhasil memuat 30 record ...
Data aktif sekarang: 30 record, VALID: 30.
```

Pilih `8` untuk riwayat, lalu `9` untuk undo muat. Jelaskan muat bersifat transaksional: file rusak/duplikat ditolak dan data lama dipertahankan.

## 10. Demo web (9:00–10:30)

Jika server lokal aktif, buka `http://localhost:8000/`.

Tunjukkan:

- Banner bahwa ini demo statis, bukan binary C++.
- Tabel 30 record dan status.
- Pencarian ID/lokasi dengan Linear Search.
- Tombol Selection Sort prioritas sementara.
- Laboratorium validasi: coba durasi kosong → `DATA_INCOMPLETE`; A `600` → `INVALID`; ID `K14-001` duplikat → `INVALID`.

Jangan mengklaim demo web menghitung M1/M2/S. Panel skor menampilkan `NOT RUN`.

## 11. Batas dan penutup (10:30–12:00)

Sampaikan jujur:

- `S`, ranking final, dan parity skor pada web **belum ada** (integrasi Tahap 08 belum).
- Modul M1/M2 lolos unit test terpisah (64 dan 57 PASS), tetapi belum di menu.
- Parity subset yang sudah ada: 15 vector, diff 0; skor `NOT RUN`.
- Demo web belum dideploy; `WEB_DEMO_URL.txt` berstatus `NOT VERIFIED`.
- Publikasi `PUBLISH_BLOCKED` karena belum ada persetujuan eksplisit.
- Tidak ada klaim empiris, fairness, diagnosis, atau standar profesional.

## Perintah cepat

```bash
./app
./validate_data
./stage04_tests
./stage05_tests
./stage09_tests
./stage10_tests
./stage12_parity_tests
node tests/stage12_parity.js
```

## Jika ada pertanyaan

| Pertanyaan | Jawaban singkat |
|---|---|
| Mengapa ranking bukan skor akhir? | Karena M1/M2/S belum diimplementasikan. |
| Apakah data nyata? | Tidak; 30 record sintetis seed 42. |
| Apakah web menjalankan C++? | Tidak; web statis, C++ tetap implementasi utama. |
| Apakah M1/M2 diuji? | Ya, unit test terpisah 64 dan 57 PASS; belum terintegrasi menu/`S`. |
| Apakah sudah online? | Belum; publikasi belum disetujui dan URL belum diverifikasi. |
