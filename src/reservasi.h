#pragma once
#include <string>

bool hangus(int i);
int posisiAntrean(std::string nim, int idBuku);
int jumlahAntrean(int idBuku);
void prosesKlaim();
void hapusBarisAntrean(int baris);
void hapusAntreanMahasiswa(std::string nim);
int tampilPengajuan(std::string nim);
void ajukanPinjam(std::string nim);
void pengajuanSaya(std::string nim);
void serahkanBuku();
