#include "menu_user.h"
#include "buku.h"
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "simulasi.h"
#include "utils.h"
#include <iostream>
using namespace std;

void menuUser(Data& d, const string& nim) {
    Mahasiswa* m = cariMhs(d, nim);
    while (true) {
        cout << "\n=== MENU MAHASISWA: " << (m ? m->nama : nim) << " ===\n";
        bannerWaktu();
        cout << "1. Lihat daftar & status buku\n2. Cari buku\n3. Pinjam buku\n4. Kembalikan buku\n"
             << "5. Perpanjang pinjaman\n6. Reservasi buku (antre)\n7. Reservasi saya\n"
             << "8. Batalkan reservasi\n9. Riwayat pinjaman\n0. Logout\n";
        switch (inputInt("Pilih")) {
            case 1: tampilBuku(d, d.buku); break;
            case 2: cariJudul(d); break;
            case 3: pinjamBuku(d, nim); break;
            case 4: kembalikanBuku(d, nim); break;
            case 5: perpanjangPinjaman(d, nim); break;
            case 6: reservasiBuku(d, nim); break;
            case 7: tampilReservasi(d, nim); break;
            case 8: batalReservasi(d, nim); break;
            case 9: tampilPinjaman(d, nim); break;
            case 0: return;
            default: cout << "Pilihan tidak valid.\n";
        }
    }
}
