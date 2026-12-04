// transaksi.cpp - Modul Transaksi (Mahasiswa B): F3, F4, F8
#include "sipus.h"

namespace {

bool tahunKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

int hariDalamBulan(int bulan, int tahun) {
    static const int HARI[12] = {31, 28, 31, 30, 31, 30,
                                 31, 31, 30, 31, 30, 31};
    if (bulan < 1 || bulan > 12) {
        return 0;
    }
    if (bulan == 2 && tahunKabisat(tahun)) {
        return 29;
    }
    return HARI[bulan - 1];
}

// Jumlah hari sejak 1 Januari tahun 1 sampai tanggal t.
// Selisih dua tanggal = selisih dua angka ini.
int hitungHari(const Tanggal& t) {
    int total = 0;
    for (int th = 1; th < t.tahun; ++th) {
        total += tahunKabisat(th) ? 366 : 365;
    }
    for (int b = 1; b < t.bulan; ++b) {
        total += hariDalamBulan(b, t.tahun);
    }
    return total + t.hari;
}

} // namespace

// ---------- Memori dinamis ----------

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) {
        kapasitasAwal = 1;
    }
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// ---------- Tanggal ----------

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1 || t.bulan < 1 || t.bulan > 12 || t.hari < 1) {
        return false;
    }
    return t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

// Selisih hari dari awal ke akhir (negatif jika akhir sebelum awal).
// Kedua tanggal harus valid.
int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return hitungHari(akhir) - hitungHari(awal);
}

Tanggal tambahHari(const Tanggal& t, int jumlah) {
    Tanggal hasil = t;
    for (int i = 0; i < jumlah; ++i) {
        ++hasil.hari;
        if (hasil.hari > hariDalamBulan(hasil.bulan, hasil.tahun)) {
            hasil.hari = 1;
            ++hasil.bulan;
            if (hasil.bulan > 12) {
                hasil.bulan = 1;
                ++hasil.tahun;
            }
        }
    }
    return hasil;
}

// ---------- Pemeriksaan pinjaman ----------

bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai) {
            return true;
        }
    }
    return false;
}