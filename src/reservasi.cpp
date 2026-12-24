#include <ctime>
#include <iostream>
#include "buku.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
#include "waktu.h"
using namespace std;

// Hangus = sudah bisa diambil tetapi lewat batas klaim.
// Dihitung dari tanggal program, jadi aktif lagi jika tanggal dimundurkan.
bool hangus(int i) {
    return res[i][R_SIAP] > 0 && hariKe(waktuSekarang()) - hariKe(res[i][R_SIAP]) > BATAS_KLAIM;
}

// Posisi antrean (mulai 0) milik nim pada satu buku, -1 jika tidak antre
int posisiAntrean(string nim, int idBuku) {
    int pos = 0;
    for (int i = 0; i < jumlahRes; i++) {
        if (res[i][R_BUKU] != idBuku || hangus(i)) continue;
        if (resNim[i] == nim) return pos;
        pos++;
    }
    return -1;
}

// b = nomor baris buku.
// Yang antre: boleh pinjam jika posisinya < stok. Yang tidak antre: stok harus lebih dari jumlah antrean.
bool bisaPinjam(int b, string nim) {
    int id = bukuAngka[b][B_ID];
    int pos = posisiAntrean(nim, id);
    if (pos >= 0) return pos < bukuAngka[b][B_STOK];
    return bukuAngka[b][B_STOK] > jumlahAntrean(id);
}

int tampilReservasi(string nim) {
    cout << kolom("ID", 5) << kolom("NIM", 12) << kolom("Judul", 28) << kolom("Posisi", 8) << "Status\n";
    garis(70);
    int n = 0;
    for (int i = 0; i < jumlahRes; i++) {
        if (nim != "" && resNim[i] != nim) continue;
        n++;
        int b = cariBuku(res[i][R_BUKU], 0);
        int pos = posisiAntrean(resNim[i], res[i][R_BUKU]);
        string urutan = to_string(pos + 1);
        string status = "Menunggu";
        if (b != -1 && pos < bukuAngka[b][B_STOK]) status = "Siap dipinjam";
        if (hangus(i)) {
            urutan = "-";
            status = "Hangus";
        }
        cout << kolom(to_string(res[i][R_ID]), 5) << kolom(resNim[i], 12)
             << kolom(potong(judulBuku(res[i][R_BUKU]), 26), 28) << kolom(urutan, 8)
             << status;
        if (res[i][R_SIAP] > 0) cout << " (ambil s/d " << formatTanggal(res[i][R_SIAP] + BATAS_KLAIM * HARI) << ")";
        cout << '\n';
    }
    if (n == 0) cout << "(tidak ada reservasi)\n";
    return n;
}

void reservasiBuku(string nim) {
    tampilBuku();
    int id = inputInt("ID buku yang direservasi");
    int b = cariBuku(id, 0);
    if (b == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim && pinjam[i][P_BUKU] == id && masihDipinjam(i)) {
            cout << "Anda sedang meminjam buku ini.\n";
            return;
        }
    }
    int pos = posisiAntrean(nim, id);
    if (pos >= 0) { cout << "Anda sudah dalam antrean (posisi " << pos + 1 << ").\n"; return; }
    if (bisaPinjam(b, nim)) { cout << "Buku tersedia, langsung pinjam saja.\n"; return; }
    // Antre ulang: hapus reservasi lama yang hangus untuk buku ini
    for (int i = jumlahRes - 1; i >= 0; i--) {
        if (resNim[i] == nim && res[i][R_BUKU] == id) hapusBarisReservasi(i);
    }
    if (penuh(jumlahRes)) return;
    long long idBaru = 1;
    if (jumlahRes > 0) idBaru = res[jumlahRes - 1][R_ID] + 1;
    res[jumlahRes][R_ID] = idBaru;
    resNim[jumlahRes] = nim;
    res[jumlahRes][R_BUKU] = id;
    res[jumlahRes][R_TGL] = waktuSekarang();
    res[jumlahRes][R_SIAP] = 0;
    jumlahRes++;
    simpanReservasi();
    cout << "Masuk antrean, posisi " << jumlahAntrean(id) << ".\n";
}

// Menghapus satu baris dengan menggeser baris di bawahnya ke atas
void hapusBarisReservasi(int baris) {
    for (int i = baris; i < jumlahRes - 1; i++) {
        resNim[i] = resNim[i + 1];
        for (int k = 0; k < 4; k++) res[i][k] = res[i + 1][k];
    }
    jumlahRes--;
}

void batalReservasi(string nim) {
    if (tampilReservasi(nim) == 0) return;
    int id = inputInt("ID reservasi yang dibatalkan");
    for (int i = 0; i < jumlahRes; i++) {
        if (res[i][R_ID] == id && resNim[i] == nim) {
            hapusBarisReservasi(i);
            simpanReservasi();
            cout << "Reservasi dibatalkan.\n";
            return;
        }
    }
    cout << "ID reservasi tidak valid.\n";
}

// Mencatat kapan sebuah reservasi mulai bisa diambil.
// Reservasi hangus tidak diubah dan tidak dihapus.
void prosesKlaim() {
    bool berubah = false;
    for (int i = 0; i < jumlahRes; i++) {
        if (hangus(i)) continue;
        int b = cariBuku(res[i][R_BUKU], 0);
        bool siap = b != -1 && posisiAntrean(resNim[i], res[i][R_BUKU]) < bukuAngka[b][B_STOK];
        if (siap && res[i][R_SIAP] == 0) {
            res[i][R_SIAP] = waktuSekarang();
            berubah = true;
        } else if (!siap && res[i][R_SIAP] > 0) {
            res[i][R_SIAP] = 0;
            berubah = true;
        }
    }
    if (berubah) simpanReservasi();
}

// Dipakai saat buku berhasil dipinjam
void hapusReservasi(string nim, int idBuku) {
    for (int i = jumlahRes - 1; i >= 0; i--) {
        if (resNim[i] == nim && res[i][R_BUKU] == idBuku) hapusBarisReservasi(i);
    }
    simpanReservasi();
}
