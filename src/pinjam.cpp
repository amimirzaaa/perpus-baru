// Peminjaman, pengembalian, denda, dan skor
#include <iostream>
#include "buku.h"
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

long long jatuhTempo(int i) {
    long long lama = LAMA_PINJAM + pinjam[i][P_PERPANJANG] * LAMA_PERPANJANG;
    return pinjam[i][P_PINJAM] + lama * HARI;
}

int hariTelat(int i) {
    long long akhir = pinjam[i][P_KEMBALI];
    if (akhir == 0) akhir = waktuSekarang();     // belum dikembalikan
    int telat = hariKe(akhir) - hariKe(jatuhTempo(i));
    if (telat > 0) return telat;
    return 0;
}

int hitungDenda(int i) {
    int denda = hariTelat(i) * DENDA_PER_HARI;
    if (denda > DENDA_MAKS) denda = DENDA_MAKS;
    return denda;
}

// Skor mulai 100. Telat -20, kembali tepat waktu +5. Selalu di antara 0 dan 100.
int hitungSkor(string nim) {
    int skor = 100;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim) {
            if (hariTelat(i) > 0) skor -= 20;
            else if (pinjam[i][P_KEMBALI] != 0) skor += 5;
            if (skor > 100) skor = 100;
            if (skor < 0) skor = 0;
        }
    }
    return skor;
}

int batasPinjam(int skor) {
    if (skor >= 80) return MAKS_PINJAM;
    if (skor >= 50) return 2;
    return 1;
}

string tingkatSkor(int skor) {
    if (skor >= 80) return "Baik";
    if (skor >= 50) return "Cukup";
    return "Kurang";
}

int jumlahDipinjam(string nim) {
    int n = 0;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim && pinjam[i][P_KEMBALI] == 0) n++;
    }
    return n;
}

bool adaTerlambat(string nim) {
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim && pinjam[i][P_KEMBALI] == 0 && hariTelat(i) > 0) return true;
    }
    return false;
}

bool sedangDipinjam(string nim, int idBuku) {
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim && pinjam[i][P_BUKU] == idBuku && pinjam[i][P_KEMBALI] == 0) return true;
    }
    return false;
}

// Dipanggil saat admin menyerahkan buku
void catatPinjaman(string nim, int idBuku) {
    int idBaru = 1;
    if (jumlahPinjam > 0) idBaru = pinjam[jumlahPinjam - 1][P_ID] + 1;
    pinjam[jumlahPinjam][P_ID] = idBaru;
    pinjamNim[jumlahPinjam] = nim;
    pinjam[jumlahPinjam][P_BUKU] = idBuku;
    pinjam[jumlahPinjam][P_PINJAM] = waktuSekarang();
    pinjam[jumlahPinjam][P_KEMBALI] = 0;
    pinjam[jumlahPinjam][P_PERPANJANG] = 0;
    jumlahPinjam++;

    int b = cariBuku(idBuku, 0);
    bukuAngka[b][B_STOK]--;
    simpanBuku();
    simpanPinjam();
    cout << "Buku diserahkan. Jatuh tempo: " << formatTanggal(jatuhTempo(jumlahPinjam - 1)) << '\n';
}

// nim kosong = semua mahasiswa. Hasil: banyak baris yang tampil.
int tampilPinjaman(string nim, bool hanyaAktif) {
    cout << kolom("ID", 5) << kolom("NIM", 13) << kolom("Judul", 28) << kolom("Pinjam", 12)
         << kolom("Tempo", 13) << kolom("Kembali", 12) << kolom("Telat", 10) << "Denda\n";
    garis(100);
    int n = 0;
    for (int i = 0; i < jumlahPinjam; i++) {
        bool cocok = (nim == "" || pinjamNim[i] == nim);
        if (hanyaAktif && pinjam[i][P_KEMBALI] != 0) cocok = false;
        if (cocok) {
            string tempo = formatTanggal(jatuhTempo(i));
            if (pinjam[i][P_PERPANJANG] == 1) tempo += "*";
            string kembali = "-";
            if (pinjam[i][P_KEMBALI] != 0) kembali = formatTanggal(pinjam[i][P_KEMBALI]);
            cout << kolom(to_string(pinjam[i][P_ID]), 5) << kolom(pinjamNim[i], 13)
                 << kolom(judulBuku(pinjam[i][P_BUKU]), 28) << kolom(formatTanggal(pinjam[i][P_PINJAM]), 12)
                 << kolom(tempo, 13) << kolom(kembali, 12) << kolom(to_string(hariTelat(i)) + " hari", 10)
                 << "Rp" << hitungDenda(i) << '\n';
            n++;
        }
    }
    if (n == 0) cout << "(tidak ada data)\n";
    return n;
}

// Mencari pinjaman aktif milik nim. -1 = tidak ada.
int cariPinjaman(int id, string nim) {
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjam[i][P_ID] == id && pinjamNim[i] == nim && pinjam[i][P_KEMBALI] == 0) return i;
    }
    return -1;
}

// Admin menerima buku yang sudah benar-benar diserahkan mahasiswa
void terimaPengembalian() {
    string nim = input("NIM");
    if (cariMhs(nim, 0) == -1) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    if (tampilPinjaman(nim, true) == 0) return;
    int i = cariPinjaman(inputInt("ID pinjaman"), nim);
    if (i == -1) { cout << "ID pinjaman tidak valid.\n"; return; }
    if (hariKe(waktuSekarang()) < hariKe(pinjam[i][P_PINJAM])) { cout << "Majukan tanggal dulu.\n"; return; }

    pinjam[i][P_KEMBALI] = waktuSekarang();
    int b = cariBuku(pinjam[i][P_BUKU], 0);
    if (b != -1) bukuAngka[b][B_STOK]++;
    simpanBuku();
    simpanPinjam();
    cout << "Buku diterima. Denda: Rp" << hitungDenda(i) << '\n';
}

void perpanjangPinjaman(string nim) {
    if (tampilPinjaman(nim, true) == 0) return;
    int i = cariPinjaman(inputInt("ID pinjaman"), nim);
    if (i == -1) { cout << "ID pinjaman tidak valid.\n"; return; }
    if (pinjam[i][P_PERPANJANG] == 1) { cout << "Sudah diperpanjang, maksimal 1x.\n"; return; }
    if (hariTelat(i) > 0) { cout << "Sudah terlambat, tidak bisa diperpanjang.\n"; return; }
    if (jumlahAntrean(pinjam[i][P_BUKU]) > 0) { cout << "Ada antrean untuk buku ini.\n"; return; }
    pinjam[i][P_PERPANJANG] = 1;
    simpanPinjam();
    cout << "Diperpanjang " << LAMA_PERPANJANG << " hari. Jatuh tempo baru: " << formatTanggal(jatuhTempo(i)) << '\n';
}
