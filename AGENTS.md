# AGENTS.md — Aturan kerja OpenCode untuk proyek K14

Dokumen ini mengikat seluruh pengerjaan di repository **K14 — Pemantauan polusi udara dan analisis risiko**. Baca `00_README (1).md`, `01_analisis_spesifikasi.md`, dan `PROJECT_SPEC.md` sebelum mengubah file.

## 1. Batas AI, provider, biaya, dan kuota

- Satu-satunya model/provider AI yang diizinkan: **Big Pickle melalui OpenCode**.
- Jangan menggunakan, menawarkan, mengonfigurasi, atau berpindah ke provider/model lain, termasuk fallback atau auto-switch.
- Gunakan Big Pickle hanya selama aksesnya benar-benar gratis dan tersedia pada akun pengguna.
- **FULL STOP** jika Big Pickle mencapai limit/kuota, kena rate limit, tidak tersedia, meminta upgrade/pembayaran/API key berbayar, atau status gratis tidak dapat dipastikan.
- Saat FULL STOP: hentikan inferensi, jangan retry berulang, jangan pindah model, jangan membuat akun baru, jangan mengaktifkan billing, jangan memasukkan kartu, dan jangan melakukan tindakan berbiaya.
- Setelah FULL STOP: simpan pekerjaan lokal, catat tahap terakhir serta alasan berhenti di `PROGRESS.md`, lalu tunggu keputusan pengguna.
- GitHub Codespaces hanya boleh dipakai dalam kuota gratis. Jika kuota habis atau ada indikasi biaya, hentikan sesi.
- Jangan meminta atau menyimpan token, password, API key, secret, atau kredensial apa pun di percakapan, source, konfigurasi, dokumentasi, commit, atau repository.

## 2. Disiplin tahap

- Kerjakan **satu prompt/tahap per instruksi**. Jangan melompati atau menggabungkan tahap tanpa permintaan eksplisit.
- Sebelum mengubah file, baca file terkait dan periksa pekerjaan yang sudah ada. Jangan menimpa tanpa alasan.
- Ubah hanya file yang diperlukan untuk tahap aktif.
- Jangan memulai coding fitur pada Tahap 01; Tahap 01 hanya dokumentasi analisis dan spesifikasi.
- Setelah setiap tahap, perbarui `PROGRESS.md` berdasarkan bukti aktual dan laporkan file yang dibuat/diubah, perintah yang dijalankan, hasil, serta masalah tersisa.
- Jangan melanjutkan ke tahap berikutnya sebelum pengguna memeriksa laporan tahap aktif.

## 3. Bahasa dan build

- Implementasi utama wajib **C++17** dengan compiler `g++` dan standard library.
- Python tidak boleh menjadi implementasi utama, generator utama, atau validator utama.
- Program utama berbasis console/menu teks, modular, dapat dikompilasi, dijalankan, diuji, dan didemonstrasikan.
- Gunakan perintah build yang eksplisit, misalnya setelah source tersedia:
  ```bash
  g++ -std=c++17 -Wall -Wextra -O2 -o app src/*.cpp
  ./app
  ```
- Jangan mengklaim kompilasi atau pengujian berhasil tanpa benar-benar menjalankannya.
- Catat status aktual sebagai `PASS`, `FAIL`, atau `NOT RUN`, beserta perintah dan log ringkas.

## 4. Larangan algoritma pengganti

Jangan memakai pengganti dari standard library untuk materi wajib:

- `std::sort` dilarang menggantikan **Sorting manual** (gunakan Selection Sort manual).
- `std::find` dilarang menggantikan **Searching manual** (gunakan Linear Search manual).
- `std::list` dilarang menggantikan **Linked List manual**.
- `std::stack` dilarang menggantikan **Stack LIFO manual**.
- **Call Stack** harus berupa pemanggilan fungsi bertingkat nyata, bukan simulasi struktur data stack.

Audit source dengan pencarian teks pada tahap pengujian dan dokumentasikan hasilnya.

## 5. Data dan perhitungan

- Dataset harus tepat **30 record**, seluruhnya fiktif, bukan data mahasiswa/warga/pasien/pelanggan nyata.
- Default random seed **42**; seed sama + algoritma sama harus menghasilkan dataset yang dapat direproduksi.
- Jangan menambahkan nama, alamat, nomor identitas, atau data pribadi nyata.
- Bobot indikator tidak boleh diubah:
  - M1: konsentrasi A 50%, konsentrasi B 30%, lokasi 20%.
  - M2: indeks paparan gabungan 40%, kategori risiko 35%, kelompok rentan 25%.
  - Total bobot setiap modul harus 100%.
- Formula akhir: `S = 0.50M1 + 0.50M2`.
- Simpan presisi internal; tampilkan skor 2 desimal; jangan membulatkan skor indikator sebelum agregasi.
- Jangan menjumlahkan konsentrasi A dan B secara langsung karena satuannya berbeda; normalisasi terpisah.
- Jika `max == min`, beri skor 50 untuk indikator tersebut dan jelaskan.
- Normalisasi min–maks hanya dalam dataset dan skenario yang sama; jangan membandingkan skor lintas kelompok.

## 6. Status data

- `VALID`: semua field wajib lengkap, dapat diparse, enum dikenali, nilai dalam rentang, dan ID unik.
- `DATA_INCOMPLETE`: ada field wajib kosong/tidak diketahui; data kosong bukan nilai 0.
- `INVALID`: nilai tidak dapat diparse, di luar rentang, enum tidak dikenal, ID duplikat, atau nilai mustahil.
- Jika record sekaligus tidak lengkap dan invalid, prioritaskan `INVALID`.
- Hanya `VALID` yang boleh dinormalisasi, dihitung, dan diranking.
- Record `DATA_INCOMPLETE`/`INVALID` tidak boleh masuk ranking akhir; tampilkan status dan alasannya.
- Ubah batas validasi final hanya dengan mencatat alasan dan memperbarui `PROJECT_SPEC.md`/`PROGRESS.md`.

## 7. Struktur dan kualitas kode

- Pertahankan gaya kode yang sudah ada dan struktur modular yang mudah diaudit.
- Gunakan pointer secara eksplisit untuk demonstrasi materi Pointer dan Linked List manual.
- Kelola memori linked list dengan benar; bebaskan node yang dihapus; hindari kebocoran memori dan dereference null.
- Hindari variabel global yang tidak perlu; gunakan parameter dan struktur data yang jelas.
- Jangan menambahkan komentar kode kecuali diminta atau diperlukan untuk menjelaskan algoritma wajib.
- Jangan menambahkan dependency eksternal yang tidak diperlukan atau berbayar.
- Jaga agar aplikasi tetap berjalan tanpa jaringan saat runtime.

## 8. File handling dan keamanan

- Simpan/muat file teks secara aman; tangani file tidak ditemukan, format salah, dan data kosong.
- Jangan menyimpan kredensial atau data pribadi di file data.
- Jangan menulis ke luar workspace/repository tanpa izin.
- Jangan commit file sementara, log rahasia, atau data yang tidak diperlukan.

## 9. Git dan publikasi

- Jangan menjalankan `git commit`, `git push`, membuat PR, mengubah visibility repository, atau mengaktifkan GitHub Pages tanpa permintaan/persetujuan eksplisit pengguna.
- Sebelum commit/push: periksa `git status`, `git diff`, dan `git log`; pastikan tidak ada secret/data pribadi.
- Jangan mengubah konfigurasi git, melewati hook, atau force-push tanpa izin.
- Repository publik dan GitHub Pages memerlukan persetujuan eksplisit. Jika belum ada izin, catat `PUBLISH_BLOCKED`.
- Jangan mengarang URL demo. `WEB_DEMO_URL.txt` hanya boleh berisi URL yang sudah diuji tanpa login.

## 10. Pelaporan dan bukti

Setiap laporan tahap minimal memuat:

1. File yang dibuat/diubah.
2. Perintah yang dijalankan.
3. Hasil aktual (`PASS`/`FAIL`/`NOT RUN`) dengan cuplikan log ringkas.
4. Masalah yang belum selesai dan keputusan yang menunggu persetujuan.
5. Status tahap di `PROGRESS.md`.

Simpan log ringkas di file (misalnya `logs/`) agar dapat diaudit. Jangan mencetak seluruh dataset atau seluruh source ke percakapan.

## 11. Definisi selesai per tahap

Sebuah tahap selesai hanya jika:

- Deliverable tahap ada dan dapat diperiksa.
- Perubahan hanya mencakup lingkup tahap tersebut.
- Pemeriksaan/uji yang relevan sudah benar-benar dijalankan dan dicatat.
- `PROGRESS.md` diperbarui.
- Laporan hasil dan bukti disampaikan kepada pengguna.
- Tidak ada klaim yang tidak didukung bukti.
