#include "auth.h"
#include "config.h"
#include "pengguna.h"
#include "storage.h"
#include "utils.h"
#include <iostream>
using namespace std;

void registrasi(Data& d) {
    string nim = input("NIM (contoh 26.11.6844)");
    Mahasiswa* m = cariMhs(d, nim);
    if (!m) { cout << "NIM tidak terdaftar di database mahasiswa.\n"; return; }
    if (cariUser(d, nim)) { cout << "NIM ini sudah registrasi.\n"; return; }

    string nama = input("Nama lengkap"), prodi = input("Program studi"), angkatan = input("Angkatan");
    if (lower(nama) != lower(m->nama) || lower(prodi) != lower(m->prodi) || angkatan != m->angkatan) {
        cout << "Data tidak sesuai dengan database mahasiswa.\n";
        return;
    }
    string pass = input("Password (min 6 karakter)");
    if (pass.size() < 6 || pass != input("Ulangi password")) {
        cout << "Password tidak valid atau tidak sama.\n";
        return;
    }
    d.users.push_back({nim, hashPass(pass), true});
    simpanUsers(d);
    cout << "Registrasi berhasil. Silakan login.\n";
}

string loginUser(Data& d) {
    string nim = input("NIM"), pass = input("Password");
    User* u = cariUser(d, nim);
    if (!u || u->passHash != hashPass(pass)) { cout << "NIM atau password salah.\n"; return ""; }
    if (!u->aktif) { cout << "Akun dinonaktifkan. Hubungi admin.\n"; return ""; }
    return nim;
}

bool loginAdmin() {
    string user = input("Username"), pass = input("Password");
    return user == ADMIN_USER && pass == ADMIN_PASS;
}
