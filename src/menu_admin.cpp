// Menu admin
#include <iostream>
#include "buku.h"
#include "menu_admin.h"
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

void statistik() {
    int judul = 0, dipinjam = 0, terlambat = 0;
    for (int i = 0; i < jumlahBuku; i++) {
        if (bukuAngka[i][B_STOK] >= 0) judul++;
    }
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjam[i][P_KEMBALI] == 0) {
            dipinjam++;
            if (hariTelat(i) > 0) terlambat++;
        }
    }
    cout << "Judul buku: " << judul << " | Akun: " << jumlahUser << '/' << jumlahMhs
         << " | Dipinjam: " << dipinjam << " | Terlambat: " << terlambat << '\n';
}

void laporan() {
    cout << "\nSEMUA PEMINJAMAN\n";
    tampilPinjaman("", false);
    cout << "\nANTREAN PENGAJUAN\n";
    tampilPengajuan("");
}

void menuAdmin() {
    int pilih;
    do {
        prosesKlaim();
        cout << "\n=== MENU ADMIN ===\n";
        cout << "Tanggal: " << formatTanggal(waktuSekarang()) << '\n';
        statistik();
        cout << "-- Buku --\n1. Katalog/cari\n2. Tambah buku\n3. Edit buku\n4. Hapus buku\n"
             << "-- Mahasiswa --\n5. Daftar mahasiswa\n6. Tambah mahasiswa\n7. Edit mahasiswa\n"
             << "8. Aktif/nonaktifkan akun\n9. Reset password\n"
             << "-- Transaksi --\n10. Serahkan buku\n11. Terima pengembalian\n"
             << "12. Laporan peminjaman dan antrean\n0. Logout\n";
        pilih = inputInt("Pilih");
        switch (pilih) {
            case 1: katalog(); break;
            case 2: tambahBuku(); break;
            case 3: editBuku(); break;
            case 4: hapusBuku(); break;
            case 5: tampilUser(); break;
            case 6: tambahMahasiswa(); break;
            case 7: editMahasiswa(); break;
            case 8: ubahStatusUser(); break;
            case 9: resetPassword(); break;
            case 10: serahkanBuku(); break;
            case 11: terimaPengembalian(); break;
            case 12: laporan(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}
