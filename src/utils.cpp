#include "utils.h"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>
using namespace std;

string input(const string& label) {
    cout << label << ": ";
    string s;
    if (!getline(cin, s)) exit(0);
    replace(s.begin(), s.end(), '|', '/');
    return s;
}

int inputInt(const string& label) {
    while (true) {
        try { return stoi(input(label)); }
        catch (...) { cout << "Input harus berupa angka.\n"; }
    }
}

void ubahField(string& target, const string& label) {
    string s = input(label + " [" + target + "] (kosong = tetap)");
    if (!s.empty()) target = s;
}

string hashPass(const string& s) {
    uint64_t h = 5381;
    for (unsigned char c : s) h = h * 33 + c;
    return to_string(h);
}

string formatTanggal(time_t t) {
    char buf[16];
    strftime(buf, sizeof buf, "%d-%m-%Y", localtime(&t));
    return buf;
}

vector<string> split(const string& s, char pemisah) {
    vector<string> hasil;
    string item;
    istringstream ss(s);
    while (getline(ss, item, pemisah)) hasil.push_back(item);
    return hasil;
}

string lower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

static time_t offsetDetik = 0;

time_t waktuSekarang() { return time(nullptr) + offsetDetik; }
void majukanWaktu(int hari) { offsetDetik += (time_t)hari * 86400; }
void resetWaktu() { offsetDetik = 0; }
int offsetHari() { return offsetDetik / 86400; }
