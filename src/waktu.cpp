// Pengaturan simulasi waktu: tanggal program = tanggal asli + geser
#include <ctime>
#include <iostream>
#include <string>
#include "config.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

// Selisih dari waktu asli (detik). Saat program dibuka selalu 0 = hari ini.
long long geser = 0;

long long waktuSekarang() {
    return time(0) + geser;
}

bool kabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

int hariDalamBulan(int bulan, int tahun) {
    int jumlah[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun)) return 29;
    return jumlah[bulan - 1];
}

// Mengambil angka dari teks, mulai posisi "awal" sebanyak "panjang" huruf.
// Hasil -1 jika ada yang bukan angka.
int ambilAngka(string s, int awal, int panjang) {
    int hasil = 0;
    for (int i = awal; i < awal + panjang; i++) {
        if (s[i] < '0' || s[i] > '9') return -1;
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}

// Nomor urut hari dari teks dd-mm-yyyy (dihitung sejak 2000), -1 jika tidak valid
int nomorHari(string s) {
    if (s.length() != 10 || s[2] != '-' || s[5] != '-') return -1;
    int hari = ambilAngka(s, 0, 2);
    int bulan = ambilAngka(s, 3, 2);
    int tahun = ambilAngka(s, 6, 4);
    if (tahun < 2000 || tahun > 2100 || bulan < 1 || bulan > 12) return -1;
    if (hari < 1 || hari > hariDalamBulan(bulan, tahun)) return -1;
    int total = 0;
    for (int t = 2000; t < tahun; t++) {
        if (kabisat(t)) total += 366;
        else total += 365;
    }
    for (int b = 1; b < bulan; b++) total += hariDalamBulan(b, tahun);
    return total + hari;
}

// Nomor hari dari waktu dalam detik, dipakai untuk menghitung selisih hari kalender
int hariKe(long long t) {
    return nomorHari(formatTanggal(t));
}

void ubahTanggal() {
    cout << "\nTanggal program : " << formatTanggal(waktuSekarang()) << '\n';
    cout << "Isi tanggal (dd-mm-yyyy), jumlah hari (+10 / -3), atau kosongkan untuk hari ini.\n";
    string s = input("Tanggal baru");
    if (s == "") {
        geser = 0;
    } else if (s[0] == '+' || s[0] == '-') {
        int panjang = s.length() - 1;
        int n = -1;
        if (panjang >= 1 && panjang <= 4) n = ambilAngka(s, 1, panjang);
        if (n < 0) { cout << "Format tidak valid.\n"; return; }
        if (s[0] == '-') n = -n;
        int tujuan = hariKe(waktuSekarang() + (long long)n * HARI);
        if (tujuan == -1) { cout << "Tanggal di luar rentang 2000-2100.\n"; return; }
        geser += (long long)n * HARI;
    } else {
        int tujuan = nomorHari(s);
        if (tujuan == -1) { cout << "Format tidak valid.\n"; return; }
        geser = (long long)(tujuan - hariKe(time(0))) * HARI;
    }
    cout << "Tanggal program sekarang: " << formatTanggal(waktuSekarang()) << '\n';
}
