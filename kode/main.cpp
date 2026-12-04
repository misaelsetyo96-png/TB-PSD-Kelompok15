// main.cpp - program utama SiPus
#include <iostream>
#include <limits>
#include "sipus.h"
using namespace std;

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi{nullptr, 0, 0};

    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    // TODO: inisialisasi transaksi

    int pilihan = -1;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku      5. Kembalikan Buku\n"
             << "2. Kelola Anggota   6. Cari Buku\n"
             << "3. Daftar Buku      7. Laporan Bulanan\n"
             << "4. Pinjam Buku      0. Keluar\n"
             << "Pilihan: ";

        if (!(cin >> pilihan)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka.\n";
            pilihan = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1:
                menuBuku(buku, transaksi);
                break;
            case 2:
                menuAnggota(anggota);
                break;
            // TODO: case 3 s.d. 7

            case 0:
                cout << "Terima kasih.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia.\n";
                break;
        }

    } while (pilihan != 0);

    bebaskan(buku);
    bebaskan(anggota);
    // TODO: bebaskan transaksi

    return 0;
}
