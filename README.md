# Verifikasi Pengguna Manusia (CLI) – C++ Project

Aplikasi konsol interaktif untuk verifikasi pengguna manusia berbasis C++. Program ini terdiri dari tiga tantangan sederhana yang harus diselesaikan secara berurutan: mengetik ulang kode acak, menjawab soal aritmetika mudah, dan menyalin kalimat pendek secara persis. Seluruh tantangan harus berhasil (skor 3/3) agar pengguna dinyatakan lulus verifikasi.

## Fitur Utama

- **Tiga Tahap Verifikasi:**
  1. **Ketik Ulang Kode Acak:** Pengguna diminta mengetik ulang kode acak yang ditampilkan, dengan toleransi spasi dan huruf besar/kecil.
  2. **Aritmetika Sederhana:** Pengguna harus menjawab soal penjumlahan atau pengurangan satu digit dengan hasil non-negatif.
  3. **Ketik Kalimat Persis:** Pengguna harus menyalin kalimat pendek secara identik (case-sensitive, termasuk tanda baca).

- **Batas Waktu:** Setiap tantangan memiliki batas waktu (20 detik untuk kode dan aritmetika, 25 detik untuk mengetik kalimat). Waktu dihitung sejak soal ditampilkan hingga pengguna menekan Enter.

- **Validasi Input:** Program memeriksa kebenaran jawaban, validasi angka, serta memastikan input diberikan dalam batas waktu.

- **Warna Terminal:** Output program menggunakan warna (ANSI escape sequence) agar lebih informatif dan menarik. Mendukung Windows 10+ dan terminal modern.

- **Opsi Ulang:** Jika gagal, pengguna dapat memilih untuk mengulang seluruh rangkaian verifikasi atau keluar dari aplikasi.

## Cara Menjalankan

1. **Kompilasi:**
   - Pastikan sudah terpasang compiler C++ (misal: g++ dari MinGW atau WSL).
   - Buka terminal di folder project, lalu jalankan:
     ```
     g++ utsProject.cpp -std=c++17 -O2 -o utsProject.exe
     ```

2. **Jalankan Program:**
   ```
   ./utsProject.exe
   ```
   atau di Windows:
   ```
   utsProject.exe
   ```

3. **Catatan:**
   - Untuk warna terminal di Windows, gunakan Windows 10/11 atau terminal modern (misal: VS Code Terminal, Windows Terminal).
   - Jika warna tidak muncul, program tetap berjalan normal.

## Struktur Kode

- **Header & Konstanta Warna:** Menyediakan fungsi dan konstanta untuk mengatur warna output terminal.
- **Utility Functions:** Fungsi pembantu untuk generate kode acak dan normalisasi input.
- **Challenge Functions:** Tiga fungsi utama untuk setiap tantangan verifikasi.
- **Main Program:** Mengatur alur verifikasi, evaluasi skor, dan opsi pengulangan.

## Contoh Output

```
========== Verifikasi Pengguna Manusia (CLI) ==========
Lulus jika semua 3 tahap berhasil.
==========================================
[1] Ketik ulang kode acak (abaikan spasi & huruf besar/kecil). Batas waktu: 20 detik.
Kode: AB CDE
> abcde
Berhasil. Waktu: 4.2 dtk

[2] Jawab soal aritmetika sederhana. Batas waktu: 20 detik.
Hitung: 7 + 2 = ?
> 9
Berhasil. Waktu: 2.1 dtk

[3] Ketik ulang kalimat berikut persis dalam 25 detik.
Saya manusia, bukan robot.
> Saya manusia, bukan robot.
Berhasil. Waktu: 6.5 dtk

==========================================
Skor: 3/3
Status: LULUS verifikasi. Selamat datang!
==========================================
```

## Lisensi

Proyek ini bebas digunakan untuk pembelajaran dan pengembangan lebih lanjut.

## Kontribusi

Silakan fork, clone, dan pull request jika ingin menambah fitur atau memperbaiki bug. Jangan lupa untuk memberi bintang ⭐ jika proyek ini bermanfaat!

---
