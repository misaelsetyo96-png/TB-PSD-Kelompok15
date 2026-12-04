#include "sipus.h"
#include <iostream>
#include <iomanip>

using namespace std;

// ================= F7: MENGISI REKAP =================

void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b,
              int rekap[][JML_BULAN]) {

    // Mengosongkan seluruh isi array 2D
    for (int i = 0; i < JML_KATEGORI; ++i) {
        for (int j = 0; j < JML_BULAN; ++j) {
            rekap[i][j] = 0;
        }
    }

    // Menghitung transaksi peminjaman berdasarkan
    // kategori buku dan bulan peminjaman
    for (int i = 0; i < t.n; ++i) {
        const Transaksi& trx = t.data[i];

        // Hanya menghitung transaksi yang valid
        if (trx.tglPinjam.bulan < 1 ||
            trx.tglPinjam.bulan > JML_BULAN) {
            continue;
        }

        int kategori = -1;

        // Mencari kategori buku berdasarkan kode
        for (int j = 0; j < b.n; ++j) {
            if (b.data[j].kode == trx.kodeBuku) {
                kategori = b.data[j].kategori;
                break;
            }
        }

        if (kategori >= 0 &&
            kategori < JML_KATEGORI) {
            int bulan = trx.tglPinjam.bulan - 1;
            ++rekap[kategori][bulan];
        }
    }
}

// ================= F7: MENAMPILKAN REKAP =================

void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]) {

    const string namaBulan[JML_BULAN] = {
        "Jan", "Feb", "Mar", "Apr",
        "Mei", "Jun", "Jul", "Agu",
        "Sep", "Okt", "Nov", "Des"
    };

    int totalBaris[JML_KATEGORI] = {};
    int totalKolom[JML_BULAN] = {};

    cout << "\n========== REKAP PEMINJAMAN ==========\n\n";

    cout << left << setw(18) << "Kategori";

    for (int j = 0; j < JML_BULAN; ++j) {
        cout << right << setw(5) << namaBulan[j];
    }

    cout << right << setw(8) << "Total" << '\n';

    cout << string(18 + JML_BULAN * 5 + 8, '-') << '\n';

    int kategoriTerpopuler = 0;

    for (int i = 0; i < JML_KATEGORI; ++i) {
        cout << left << setw(18) << namaKategori[i];

        for (int j = 0; j < JML_BULAN; ++j) {
            cout << right << setw(5) << rekap[i][j];

            totalBaris[i] += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }

        cout << right << setw(8) << totalBaris[i] << '\n';

        if (totalBaris[i] >
            totalBaris[kategoriTerpopuler]) {
            kategoriTerpopuler = i;
        }
    }

    cout << string(18 + JML_BULAN * 5 + 8, '-') << '\n';

    cout << left << setw(18) << "Total";

    int totalKeseluruhan = 0;

    for (int j = 0; j < JML_BULAN; ++j) {
        cout << right << setw(5) << totalKolom[j];
        totalKeseluruhan += totalKolom[j];
    }

    cout << right << setw(8) << totalKeseluruhan << '\n';

    cout << "\nKategori terpopuler: ";

    if (totalKeseluruhan == 0) {
        cout << "Belum ada peminjaman.\n";
    } else {
        cout << namaKategori[kategoriTerpopuler]
             << " (" << totalBaris[kategoriTerpopuler]
             << " peminjaman)\n";
    }
}

// ================= MENU F7 =================

void menuLaporan(const DaftarTransaksi& t,
                 const DaftarBuku& b) {

    const string namaKategori[JML_KATEGORI] = {
        "Pemrograman",
        "Basis Data",
        "Jaringan",
        "Matematika",
        "Umum"
    };

    int rekap[JML_KATEGORI][JML_BULAN] = {};

    isiRekap(t, b, rekap);
    tampilRekap(rekap, namaKategori);
}