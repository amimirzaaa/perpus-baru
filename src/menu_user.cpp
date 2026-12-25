// Menu mahasiswa
#include <iostream>
#include "buku.h"
#include "menu_user.h"
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

void menuUser(string nim) {
    int m = cariMhs(nim, 0);
    int pilih;
    do {
        prosesKlaim();
        int skor = hitungSkor(nim);
        cout << "\n=== MENU MAHASISWA ===\n";
        if (m != -1) cout << mhs[m][M_NAMA] << '\n';
        cout << "Tanggal: " << formatTanggal(waktuSekarang()) << '\n'
             << "Skor: " << skor << " (" << tingkatSkor(skor) << ") | Batas: " << batasPinjam(skor) << " buku\n"
             << "1. Katalog/cari\n2. Buku favorit\n3. Ajukan peminjaman\n4. Pengajuan saya/batalkan\n"
             << "5. Perpanjang pinjaman\n6. Riwayat pinjaman dan denda\n0. Logout\n";
        pilih = inputInt("Pilih");
        switch (pilih) {
            case 1: katalog(); break;
            case 2: bukuFavorit(nim); break;
            case 3: ajukanPinjam(nim); break;
            case 4: pengajuanSaya(nim); break;
            case 5: perpanjangPinjaman(nim); break;
            case 6: tampilPinjaman(nim, false); break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}
