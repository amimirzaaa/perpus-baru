#include "buku.h"
#include "storage.h"
#include "utils.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
using namespace std;

Buku* cariBuku(vector<Buku>& v, int id) {
    auto it = find_if(v.begin(), v.end(), [&](const Buku& b) { return b.id == id; });
    return it == v.end() ? nullptr : &*it;
}

const Buku* cariBuku(const vector<Buku>& v, int id) {
    auto it = find_if(v.begin(), v.end(), [&](const Buku& b) { return b.id == id; });
    return it == v.end() ? nullptr : &*it;
}

string judulBuku(const Data& d, int id) {
    const Buku* b = cariBuku(d.buku, id);
    return b ? b->judul : "(dihapus)";
}

void tampilBuku(const Data& d, const vector<Buku>& v) {
    cout << left << setw(5) << "ID" << setw(32) << "Judul" << setw(22) << "Penulis" << setw(6) << "Stok"
         << setw(9) << "Antrean" << "Status\n" << string(88, '-') << '\n';
    for (auto& b : v) {
        int antre = jumlahAntrean(d, b.id);
        cout << setw(5) << b.id << setw(32) << b.judul.substr(0, 30) << setw(22) << b.penulis.substr(0, 20)
             << setw(6) << b.stok << setw(9) << antre << (b.stok > antre ? "Tersedia" : "Tidak tersedia") << '\n';
    }
    if (v.empty()) cout << "(belum ada buku)\n";
}

void cariJudul(const Data& d) {
    string kata = lower(input("Kata kunci judul/penulis"));
    vector<Buku> hasil;
    copy_if(d.buku.begin(), d.buku.end(), back_inserter(hasil), [&](const Buku& b) {
        return lower(b.judul).find(kata) != string::npos || lower(b.penulis).find(kata) != string::npos;
    });
    tampilBuku(d, hasil);
}

void tambahBuku(Data& d) {
    Buku b{d.buku.empty() ? 1 : d.buku.back().id + 1, input("Judul"), input("Penulis"), inputInt("Stok")};
    if (b.judul.empty() || b.stok < 0) { cout << "Data tidak valid.\n"; return; }
    d.buku.push_back(b);
    simpanBuku(d);
    cout << "Buku ditambahkan dengan ID " << b.id << ".\n";
}

void editBuku(Data& d) {
    Buku* b = cariBuku(d.buku, inputInt("ID buku"));
    if (!b) { cout << "Buku tidak ditemukan.\n"; return; }
    ubahField(b->judul, "Judul");
    ubahField(b->penulis, "Penulis");
    string stok = to_string(b->stok);
    ubahField(stok, "Stok tersedia");
    b->stok = max(0, atoi(stok.c_str()));
    simpanBuku(d);
    cout << "Buku diperbarui.\n";
}

void hapusBuku(Data& d) {
    int id = inputInt("ID buku");
    if (!cariBuku(d.buku, id)) { cout << "Buku tidak ditemukan.\n"; return; }
    if (any_of(d.pinjam.begin(), d.pinjam.end(), [&](const Pinjaman& p) { return p.idBuku == id && masihDipinjam(p); })) {
        cout << "Buku sedang dipinjam, tidak bisa dihapus.\n";
        return;
    }
    d.buku.erase(remove_if(d.buku.begin(), d.buku.end(), [&](const Buku& b) { return b.id == id; }), d.buku.end());
    d.reservasi.erase(remove_if(d.reservasi.begin(), d.reservasi.end(), [&](const Reservasi& r) { return r.idBuku == id; }), d.reservasi.end());
    simpanBuku(d);
    simpanReservasi(d);
    cout << "Buku dihapus.\n";
}
