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
        string nama = nim;
        if (m != -1) nama = mhs[m][M_NAMA];
        cout << "\n=== MENU MAHASISWA: " << nama << " ===\n"
             << "Tanggal: " << formatTanggal(waktuSekarang()) << '\n'
             << "Skor kedisiplinan: " << skor << " (" << tingkatSkor(skor) << ") | Batas pinjam: " << batasPinjam(skor) << " buku\n"
             << "1. Lihat daftar & status buku\n2. Cari buku\n3. Pinjam buku\n4. Kembalikan buku\n"
             << "5. Perpanjang pinjaman\n6. Reservasi buku (antre)\n7. Reservasi saya\n"
             << "8. Batalkan reservasi\n9. Riwayat pinjaman\n0. Logout\n";
        pilih = inputInt("Pilih");
        switch (pilih) {
            case 1: tampilBuku(); break;
            case 2: cariJudul(); break;
            case 3: pinjamBuku(nim); break;
            case 4: kembalikanBuku(nim); break;
            case 5: perpanjangPinjaman(nim); break;
            case 6: reservasiBuku(nim); break;
            case 7: tampilReservasi(nim); break;
            case 8: batalReservasi(nim); break;
            case 9: tampilPinjaman(nim, false); break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}
