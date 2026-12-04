// transaksi.cpp - Modul Transaksi (Mahasiswa B): F3, F4, F8
#include "sipus.h"

bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai) {
            return true;
        }
    }
    return false;
}
