#pragma once
#include <ctime>
#include <string>
#include <vector>

std::string input(const std::string& label);
int inputInt(const std::string& label);
void ubahField(std::string& target, const std::string& label);
std::string hashPass(const std::string& s);
std::string formatTanggal(std::time_t t);
std::vector<std::string> split(const std::string& s, char pemisah = '|');
std::string lower(std::string s);

std::time_t waktuSekarang();
void majukanWaktu(int hari);
void resetWaktu();
int offsetHari();
