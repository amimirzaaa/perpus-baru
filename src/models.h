#pragma once
#include <string>
#include "config.h"

// Semua array dibuat di storage.cpp. "extern" = dipakai bersama oleh file lain.
// Array 2 dimensi seperti tabel: [baris][kolom]. Satu baris = satu data.

// Mahasiswa
const int M_NIM = 0, M_NAMA = 1, M_PRODI = 2, M_ANGKATAN = 3;
extern std::string mhs[MAKS_DATA][4];
extern int jumlahMhs;

// Akun. Kolom aktif berisi "1" (aktif) atau "0" (nonaktif)
const int U_NIM = 0, U_PASS = 1, U_AKTIF = 2;
extern std::string users[MAKS_DATA][3];
extern int jumlahUser;

// Buku: teks dan angka dipisah, nomor barisnya sama
const int B_JUDUL = 0, B_PENULIS = 1;
const int B_ID = 0, B_STOK = 1;
extern std::string bukuTeks[MAKS_DATA][2];
extern int bukuAngka[MAKS_DATA][2];
extern int jumlahBuku;

// Pinjaman. P_KEMBALI = 0 berarti belum dikembalikan
const int P_ID = 0, P_BUKU = 1, P_PINJAM = 2, P_KEMBALI = 3, P_PERPANJANG = 4;
extern std::string pinjamNim[MAKS_DATA];
extern long long pinjam[MAKS_DATA][5];
extern int jumlahPinjam;

// Antrean pengajuan (urutan baris = urutan antrean)
// R_SIAP = waktu buku mulai bisa diambil, 0 = masih menunggu
const int R_ID = 0, R_BUKU = 1, R_TGL = 2, R_SIAP = 3;
extern std::string antreNim[MAKS_DATA];
extern long long antre[MAKS_DATA][4];
extern int jumlahAntre;

// Buku favorit
extern std::string favNim[MAKS_DATA];
extern int favBuku[MAKS_DATA];
extern int jumlahFav;
