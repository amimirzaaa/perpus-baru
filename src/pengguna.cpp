// Data mahasiswa dan akun
#include <iostream>
#include "pengguna.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
using namespace std;

// Mencari baris akun. -1 = tidak ada.
int cariUser(string nim) {
    for (int i = 0; i < jumlahUser; i++) {
        if (users[i][U_NIM] == nim) return i;
    }
    return -1;
}

// REKURSIF: cari mahasiswa mulai dari baris i
int cariMhs(string nim, int i) {
    if (i >= jumlahMhs) return -1;
    if (mhs[i][M_NIM] == nim) return i;
    return cariMhs(nim, i + 1);
}

void tampilUser() {
    cout << kolom("NIM", 13) << kolom("Nama", 22) << kolom("Prodi", 22) << kolom("Angkatan", 10) << "Akun\n";
    garis(83);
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
    string nim = input("NIM");
    string nama = input("Nama");
    string prodi = input("Prodi");
    string angkatan = input("Angkatan");
    if (nim == "" || nama == "") { cout << "Data tidak lengkap.\n"; return; }
    if (cariMhs(nim, 0) != -1) { cout << "NIM sudah ada.\n"; return; }
    if (penuh(jumlahMhs)) return;
    mhs[jumlahMhs][M_NIM] = nim;
    mhs[jumlahMhs][M_NAMA] = nama;
    mhs[jumlahMhs][M_PRODI] = prodi;
    mhs[jumlahMhs][M_ANGKATAN] = angkatan;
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
    string nim = input("NIM");
    int u = cariUser(nim);
    if (u == -1) { cout << "Akun tidak ditemukan.\n"; return; }
    if (users[u][U_AKTIF] == "1") {
        users[u][U_AKTIF] = "0";
        hapusAntreanMahasiswa(nim);     // antreannya dilepas
        cout << "Akun sekarang nonaktif, pengajuannya dihapus.\n";
    } else {
        users[u][U_AKTIF] = "1";
        cout << "Akun sekarang aktif.\n";
    }
    simpanUsers();
}

void resetPassword() {
    int u = cariUser(input("NIM"));
    if (u == -1) { cout << "Akun tidak ditemukan.\n"; return; }
    string pass = input("Password baru (min 6 karakter)");
    if (pass.length() < 6) { cout << "Password terlalu pendek.\n"; return; }
    users[u][U_PASS] = hashPass(pass);
    simpanUsers();
    cout << "Password direset.\n";
}
