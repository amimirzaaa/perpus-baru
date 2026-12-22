#pragma once
#include <algorithm>
#include <ctime>
#include <string>
#include <vector>

struct Mahasiswa { std::string nim, nama, prodi, angkatan; };
struct User      { std::string nim, passHash; bool aktif; };
struct Buku      { int id; std::string judul, penulis; int stok; };
struct Pinjaman  { int id; std::string nim; int idBuku; std::time_t tglPinjam, tglKembali; bool diperpanjang; };
struct Reservasi { int id; std::string nim; int idBuku; std::time_t tgl; };

struct Data {
    std::vector<Mahasiswa> mhs;
    std::vector<User> users;
    std::vector<Buku> buku;
    std::vector<Pinjaman> pinjam;
    std::vector<Reservasi> reservasi;
};

inline bool masihDipinjam(const Pinjaman& p) { return p.tglKembali == 0; }

inline int jumlahAntrean(const Data& d, int idBuku) {
    return std::count_if(d.reservasi.begin(), d.reservasi.end(),
                         [&](const Reservasi& r) { return r.idBuku == idBuku; });
}
