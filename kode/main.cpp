#include <iostream>
#include <limits>
#include "sipus.h"

using namespace std;

int main() {
    DaftarBuku buku{};
    DaftarAnggota anggota{};
    DaftarTransaksi transaksi{};

    // Kapasitas awal maksimal 4 sesuai ketentuan
    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    int pilihan = -1;

    do {
        cout << "\n========================================\n";
        cout << "       SiPus: Perpustakaan Mini\n";
        cout << "========================================\n";
        cout << "1. Kelola Buku\n";
        cout << "2. Kelola Anggota\n";
        cout << "3. Daftar Buku\n";
        cout << "4. Pinjam Buku\n";
        cout << "5. Kembalikan Buku\n";
        cout << "6. Cari Buku\n";
        cout << "7. Laporan Bulanan\n";
        cout << "8. Riwayat dan Total Denda\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";

        if (!(cin >> pilihan)) {
            if (cin.eof()) {
                break;
            }

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            cout << "Input harus berupa angka.\n";
            pilihan = -1;
            continue;
        }

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        switch (pilihan) {
            case 1:
                menuBuku(buku, transaksi);
                break;

            case 2:
                menuAnggota(anggota);
                break;

            case 3:
                tampilBuku(buku);
                break;

            case 4:
                menuPinjam(transaksi, buku, anggota);
                break;

            case 5:
                menuKembali(transaksi, buku, anggota);
                break;

            case 6:
                menuCariBuku(buku);
                break;

            case 7:
                menuLaporan(transaksi, buku);
                break;

            case 8:
                menuRiwayat(transaksi);
                break;

            case 0:
                cout << "\nTerima kasih telah menggunakan SiPus.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia.\n";
                break;
        }

    } while (pilihan != 0);

    // Membebaskan seluruh array dinamis
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);

    return 0;
}