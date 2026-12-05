// uji.cpp - pengujian otomatis SiPus (modul buku dan anggota)
// Kasus uji untuk F3, F4, F7, F8 ditambahkan setelah modul transaksi selesai.
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;

void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

// ---------- F1: kelola buku ----------
void ujiBuku() {
    cout << "\n--- F1: Kelola Buku ---\n";
    DaftarBuku d;
    inisialisasi(d, 2); // kapasitas awal kecil agar pembesaran teruji
    cek(d.kapasitas == 2 && d.n == 0, "inisialisasi buku kapasitas 2");

    for (int i = 1; i <= 5; i++) {
        Buku b = {"BK-00" + to_string(i), "Judul " + to_string(i),
                  "Penulis", 0, 2020 + i, 1, 0};
        tambahBuku(d, b);
    }
    cek(d.n == 5 && d.kapasitas >= 5, "array buku membesar (2 -> >=5)");

    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda), "kode buku ganda ditolak");

    Buku formatSalah = {"BK-01", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, formatSalah), "format kode salah ditolak");

    Buku stokNegatif = {"BK-100", "X", "Y", 0, 2020, -1, 0};
    cek(!tambahBuku(d, stokNegatif), "stok negatif ditolak");

    Buku katSalah = {"BK-101", "X", "Y", 9, 2020, 1, 0};
    cek(!tambahBuku(d, katSalah), "kategori di luar rentang ditolak");

    cek(cariKode(d, "BK-003") != nullptr
        && cariKode(d, "BK-003")->judul == "Judul 3",
        "cariKode menemukan buku");
    cek(cariKode(d, "BK-999") == nullptr, "cariKode kode tidak ada = nullptr");

    Buku baru = {"BK-002", "Judul Baru", "Penulis", 1, 2024, 7, 0};
    cek(ubahBuku(d, "BK-002", baru)
        && cariKode(d, "BK-002")->judul == "Judul Baru",
        "ubahBuku berhasil");
    Buku kodeBeda = {"BK-777", "X", "Y", 0, 2020, 1, 0};
    cek(!ubahBuku(d, "BK-002", kodeBeda), "ubahBuku dengan kode berbeda ditolak");

    // Buku yang masih dipinjam tidak boleh dihapus
    Transaksi trx[2] = {
        {1, "AG-001", "BK-001", {1, 1, 2026}, {0, 0, 0}, false, 0},
        {2, "AG-001", "BK-002", {1, 1, 2026}, {5, 1, 2026}, true, 0}
    };
    DaftarTransaksi t = {trx, 2, 2};
    cek(!hapusBuku(d, t, "BK-001") && d.n == 5,
        "hapus buku yang masih dipinjam ditolak");
    cek(hapusBuku(d, t, "BK-002") && d.n == 4,
        "hapus buku yang sudah dikembalikan berhasil");
    cek(!hapusBuku(d, t, "BK-999"), "hapus kode yang tidak ada gagal");

    bebaskan(d);
    cek(d.data == nullptr && d.n == 0, "memori buku dibebaskan");
}

// ---------- F5 dan F6: cari dan urut ----------
void ujiCariUrut() {
    cout << "\n--- F5 dan F6: Cari dan Urut ---\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-003", "basis data", "Sari", 1, 2022, 2, 5});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 9});
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 1});

    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[1].kode == "BK-002"
        && d.data[2].kode == "BK-003", "urutkanKode");

    urutkanJudul(d);
    cek(d.data[0].judul == "Algoritma" && d.data[1].judul == "basis data"
        && d.data[2].judul == "Struktur Data",
        "urutkanJudul tidak peka huruf besar/kecil");

    urutkanDipinjam(d);
    cek(d.data[0].totalDipinjam == 9 && d.data[1].totalDipinjam == 5
        && d.data[2].totalDipinjam == 1, "urutkanDipinjam (terbanyak dulu)");

    urutkanKode(d);
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-003") == 2,
        "binary search rekursif: kode ditemukan");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-999") == -1,
        "binary search rekursif: kode tidak ada");
    cek(binarySearchKode(d.data, 0, -1, "BK-001") == -1,
        "binary search pada array kosong");

    // Menangkap keluaran cariJudul untuk diperiksa
    ostringstream keluaran;
    streambuf* lama = cout.rdbuf(keluaran.rdbuf());
    cariJudul(d, "STRUKTUR");
    cout.rdbuf(lama);
    string teks = keluaran.str();
    cek(teks.find("BK-002") != string::npos && teks.find("BK-001") == string::npos,
        "cariJudul tidak peka huruf besar/kecil");

    ostringstream keluaran2;
    lama = cout.rdbuf(keluaran2.rdbuf());
    cariJudul(d, "zzz");
    cout.rdbuf(lama);
    cek(keluaran2.str().find("tidak ditemukan") != string::npos,
        "cariJudul tanpa hasil memberi pesan");

    bebaskan(d);
}

// ---------- F2: kelola anggota ----------
void ujiAnggota() {
    cout << "\n--- F2: Kelola Anggota ---\n";
    DaftarAnggota a;
    inisialisasi(a, 2);

    for (int i = 1; i <= 5; i++) {
        Anggota x = {"AG-00" + to_string(i), "Nama " + to_string(i),
                     "Informatika", 0};
        tambahAnggota(a, x);
    }
    cek(a.n == 5 && a.kapasitas >= 5, "array anggota membesar (2 -> >=5)");

    cek(!tambahAnggota(a, {"AG-001", "Lain", "TI", 0}), "ID anggota ganda ditolak");
    cek(!tambahAnggota(a, {"AG-1", "Lain", "TI", 0}), "format ID salah ditolak");
    cek(!tambahAnggota(a, {"AG-050", "", "TI", 0}), "nama kosong ditolak");
    cek(!tambahAnggota(a, {"AG-051", "Lain", "", 0}), "prodi kosong ditolak");

    tambahAnggota(a, {"AG-060", "Budi", "TI", 7});
    cek(cariAnggota(a, "AG-060")->sedangPinjam == 0,
        "anggota baru selalu mulai dari 0 pinjaman");

    Anggota* p = cariAnggota(a, "AG-002");
    cek(p != nullptr && p->nama == "Nama 2", "cariAnggota menemukan anggota");
    p->sedangPinjam = 2;
    cek(cariAnggota(a, "AG-002")->sedangPinjam == 2,
        "pointer cariAnggota mengubah data asli");
    cek(cariAnggota(a, "AG-999") == nullptr, "cariAnggota tidak ada = nullptr");

    cek(ubahAnggota(a, "AG-003", "Nama Baru", "SI")
        && cariAnggota(a, "AG-003")->nama == "Nama Baru", "ubahAnggota berhasil");
    cek(!ubahAnggota(a, "AG-999", "X", "Y"), "ubahAnggota ID tidak ada gagal");
    cek(!ubahAnggota(a, "AG-003", "", "Y"), "ubahAnggota nama kosong ditolak");

    bebaskan(a);
    cek(a.data == nullptr && a.n == 0, "memori anggota dibebaskan");
}

int main() {
    ujiBuku();
    ujiCariUrut();
    ujiAnggota();
    cout << "\n" << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}// uji.cpp - pengujian otomatis SiPus (modul buku dan anggota)
// Kasus uji untuk F3, F4, F7, F8 ditambahkan setelah modul transaksi selesai.
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;

void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

// ---------- F1: kelola buku ----------
void ujiBuku() {
    cout << "\n--- F1: Kelola Buku ---\n";
    DaftarBuku d;
    inisialisasi(d, 2); // kapasitas awal kecil agar pembesaran teruji
    cek(d.kapasitas == 2 && d.n == 0, "inisialisasi buku kapasitas 2");

    for (int i = 1; i <= 5; i++) {
        Buku b = {"BK-00" + to_string(i), "Judul " + to_string(i),
                  "Penulis", 0, 2020 + i, 1, 0};
        tambahBuku(d, b);
    }
    cek(d.n == 5 && d.kapasitas >= 5, "array buku membesar (2 -> >=5)");

    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda), "kode buku ganda ditolak");

    Buku formatSalah = {"BK-01", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, formatSalah), "format kode salah ditolak");

    Buku stokNegatif = {"BK-100", "X", "Y", 0, 2020, -1, 0};
    cek(!tambahBuku(d, stokNegatif), "stok negatif ditolak");

    Buku katSalah = {"BK-101", "X", "Y", 9, 2020, 1, 0};
    cek(!tambahBuku(d, katSalah), "kategori di luar rentang ditolak");

    cek(cariKode(d, "BK-003") != nullptr
        && cariKode(d, "BK-003")->judul == "Judul 3",
        "cariKode menemukan buku");
    cek(cariKode(d, "BK-999") == nullptr, "cariKode kode tidak ada = nullptr");

    Buku baru = {"BK-002", "Judul Baru", "Penulis", 1, 2024, 7, 0};
    cek(ubahBuku(d, "BK-002", baru)
        && cariKode(d, "BK-002")->judul == "Judul Baru",
        "ubahBuku berhasil");
    Buku kodeBeda = {"BK-777", "X", "Y", 0, 2020, 1, 0};
    cek(!ubahBuku(d, "BK-002", kodeBeda), "ubahBuku dengan kode berbeda ditolak");

    // Buku yang masih dipinjam tidak boleh dihapus
    Transaksi trx[2] = {
        {1, "AG-001", "BK-001", {1, 1, 2026}, {0, 0, 0}, false, 0},
        {2, "AG-001", "BK-002", {1, 1, 2026}, {5, 1, 2026}, true, 0}
    };
    DaftarTransaksi t = {trx, 2, 2};
    cek(!hapusBuku(d, t, "BK-001") && d.n == 5,
        "hapus buku yang masih dipinjam ditolak");
    cek(hapusBuku(d, t, "BK-002") && d.n == 4,
        "hapus buku yang sudah dikembalikan berhasil");
    cek(!hapusBuku(d, t, "BK-999"), "hapus kode yang tidak ada gagal");

    bebaskan(d);
    cek(d.data == nullptr && d.n == 0, "memori buku dibebaskan");
}

// ---------- F5 dan F6: cari dan urut ----------
void ujiCariUrut() {
    cout << "\n--- F5 dan F6: Cari dan Urut ---\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-003", "basis data", "Sari", 1, 2022, 2, 5});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 9});
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 1});

    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[1].kode == "BK-002"
        && d.data[2].kode == "BK-003", "urutkanKode");

    urutkanJudul(d);
    cek(d.data[0].judul == "Algoritma" && d.data[1].judul == "basis data"
        && d.data[2].judul == "Struktur Data",
        "urutkanJudul tidak peka huruf besar/kecil");

    urutkanDipinjam(d);
    cek(d.data[0].totalDipinjam == 9 && d.data[1].totalDipinjam == 5
        && d.data[2].totalDipinjam == 1, "urutkanDipinjam (terbanyak dulu)");

    urutkanKode(d);
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-003") == 2,
        "binary search rekursif: kode ditemukan");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-999") == -1,
        "binary search rekursif: kode tidak ada");
    cek(binarySearchKode(d.data, 0, -1, "BK-001") == -1,
        "binary search pada array kosong");

    // Menangkap keluaran cariJudul untuk diperiksa
    ostringstream keluaran;
    streambuf* lama = cout.rdbuf(keluaran.rdbuf());
    cariJudul(d, "STRUKTUR");
    cout.rdbuf(lama);
    string teks = keluaran.str();
    cek(teks.find("BK-002") != string::npos && teks.find("BK-001") == string::npos,
        "cariJudul tidak peka huruf besar/kecil");

    ostringstream keluaran2;
    lama = cout.rdbuf(keluaran2.rdbuf());
    cariJudul(d, "zzz");
    cout.rdbuf(lama);
    cek(keluaran2.str().find("tidak ditemukan") != string::npos,
        "cariJudul tanpa hasil memberi pesan");

    bebaskan(d);
}

// ---------- F2: kelola anggota ----------
void ujiAnggota() {
    cout << "\n--- F2: Kelola Anggota ---\n";
    DaftarAnggota a;
    inisialisasi(a, 2);

    for (int i = 1; i <= 5; i++) {
        Anggota x = {"AG-00" + to_string(i), "Nama " + to_string(i),
                     "Informatika", 0};
        tambahAnggota(a, x);
    }
    cek(a.n == 5 && a.kapasitas >= 5, "array anggota membesar (2 -> >=5)");

    cek(!tambahAnggota(a, {"AG-001", "Lain", "TI", 0}), "ID anggota ganda ditolak");
    cek(!tambahAnggota(a, {"AG-1", "Lain", "TI", 0}), "format ID salah ditolak");
    cek(!tambahAnggota(a, {"AG-050", "", "TI", 0}), "nama kosong ditolak");
    cek(!tambahAnggota(a, {"AG-051", "Lain", "", 0}), "prodi kosong ditolak");

    tambahAnggota(a, {"AG-060", "Budi", "TI", 7});
    cek(cariAnggota(a, "AG-060")->sedangPinjam == 0,
        "anggota baru selalu mulai dari 0 pinjaman");

    Anggota* p = cariAnggota(a, "AG-002");
    cek(p != nullptr && p->nama == "Nama 2", "cariAnggota menemukan anggota");
    p->sedangPinjam = 2;
    cek(cariAnggota(a, "AG-002")->sedangPinjam == 2,
        "pointer cariAnggota mengubah data asli");
    cek(cariAnggota(a, "AG-999") == nullptr, "cariAnggota tidak ada = nullptr");

    cek(ubahAnggota(a, "AG-003", "Nama Baru", "SI")
        && cariAnggota(a, "AG-003")->nama == "Nama Baru", "ubahAnggota berhasil");
    cek(!ubahAnggota(a, "AG-999", "X", "Y"), "ubahAnggota ID tidak ada gagal");
    cek(!ubahAnggota(a, "AG-003", "", "Y"), "ubahAnggota nama kosong ditolak");

    bebaskan(a);
    cek(a.data == nullptr && a.n == 0, "memori anggota dibebaskan");
}


// ---------- Fitur tambahan: Merge Sort ----------
void ujiMergeSort() {
    cout << "\n--- Fitur Tambahan: Merge Sort ---\n";
    long long selection = 0;
    long long merge = 0;

    DaftarBuku d;
    inisialisasi(d, 2);
    for (int i = 0; i < 50; ++i) {
        string kode = "BK-";
        kode += (i < 10 ? "00" : "0");
        kode += to_string(i);
        tambahBuku(d, {
            kode,
            "Judul " + to_string((i * 17) % 50),
            "Penulis",
            i % JML_KATEGORI,
            2020 + i % 5,
            1,
            (i * 13) % 100
        });
    }

    urutkanMergeDanBandingkan(
        d, KriteriaUrutBuku::Kode, selection, merge);
    bool kodeBenar = true;
    bool kodeUnik = true;
    for (int i = 0; i < d.n; ++i) {
        string harapan = "BK-";
        harapan += (i < 10 ? "00" : "0");
        harapan += to_string(i);
        if (d.data[i].kode != harapan) {
            kodeBenar = false;
        }
        for (int j = i + 1; j < d.n; ++j) {
            if (d.data[i].kode == d.data[j].kode) {
                kodeUnik = false;
            }
        }
    }
    cek(kodeBenar, "50 buku terurut berdasarkan kode");
    cek(selection == 1225, "Selection Sort menghitung 1225 perbandingan");
    cek(merge > 0 && merge < selection,
        "Merge Sort memakai lebih sedikit perbandingan");
    cek(d.n == 50 && kodeUnik,
        "jumlah buku tetap dan tidak ada kode ganda");

    urutkanMergeDanBandingkan(
        d, KriteriaUrutBuku::TotalDipinjam, selection, merge);
    bool jumlahTerurut = true;
    for (int i = 1; i < d.n; ++i) {
        if (d.data[i - 1].totalDipinjam < d.data[i].totalDipinjam) {
            jumlahTerurut = false;
        }
    }
    cek(jumlahTerurut, "urutan jumlah dipinjam dari terbanyak");
    bebaskan(d);

    DaftarBuku judul;
    inisialisasi(judul, 2);
    tambahBuku(judul, {"BK-003", "sama", "P", 0, 2020, 1, 0});
    tambahBuku(judul, {"BK-001", "Alpha", "P", 0, 2020, 1, 0});
    tambahBuku(judul, {"BK-002", "SAMA", "P", 0, 2020, 1, 0});
    tambahBuku(judul, {"BK-004", "beta", "P", 0, 2020, 1, 0});
    urutkanMergeDanBandingkan(
        judul, KriteriaUrutBuku::Judul, selection, merge);
    cek(judul.data[0].kode == "BK-001"
        && judul.data[1].kode == "BK-004",
        "judul terurut tanpa membedakan huruf besar/kecil");
    cek(judul.data[2].kode == "BK-003"
        && judul.data[3].kode == "BK-002",
        "judul kembar mempertahankan urutan awal (stabil)");
    bebaskan(judul);

    DaftarBuku kosong;
    inisialisasi(kosong, 2);
    urutkanMergeDanBandingkan(
        kosong, KriteriaUrutBuku::Kode, selection, merge);
    cek(kosong.n == 0 && selection == 0 && merge == 0,
        "daftar kosong aman dengan hitungan nol");
    bebaskan(kosong);

    DaftarBuku satu;
    inisialisasi(satu, 2);
    tambahBuku(satu, {"BK-001", "Satu", "P", 0, 2020, 1, 0});
    urutkanMergeDanBandingkan(
        satu, KriteriaUrutBuku::Kode, selection, merge);
    cek(satu.n == 1 && satu.data[0].kode == "BK-001"
        && selection == 0 && merge == 0,
        "satu buku aman dengan hitungan nol");
    bebaskan(satu);

    DaftarBuku dua;
    inisialisasi(dua, 2);
    tambahBuku(dua, {"BK-002", "B", "P", 0, 2020, 1, 0});
    tambahBuku(dua, {"BK-001", "A", "P", 0, 2020, 1, 0});
    urutkanMergeDanBandingkan(
        dua, KriteriaUrutBuku::Kode, selection, merge);
    cek(dua.n == 2 && dua.data[0].kode == "BK-001"
        && dua.data[1].kode == "BK-002"
        && selection == 1 && merge == 1,
        "dua buku terurut dan hitungan perbandingan tepat");
    bebaskan(dua);
}

int main() {
    ujiBuku();
    ujiCariUrut();
    ujiAnggota();
    ujiMergeSort();
    cout << "\n" << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}

