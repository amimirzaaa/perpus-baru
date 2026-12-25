// Pengajuan peminjaman dan antrean
#include <iostream>
#include "buku.h"
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

// Hangus = sudah siap diambil tetapi lewat batas. Data TIDAK dihapus,
// jadi aktif lagi jika tanggal simulasi dimundurkan.
bool hangus(int i) {
    return antre[i][R_SIAP] > 0 && hariKe(waktuSekarang()) - hariKe(antre[i][R_SIAP]) > BATAS_AMBIL;
}

// Posisi nim di antrean buku (mulai 0). -1 = tidak antre.
int posisiAntrean(string nim, int idBuku) {
    int posisi = 0;
    for (int i = 0; i < jumlahAntre; i++) {
        if (antre[i][R_BUKU] == idBuku && !hangus(i)) {
            if (antreNim[i] == nim) return posisi;
            posisi++;
        }
    }
    return -1;
}

int jumlahAntrean(int idBuku) {
    int n = 0;
    for (int i = 0; i < jumlahAntre; i++) {
        if (antre[i][R_BUKU] == idBuku && !hangus(i)) n++;
    }
    return n;
}

// true jika pengajuan di baris i sudah mendapat jatah stok
bool siapDiambil(int i) {
    int b = cariBuku(antre[i][R_BUKU], 0);
    if (b == -1 || hangus(i)) return false;
    return posisiAntrean(antreNim[i], antre[i][R_BUKU]) < bukuAngka[b][B_STOK];
}

// Mencatat kapan sebuah pengajuan mulai siap diambil
void prosesKlaim() {
    for (int i = 0; i < jumlahAntre; i++) {
        if (!hangus(i)) {
            if (!siapDiambil(i)) antre[i][R_SIAP] = 0;
            else if (antre[i][R_SIAP] == 0) antre[i][R_SIAP] = waktuSekarang();
        }
    }
    simpanAntrean();
}

// Menghapus satu baris dengan menggeser baris di bawahnya ke atas
void hapusBarisAntrean(int baris) {
    for (int i = baris; i < jumlahAntre - 1; i++) {
        antreNim[i] = antreNim[i + 1];
        for (int k = 0; k < 4; k++) antre[i][k] = antre[i + 1][k];
    }
    jumlahAntre--;
}

void hapusAntreanMahasiswa(string nim) {
    for (int i = jumlahAntre - 1; i >= 0; i--) {
        if (antreNim[i] == nim) hapusBarisAntrean(i);
    }
    simpanAntrean();
}

// nim kosong = semua mahasiswa. Hasil: banyak baris yang tampil.
int tampilPengajuan(string nim) {
    cout << kolom("ID", 5) << kolom("NIM", 13) << kolom("Judul", 30) << kolom("Posisi", 8) << "Status\n";
    garis(85);
    int n = 0;
    for (int i = 0; i < jumlahAntre; i++) {
        if (nim == "" || antreNim[i] == nim) {
            string posisi = to_string(posisiAntrean(antreNim[i], antre[i][R_BUKU]) + 1);
            string status = "Menunggu";
            if (siapDiambil(i)) {
                status = "Siap diambil (s/d " + formatTanggal(antre[i][R_SIAP] + BATAS_AMBIL * HARI) + ")";
            }
            if (hangus(i)) {
                posisi = "-";
                status = "Hangus";
            }
            cout << kolom(to_string(antre[i][R_ID]), 5) << kolom(antreNim[i], 13)
                 << kolom(judulBuku(antre[i][R_BUKU]), 30) << kolom(posisi, 8) << status << '\n';
            n++;
        }
    }
    if (n == 0) cout << "(tidak ada pengajuan)\n";
    return n;
}

// Mencari baris pengajuan milik nim. -1 = tidak ada.
int cariPengajuan(int id, string nim) {
    for (int i = 0; i < jumlahAntre; i++) {
        if (antre[i][R_ID] == id && antreNim[i] == nim) return i;
    }
    return -1;
}

void ajukanPinjam(string nim) {
    // Pinjaman aktif + pengajuan aktif tidak boleh melebihi batas
    int dipakai = jumlahDipinjam(nim);
    for (int i = 0; i < jumlahAntre; i++) {
        if (antreNim[i] == nim && !hangus(i)) dipakai++;
    }
    if (dipakai >= batasPinjam(hitungSkor(nim))) { cout << "Batas peminjaman tercapai.\n"; return; }
    if (adaTerlambat(nim)) { cout << "Kembalikan buku yang terlambat dulu.\n"; return; }

    tampilBuku();
    int id = inputInt("ID buku");
    if (cariBukuAda(id) == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    if (sedangDipinjam(nim, id)) { cout << "Anda sedang meminjam buku ini.\n"; return; }
    if (posisiAntrean(nim, id) >= 0) { cout << "Anda sudah dalam antrean.\n"; return; }

    // Pengajuan lama yang hangus untuk buku ini diganti
    for (int i = jumlahAntre - 1; i >= 0; i--) {
        if (antreNim[i] == nim && antre[i][R_BUKU] == id) hapusBarisAntrean(i);
    }
    if (penuh(jumlahAntre)) return;
    int idBaru = 1;
    if (jumlahAntre > 0) idBaru = antre[jumlahAntre - 1][R_ID] + 1;
    antre[jumlahAntre][R_ID] = idBaru;
    antreNim[jumlahAntre] = nim;
    antre[jumlahAntre][R_BUKU] = id;
    antre[jumlahAntre][R_TGL] = waktuSekarang();
    antre[jumlahAntre][R_SIAP] = 0;
    jumlahAntre++;
    prosesKlaim();

    int i = jumlahAntre - 1;
    if (siapDiambil(i)) {
        cout << "Siap diambil s/d " << formatTanggal(antre[i][R_SIAP] + BATAS_AMBIL * HARI) << ".\n";
    } else {
        cout << "Masuk antrean, posisi " << posisiAntrean(nim, id) + 1 << ".\n";
    }
}

void pengajuanSaya(string nim) {
    if (tampilPengajuan(nim) == 0) return;
    string s = input("ID yang dibatalkan (Enter = kembali)");
    if (s == "") return;
    int i = cariPengajuan(keAngka(s), nim);
    if (i == -1) { cout << "ID tidak valid.\n"; return; }
    hapusBarisAntrean(i);
    simpanAntrean();
    cout << "Pengajuan dibatalkan.\n";
}

// Admin menyerahkan buku di meja perpustakaan: hitungan 7 hari dimulai di sini
void serahkanBuku() {
    string nim = input("NIM");
    if (cariMhs(nim, 0) == -1) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    if (tampilPengajuan(nim) == 0) return;
    int i = cariPengajuan(inputInt("ID pengajuan"), nim);
    if (i == -1) { cout << "ID tidak valid.\n"; return; }
    if (!siapDiambil(i)) { cout << "Belum bisa diserahkan.\n"; return; }
    if (adaTerlambat(nim)) { cout << "Kembalikan buku yang terlambat dulu.\n"; return; }
    if (jumlahDipinjam(nim) >= batasPinjam(hitungSkor(nim))) { cout << "Batas peminjaman tercapai.\n"; return; }
    if (penuh(jumlahPinjam)) return;
    catatPinjaman(nim, antre[i][R_BUKU]);
    hapusBarisAntrean(i);
    simpanAntrean();
}
