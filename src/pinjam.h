#pragma once
#include <string>

int hariTelat(int i);
int hitungDenda(int i);
int hitungSkor(std::string nim);
int batasPinjam(int skor);
std::string tingkatSkor(int skor);
int jumlahDipinjam(std::string nim);
bool adaTerlambat(std::string nim);
bool sedangDipinjam(std::string nim, int idBuku);
void catatPinjaman(std::string nim, int idBuku);
int tampilPinjaman(std::string nim, bool hanyaAktif);
void terimaPengembalian();
void perpanjangPinjaman(std::string nim);
