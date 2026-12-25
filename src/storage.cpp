// Membaca dan menyimpan data. File (fstream) dipakai agar data tidak hilang.
#include <fstream>
#include "storage.h"
#include "utils.h"
using namespace std;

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
string antreNim[MAKS_DATA];
long long antre[MAKS_DATA][4];
int jumlahAntre = 0;
string favNim[MAKS_DATA];
int favBuku[MAKS_DATA];
int jumlahFav = 0;

// Memotong satu baris pada tanda |. Contoh "a|b" menjadi r[0]="a", r[1]="b"
void pecah(string baris, string r[6]) {
    for (int k = 0; k < 6; k++) r[k] = "";
    int k = 0;
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|' && k < 5) k++;
        else if (baris[i] != '\r') r[k] += baris[i];
    }
}

// Baris dibaca selama file belum habis dan array belum penuh
void muatData() {
    string baris;
    string r[6];

    ifstream f1(FILE_MHS);
    while (jumlahMhs < MAKS_DATA && getline(f1, baris)) {
        pecah(baris, r);
        if (r[0] != "") {
            for (int k = 0; k < 4; k++) mhs[jumlahMhs][k] = r[k];
            jumlahMhs++;
        }
    }
    ifstream f2(FILE_USER);
    while (jumlahUser < MAKS_DATA && getline(f2, baris)) {
        pecah(baris, r);
        if (r[0] != "") {
            for (int k = 0; k < 3; k++) users[jumlahUser][k] = r[k];
            jumlahUser++;
        }
    }
    ifstream f3(FILE_BUKU);
    while (jumlahBuku < MAKS_DATA && getline(f3, baris)) {
        pecah(baris, r);
        if (r[0] != "") {
            bukuAngka[jumlahBuku][B_ID] = keAngka(r[0]);
            bukuTeks[jumlahBuku][B_JUDUL] = r[1];
            bukuTeks[jumlahBuku][B_PENULIS] = r[2];
            bukuAngka[jumlahBuku][B_STOK] = keAngka(r[3]);
            if (r[3] == "-1") bukuAngka[jumlahBuku][B_STOK] = -1;   // buku dihapus
            jumlahBuku++;
        }
    }
    ifstream f4(FILE_PINJAM);
    while (jumlahPinjam < MAKS_DATA && getline(f4, baris)) {
        pecah(baris, r);
        if (r[0] != "") {
            pinjam[jumlahPinjam][P_ID] = keAngka(r[0]);
            pinjamNim[jumlahPinjam] = r[1];
            pinjam[jumlahPinjam][P_BUKU] = keAngka(r[2]);
            pinjam[jumlahPinjam][P_PINJAM] = keAngka(r[3]);
            pinjam[jumlahPinjam][P_KEMBALI] = keAngka(r[4]);
            pinjam[jumlahPinjam][P_PERPANJANG] = keAngka(r[5]);
            jumlahPinjam++;
        }
    }
    ifstream f5(FILE_ANTREAN);
    while (jumlahAntre < MAKS_DATA && getline(f5, baris)) {
        pecah(baris, r);
        if (r[0] != "") {
            antre[jumlahAntre][R_ID] = keAngka(r[0]);
            antreNim[jumlahAntre] = r[1];
            antre[jumlahAntre][R_BUKU] = keAngka(r[2]);
            antre[jumlahAntre][R_TGL] = keAngka(r[3]);
            antre[jumlahAntre][R_SIAP] = keAngka(r[4]);
            jumlahAntre++;
        }
    }
    ifstream f6(FILE_FAVORIT);
    while (jumlahFav < MAKS_DATA && getline(f6, baris)) {
        pecah(baris, r);
        if (r[0] != "") {
            favNim[jumlahFav] = r[0];
            favBuku[jumlahFav] = keAngka(r[1]);
            jumlahFav++;
        }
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
        f << bukuAngka[i][B_ID] << '|' << bukuTeks[i][B_JUDUL] << '|' << bukuTeks[i][B_PENULIS] << '|'
          << bukuAngka[i][B_STOK] << '\n';
}

void simpanPinjam() {
    ofstream f(FILE_PINJAM);
    for (int i = 0; i < jumlahPinjam; i++)
        f << pinjam[i][P_ID] << '|' << pinjamNim[i] << '|' << pinjam[i][P_BUKU] << '|' << pinjam[i][P_PINJAM] << '|'
          << pinjam[i][P_KEMBALI] << '|' << pinjam[i][P_PERPANJANG] << '\n';
}

void simpanAntrean() {
    ofstream f(FILE_ANTREAN);
    for (int i = 0; i < jumlahAntre; i++)
        f << antre[i][R_ID] << '|' << antreNim[i] << '|' << antre[i][R_BUKU] << '|' << antre[i][R_TGL] << '|'
          << antre[i][R_SIAP] << '\n';
}

void simpanFavorit() {
    ofstream f(FILE_FAVORIT);
    for (int i = 0; i < jumlahFav; i++)
        f << favNim[i] << '|' << favBuku[i] << '\n';
}
