#include <iostream>
#include "buku.h"
#include "pinjam.h"
#include "reservasi.h"
#include "storage.h"
#include "utils.h"
using namespace std;

// REKURSIF: cari baris buku mulai dari baris i. Hasil -1 jika tidak ada.
int cariBuku(int id, int i) {
    if (i >= jumlahBuku) return -1;          // basis: data habis
    if (bukuAngka[i][B_ID] == id) return i;  // basis: ketemu
    return cariBuku(id, i + 1);              // lanjut ke baris berikutnya
}

// Menghitung banyak orang yang antre untuk satu buku
int jumlahAntrean(int idBuku) {
    int n = 0;
    for (int i = 0; i < jumlahRes; i++) {
        if (res[i][R_BUKU] == idBuku && !hangus(i)) n++;
    }
    return n;
}

string judulBuku(int id) {
    int b = cariBuku(id, 0);
    if (b == -1) return "(dihapus)";
    return bukuTeks[b][B_JUDUL];
}

void tampilKepalaBuku() {
    cout << kolom("ID", 5) << kolom("Judul", 32) << kolom("Penulis", 22) << kolom("Stok", 6)
         << kolom("Antrean", 9) << "Status\n";
    garis(88);
}

void tampilSatuBuku(int i) {
    int antre = jumlahAntrean(bukuAngka[i][B_ID]);
    string status = "Tidak tersedia";
    if (bukuAngka[i][B_STOK] > antre) status = "Tersedia";
    cout << kolom(to_string(bukuAngka[i][B_ID]), 5) << kolom(potong(bukuTeks[i][B_JUDUL], 30), 32)
         << kolom(potong(bukuTeks[i][B_PENULIS], 20), 22) << kolom(to_string(bukuAngka[i][B_STOK]), 6)
         << kolom(to_string(antre), 9) << status << '\n';
}

// Menampilkan semua buku
void tampilBuku() {
    tampilKepalaBuku();
    for (int i = 0; i < jumlahBuku; i++) tampilSatuBuku(i);
    if (jumlahBuku == 0) cout << "(belum ada buku)\n";
}

// Menampilkan buku yang judul atau penulisnya mengandung kata kunci
void cariJudul() {
    string kata = lower(input("Kata kunci judul/penulis"));
    int ketemu = 0;
    tampilKepalaBuku();
    for (int i = 0; i < jumlahBuku; i++) {
        if (mengandung(lower(bukuTeks[i][B_JUDUL]), kata) || mengandung(lower(bukuTeks[i][B_PENULIS]), kata)) {
            tampilSatuBuku(i);
            ketemu++;
        }
    }
    if (ketemu == 0) cout << "(belum ada buku)\n";
}

void tambahBuku() {
    int id = 1;
    if (jumlahBuku > 0) id = bukuAngka[jumlahBuku - 1][B_ID] + 1;
    string judul = input("Judul");
    string penulis = input("Penulis");
    int stok = inputInt("Stok");
    if (judul == "" || stok < 0) { cout << "Data tidak valid.\n"; return; }
    if (penuh(jumlahBuku)) return;
    bukuAngka[jumlahBuku][B_ID] = id;
    bukuTeks[jumlahBuku][B_JUDUL] = judul;
    bukuTeks[jumlahBuku][B_PENULIS] = penulis;
    bukuAngka[jumlahBuku][B_STOK] = stok;
    jumlahBuku++;
    simpanBuku();
    cout << "Buku ditambahkan dengan ID " << id << ".\n";
}

void editBuku() {
    int b = cariBuku(inputInt("ID buku"), 0);
    if (b == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    bukuTeks[b][B_JUDUL] = ubahField(bukuTeks[b][B_JUDUL], "Judul");
    bukuTeks[b][B_PENULIS] = ubahField(bukuTeks[b][B_PENULIS], "Penulis");
    string stok = ubahField(to_string(bukuAngka[b][B_STOK]), "Stok tersedia");
    int angka = keAngka(stok);
    if (angka < 0) angka = 0;
    bukuAngka[b][B_STOK] = angka;
    simpanBuku();
    cout << "Buku diperbarui.\n";
}

void hapusBuku() {
    int id = inputInt("ID buku");
    if (cariBuku(id, 0) == -1) { cout << "Buku tidak ditemukan.\n"; return; }
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjam[i][P_BUKU] == id && masihDipinjam(i)) {
            cout << "Buku sedang dipinjam, tidak bisa dihapus.\n";
            return;
        }
    }
    // Hapus dengan cara menyalin baris yang dipertahankan ke depan
    int n = 0;
    for (int i = 0; i < jumlahBuku; i++) {
        if (bukuAngka[i][B_ID] == id) continue;
        for (int k = 0; k < 2; k++) {       // nested loop: salin tiap kolom
            bukuTeks[n][k] = bukuTeks[i][k];
            bukuAngka[n][k] = bukuAngka[i][k];
        }
        n++;
    }
    jumlahBuku = n;
    for (int i = jumlahRes - 1; i >= 0; i--) {
        if (res[i][R_BUKU] == id) hapusBarisReservasi(i);
    }
    simpanBuku();
    simpanReservasi();
    cout << "Buku dihapus.\n";
}
