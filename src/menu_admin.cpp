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
    int aktif = 0, telat = 0, antre = 0;
    for (int i = 0; i < jumlahRes; i++) {
        if (!hangus(i)) antre++;
    }
    for (int i = 0; i < jumlahPinjam; i++) {
        if (masihDipinjam(i)) {
            aktif++;
            if (hitungDenda(i) > 0) telat++;
        }
    }
    cout << "Judul buku: " << jumlahBuku << " | Mahasiswa terdaftar: " << jumlahUser << '/' << jumlahMhs
         << " | Dipinjam: " << aktif << " | Terlambat: " << telat
         << " | Antrean: " << antre << '\n';
}

// Dipakai petugas setelah menerima buku, terutama untuk akun nonaktif
void prosesPengembalian() {
    string nim = input("NIM");
    if (cariMhs(nim, 0) == -1) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    kembalikanBuku(nim);
}

void menuAdmin() {
    int pilih;
    do {
        prosesKlaim();
        cout << "\n=== MENU ADMIN ===\n";
        cout << "Tanggal: " << formatTanggal(waktuSekarang()) << '\n';
        statistik();
        cout << "1. Daftar buku\n2. Cari buku\n3. Tambah buku\n4. Edit buku\n5. Hapus buku\n"
             << "6. Daftar mahasiswa & status akun\n7. Tambah data mahasiswa\n8. Edit data mahasiswa\n"
             << "9. Aktif/nonaktifkan akun\n10. Reset password\n11. Hapus akun\n"
             << "12. Semua peminjaman\n13. Peminjaman aktif\n14. Daftar reservasi\n15. Proses pengembalian\n0. Logout\n";
        pilih = inputInt("Pilih");
        switch (pilih) {
            case 1: tampilBuku(); break;
            case 2: cariJudul(); break;
            case 3: tambahBuku(); break;
            case 4: editBuku(); break;
            case 5: hapusBuku(); break;
            case 6: tampilUser(); break;
            case 7: tambahMahasiswa(); break;
            case 8: editMahasiswa(); break;
            case 9: ubahStatusUser(); break;
            case 10: resetPassword(); break;
            case 11: hapusUser(); break;
            case 12: tampilPinjaman("", false); break;
            case 13: tampilPinjaman("", true); break;
            case 14: tampilReservasi(""); break;
            case 15: prosesPengembalian(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}
