#pragma once
#include <string>
#include "config.h"

// Semua data disimpan dalam array. Satu BARIS = satu data, satu KOLOM = satu keterangan.
// Kata "extern" berarti array ini dibuat di storage.cpp dan dipakai bersama oleh file lain.

// mhs[i][kolom]
const int M_NIM = 0, M_NAMA = 1, M_PRODI = 2, M_ANGKATAN = 3;
extern std::string mhs[MAKS_DATA][4];
extern int jumlahMhs;

// users[i][kolom], kolom aktif berisi "1" atau "0"
const int U_NIM = 0, U_PASS = 1, U_AKTIF = 2;
extern std::string users[MAKS_DATA][3];
extern int jumlahUser;

// Buku: bagian teks dan bagian angka, nomor baris keduanya sama
const int B_JUDUL = 0, B_PENULIS = 1;
const int B_ID = 0, B_STOK = 1;
extern std::string bukuTeks[MAKS_DATA][2];
extern int bukuAngka[MAKS_DATA][2];
extern int jumlahBuku;

// Pinjaman
const int P_ID = 0, P_BUKU = 1, P_TGL_PINJAM = 2, P_TGL_KEMBALI = 3, P_PERPANJANG = 4;
extern std::string pinjamNim[MAKS_DATA];
extern long long pinjam[MAKS_DATA][5];
extern int jumlahPinjam;

// Reservasi (urutan baris = urutan antrean)
const int R_ID = 0, R_BUKU = 1, R_TGL = 2, R_SIAP = 3;   // R_SIAP = waktu buku mulai bisa diambil (0 = menunggu)
extern std::string resNim[MAKS_DATA];
extern long long res[MAKS_DATA][4];
extern int jumlahRes;
