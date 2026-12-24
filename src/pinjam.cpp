#include <ctime>
#include <iostream>
#include "buku.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

// Tanggal kembali 0 berarti belum dikembalikan
bool masihDipinjam(int i) {
    return pinjam[i][P_TGL_KEMBALI] == 0;
}

long long jatuhTempo(int i) {
    int lama = LAMA_PINJAM;
    if (pinjam[i][P_PERPANJANG] == 1) lama = lama + LAMA_PERPANJANG;
    return pinjam[i][P_TGL_PINJAM] + lama * HARI;
}

// Jumlah hari terlambat (selisih tanggal kalender)
int hariTelat(int i) {
    long long akhir = pinjam[i][P_TGL_KEMBALI];
    if (masihDipinjam(i)) akhir = waktuSekarang();
    int telat = hariKe(akhir) - hariKe(jatuhTempo(i));
    if (telat > 0) return telat;
    return 0;
}

// Skor kedisiplinan 0 - 100, dihitung dari riwayat pinjaman.
// Terlambat: -20. Dikembalikan tepat waktu: +5.
int hitungSkor(string nim) {
    int skor = 100;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] != nim) continue;
        if (hitungDenda(i) > 0) skor = skor - 20;
        else if (!masihDipinjam(i)) skor = skor + 5;
        if (skor > 100) skor = 100;
        if (skor < 0) skor = 0;
    }
    return skor;
}

// Skor menentukan banyak buku yang boleh dipinjam
int batasPinjam(int skor) {
    if (skor >= 80) return MAKS_PINJAM;
    if (skor >= 50) return 2;
    return 1;
}

string tingkatSkor(int skor) {
    switch (batasPinjam(skor)) {
        case 1: return "Kurang";
        case 2: return "Cukup";
        default: return "Baik";
    }
}

int hitungDenda(int i) {
    return hariTelat(i) * DENDA_PER_HARI;
}

// Mencari pinjaman aktif milik nim berdasarkan ID pinjaman
int cariPinjamanAktif(int id, string nim) {
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjam[i][P_ID] == id && pinjamNim[i] == nim && masihDipinjam(i)) return i;
    }
    return -1;
}

// nim kosong = semua mahasiswa. Hasil: banyak baris yang ditampilkan.
int tampilPinjaman(string nim, bool hanyaAktif) {
    cout << kolom("ID", 5) << kolom("NIM", 12) << kolom("Judul", 28) << kolom("Pinjam", 12)
         << kolom("Tempo", 12) << kolom("Kembali", 12) << kolom("Telat", 9) << "Denda\n";
    garis(99);
    int n = 0;
    for (int i = 0; i < jumlahPinjam; i++) {
        if ((nim != "" && pinjamNim[i] != nim) || (hanyaAktif && !masihDipinjam(i))) continue;
        n++;
        string tempo = formatTanggal(jatuhTempo(i));
        if (pinjam[i][P_PERPANJANG] == 1) tempo += "*";
        string kembali = "-";
        if (!masihDipinjam(i)) kembali = formatTanggal(pinjam[i][P_TGL_KEMBALI]);
        cout << kolom(to_string(pinjam[i][P_ID]), 5) << kolom(pinjamNim[i], 12)
             << kolom(potong(judulBuku(pinjam[i][P_BUKU]), 26), 28)
             << kolom(formatTanggal(pinjam[i][P_TGL_PINJAM]), 12) << kolom(tempo, 12) << kolom(kembali, 12)
             << kolom(to_string(hariTelat(i)) + " hari", 9) << "Rp" << hitungDenda(i) << '\n';
    }
    if (n > 0) cout << "(* = sudah diperpanjang)\n";
    else cout << "(tidak ada data)\n";
    return n;
}

void pinjamBuku(string nim) {
    int aktif = 0;
    bool telat = false;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim && masihDipinjam(i)) {
            aktif++;
            if (hitungDenda(i) > 0) telat = true;
        }
    }
    int batas = batasPinjam(hitungSkor(nim));
    if (aktif >= batas) {
        cout << "Batas peminjaman " << batas << " buku tercapai.\n";
        return;
    }
    if (telat) {
        cout << "Ada buku terlambat. Kembalikan dan lunasi denda dulu.\n";
        return;
    }
    tampilBuku();
    int id = inputInt("ID buku yang dipinjam");
    int b = cariBuku(id, 0);
    if (b == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    if (!bisaPinjam(b, nim)) {
        cout << "Buku tidak tersedia. Gunakan menu Reservasi untuk masuk antrean.\n";
        return;
    }
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim && masihDipinjam(i) && pinjam[i][P_BUKU] == id) {
            cout << "Buku ini sedang Anda pinjam.\n";
            return;
        }
    }
    if (penuh(jumlahPinjam)) return;
    long long sekarang = waktuSekarang();
    long long idBaru = 1;
    if (jumlahPinjam > 0) idBaru = pinjam[jumlahPinjam - 1][P_ID] + 1;
    pinjam[jumlahPinjam][P_ID] = idBaru;
    pinjamNim[jumlahPinjam] = nim;
    pinjam[jumlahPinjam][P_BUKU] = id;
    pinjam[jumlahPinjam][P_TGL_PINJAM] = sekarang;
    pinjam[jumlahPinjam][P_TGL_KEMBALI] = 0;
    pinjam[jumlahPinjam][P_PERPANJANG] = 0;
    jumlahPinjam++;
    bukuAngka[b][B_STOK]--;
    hapusReservasi(nim, id);
    simpanBuku();
    simpanPinjam();
    cout << "Berhasil. Jatuh tempo: " << formatTanggal(sekarang + LAMA_PINJAM * HARI) << '\n';
}

void kembalikanBuku(string nim) {
    if (tampilPinjaman(nim, true) == 0) return;
    int i = cariPinjamanAktif(inputInt("ID pinjaman yang dikembalikan"), nim);
    if (i == -1) { cout << "ID pinjaman tidak valid.\n"; return; }
    if (hariKe(waktuSekarang()) < hariKe(pinjam[i][P_TGL_PINJAM])) {
        cout << "Tanggal program lebih awal dari tanggal pinjam. Majukan tanggal dulu.\n";
        return;
    }
    pinjam[i][P_TGL_KEMBALI] = waktuSekarang();
    int b = cariBuku(pinjam[i][P_BUKU], 0);
    if (b != -1) bukuAngka[b][B_STOK]++;
    simpanBuku();
    simpanPinjam();
    cout << "Buku dikembalikan. Denda: Rp" << hitungDenda(i) << '\n';
}

void perpanjangPinjaman(string nim) {
    if (tampilPinjaman(nim, true) == 0) return;
    int i = cariPinjamanAktif(inputInt("ID pinjaman yang diperpanjang"), nim);
    if (i == -1) { cout << "ID pinjaman tidak valid.\n"; return; }
    if (pinjam[i][P_PERPANJANG] == 1) { cout << "Pinjaman sudah pernah diperpanjang (maksimal 1x).\n"; return; }
    if (hariTelat(i) > 0) { cout << "Sudah lewat jatuh tempo, tidak bisa diperpanjang.\n"; return; }
    if (jumlahAntrean(pinjam[i][P_BUKU]) > 0) { cout << "Ada antrean reservasi untuk buku ini.\n"; return; }
    pinjam[i][P_PERPANJANG] = 1;
    simpanPinjam();
    cout << "Diperpanjang " << LAMA_PERPANJANG << " hari. Jatuh tempo baru: " << formatTanggal(jatuhTempo(i)) << '\n';
}
