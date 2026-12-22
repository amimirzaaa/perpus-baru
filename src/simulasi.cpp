#include "simulasi.h"
#include "pinjam.h"
#include "utils.h"
#include <algorithm>
#include <iostream>
using namespace std;

void bannerWaktu() {
    if (offsetHari())
        cout << "[SIMULASI WAKTU] Tanggal sistem: " << formatTanggal(waktuSekarang()) << " (+" << offsetHari() << " hari)\n";
}

void menuSimulasi(const Data& d) {
    while (true) {
        cout << "\n=== SIMULASI WAKTU ===\nTanggal sistem: " << formatTanggal(waktuSekarang())
             << " (+" << offsetHari() << " hari dari waktu asli)\n"
             << "1. Majukan waktu\n2. Kembali ke waktu asli\n0. Kembali\n";
        switch (inputInt("Pilih")) {
            case 1: {
                int hari = inputInt("Majukan berapa hari (1-365)");
                if (hari < 1 || hari > 365) { cout << "Di luar rentang.\n"; break; }
                majukanWaktu(hari);
                cout << "Tanggal sistem sekarang: " << formatTanggal(waktuSekarang()) << "\nPeminjaman aktif:\n";
                tampilPinjaman(d, "", true);
                break;
            }
            case 2:
                if (any_of(d.pinjam.begin(), d.pinjam.end(), [](const Pinjaman& p) { return p.tglPinjam > time(nullptr); }))
                    cout << "Peringatan: ada transaksi bertanggal simulasi. Kembalikan bukunya dulu atau reset data demo.\n";
                resetWaktu();
                cout << "Waktu kembali normal.\n";
                break;
            case 0: return;
            default: cout << "Pilihan tidak valid.\n";
        }
    }
}
