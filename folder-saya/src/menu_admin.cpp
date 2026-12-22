#include <iostream>
#include "buku.h"
#include "menu_admin.h"
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
using namespace std;

void statistik() {
    int aktif = 0, telat = 0;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (masihDipinjam(i)) {
            aktif++;
            if (hitungDenda(i) > 0) telat++;
        }
    }
    cout << "Judul buku: " << jumlahBuku << " | Mahasiswa terdaftar: " << jumlahUser << '/' << jumlahMhs
         << " | Dipinjam: " << aktif << " | Terlambat: " << telat
         << " | Antrean: " << jumlahRes << '\n';
}

void menuAdmin() {
    int pilih;
    do {
        cout << "\n=== MENU ADMIN ===\n";
        statistik();
        cout << "1. Daftar buku\n2. Tambah buku\n3. Edit buku\n4. Hapus buku\n"
             << "5. Daftar mahasiswa & status akun\n6. Tambah data mahasiswa\n7. Edit data mahasiswa\n"
             << "8. Aktif/nonaktifkan akun\n9. Reset password\n10. Hapus akun\n"
             << "11. Semua peminjaman\n12. Peminjaman aktif\n13. Daftar reservasi\n0. Logout\n";
        pilih = inputInt("Pilih");
        switch (pilih) {
            case 1: tampilBuku(); break;
            case 2: tambahBuku(); break;
            case 3: editBuku(); break;
            case 4: hapusBuku(); break;
            case 5: tampilUser(); break;
            case 6: tambahMahasiswa(); break;
            case 7: editMahasiswa(); break;
            case 8: ubahStatusUser(); break;
            case 9: resetPassword(); break;
            case 10: hapusUser(); break;
            case 11: tampilPinjaman("", false); break;
            case 12: tampilPinjaman("", true); break;
            case 13: tampilReservasi(""); break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}
