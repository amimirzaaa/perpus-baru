#include <iostream>
#include "pengguna.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
using namespace std;

// Mencari baris akun. Hasil -1 jika tidak ada.
int cariUser(string nim) {
    for (int i = 0; i < jumlahUser; i++) {
        if (users[i][U_NIM] == nim) return i;
    }
    return -1;
}

// REKURSIF: mencari baris mahasiswa mulai dari baris i
int cariMhs(string nim, int i) {
    if (i >= jumlahMhs) return -1;
    if (mhs[i][M_NIM] == nim) return i;
    return cariMhs(nim, i + 1);
}

void tampilUser() {
    cout << kolom("NIM", 13) << kolom("Nama", 22) << kolom("Prodi", 22) << kolom("Angkatan", 10) << "Akun\n";
    garis(75);
    for (int i = 0; i < jumlahMhs; i++) {
        int u = cariUser(mhs[i][M_NIM]);
        string status = "Belum registrasi";
        if (u != -1) {
            if (users[u][U_AKTIF] == "1") status = "Aktif";
            else status = "Nonaktif";
        }
        cout << kolom(mhs[i][M_NIM], 13) << kolom(mhs[i][M_NAMA], 22) << kolom(mhs[i][M_PRODI], 22)
             << kolom(mhs[i][M_ANGKATAN], 10) << status << '\n';
    }
}

void tambahMahasiswa() {
    string baru[4];
    baru[M_NIM] = input("NIM");
    baru[M_NAMA] = input("Nama");
    baru[M_PRODI] = input("Prodi");
    baru[M_ANGKATAN] = input("Angkatan");
    if (baru[M_NIM] == "" || baru[M_NAMA] == "") { cout << "Data tidak lengkap.\n"; return; }
    if (cariMhs(baru[M_NIM], 0) != -1) { cout << "NIM sudah ada.\n"; return; }
    if (penuh(jumlahMhs)) return;
    for (int k = 0; k < 4; k++) mhs[jumlahMhs][k] = baru[k];
    jumlahMhs++;
    simpanMhs();
    cout << "Data mahasiswa ditambahkan.\n";
}

void editMahasiswa() {
    int m = cariMhs(input("NIM"), 0);
    if (m == -1) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    mhs[m][M_NAMA] = ubahField(mhs[m][M_NAMA], "Nama");
    mhs[m][M_PRODI] = ubahField(mhs[m][M_PRODI], "Prodi");
    mhs[m][M_ANGKATAN] = ubahField(mhs[m][M_ANGKATAN], "Angkatan");
    simpanMhs();
    cout << "Data mahasiswa diperbarui.\n";
}

void ubahStatusUser() {
    int u = cariUser(input("NIM"));
    if (u == -1) { cout << "User belum registrasi / tidak ditemukan.\n"; return; }
    string status;
    if (users[u][U_AKTIF] == "1") {
        users[u][U_AKTIF] = "0";
        status = "nonaktif";
    } else {
        users[u][U_AKTIF] = "1";
        status = "aktif";
    }
    simpanUsers();
    cout << "Akun sekarang " << status << ".\n";

    // Akun yang dinonaktifkan kehilangan antreannya, pinjamannya tetap tercatat
    if (users[u][U_AKTIF] == "0") {
        for (int i = jumlahRes - 1; i >= 0; i--) {
            if (resNim[i] == users[u][U_NIM]) hapusBarisReservasi(i);
        }
        simpanReservasi();
        cout << "Reservasi akun ini dihapus.\n";
    }
}

void resetPassword() {
    int u = cariUser(input("NIM"));
    if (u == -1) { cout << "User belum registrasi / tidak ditemukan.\n"; return; }
    string pass = input("Password baru (min 6 karakter)");
    if (pass.length() < 6) { cout << "Password terlalu pendek.\n"; return; }
    users[u][U_PASS] = hashPass(pass);
    simpanUsers();
    cout << "Password direset.\n";
}

void hapusUser() {
    string nim = input("NIM");
    if (cariUser(nim) == -1) { cout << "User tidak ditemukan.\n"; return; }
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == nim && masihDipinjam(i)) {
            cout << "User masih punya pinjaman aktif.\n";
            return;
        }
    }
    int n = 0;
    for (int i = 0; i < jumlahUser; i++) {
        if (users[i][U_NIM] == nim) continue;
        for (int k = 0; k < 3; k++) users[n][k] = users[i][k];
        n++;
    }
    jumlahUser = n;
    for (int i = jumlahRes - 1; i >= 0; i--) {
        if (resNim[i] == nim) hapusBarisReservasi(i);
    }
    simpanUsers();
    simpanReservasi();
    cout << "Akun dihapus (data mahasiswa tetap ada).\n";
}
