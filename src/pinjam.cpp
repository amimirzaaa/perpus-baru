#include "pinjam.h"
#include "buku.h"
#include "config.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
using namespace std;

static constexpr int HARI = 86400;

time_t jatuhTempo(const Pinjaman& p) {
    return p.tglPinjam + (LAMA_PINJAM + (p.diperpanjang ? LAMA_PERPANJANG : 0)) * HARI;
}

int hitungDenda(const Pinjaman& p) {
    time_t akhir = masihDipinjam(p) ? waktuSekarang() : p.tglKembali;
    long telat = (akhir - jatuhTempo(p)) / HARI;
    return telat > 0 ? telat * DENDA_PER_HARI : 0;
}

int tampilPinjaman(const Data& d, const string& nim, bool hanyaAktif) {
    cout << left << setw(5) << "ID" << setw(12) << "NIM" << setw(28) << "Judul" << setw(12) << "Pinjam"
         << setw(12) << "Tempo" << setw(12) << "Kembali" << "Denda\n" << string(90, '-') << '\n';
    int n = 0;
    for (auto& p : d.pinjam) {
        if ((!nim.empty() && p.nim != nim) || (hanyaAktif && !masihDipinjam(p))) continue;
        ++n;
        cout << setw(5) << p.id << setw(12) << p.nim << setw(28) << judulBuku(d, p.idBuku).substr(0, 26)
             << setw(12) << formatTanggal(p.tglPinjam) << setw(12) << formatTanggal(jatuhTempo(p)) + (p.diperpanjang ? "*" : "")
             << setw(12) << (masihDipinjam(p) ? "-" : formatTanggal(p.tglKembali)) << "Rp" << hitungDenda(p) << '\n';
    }
    if (n) cout << "(* = sudah diperpanjang)\n";
    else cout << "(tidak ada data)\n";
    return n;
}

void pinjamBuku(Data& d, const string& nim) {
    auto milik = [&](const Pinjaman& p) { return p.nim == nim && masihDipinjam(p); };
    if (count_if(d.pinjam.begin(), d.pinjam.end(), milik) >= MAKS_PINJAM) {
        cout << "Batas peminjaman " << MAKS_PINJAM << " buku tercapai.\n";
        return;
    }
    if (any_of(d.pinjam.begin(), d.pinjam.end(), [&](const Pinjaman& p) { return milik(p) && hitungDenda(p) > 0; })) {
        cout << "Ada buku terlambat. Kembalikan dan lunasi denda dulu.\n";
        return;
    }
    tampilBuku(d, d.buku);
    int id = inputInt("ID buku yang dipinjam");
    Buku* b = cariBuku(d.buku, id);
    if (!b) { cout << "Buku tidak ditemukan.\n"; return; }
    if (!bisaPinjam(d, *b, nim)) {
        cout << "Buku tidak tersedia. Gunakan menu Reservasi untuk masuk antrean.\n";
        return;
    }
    if (any_of(d.pinjam.begin(), d.pinjam.end(), [&](const Pinjaman& p) { return milik(p) && p.idBuku == id; })) {
        cout << "Buku ini sedang Anda pinjam.\n";
        return;
    }
    time_t sekarang = waktuSekarang();
    d.pinjam.push_back({d.pinjam.empty() ? 1 : d.pinjam.back().id + 1, nim, id, sekarang, 0, false});
    b->stok--;
    hapusReservasi(d, nim, id);
    simpanBuku(d);
    simpanPinjam(d);
    cout << "Berhasil. Jatuh tempo: " << formatTanggal(sekarang + LAMA_PINJAM * HARI) << '\n';
}

void kembalikanBuku(Data& d, const string& nim) {
    if (!tampilPinjaman(d, nim, true)) return;
    int id = inputInt("ID pinjaman yang dikembalikan");
    auto it = find_if(d.pinjam.begin(), d.pinjam.end(),
                      [&](const Pinjaman& p) { return p.id == id && p.nim == nim && masihDipinjam(p); });
    if (it == d.pinjam.end()) { cout << "ID pinjaman tidak valid.\n"; return; }
    it->tglKembali = waktuSekarang();
    if (Buku* b = cariBuku(d.buku, it->idBuku)) b->stok++;
    simpanBuku(d);
    simpanPinjam(d);
    cout << "Buku dikembalikan. Denda: Rp" << hitungDenda(*it) << '\n';
}

void perpanjangPinjaman(Data& d, const string& nim) {
    if (!tampilPinjaman(d, nim, true)) return;
    int id = inputInt("ID pinjaman yang diperpanjang");
    auto it = find_if(d.pinjam.begin(), d.pinjam.end(),
                      [&](const Pinjaman& p) { return p.id == id && p.nim == nim && masihDipinjam(p); });
    if (it == d.pinjam.end()) { cout << "ID pinjaman tidak valid.\n"; return; }
    if (it->diperpanjang) { cout << "Pinjaman sudah pernah diperpanjang (maksimal 1x).\n"; return; }
    if (waktuSekarang() > jatuhTempo(*it)) { cout << "Sudah lewat jatuh tempo, tidak bisa diperpanjang.\n"; return; }
    if (jumlahAntrean(d, it->idBuku) > 0) { cout << "Ada antrean reservasi untuk buku ini.\n"; return; }
    it->diperpanjang = true;
    simpanPinjam(d);
    cout << "Diperpanjang " << LAMA_PERPANJANG << " hari. Jatuh tempo baru: " << formatTanggal(jatuhTempo(*it)) << '\n';
}
