#pragma once
#include "models.h"

std::time_t jatuhTempo(const Pinjaman& p);
int hitungDenda(const Pinjaman& p);
int tampilPinjaman(const Data& d, const std::string& nim = "", bool hanyaAktif = false);
void pinjamBuku(Data& d, const std::string& nim);
void kembalikanBuku(Data& d, const std::string& nim);
void perpanjangPinjaman(Data& d, const std::string& nim);
