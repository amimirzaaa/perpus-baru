#pragma once
#include <string>

bool masihDipinjam(int i);
long long jatuhTempo(int i);
int hariTelat(int i);
int hitungDenda(int i);
int hitungSkor(std::string nim);
int batasPinjam(int skor);
std::string tingkatSkor(int skor);
int tampilPinjaman(std::string nim, bool hanyaAktif);
void pinjamBuku(std::string nim);
void kembalikanBuku(std::string nim);
void perpanjangPinjaman(std::string nim);
