# Pointer, Linked List Manual, dan CRUD — K14

Dokumen ini menjelaskan implementasi Tahap 04 untuk tema pemantauan polusi udara dan analisis risiko. Implementasi utama berada di `src/candidate_list.h`, `src/candidate_list.cpp`, dan menu CRUD pada `src/main.cpp` (menu 10).

## 1. Struktur data

```cpp
struct Candidate {
    std::string id;
    std::string location;
    double concentrationA;
    double concentrationB;
    double exposureDuration;
    std::string riskCategory;
    int vulnerableCount;
    std::string dataOrigin;
    int seed;
    RecordStatus status;
    std::string statusReason;
};

struct Node {
    Candidate data;
    Node* next;
};
```

`Candidate` memakai field yang sama dengan dataset CSV K14. `Node` menyimpan satu `Candidate` dan pointer `next`. Linked list dikelola oleh `CandidateList` dengan `head_`, `tail_`, dan `size_`.

## 2. Pointer dan alamat secara konseptual

- `head_` menunjuk node pertama. Jika list kosong, `head_ == nullptr`.
- `tail_` menunjuk node terakhir. `tail_->next == nullptr`.
- Setiap node memiliki alamat sendiri. Node berikutnya diakses melalui `node->next`.
- Alamat aktual bergantung pada proses dan alokasi memori; alamat pada satu eksekusi tidak boleh dianggap tetap.
- Menu 10 pilihan 8 menampilkan peta konseptual: alamat `head`, alamat setiap node, ID, dan alamat `next`. Contoh bentuk keluaran:

```text
head = 0x...
1. node=0x... id=K14-001 next=0x...
2. node=0x... id=K14-002 next=0
```

- `nullptr` menandai akhir list. Tidak ada dereference sebelum pointer diperiksa terhadap `nullptr`.

## 3. Operasi wajib dan kompleksitas

| Operasi | Perilaku | Kompleksitas |
|---|---|---|
| `insert` | Menambah node di akhir; menolak ID kosong/duplikat | O(n) karena pemeriksaan ID |
| `traverse` | Mengunjungi node dari `head` sampai `nullptr` | O(n) |
| `findById` | Pencarian manual dengan perbandingan ID | O(n) |
| `updateById` | Mengubah data node; validasi ID baru dan duplikat | O(n) |
| `removeById` | Menghapus node awal/tengah/akhir dan menyambung ulang `next` | O(n) |
| `size` / `empty` | Melaporkan jumlah/status list | O(1) |
| `countValid` | Menghitung node berstatus `VALID` | O(n) |
| `clear` | Menghapus seluruh node | O(n) |

`insert` memakai `tail_` untuk menambah di akhir tanpa traversal, tetapi tetap melakukan pencarian ID untuk mencegah duplikat sehingga kompleksitas totalnya O(n).

## 4. Traversal dan tampilan

Traversal manual tidak memakai `std::list` atau `std::find`:

```cpp
for (const Node* node = list.head(); node != nullptr; node = node->next) {
    tampilkan(node->data);
}
```

Menu CRUD pilihan 1 memakai `CandidateList::traverse` dengan callback untuk menampilkan tabel record. Pilihan 8 menampilkan peta pointer.

## 5. Insert, update, dan delete

### Insert

1. Menolak `id` kosong.
2. Mencari ID yang sama; jika ada, insert ditolak dengan pesan `ID duplikat`.
3. Node baru dialokasikan, `next` diisi `nullptr`.
4. Jika list kosong, `head_` dan `tail_` menunjuk node baru.
5. Jika tidak, `tail_->next` diarahkan ke node baru, lalu `tail_` diperbarui.
6. `size_` bertambah satu.

### Update

1. Cari node berdasarkan ID lama.
2. Jika ID baru berbeda, periksa duplikat ID baru.
3. Ganti `node->data`; alamat node tetap.
4. ID kosong, ID tidak ditemukan, atau ID duplikat ditolak tanpa mengubah data.

### Delete

1. Telusuri list sambil menyimpan `previous`.
2. Jika node tidak ditemukan, operasi ditolak.
3. Tentukan posisi: `awal`, `tengah`, `akhir`, atau `awal (sekaligus akhir)` untuk satu node.
4. Jika node adalah `head_`, `head_ = current->next`; jika bukan, `previous->next = current->next`.
5. Jika node adalah `tail_`, `tail_ = previous`.
6. Node dihapus tepat satu kali, lalu `size_` berkurang.

## 6. Manajemen memori

- Destructor memanggil `clear`.
- `clear` menyimpan `next` sebelum `delete`, sehingga traversal tetap aman setelah node dihapus.
- Copy constructor dan copy assignment melakukan deep copy; dua list tidak berbagi node.
- Move constructor dan move assignment memindahkan `head_`, `tail_`, dan `size_`, lalu mengosongkan sumber agar tidak terjadi double free.
- Tidak ada pointer yang dipakai setelah `delete`.
- `head_` dan `tail_` diperbarui pada setiap perubahan ujung list.

## 7. Validasi dan status data

Validasi CRUD memakai aturan bersama di `src/data_rules.h`, yang juga dipakai loader CSV:

- Lokasi: `Jalan`, `Industri`, `Permukiman`, `Taman`.
- Kategori risiko: `Sangat Rendah`, `Rendah`, `Sedang`, `Tinggi`, `Sangat Tinggi`.
- Konsentrasi A: 0–500; konsentrasi B: 0–300; durasi: 0–24.
- Kelompok rentan: 0–1000; seed: 0–2147483647.
- `data_origin` wajib `SYNTHETIC`.
- ID wajib unik dan tidak kosong.

CRUD menolak input yang tidak valid atau tidak lengkap. Record yang dimuat dari CSV tetap membawa status `VALID`, `DATA_INCOMPLETE`, atau `INVALID`; record bermasalah tidak dihapus diam-diam dari list.

Loader CSV:

- Header harus sesuai.
- Baris dengan jumlah field salah dilewati, nomor baris dilaporkan, dan tidak ada record parsial yang dimasukkan.
- Nilai kosong ditandai `DATA_INCOMPLETE`; nilai di luar rentang, enum tidak dikenal, atau ID duplikat ditandai `INVALID`.
- Jika satu record sekaligus tidak lengkap dan invalid, status `INVALID` diprioritaskan.

## 8. Integrasi aplikasi

- Saat startup, 30 record CSV dimuat ke `CandidateList` dan juga ke `std::vector<Record>` untuk kebutuhan Tahap 05/09.
- Setelah operasi CRUD berhasil, `records = list.toRecords()` menjaga data aktif tetap sinkron.
- Setelah muat CSV atau undo, linked list dibangun ulang dari data aktif.
- Aksi tambah, ubah, hapus, dan kosongkan list dicatat pada `HistoryStack` dengan snapshot sebelum perubahan, sehingga dapat di-undo.
- Menu CRUD tersedia pada menu utama pilihan 10.

## 9. Bukti pengujian

- Harness `tests/stage04_tests.cpp`: 99 pemeriksaan, 0 gagal.
- Cakupan: list kosong, satu node, banyak node, copy/move, duplikat, ID tidak ditemukan, update, delete awal/tengah/akhir, delete semua node, clear, validasi field, load 30 record, konversi `Record`/`Candidate`, baris CSV rusak, dan ID duplikat pada file.
- Regresi Tahap 05 (39), Tahap 09 (48), dan Tahap 10 (69): seluruhnya PASS.
- ASan+UBSan: PASS, tanpa temuan kebocoran atau runtime error.
- Smoke test menu CRUD: tambah, ubah, cari, hapus awal/tengah/akhir, peta pointer, clear, dan count berjalan dengan exit 0.
- Audit: tidak ditemukan `std::sort`, `std::find`, `std::list`, atau `std::stack` pada source yang diaudit.

Log ringkas berada di `logs/stage04_build.log`, `logs/stage04_tests.log`, `logs/stage04_tests_detail.log`, `logs/stage04_app_crud_smoke.log`, `logs/stage04_app_default.log`, dan `logs/stage04_audit.log`.
