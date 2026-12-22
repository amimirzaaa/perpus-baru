#include <iostream>
#include "auth.h"
#include "menu_admin.h"
#include "menu_user.h"
#include "storage.h"
#include "utils.h"
using namespace std;

int main() {
    muatData();
    int pilih;
    do {
        cout << "\n=== PERPUSTAKAAN ===\n1. Login mahasiswa\n2. Registrasi mahasiswa\n3. Login admin\n0. Keluar\n";
        pilih = inputInt("Pilih");
        switch (pilih) {
            case 1: {
                string nim = loginUser();
                if (nim != "") menuUser(nim);
                break;
            }
            case 2: registrasi(); break;
            case 3:
                if (loginAdmin()) menuAdmin();
                else cout << "Login admin gagal.\n";
                break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
    return 0;
}
