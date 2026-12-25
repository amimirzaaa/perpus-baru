# Sistem Perpustakaan: Antrean yang Adil (C++)

## Jalankan
    g++ -std=c++17 src/*.cpp -o perpustakaan
Jalankan dari folder ini agar folder data/ ditemukan. Admin: admin / admin123

## Aturan
- Mahasiswa mengajukan peminjaman; admin menyerahkan buku (7 hari dimulai saat itu).
- Buku siap harus diambil paling lambat besok, jika tidak: Hangus.
- Denda Rp1000 per hari, maksimal Rp30000.
- Skor 80+ boleh 3 buku, 50-79 boleh 2, di bawah 50 boleh 1.

## Pembagian file
- main, auth, utils
- buku, menu_user, waktu
- pinjam, reservasi, storage
- pengguna, menu_admin, config.h, models.h
