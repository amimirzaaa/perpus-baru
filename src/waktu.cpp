// Simulasi tanggal: tanggal program = tanggal asli + geser
#include <ctime>
#include <iostream>
#include "config.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

long long geser = 0;   // 0 = hari ini. Kembali 0 setiap program dibuka.

long long waktuSekarang() {
    return time(0) + geser;
}

// Detik menjadi teks dd-mm-yyyy (memakai fungsi bawaan C++)
string formatTanggal(long long t) {
    time_t waktu = t;
    char hasil[16];
    strftime(hasil, 16, "%d-%m-%Y", localtime(&waktu));
    return hasil;
}

int hariDalamTahun(int tahun) {
    if ((tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0) return 366;
    return 365;
}

int hariDalamBulan(int bulan, int tahun) {
    int jumlah[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && hariDalamTahun(tahun) == 366) return 29;
    return jumlah[bulan - 1];
}

// Teks dd-mm-yyyy menjadi nomor urut hari sejak tahun 2000. -1 = tidak valid.
int nomorHari(string s) {
    if (s.length() != 10 || s[2] != '-' || s[5] != '-') return -1;
    string h = "", b = "", t = "";
    for (int i = 0; i < 2; i++) h += s[i];
    for (int i = 3; i < 5; i++) b += s[i];
    for (int i = 6; i < 10; i++) t += s[i];
    int hari = keAngka(h), bulan = keAngka(b), tahun = keAngka(t);
    if (tahun < 2000 || tahun > 2100 || bulan < 1 || bulan > 12) return -1;
    if (hari < 1 || hari > hariDalamBulan(bulan, tahun)) return -1;

    int total = hari;
    for (int i = 2000; i < tahun; i++) total += hariDalamTahun(i);
    for (int i = 1; i < bulan; i++) total += hariDalamBulan(i, tahun);
    return total;
}

// Nomor hari dari suatu waktu, supaya selisih hari tinggal dikurangkan
int hariKe(long long t) {
    return nomorHari(formatTanggal(t));
}

void ubahTanggal() {
    cout << "\nTanggal program: " << formatTanggal(waktuSekarang()) << '\n';
    cout << "Ketik +10, -3, atau dd-mm-yyyy. Enter = hari ini.\n";
    string s = input("Tanggal baru");
    if (s == "") {
        geser = 0;
    } else if (s[0] == '+' || s[0] == '-') {
        string angka = "";
        for (int i = 1; i < (int)s.length(); i++) angka += s[i];
        if (!angkaSemua(angka) || angka.length() > 4) { cout << "Format tidak valid.\n"; return; }
        long long selisih = keAngka(angka) * HARI;
        if (s[0] == '-') selisih = -selisih;
        if (hariKe(waktuSekarang() + selisih) == -1) { cout << "Di luar tahun 2000-2100.\n"; return; }
        geser += selisih;
    } else {
        int tujuan = nomorHari(s);
        if (tujuan == -1) { cout << "Format tidak valid.\n"; return; }
        geser = (long long)(tujuan - hariKe(time(0))) * HARI;
    }
    cout << "Tanggal program sekarang: " << formatTanggal(waktuSekarang()) << '\n';
}
