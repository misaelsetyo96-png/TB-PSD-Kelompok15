
#include "sipus.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

namespace {

bool tahunKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0)
           || tahun % 400 == 0;
}

int hariDalamBulan(int bulan, int tahun) {
    const int HARI[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (bulan < 1 || bulan > 12) {
        return 0;
    }

    if (bulan == 2 && tahunKabisat(tahun)) {
        return 29;
    }

    return HARI[bulan - 1];
}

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

void perbesarTransaksi(DaftarTransaksi& d) {
    int kapasitasBaru =
        (d.kapasitas < 1) ? 1 : d.kapasitas * 2;

    Transaksi* dataBaru =
        new Transaksi[kapasitasBaru];

    for (int i = 0; i < d.n; ++i) {
        dataBaru[i] = d.data[i];
    }

    delete[] d.data;

    d.data = dataBaru;
    d.kapasitas = kapasitasBaru;
}

int nomorTransaksiBerikutnya(const DaftarTransaksi& t) {
    int terbesar = 0;

    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].nomor > terbesar) {
            terbesar = t.data[i].nomor;
        }
    }

    return terbesar + 1;
}

bool bacaTanggal(Tanggal& t) {
    cout << "Tanggal (hari bulan tahun): ";

    if (!(cin >> t.hari >> t.bulan >> t.tahun)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tanggal harus berupa angka.\n";
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!tanggalValid(t)) {
        cout << "Tanggal tidak valid.\n";
        return false;
    }

    return true;
}

} // namespace

// ================= MEMORI DINAMIS =================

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

// ================= VALIDASI TANGGAL =================

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1 || t.bulan < 1 ||
        t.bulan > 12 || t.hari < 1) {
        return false;
    }

    return t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

Tanggal tambahHari(const Tanggal& t, int jumlah) {
    Tanggal hasil = t;

    for (int i = 0; i < jumlah; ++i) {
        ++hasil.hari;

        if (hasil.hari >
            hariDalamBulan(hasil.bulan, hasil.tahun)) {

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

int selisihHari(const Tanggal& awal,
                const Tanggal& akhir) {
    if (!tanggalValid(awal) || !tanggalValid(akhir)) {
        return -1;
    }

    return hitungHari(akhir) - hitungHari(awal);
}

// ================= PEMERIKSAAN PINJAMAN =================

bool bukuSedangDipinjam(const DaftarTransaksi& t,
                        const string& kode) {
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].kodeBuku == kode &&
            !t.data[i].selesai) {
            return true;
        }
    }

    return false;
}

// ================= F3: PEMINJAMAN =================

bool pinjamBuku(DaftarTransaksi& t,
                DaftarBuku& b,
                DaftarAnggota& a,
                const string& idAg,
                const string& kodeBk,
                const Tanggal& tgl) {

    if (!tanggalValid(tgl)) {
        return false;
    }

    Anggota* anggota = cariAnggota(a, idAg);
    Buku* buku = cariKode(b, kodeBk);

    if (anggota == nullptr || buku == nullptr) {
        return false;
    }

    if (anggota->sedangPinjam >= MAKS_PINJAM) {
        return false;
    }

    if (buku->stok <= 0) {
        return false;
    }

    if (t.n == t.kapasitas) {
        perbesarTransaksi(t);
    }

    Transaksi baru{};

    baru.nomor = nomorTransaksiBerikutnya(t);
    baru.idAnggota = idAg;
    baru.kodeBuku = kodeBk;
    baru.tglPinjam = tgl;
    baru.tglKembali = {0, 0, 0};
    baru.selesai = false;
    baru.denda = 0;

    t.data[t.n] = baru;
    ++t.n;

    --buku->stok;
    ++buku->totalDipinjam;
    ++anggota->sedangPinjam;

    return true;
}

// ================= F4: PENGEMBALIAN =================

bool kembalikanBuku(DaftarTransaksi& t,
                    DaftarBuku& b,
                    DaftarAnggota& a,
                    int nomor,
                    const Tanggal& tgl) {

    if (!tanggalValid(tgl)) {
        return false;
    }

    for (int i = 0; i < t.n; ++i) {
        Transaksi& trx = t.data[i];

        if (trx.nomor == nomor && !trx.selesai) {
            int lamaPinjam =
                selisihHari(trx.tglPinjam, tgl);

            if (lamaPinjam < 0) {
                return false;
            }

            Buku* buku = cariKode(b, trx.kodeBuku);
            Anggota* anggota =
                cariAnggota(a, trx.idAnggota);

            if (buku == nullptr || anggota == nullptr) {
                return false;
            }

            int terlambat = lamaPinjam - 7;

            if (terlambat < 0) {
                terlambat = 0;
            }

            trx.tglKembali = tgl;
            trx.selesai = true;
            trx.denda = terlambat * DENDA_HARIAN;

            ++buku->stok;

            if (anggota->sedangPinjam > 0) {
                --anggota->sedangPinjam;
            }

            return true;
        }
    }

    return false;
}

// ================= F8: TOTAL DENDA REKURSIF =================

int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) {
        return 0;
    }

    return arr[n - 1].denda +
           totalDendaRekursif(arr, n - 1);
}

// ================= F8: RIWAYAT REKURSIF =================

void tampilRiwayatRekursif(const Transaksi arr[],
                           int n,
                           const string& idAnggota) {
    if (n <= 0) {
        return;
    }

    tampilRiwayatRekursif(arr, n - 1, idAnggota);

    const Transaksi& trx = arr[n - 1];

    if (trx.idAnggota == idAnggota) {
        cout << left
             << setw(10) << trx.nomor
             << setw(12) << trx.kodeBuku
             << setw(12) << trx.tglPinjam.hari
             << "/"
             << trx.tglPinjam.bulan
             << "/"
             << trx.tglPinjam.tahun
             << setw(14) << (trx.selesai ? "Selesai" : "Dipinjam")
             << "Rp" << trx.denda << '\n';
    }
}

void menuRiwayat(const DaftarTransaksi& t) {
    string id;

    cout << "\nID anggota: ";
    getline(cin, id);

    cout << "\n========== RIWAYAT TRANSAKSI ==========\n";

    cout << left
         << setw(10) << "Nomor"
         << setw(12) << "Kode Buku"
         << setw(18) << "Tgl Pinjam"
         << setw(14) << "Status"
         << "Denda\n";

    tampilRiwayatRekursif(t.data, t.n, id);

    cout << "\nTotal denda seluruh transaksi: Rp"
         << totalDendaRekursif(t.data, t.n) << '\n';
}

// ================= MENU F3 =================

void menuPinjam(DaftarTransaksi& t,
                DaftarBuku& b,
                DaftarAnggota& a) {
    string id;
    string kode;
    Tanggal tanggal{};

    cout << "\n========== PEMINJAMAN BUKU ==========\n";

    cout << "ID anggota: ";
    getline(cin, id);

    cout << "Kode buku : ";
    getline(cin, kode);

    if (!bacaTanggal(tanggal)) {
        return;
    }

    if (pinjamBuku(t, b, a, id, kode, tanggal)) {
        int nomor = t.data[t.n - 1].nomor;
        Tanggal batas = tambahHari(tanggal, 7);

        cout << "\nPeminjaman berhasil.\n";
        cout << "Nomor transaksi : " << nomor << '\n';
        cout << "Batas kembali   : "
             << batas.hari << '/'
             << batas.bulan << '/'
             << batas.tahun << '\n';
    } else {
        cout << "\nPeminjaman gagal.\n";
        cout << "Periksa ID anggota, kode buku, stok,\n";
        cout << "batas maksimal pinjaman, dan tanggal.\n";
    }
}

// ================= MENU F4 =================

void menuKembali(DaftarTransaksi& t,
                 DaftarBuku& b,
                 DaftarAnggota& a) {
    int nomor;
    Tanggal tanggal{};

    cout << "\n========== PENGEMBALIAN BUKU ==========\n";
    cout << "Nomor transaksi: ";

    if (!(cin >> nomor)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nomor transaksi harus berupa angka.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!bacaTanggal(tanggal)) {
        return;
    }

    if (kembalikanBuku(t, b, a, nomor, tanggal)) {
        for (int i = 0; i < t.n; ++i) {
            if (t.data[i].nomor == nomor) {
                cout << "\nBuku berhasil dikembalikan.\n";
                cout << "Denda: Rp" << t.data[i].denda << '\n';
                break;
            }
        }
    } else {
        cout << "\nPengembalian gagal.\n";
        cout << "Periksa nomor transaksi dan tanggal.\n";
    }
}
