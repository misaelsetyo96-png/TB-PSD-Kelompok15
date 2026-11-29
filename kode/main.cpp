// main.cpp - program utama SiPus (kerangka awal)
#include <iostream>
#include "sipus.h"
using namespace std;

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4); // Kapasitas awal kecil agar fitur pembesaran teruji
    // TODO: inisialisasi anggota & transaksi

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku      5. Kembalikan Buku\n"
             << "2. Kelola Anggota   6. Cari Buku\n"
             << "3. Daftar Buku      7. Laporan Bulanan\n"
             << "4. Pinjam Buku      0. Keluar\n"
             << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();
        switch (pilihan) {
            case 1: /* menuBuku(buku); */ break;
            // TODO: case 2 s.d. 7
        }
    } while (pilihan != 0);

    bebaskan(buku); // Wajib: tidak boleh ada kebocoran
    // TODO: bebaskan anggota & transaksi
    return 0;
}
