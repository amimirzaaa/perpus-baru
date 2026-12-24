// Catatan: baca/tulis file (fstream) berada di luar materi dasar,
// tetapi wajib ada supaya data tidak hilang saat program ditutup.
#include <fstream>
#include <iostream>
#include "storage.h"
#include "utils.h"
using namespace std;

// Array dibuat di sini
string mhs[MAKS_DATA][4];
int jumlahMhs = 0;
string users[MAKS_DATA][3];
int jumlahUser = 0;
string bukuTeks[MAKS_DATA][2];
int bukuAngka[MAKS_DATA][2];
int jumlahBuku = 0;
string pinjamNim[MAKS_DATA];
long long pinjam[MAKS_DATA][5];
int jumlahPinjam = 0;
string resNim[MAKS_DATA];
long long res[MAKS_DATA][4];
int jumlahRes = 0;

// Memecah satu baris berdasarkan tanda |, mengembalikan jumlah kolom
int pecah(string baris, string hasil[6]) {
    int n = 0;
    string item = "";
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            if (n < 6) hasil[n] = item;
            n++;
            item = "";
        } else {
            item += baris[i];
        }
    }
    if (item != "") {
        if (n < 6) hasil[n] = item;
        n++;
    }
    return n;
}

// Jika file berisi lebih banyak dari ukuran array, program dihentikan
// supaya data di file tidak terpotong saat disimpan ulang
void cekMuat(int jumlah) {
    if (jumlah >= MAKS_DATA) {
        cout << "Data di file melebihi MAKS_DATA. Perbesar nilainya di config.h\n";
        exit(1);
    }
}

void muatData() {
    string baris;
    string r[6];

    ifstream f1(FILE_MHS);
    while (getline(f1, baris)) {
        if (pecah(baris, r) < 4) continue;
        cekMuat(jumlahMhs);
        for (int k = 0; k < 4; k++) mhs[jumlahMhs][k] = r[k];
        jumlahMhs++;
    }

    ifstream f2(FILE_USER);
    while (getline(f2, baris)) {
        if (pecah(baris, r) < 3) continue;
        cekMuat(jumlahUser);
        users[jumlahUser][U_NIM] = r[0];
        users[jumlahUser][U_PASS] = r[1];
        users[jumlahUser][U_AKTIF] = "0";
        if (r[2] == "1") users[jumlahUser][U_AKTIF] = "1";
        jumlahUser++;
    }

    ifstream f3(FILE_BUKU);
    while (getline(f3, baris)) {
        if (pecah(baris, r) < 4) continue;
        cekMuat(jumlahBuku);
        bukuAngka[jumlahBuku][B_ID] = keAngka(r[0]);
        bukuTeks[jumlahBuku][B_JUDUL] = r[1];
        bukuTeks[jumlahBuku][B_PENULIS] = r[2];
        bukuAngka[jumlahBuku][B_STOK] = keAngka(r[3]);
        jumlahBuku++;
    }

    ifstream f4(FILE_PINJAM);
    while (getline(f4, baris)) {
        int n = pecah(baris, r);
        if (n < 5) continue;
        cekMuat(jumlahPinjam);
        pinjam[jumlahPinjam][P_ID] = keAngka(r[0]);
        pinjamNim[jumlahPinjam] = r[1];
        pinjam[jumlahPinjam][P_BUKU] = keAngka(r[2]);
        pinjam[jumlahPinjam][P_TGL_PINJAM] = keAngka(r[3]);
        pinjam[jumlahPinjam][P_TGL_KEMBALI] = keAngka(r[4]);
        pinjam[jumlahPinjam][P_PERPANJANG] = 0;
        if (n > 5 && r[5] == "1") pinjam[jumlahPinjam][P_PERPANJANG] = 1;
        jumlahPinjam++;
    }

    ifstream f5(FILE_RESERVASI);
    while (getline(f5, baris)) {
        int n = pecah(baris, r);
        if (n < 4) continue;
        cekMuat(jumlahRes);
        res[jumlahRes][R_ID] = keAngka(r[0]);
        resNim[jumlahRes] = r[1];
        res[jumlahRes][R_BUKU] = keAngka(r[2]);
        res[jumlahRes][R_TGL] = keAngka(r[3]);
        res[jumlahRes][R_SIAP] = 0;
        if (n > 4) res[jumlahRes][R_SIAP] = keAngka(r[4]);
        jumlahRes++;
    }
}

void simpanMhs() {
    ofstream f(FILE_MHS);
    for (int i = 0; i < jumlahMhs; i++)
        f << mhs[i][M_NIM] << '|' << mhs[i][M_NAMA] << '|' << mhs[i][M_PRODI] << '|' << mhs[i][M_ANGKATAN] << '\n';
}

void simpanUsers() {
    ofstream f(FILE_USER);
    for (int i = 0; i < jumlahUser; i++)
        f << users[i][U_NIM] << '|' << users[i][U_PASS] << '|' << users[i][U_AKTIF] << '\n';
}

void simpanBuku() {
    ofstream f(FILE_BUKU);
    for (int i = 0; i < jumlahBuku; i++)
        f << bukuAngka[i][B_ID] << '|' << bukuTeks[i][B_JUDUL] << '|' << bukuTeks[i][B_PENULIS] << '|' << bukuAngka[i][B_STOK] << '\n';
}

void simpanPinjam() {
    ofstream f(FILE_PINJAM);
    for (int i = 0; i < jumlahPinjam; i++)
        f << pinjam[i][P_ID] << '|' << pinjamNim[i] << '|' << pinjam[i][P_BUKU] << '|' << pinjam[i][P_TGL_PINJAM] << '|'
          << pinjam[i][P_TGL_KEMBALI] << '|' << pinjam[i][P_PERPANJANG] << '\n';
}

void simpanReservasi() {
    ofstream f(FILE_RESERVASI);
    for (int i = 0; i < jumlahRes; i++)
        f << res[i][R_ID] << '|' << resNim[i] << '|' << res[i][R_BUKU] << '|' << res[i][R_TGL] << '|' << res[i][R_SIAP] << '\n';
}
