#include "pengguna.h"
#include "storage.h"
#include "utils.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
using namespace std;

User* cariUser(Data& d, const string& nim) {
    auto it = find_if(d.users.begin(), d.users.end(), [&](const User& u) { return u.nim == nim; });
    return it == d.users.end() ? nullptr : &*it;
}

Mahasiswa* cariMhs(Data& d, const string& nim) {
    auto it = find_if(d.mhs.begin(), d.mhs.end(), [&](const Mahasiswa& m) { return m.nim == nim; });
    return it == d.mhs.end() ? nullptr : &*it;
}

void tampilUser(const Data& d) {
    cout << left << setw(13) << "NIM" << setw(22) << "Nama" << setw(22) << "Prodi" << setw(10) << "Angkatan" << "Akun\n"
         << string(75, '-') << '\n';
    for (auto& m : d.mhs) {
        auto u = find_if(d.users.begin(), d.users.end(), [&](const User& x) { return x.nim == m.nim; });
        cout << setw(13) << m.nim << setw(22) << m.nama << setw(22) << m.prodi << setw(10) << m.angkatan
             << (u == d.users.end() ? "Belum registrasi" : u->aktif ? "Aktif" : "Nonaktif") << '\n';
    }
}

void tambahMahasiswa(Data& d) {
    Mahasiswa m{input("NIM"), input("Nama"), input("Prodi"), input("Angkatan")};
    if (m.nim.empty() || m.nama.empty()) { cout << "Data tidak lengkap.\n"; return; }
    if (cariMhs(d, m.nim)) { cout << "NIM sudah ada.\n"; return; }
    d.mhs.push_back(m);
    simpanMhs(d);
    cout << "Data mahasiswa ditambahkan.\n";
}

void editMahasiswa(Data& d) {
    Mahasiswa* m = cariMhs(d, input("NIM"));
    if (!m) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    ubahField(m->nama, "Nama");
    ubahField(m->prodi, "Prodi");
    ubahField(m->angkatan, "Angkatan");
    simpanMhs(d);
    cout << "Data mahasiswa diperbarui.\n";
}

void ubahStatusUser(Data& d) {
    User* u = cariUser(d, input("NIM"));
    if (!u) { cout << "User belum registrasi / tidak ditemukan.\n"; return; }
    u->aktif = !u->aktif;
    simpanUsers(d);
    cout << "Akun sekarang " << (u->aktif ? "aktif" : "nonaktif") << ".\n";
}

void resetPassword(Data& d) {
    User* u = cariUser(d, input("NIM"));
    if (!u) { cout << "User belum registrasi / tidak ditemukan.\n"; return; }
    string pass = input("Password baru (min 6 karakter)");
    if (pass.size() < 6) { cout << "Password terlalu pendek.\n"; return; }
    u->passHash = hashPass(pass);
    simpanUsers(d);
    cout << "Password direset.\n";
}

void hapusUser(Data& d) {
    string nim = input("NIM");
    if (!cariUser(d, nim)) { cout << "User tidak ditemukan.\n"; return; }
    if (any_of(d.pinjam.begin(), d.pinjam.end(), [&](const Pinjaman& p) { return p.nim == nim && masihDipinjam(p); })) {
        cout << "User masih punya pinjaman aktif.\n";
        return;
    }
    d.users.erase(remove_if(d.users.begin(), d.users.end(), [&](const User& u) { return u.nim == nim; }), d.users.end());
    d.reservasi.erase(remove_if(d.reservasi.begin(), d.reservasi.end(), [&](const Reservasi& r) { return r.nim == nim; }), d.reservasi.end());
    simpanUsers(d);
    simpanReservasi(d);
    cout << "Akun dihapus (data mahasiswa tetap ada).\n";
}
