# Sistem Perpustakaan (C++)

Aplikasi perpustakaan berbasis terminal dengan dua sisi: **mahasiswa** dan **admin**.
Registrasi mahasiswa divalidasi terhadap database mahasiswa, sehingga hanya mahasiswa yang datanya
cocok (NIM, nama, prodi, angkatan) yang bisa membuat akun.

Proyek Final Project, Universitas AMIKOM Yogyakarta.

## Anggota Kelompok

| Nama | NIM | Modul |
|---|---|---|
| Mirza Jaka Aditya | 26.11.6844 | `auth`, `utils`, `main` |
| Rofif Nabawi | (isi NIM) | `buku`, `menu_user` |
| James Mikhael Kia Muda | (isi NIM) | `pinjam`, `reservasi`, `storage` |
| Abdul Aziz Al Atsari | (isi NIM) | `pengguna`, `menu_admin`, `config` |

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

### Admin
- Tambah, edit, dan hapus buku
- Melihat data mahasiswa beserta status akun (belum registrasi / aktif / nonaktif)
- Tambah dan edit data mahasiswa
- Aktifkan atau nonaktifkan akun, reset password, hapus akun
- Melihat semua peminjaman, peminjaman aktif, dan daftar reservasi
- Statistik ringkas di menu (jumlah buku, akun, dipinjam, terlambat, antrean)
- **Simulasi waktu** (khusus demo): memajukan tanggal sistem untuk memperlihatkan denda dan keterlambatan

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

## Skenario Demo: Simulasi Keterlambatan

Fitur simulasi menggeser tanggal sistem tanpa mengubah jam komputer. Semua perhitungan (jatuh tempo, denda,
perpanjangan) memakai satu fungsi waktu, sehingga ikut bergeser.

1. Registrasi dan login sebagai mahasiswa, lalu pinjam satu buku (menu 3). Catat jatuh tempo (7 hari).
2. Logout, login admin, buka **menu 14 (Simulasi waktu)**, pilih **1** dan majukan 10 hari.
   Tabel pinjaman aktif langsung menampilkan denda (3 hari terlambat = Rp3.000).
3. Login lagi sebagai mahasiswa tadi:
   - Pinjam buku baru: **ditolak** karena ada buku terlambat.
   - Perpanjang pinjaman: **ditolak** karena sudah lewat jatuh tempo.
   - Kembalikan buku: denda Rp3.000 ditampilkan.
4. Kembali ke admin, menu 14, pilih **2** untuk mengembalikan waktu ke normal.

Selama simulasi aktif, banner `[SIMULASI WAKTU]` tampil di setiap menu. Waktu simulasi hanya hidup selama program
berjalan dan tidak disimpan ke file. Sebelum demo, kosongkan `users.txt`, `pinjaman.txt`, dan `reservasi.txt`
agar data uji sebelumnya tidak ikut terbawa.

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
    ├── models.h         struct data (Mahasiswa, User, Buku, Pinjaman, Reservasi)
    ├── utils.*          input, hash password, format tanggal
    ├── storage.*        baca dan simpan file
    ├── auth.*           registrasi dan login
    ├── buku.*           kelola dan cari buku
    ├── pinjam.*         pinjam, kembali, perpanjang, denda
    ├── reservasi.*      antrean reservasi
    ├── pengguna.*       kelola mahasiswa dan akun (admin)
    ├── simulasi.*       simulasi waktu untuk demo
    ├── menu_user.*      menu mahasiswa
    └── menu_admin.*     menu admin
```

## Alur Kerja Program

1. Saat start, `muatData()` membaca semua file di `data/` ke memori (struct `Data`).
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
| `reservasi.txt` | `id\|nim\|id_buku\|tgl` |

`tgl_kembali = 0` berarti buku belum dikembalikan. Tanggal disimpan sebagai timestamp Unix.

## Keterbatasan

- Penyimpanan memakai file teks yang ditulis ulang tiap perubahan, cukup untuk skala kecil.
- Hash password memakai djb2 (sederhana), tidak untuk produksi.
- Akun admin tertulis di `config.h`.
- Antrean reservasi belum punya batas waktu klaim, dan admin belum bisa membatalkan reservasi.
- ID buku bisa terpakai ulang jika buku dengan ID terakhir dihapus.

## Pengembangan Selanjutnya

- Batas waktu klaim untuk reservasi
- Migrasi penyimpanan ke SQLite atau MySQL (cukup mengganti `storage.cpp`)
- Hash password yang lebih kuat (bcrypt/argon2 dengan salt)
- Antarmuka grafis
