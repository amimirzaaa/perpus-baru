#include <ctime>
#include <iostream>
#include "config.h"
#include "utils.h"
using namespace std;

// Membaca satu baris input. Tanda | diganti / karena | dipakai pemisah di file.
string input(string label) {
    cout << label << ": ";
    string s;
    if (!getline(cin, s)) exit(0);   // input habis, program berhenti
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '|') s[i] = '/';
    }
    return s;
}

// Mencari posisi awal angka (melewati spasi dan tab di depan)
int lewatiSpasi(string s) {
    int i = 0;
    while (i < (int)s.length() && (s[i] == ' ' || (s[i] >= '\t' && s[i] <= '\r'))) i++;
    return i;
}

// true jika teks diawali angka (boleh ada spasi dan tanda +/-)
bool adaAngka(string s) {
    int i = lewatiSpasi(s);
    if (i < (int)s.length() && (s[i] == '+' || s[i] == '-')) i++;
    return i < (int)s.length() && s[i] >= '0' && s[i] <= '9';
}

// Mengubah teks menjadi angka. Huruf setelah angka diabaikan.
long long keAngka(string s) {
    int i = lewatiSpasi(s);
    int tanda = 1;
    if (i < (int)s.length() && (s[i] == '+' || s[i] == '-')) {
        if (s[i] == '-') tanda = -1;
        i++;
    }
    long long hasil = 0;
    while (i < (int)s.length() && s[i] >= '0' && s[i] <= '9') {
        if (hasil < 100000000000000000LL) hasil = hasil * 10 + (s[i] - '0');
        i++;
    }
    return hasil * tanda;
}

// Meminta input terus sampai berupa angka
int inputInt(string label) {
    while (true) {
        string s = input(label);
        if (adaAngka(s)) {
            long long n = keAngka(s);
            if (n >= -2147483648LL && n <= 2147483647LL) return n;
        }
        cout << "Input harus berupa angka.\n";
    }
}

// Input kosong berarti nilai lama dipertahankan
string ubahField(string lama, string label) {
    string s = input(label + " [" + lama + "] (kosong = tetap)");
    if (s == "") return lama;
    return s;
}

// Mengacak password (algoritma djb2)
string hashPass(string s) {
    unsigned long long h = 5381;
    for (int i = 0; i < (int)s.length(); i++) {
        h = h * 33 + (unsigned char)s[i];
    }
    return to_string(h);
}

// Mengubah waktu (detik) menjadi teks tanggal-bulan-tahun.
// Memakai fungsi bawaan C++ karena perhitungan kalender.
string formatTanggal(long long t) {
    time_t waktu = t;
    char buf[16];
    strftime(buf, 16, "%d-%m-%Y", localtime(&waktu));
    return buf;
}

// Mengubah huruf besar menjadi huruf kecil
string lower(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] - 'A' + 'a';
    }
    return s;
}

// true jika "kata" ada di dalam "teks" (nested loop)
bool mengandung(string teks, string kata) {
    for (int i = 0; i + (int)kata.length() <= (int)teks.length(); i++) {
        int cocok = 0;
        while (cocok < (int)kata.length() && teks[i + cocok] == kata[cocok]) cocok++;
        if (cocok == (int)kata.length()) return true;
    }
    return false;
}

// Mengambil paling banyak "panjang" huruf pertama
string potong(string s, int panjang) {
    string hasil = "";
    for (int i = 0; i < (int)s.length() && i < panjang; i++) hasil += s[i];
    return hasil;
}

// Menambah spasi di kanan supaya kolom tabel rata
string kolom(string s, int lebar) {
    while ((int)s.length() < lebar) s += ' ';
    return s;
}

// Mencetak garis tabel
void garis(int panjang) {
    for (int i = 0; i < panjang; i++) cout << '-';
    cout << '\n';
}

// Cek apakah array sudah penuh
bool penuh(int jumlah) {
    if (jumlah < MAKS_DATA) return false;
    cout << "Data penuh.\n";
    return true;
}
