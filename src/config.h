#pragma once
#include <string>

// Nama file data
const std::string FILE_MHS       = "data/mahasiswa.txt";
const std::string FILE_USER      = "data/users.txt";
const std::string FILE_BUKU      = "data/buku.txt";
const std::string FILE_PINJAM    = "data/pinjaman.txt";
const std::string FILE_RESERVASI = "data/reservasi.txt";

// Akun admin
const std::string ADMIN_USER = "admin";
const std::string ADMIN_PASS = "admin123";

// Aturan perpustakaan
const int LAMA_PINJAM     = 7;      // hari
const int MAKS_PINJAM     = 3;      // buku per mahasiswa
const int LAMA_PERPANJANG = 7;      // hari (maksimal 1x)
const int DENDA_PER_HARI  = 1000;   // rupiah
const int BATAS_KLAIM     = 2;      // hari untuk mengambil buku reservasi
const int HARI            = 86400;  // jumlah detik dalam 1 hari

// Ukuran array (jumlah baris data paling banyak)
const int MAKS_DATA = 1000;
