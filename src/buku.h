#pragma once
#include "models.h"

Buku* cariBuku(std::vector<Buku>& v, int id);
const Buku* cariBuku(const std::vector<Buku>& v, int id);
std::string judulBuku(const Data& d, int id);
void tampilBuku(const Data& d, const std::vector<Buku>& v);
void cariJudul(const Data& d);
void tambahBuku(Data& d);
void editBuku(Data& d);
void hapusBuku(Data& d);
