#include "auth.h"
#include "menu_admin.h"
#include "menu_user.h"
#include "simulasi.h"
#include "storage.h"
#include "utils.h"
#include <iostream>
using namespace std;

int main() {
    Data d;
    muatData(d);
    while (true) {
        cout << "\n=== PERPUSTAKAAN ===\n";
        bannerWaktu();
        cout << "1. Login mahasiswa\n2. Registrasi mahasiswa\n3. Login admin\n0. Keluar\n";
        switch (inputInt("Pilih")) {
            case 1:
                if (string nim = loginUser(d); !nim.empty()) menuUser(d, nim);
                break;
            case 2: registrasi(d); break;
            case 3:
                if (loginAdmin()) menuAdmin(d);
                else cout << "Login admin gagal.\n";
                break;
            case 0: return 0;
            default: cout << "Pilihan tidak valid.\n";
        }
    }
}
