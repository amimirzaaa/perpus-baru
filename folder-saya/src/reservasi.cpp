#include "reservasi.h"
#include "buku.h"
#include "storage.h"
#include "utils.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
using namespace std;

// Posisi antrean (mulai 0) milik nim pada satu buku, -1 jika tidak antre.
static int posisiAntrean(const Data& d, const string& nim, int idBuku) {
    int pos = 0;
    for (auto& r : d.reservasi) {
        if (r.idBuku != idBuku) continue;
        if (r.nim == nim) return pos;
        ++pos;
    }
    return -1;
}

// Yang antre: boleh pinjam jika posisinya < stok. Yang tidak antre: hanya jika stok melebihi jumlah antrean.
bool bisaPinjam(const Data& d, const Buku& b, const string& nim) {
    int pos = posisiAntrean(d, nim, b.id);
    return pos >= 0 ? pos < b.stok : b.stok > jumlahAntrean(d, b.id);
}

int tampilReservasi(const Data& d, const string& nim) {
    cout << left << setw(5) << "ID" << setw(12) << "NIM" << setw(28) << "Judul" << setw(8) << "Posisi"
         << "Status\n" << string(70, '-') << '\n';
    int n = 0;
    for (auto& r : d.reservasi) {
        if (!nim.empty() && r.nim != nim) continue;
        ++n;
        const Buku* b = cariBuku(d.buku, r.idBuku);
        int pos = posisiAntrean(d, r.nim, r.idBuku);
        cout << setw(5) << r.id << setw(12) << r.nim << setw(28) << judulBuku(d, r.idBuku).substr(0, 26)
             << setw(8) << pos + 1 << (b && pos < b->stok ? "Siap dipinjam" : "Menunggu") << '\n';
    }
    if (!n) cout << "(tidak ada reservasi)\n";
    return n;
}

void reservasiBuku(Data& d, const string& nim) {
    tampilBuku(d, d.buku);
    int id = inputInt("ID buku yang direservasi");
    const Buku* b = cariBuku(d.buku, id);
    if (!b) { cout << "Buku tidak ditemukan.\n"; return; }
    if (any_of(d.pinjam.begin(), d.pinjam.end(),
               [&](const Pinjaman& p) { return p.nim == nim && p.idBuku == id && masihDipinjam(p); })) {
        cout << "Anda sedang meminjam buku ini.\n";
        return;
    }
    int pos = posisiAntrean(d, nim, id);
    if (pos >= 0) { cout << "Anda sudah dalam antrean (posisi " << pos + 1 << ").\n"; return; }
    if (bisaPinjam(d, *b, nim)) { cout << "Buku tersedia, langsung pinjam saja.\n"; return; }
    d.reservasi.push_back({d.reservasi.empty() ? 1 : d.reservasi.back().id + 1, nim, id, waktuSekarang()});
    simpanReservasi(d);
    cout << "Masuk antrean, posisi " << jumlahAntrean(d, id) << ".\n";
}

void batalReservasi(Data& d, const string& nim) {
    if (!tampilReservasi(d, nim)) return;
    int id = inputInt("ID reservasi yang dibatalkan");
    auto it = find_if(d.reservasi.begin(), d.reservasi.end(),
                      [&](const Reservasi& r) { return r.id == id && r.nim == nim; });
    if (it == d.reservasi.end()) { cout << "ID reservasi tidak valid.\n"; return; }
    d.reservasi.erase(it);
    simpanReservasi(d);
    cout << "Reservasi dibatalkan.\n";
}

void hapusReservasi(Data& d, const string& nim, int idBuku) {
    d.reservasi.erase(remove_if(d.reservasi.begin(), d.reservasi.end(),
                                [&](const Reservasi& r) { return r.nim == nim && r.idBuku == idBuku; }),
                      d.reservasi.end());
    simpanReservasi(d);
}
