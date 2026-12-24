#pragma once
#include <string>

std::string input(std::string label);
bool adaAngka(std::string s);
long long keAngka(std::string s);
int inputInt(std::string label);
std::string ubahField(std::string lama, std::string label);
std::string hashPass(std::string s);
std::string formatTanggal(long long t);
std::string lower(std::string s);
bool mengandung(std::string teks, std::string kata);
std::string potong(std::string s, int panjang);
std::string kolom(std::string s, int lebar);
void garis(int panjang);
bool penuh(int jumlah);
