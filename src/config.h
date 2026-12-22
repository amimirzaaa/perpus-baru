#pragma once

inline constexpr const char* FILE_MHS    = "data/mahasiswa.txt";
inline constexpr const char* FILE_USER   = "data/users.txt";
inline constexpr const char* FILE_BUKU   = "data/buku.txt";
inline constexpr const char* FILE_PINJAM = "data/pinjaman.txt";
inline constexpr const char* FILE_RESERVASI = "data/reservasi.txt";

inline constexpr const char* ADMIN_USER = "admin";
inline constexpr const char* ADMIN_PASS = "admin123";

inline constexpr int LAMA_PINJAM    = 7;     // hari
inline constexpr int MAKS_PINJAM    = 3;     // buku per mahasiswa
inline constexpr int LAMA_PERPANJANG = 7;   // hari (maksimal 1x)
inline constexpr int DENDA_PER_HARI = 1000;  // rupiah
