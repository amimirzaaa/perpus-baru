#pragma once
#include "models.h"

bool bisaPinjam(const Data& d, const Buku& b, const std::string& nim);
int tampilReservasi(const Data& d, const std::string& nim = "");
void reservasiBuku(Data& d, const std::string& nim);
void batalReservasi(Data& d, const std::string& nim);
void hapusReservasi(Data& d, const std::string& nim, int idBuku);
