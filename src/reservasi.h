#pragma once
#include <string>

bool hangus(int i);
int posisiAntrean(std::string nim, int idBuku);
bool bisaPinjam(int b, std::string nim);
int tampilReservasi(std::string nim);
void reservasiBuku(std::string nim);
void batalReservasi(std::string nim);
void hapusBarisReservasi(int baris);
void prosesKlaim();
void hapusReservasi(std::string nim, int idBuku);
