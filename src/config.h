#pragma once
#include <string>

// ===== Angka aturan perpustakaan. Ubah di sini, lalu compile ulang. =====
const int LAMA_PINJAM     = 7;      // hari
const int LAMA_PERPANJANG = 7;      // hari (hanya 1 kali)
const int MAKS_PINJAM     = 3;      // buku, untuk skor 80 ke atas
const int BATAS_AMBIL     = 1;      // hari untuk mengambil buku (paling lambat besok)
const int DENDA_PER_HARI  = 1000;   // rupiah
const int DENDA_MAKS      = 30000;  // rupiah
const int HARI            = 86400;  // jumlah detik dalam 1 hari
const int MAKS_DATA       = 1000;   // ukuran semua array

// Akun admin
const std::string ADMIN_USER = "admin";
const std::string ADMIN_PASS = "admin123";

// Nama file data
const std::string FILE_MHS     = "data/mahasiswa.txt";
const std::string FILE_USER    = "data/users.txt";
const std::string FILE_BUKU    = "data/buku.txt";
const std::string FILE_PINJAM  = "data/pinjaman.txt";
const std::string FILE_ANTREAN = "data/reservasi.txt";
const std::string FILE_FAVORIT = "data/favorit.txt";
