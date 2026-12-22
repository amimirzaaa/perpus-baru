#include "storage.h"
#include "config.h"
#include "utils.h"
#include <fstream>
using namespace std;

static vector<vector<string>> baca(const char* path, size_t kolom) {
    vector<vector<string>> baris;
    ifstream f(path);
    string line;
    while (getline(f, line)) {
        auto r = split(line);
        if (r.size() >= kolom) baris.push_back(move(r));
    }
    return baris;
}

void muatData(Data& d) {
    for (auto& r : baca(FILE_MHS, 4))    d.mhs.push_back({r[0], r[1], r[2], r[3]});
    for (auto& r : baca(FILE_USER, 3))   d.users.push_back({r[0], r[1], r[2] == "1"});
    for (auto& r : baca(FILE_BUKU, 4))   d.buku.push_back({stoi(r[0]), r[1], r[2], stoi(r[3])});
    for (auto& r : baca(FILE_PINJAM, 5)) d.pinjam.push_back({stoi(r[0]), r[1], stoi(r[2]), (time_t)stoll(r[3]), (time_t)stoll(r[4]), r.size() > 5 && r[5] == "1"});
    for (auto& r : baca(FILE_RESERVASI, 4)) d.reservasi.push_back({stoi(r[0]), r[1], stoi(r[2]), (time_t)stoll(r[3])});
}

void simpanMhs(const Data& d) {
    ofstream f(FILE_MHS);
    for (auto& m : d.mhs) f << m.nim << '|' << m.nama << '|' << m.prodi << '|' << m.angkatan << '\n';
}

void simpanUsers(const Data& d) {
    ofstream f(FILE_USER);
    for (auto& u : d.users) f << u.nim << '|' << u.passHash << '|' << u.aktif << '\n';
}

void simpanBuku(const Data& d) {
    ofstream f(FILE_BUKU);
    for (auto& b : d.buku) f << b.id << '|' << b.judul << '|' << b.penulis << '|' << b.stok << '\n';
}

void simpanPinjam(const Data& d) {
    ofstream f(FILE_PINJAM);
    for (auto& p : d.pinjam)
        f << p.id << '|' << p.nim << '|' << p.idBuku << '|' << p.tglPinjam << '|' << p.tglKembali << '|' << p.diperpanjang << '\n';
}

void simpanReservasi(const Data& d) {
    ofstream f(FILE_RESERVASI);
    for (auto& r : d.reservasi) f << r.id << '|' << r.nim << '|' << r.idBuku << '|' << r.tgl << '\n';
}
