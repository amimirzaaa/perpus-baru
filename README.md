# Sistem Perpustakaan (C++)

Aplikasi perpustakaan berbasis terminal dengan dua sisi: **mahasiswa** dan **admin**.
Registrasi mahasiswa divalidasi terhadap database mahasiswa, sehingga hanya mahasiswa yang datanya
cocok (NIM, nama, prodi, angkatan) yang bisa membuat akun.

Proyek Final Project, Universitas AMIKOM Yogyakarta.

## Anggota Kelompok

| Nama | NIM | Modul |
|---|---|---|
| Abdul Aziz Al Atsari   | 26.11.6861 | `auth`, `utils`, `main` |
| James Mikhael Kia Muda | 26.11.6841 | `buku`, `menu_user` |
| Mirza Jaka Aditya      | 26.11.6844 | `pinjam`, `reservasi`, `storage` |
| Rofif Nabawi           | 26.11.6825 | `pengguna`, `menu_admin`, `config` |

## Fitur

### Mahasiswa
- Registrasi dengan validasi ke database mahasiswa, lalu login dengan password ter-hash
- Melihat daftar buku, status ketersediaan, dan panjang antrean
- Mencari buku berdasarkan judul atau penulis
- Meminjam buku (maksimal 3 buku, durasi 7 hari)
- Mengembalikan buku, dengan denda otomatis Rp1.000 per hari keterlambatan
- **Perpanjangan pinjaman** (maksimal 1x, tambahan 7 hari)
- **Reservasi buku** saat stok habis (antrean FIFO), melihat dan membatalkan reservasi
- Riwayat peminjaman

- **Skor kedisiplinan** (0-100): telat -20, tepat waktu +5. Skor 80+ boleh 3 buku, 50-79 boleh 2, di bawah 50 boleh 1
- **Batas klaim reservasi** 2 hari, lewat dari itu giliran pindah ke antrean berikutnya

### Umum (tanpa login)
- Melihat katalog buku lengkap
- Mencari buku dari judul atau penulis (juga tersedia di menu admin)

- **Ubah tanggal** (menu utama, nomor 6) untuk simulasi waktu. Saat program dibuka tanggalnya selalu hari ini
- Reservasi yang lewat batas klaim berstatus **Hangus** dan aktif lagi jika tanggal dimundurkan

### Admin
- **Proses pengembalian** (nomor 15): mencatat buku yang sudah diterima, termasuk dari akun nonaktif
- Menonaktifkan akun menghapus reservasinya, pinjaman tetap tercatat
- Tambah, edit, dan hapus buku
- Melihat data mahasiswa beserta status akun (belum registrasi / aktif / nonaktif)
- Tambah dan edit data mahasiswa
- Aktifkan atau nonaktifkan akun, reset password, hapus akun
- Melihat semua peminjaman, peminjaman aktif, dan daftar reservasi
- Statistik ringkas di menu (jumlah buku, akun, dipinjam, terlambat, antrean)

## Aturan Sistem

| Aturan | Nilai |
|---|---|
| Durasi peminjaman | 7 hari |
| Maksimal buku dipinjam | 3 per mahasiswa |
| Perpanjangan | 1x, +7 hari |
| Denda keterlambatan | Rp1.000 per hari |
| Peminjaman diblokir jika | ada buku terlambat |
| Perpanjangan ditolak jika | sudah lewat jatuh tempo, sudah pernah diperpanjang, atau buku punya antrean |

Semua nilai ini bisa diubah di `src/config.h`.

## Cara Menjalankan

Kebutuhan: compiler C++ yang mendukung C++17 (g++ versi 7 ke atas). Di Windows bisa memakai MinGW atau MSYS2.

**Dengan make (Linux, macOS, MSYS2):**
```
make run
```

**Tanpa make (misalnya Windows):**
```
g++ -std=c++17 src/*.cpp -o perpustakaan
./perpustakaan
```

> Jalankan program dari **folder utama proyek** (yang berisi `src/` dan `data/`), karena program membaca folder `data/` secara relatif.

## Akun dan Data Sampel

**Admin:** username `admin`, password `admin123`.

**Mahasiswa:** daftar lewat menu *Registrasi*, dengan data yang harus sama persis dengan database:

| NIM | Nama | Prodi | Angkatan |
|---|---|---|---|
| 26.11.6844 | Budi Santoso | Informatika | 2026 |
| 26.11.6845 | Siti Aisyah | Informatika | 2026 |
| 26.11.6846 | Andi Pratama | Informatika | 2026 |
| 26.12.4101 | Dewi Lestari | Sistem Informasi | 2026 |
| 26.12.4102 | Rizky Ramadhan | Sistem Informasi | 2026 |
| 26.13.2201 | Putri Maharani | Teknologi Informasi | 2026 |
| 25.11.5120 | Fajar Nugroho | Informatika | 2025 |
| 25.12.3315 | Nadia Safitri | Sistem Informasi | 2025 |
| 25.13.1890 | Dimas Prakoso | Teknologi Informasi | 2025 |
| 24.11.4777 | Laras Wulandari | Informatika | 2024 |

Nama dan prodi tidak peka huruf besar/kecil. Password minimal 6 karakter.

## Struktur Proyek

```
perpustakaan/
├── Makefile
├── data/
│   ├── mahasiswa.txt    database mahasiswa (master untuk validasi registrasi)
│   ├── users.txt        akun yang sudah registrasi
│   ├── buku.txt         data buku
│   ├── pinjaman.txt     transaksi peminjaman
│   └── reservasi.txt    antrean reservasi
└── src/
    ├── main.cpp         menu awal
    ├── config.h         konstanta dan aturan sistem
    ├── models.h         array data (mahasiswa, akun, buku, pinjaman, reservasi)
    ├── utils.*          input, hash password, format tanggal
    ├── storage.*        baca dan simpan file
    ├── auth.*           registrasi dan login
    ├── buku.*           kelola dan cari buku
    ├── pinjam.*         pinjam, kembali, perpanjang, denda
    ├── reservasi.*      antrean reservasi
    ├── pengguna.*       kelola mahasiswa dan akun (admin)
    ├── menu_user.*      menu mahasiswa
    └── menu_admin.*     menu admin
```

## Alur Kerja Program

1. Saat start, `muatData()` membaca semua file di `data/` ke memori (array).
2. Seluruh fitur bekerja pada data di memori.
3. Setiap ada perubahan, file terkait langsung ditulis ulang oleh fungsi `simpanXxx()`.

Modul bergantung satu arah: menu memanggil fitur, fitur memanggil `storage` dan `utils`.

## Format Data

Setiap baris adalah satu record, kolom dipisah tanda `|`.

| File | Format |
|---|---|
| `mahasiswa.txt` | `nim\|nama\|prodi\|angkatan` |
| `users.txt` | `nim\|hash_password\|aktif(1/0)` |
| `buku.txt` | `id\|judul\|penulis\|stok` |
| `pinjaman.txt` | `id\|nim\|id_buku\|tgl_pinjam\|tgl_kembali\|diperpanjang(1/0)` |
| `reservasi.txt` | `id\|nim\|id_buku\|tgl\|waktu_siap` |

`tgl_kembali = 0` berarti buku belum dikembalikan. Tanggal disimpan sebagai timestamp Unix.

## Keterbatasan

- Tiap jenis data maksimal 1000 baris (`MAKS_DATA` di `src/config.h`).
- Penyimpanan memakai file teks yang ditulis ulang tiap perubahan, cukup untuk skala kecil.
- Hash password memakai djb2 (sederhana), tidak untuk produksi.
- Akun admin tertulis di `config.h`.
- Admin belum bisa membatalkan reservasi.
- ID buku bisa terpakai ulang jika buku dengan ID terakhir dihapus.

## Pengembangan Selanjutnya

- Migrasi penyimpanan ke SQLite atau MySQL (cukup mengganti `storage.cpp`)
- Hash password yang lebih kuat (bcrypt/argon2 dengan salt)
- Antarmuka grafis
