#include "menu_admin.h"
#include "buku.h"
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "simulasi.h"
#include "utils.h"
#include <algorithm>
#include <iostream>
using namespace std;

static void statistik(const Data& d) {
    long aktif = count_if(d.pinjam.begin(), d.pinjam.end(), masihDipinjam);
    long telat = count_if(d.pinjam.begin(), d.pinjam.end(),
                          [](const Pinjaman& p) { return masihDipinjam(p) && hitungDenda(p) > 0; });
    cout << "Judul buku: " << d.buku.size() << " | Mahasiswa terdaftar: " << d.users.size() << '/' << d.mhs.size()
         << " | Dipinjam: " << aktif << " | Terlambat: " << telat
         << " | Antrean: " << d.reservasi.size() << '\n';
}

void menuAdmin(Data& d) {
    while (true) {
        cout << "\n=== MENU ADMIN ===\n";
        bannerWaktu();
        statistik(d);
        cout << "1. Daftar buku\n2. Tambah buku\n3. Edit buku\n4. Hapus buku\n"
             << "5. Daftar mahasiswa & status akun\n6. Tambah data mahasiswa\n7. Edit data mahasiswa\n"
             << "8. Aktif/nonaktifkan akun\n9. Reset password\n10. Hapus akun\n"
             << "11. Semua peminjaman\n12. Peminjaman aktif\n13. Daftar reservasi\n14. Simulasi waktu (demo)\n0. Logout\n";
        switch (inputInt("Pilih")) {
            case 1: tampilBuku(d, d.buku); break;
            case 2: tambahBuku(d); break;
            case 3: editBuku(d); break;
            case 4: hapusBuku(d); break;
            case 5: tampilUser(d); break;
            case 6: tambahMahasiswa(d); break;
            case 7: editMahasiswa(d); break;
            case 8: ubahStatusUser(d); break;
            case 9: resetPassword(d); break;
            case 10: hapusUser(d); break;
            case 11: tampilPinjaman(d); break;
            case 12: tampilPinjaman(d, "", true); break;
            case 13: tampilReservasi(d); break;
            case 14: menuSimulasi(d); break;
            case 0: return;
            default: cout << "Pilihan tidak valid.\n";
        }
    }
}
