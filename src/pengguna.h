#pragma once
#include "models.h"

User* cariUser(Data& d, const std::string& nim);
Mahasiswa* cariMhs(Data& d, const std::string& nim);
void tampilUser(const Data& d);
void tambahMahasiswa(Data& d);
void editMahasiswa(Data& d);
void ubahStatusUser(Data& d);
void resetPassword(Data& d);
void hapusUser(Data& d);
