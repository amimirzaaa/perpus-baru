#include <iostream>
#include "auth.h"
#include "pengguna.h"
#include "storage.h"
#include "utils.h"
using namespace std;

// Registrasi: data harus cocok dengan database mahasiswa
void registrasi() {
    string nim = input("NIM (contoh 26.11.6844)");
    int m = cariMhs(nim, 0);
    if (m == -1) { cout << "NIM tidak terdaftar di database mahasiswa.\n"; return; }
    if (cariUser(nim) != -1) { cout << "NIM ini sudah registrasi.\n"; return; }

    string nama = input("Nama lengkap");
    string prodi = input("Program studi");
    string angkatan = input("Angkatan");
    if (lower(nama) != lower(mhs[m][M_NAMA]) || lower(prodi) != lower(mhs[m][M_PRODI]) || angkatan != mhs[m][M_ANGKATAN]) {
        cout << "Data tidak sesuai dengan database mahasiswa.\n";
        return;
    }
    string pass = input("Password (min 6 karakter)");
    if (pass.length() < 6 || pass != input("Ulangi password")) {
        cout << "Password tidak valid atau tidak sama.\n";
        return;
    }
    if (penuh(jumlahUser)) return;
    users[jumlahUser][U_NIM] = nim;
    users[jumlahUser][U_PASS] = hashPass(pass);
    users[jumlahUser][U_AKTIF] = "1";
    jumlahUser++;
    simpanUsers();
    cout << "Registrasi berhasil. Silakan login.\n";
}

// Mengembalikan NIM jika berhasil, teks kosong jika gagal
string loginUser() {
    string nim = input("NIM");
    string pass = input("Password");
    int u = cariUser(nim);
    if (u == -1 || users[u][U_PASS] != hashPass(pass)) { cout << "NIM atau password salah.\n"; return ""; }
    if (users[u][U_AKTIF] != "1") { cout << "Akun dinonaktifkan. Hubungi admin.\n"; return ""; }
    return nim;
}

bool loginAdmin() {
    string user = input("Username");
    string pass = input("Password");
    return user == ADMIN_USER && pass == ADMIN_PASS;
}
