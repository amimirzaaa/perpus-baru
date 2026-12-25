// Katalog, kelola buku, dan buku favorit
#include <iostream>
#include "buku.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
using namespace std;

// REKURSIF: cari buku mulai dari baris i. Hasil -1 = tidak ada.
int cariBuku(int id, int i) {
    if (i >= jumlahBuku) return -1;          // berhenti: data habis
    if (bukuAngka[i][B_ID] == id) return i;  // berhenti: ketemu
    return cariBuku(id, i + 1);              // cek baris berikutnya
}

// Buku yang dihapus tidak dibuang dari array, hanya stoknya diisi -1,
// sehingga judulnya tetap tampil di riwayat peminjaman
int cariBukuAda(int id) {
    int b = cariBuku(id, 0);
    if (b != -1 && bukuAngka[b][B_STOK] < 0) return -1;
    return b;
}

string judulBuku(int id) {
    int b = cariBuku(id, 0);
    if (b == -1) return "(tidak diketahui)";
    return bukuTeks[b][B_JUDUL];
}

void tampilKepalaBuku() {
    cout << kolom("ID", 5) << kolom("Judul", 32) << kolom("Penulis", 22) << kolom("Stok", 6)
         << kolom("Antrean", 9) << "Status\n";
    garis(88);
}

void tampilSatuBuku(int i) {
    int antrean = jumlahAntrean(bukuAngka[i][B_ID]);
    string status = "Tidak tersedia";
    if (bukuAngka[i][B_STOK] > antrean) status = "Tersedia";
    cout << kolom(to_string(bukuAngka[i][B_ID]), 5) << kolom(bukuTeks[i][B_JUDUL], 32)
         << kolom(bukuTeks[i][B_PENULIS], 22) << kolom(to_string(bukuAngka[i][B_STOK]), 6)
         << kolom(to_string(antrean), 9) << status << '\n';
}

void tampilBuku() {
    tampilKepalaBuku();
    int banyak = 0;
    for (int i = 0; i < jumlahBuku; i++) {
        if (bukuAngka[i][B_STOK] >= 0) {
            tampilSatuBuku(i);
            banyak++;
        }
    }
    if (banyak == 0) cout << "(belum ada buku)\n";
}

// Menampilkan semua buku, lalu bisa mencari sampai pengguna menekan Enter
void katalog() {
    tampilBuku();
    string kata = input("Cari judul/penulis (Enter = kembali)");
    while (kata != "") {
        int ketemu = 0;
        tampilKepalaBuku();
        for (int i = 0; i < jumlahBuku; i++) {
            bool cocok = mengandung(kecil(bukuTeks[i][B_JUDUL]), kecil(kata)) ||
                         mengandung(kecil(bukuTeks[i][B_PENULIS]), kecil(kata));
            if (bukuAngka[i][B_STOK] >= 0 && cocok) {
                tampilSatuBuku(i);
                ketemu++;
            }
        }
        if (ketemu == 0) cout << "(belum ada buku)\n";
        kata = input("Cari judul/penulis (Enter = kembali)");
    }
}

void tambahBuku() {
    string judul = input("Judul");
    string penulis = input("Penulis");
    int stok = inputInt("Stok");
    if (judul == "") { cout << "Data tidak valid.\n"; return; }
    if (penuh(jumlahBuku)) return;
    int id = 1;
    if (jumlahBuku > 0) id = bukuAngka[jumlahBuku - 1][B_ID] + 1;
    bukuAngka[jumlahBuku][B_ID] = id;
    bukuTeks[jumlahBuku][B_JUDUL] = judul;
    bukuTeks[jumlahBuku][B_PENULIS] = penulis;
    bukuAngka[jumlahBuku][B_STOK] = stok;
    jumlahBuku++;
    simpanBuku();
    cout << "Buku ditambahkan dengan ID " << id << ".\n";
}

void editBuku() {
    int b = cariBukuAda(inputInt("ID buku"));
    if (b == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    bukuTeks[b][B_JUDUL] = ubahField(bukuTeks[b][B_JUDUL], "Judul");
    bukuTeks[b][B_PENULIS] = ubahField(bukuTeks[b][B_PENULIS], "Penulis");
    string stok = ubahField(to_string(bukuAngka[b][B_STOK]), "Stok tersedia");
    if (angkaSemua(stok)) bukuAngka[b][B_STOK] = keAngka(stok);
    else cout << "Stok harus angka, stok tidak diubah.\n";
    simpanBuku();
    cout << "Buku diperbarui.\n";
}

void hapusBuku() {
    int id = inputInt("ID buku");
    int b = cariBukuAda(id);
    if (b == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjam[i][P_BUKU] == id && pinjam[i][P_KEMBALI] == 0) {
            cout << "Buku sedang dipinjam, tidak bisa dihapus.\n";
            return;
        }
    }
    bukuAngka[b][B_STOK] = -1;          // tandai sebagai dihapus
    for (int i = jumlahAntre - 1; i >= 0; i--) {
        if (antre[i][R_BUKU] == id) hapusBarisAntrean(i);
    }
    for (int i = jumlahFav - 1; i >= 0; i--) {
        if (favBuku[i] == id) {
            favNim[i] = favNim[jumlahFav - 1];
            favBuku[i] = favBuku[jumlahFav - 1];
            jumlahFav--;
        }
    }
    simpanBuku();
    simpanAntrean();
    simpanFavorit();
    cout << "Buku dihapus.\n";
}

// Menampilkan favorit, lalu menambah atau menghapus lewat ID
void bukuFavorit(string nim) {
    cout << "\n=== BUKU FAVORIT ===\n";
    tampilKepalaBuku();
    int banyak = 0;
    for (int i = 0; i < jumlahFav; i++) {
        int b = cariBuku(favBuku[i], 0);
        if (favNim[i] == nim && b != -1) {
            tampilSatuBuku(b);
            banyak++;
        }
    }
    if (banyak == 0) cout << "(belum ada favorit)\n";

    string s = input("ID buku untuk tambah/hapus (Enter = kembali)");
    if (s == "") return;
    int id = keAngka(s);
    if (cariBukuAda(id) == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    for (int i = 0; i < jumlahFav; i++) {
        if (favNim[i] == nim && favBuku[i] == id) {
            favNim[i] = favNim[jumlahFav - 1];     // isi dengan baris terakhir
            favBuku[i] = favBuku[jumlahFav - 1];
            jumlahFav--;
            simpanFavorit();
            cout << "Dihapus dari favorit.\n";
            return;
        }
    }
    if (penuh(jumlahFav)) return;
    favNim[jumlahFav] = nim;
    favBuku[jumlahFav] = id;
    jumlahFav++;
    simpanFavorit();
    cout << "Ditambahkan ke favorit.\n";
}
