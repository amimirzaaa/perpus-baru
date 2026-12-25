// Fungsi bantu yang dipakai banyak file
#include <iostream>
#include "config.h"
#include "utils.h"
using namespace std;

// Membaca satu baris ketikan. Tanda | diganti / karena dipakai pemisah di file.
string input(string label) {
    cout << label << ": ";
    string s;
    if (!getline(cin, s)) exit(0);
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '|') s[i] = '/';
    }
    return s;
}

// true jika semua huruf adalah angka (paling banyak 12 angka)
bool angkaSemua(string s) {
    if (s == "" || s.length() > 12) return false;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// Mengubah teks "123" menjadi angka 123. Teks yang bukan angka menjadi 0.
long long keAngka(string s) {
    if (!angkaSemua(s)) return 0;
    long long hasil = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}

// Diulang sampai yang diketik berupa angka
int inputInt(string label) {
    string s = input(label);
    while (!angkaSemua(s) || s.length() > 9) {
        cout << "Input harus berupa angka.\n";
        s = input(label);
    }
    return keAngka(s);
}

// Enter saja = nilai lama dipakai lagi
string ubahField(string lama, string label) {
    string s = input(label + " [" + lama + "] (Enter = tetap)");
    if (s == "") return lama;
    return s;
}

// Mengacak password supaya tidak terbaca di file
string hashPass(string s) {
    unsigned long long h = 5381;
    for (int i = 0; i < (int)s.length(); i++) {
        h = h * 33 + s[i];
    }
    return to_string(h);
}

// Huruf besar menjadi huruf kecil
string kecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] - 'A' + 'a';
    }
    return s;
}

// NESTED LOOP: true jika "kata" ada di dalam "teks"
bool mengandung(string teks, string kata) {
    int panjangTeks = teks.length();
    int panjangKata = kata.length();
    for (int i = 0; i + panjangKata <= panjangTeks; i++) {
        int cocok = 0;
        while (cocok < panjangKata && teks[i + cocok] == kata[cocok]) cocok++;
        if (cocok == panjangKata) return true;
    }
    return false;
}

// Membuat teks pas selebar kolom tabel (dipotong atau ditambah spasi)
string kolom(string s, int lebar) {
    string hasil = "";
    for (int i = 0; i < lebar; i++) {
        if (i < (int)s.length() && i < lebar - 2) hasil += s[i];
        else hasil += ' ';
    }
    return hasil;
}

void garis(int panjang) {
    for (int i = 0; i < panjang; i++) cout << '-';
    cout << '\n';
}

bool penuh(int jumlah) {
    if (jumlah < MAKS_DATA) return false;
    cout << "Data penuh.\n";
    return true;
}
