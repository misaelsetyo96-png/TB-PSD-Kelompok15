// buku.cpp - Modul Buku (Mahasiswa A): F1, F5, F6
#include "sipus.h"
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

namespace {

bool formatKodeBukuValid(const string& kode) {
    if (kode.length() != 6 || kode[0] != 'B' || kode[1] != 'K'
        || kode[2] != '-') {
        return false;
    }

    for (int i = 3; i < 6; ++i) {
        if (!isdigit(static_cast<unsigned char>(kode[i]))) {
            return false;
        }
    }
    return true;
}

bool dataBukuValid(const Buku& b) {
    return formatKodeBukuValid(b.kode)
        && !b.judul.empty()
        && !b.penulis.empty()
        && b.kategori >= 0 && b.kategori < JML_KATEGORI
        && b.tahun > 0
        && b.stok >= 0
        && b.totalDipinjam >= 0;
}

void perbesar(DaftarBuku& d) {
    const int kapasitasBaru = d.kapasitas < 1
        ? 1
        : d.kapasitas * 2;
    Buku* dataBaru = new Buku[kapasitasBaru];

    for (int i = 0; i < d.n; ++i) {
        dataBaru[i] = d.data[i];
    }

    delete[] d.data;
    d.data = dataBaru;
    d.kapasitas = kapasitasBaru;
}

string hurufKecil(const string& teks) {
    string hasil = teks;
    for (int i = 0; i < static_cast<int>(hasil.length()); ++i) {
        hasil[i] = static_cast<char>(tolower(
            static_cast<unsigned char>(hasil[i])));
    }
    return hasil;
}

bool bukuSebelum(const Buku& a, const Buku& b,
                 KriteriaUrutBuku kriteria,
                 long long& jumlahPerbandingan) {
    ++jumlahPerbandingan;
    if (kriteria == KriteriaUrutBuku::Kode) {
        return a.kode < b.kode;
    }
    if (kriteria == KriteriaUrutBuku::Judul) {
        return hurufKecil(a.judul) < hurufKecil(b.judul);
    }
    return a.totalDipinjam > b.totalDipinjam;
}

void selectionSortBuku(Buku data[], int n,
                       KriteriaUrutBuku kriteria,
                       long long& jumlahPerbandingan) {
    for (int i = 0; i < n - 1; ++i) {
        int indeksTerpilih = i;
        for (int j = i + 1; j < n; ++j) {
            if (bukuSebelum(data[j], data[indeksTerpilih],
                            kriteria, jumlahPerbandingan)) {
                indeksTerpilih = j;
            }
        }
        if (indeksTerpilih != i) {
            Buku sementara = data[i];
            data[i] = data[indeksTerpilih];
            data[indeksTerpilih] = sementara;
        }
    }
}

void gabungBuku(Buku data[], Buku sementara[], int kiri, int tengah,
                int kanan, KriteriaUrutBuku kriteria,
                long long& jumlahPerbandingan) {
    int indeksKiri = kiri;
    int indeksKanan = tengah + 1;
    int indeksHasil = kiri;
    while (indeksKiri <= tengah && indeksKanan <= kanan) {
        if (bukuSebelum(data[indeksKanan], data[indeksKiri],
                        kriteria, jumlahPerbandingan)) {
            sementara[indeksHasil++] = data[indeksKanan++];
        } else {
            // Memilih elemen kiri saat seri menjaga kestabilan Merge Sort.
            sementara[indeksHasil++] = data[indeksKiri++];
        }
    }
    while (indeksKiri <= tengah) {
        sementara[indeksHasil++] = data[indeksKiri++];
    }
    while (indeksKanan <= kanan) {
        sementara[indeksHasil++] = data[indeksKanan++];
    }
    for (int i = kiri; i <= kanan; ++i) {
        data[i] = sementara[i];
    }
}

void mergeSortBuku(Buku data[], Buku sementara[], int kiri, int kanan,
                   KriteriaUrutBuku kriteria,
                   long long& jumlahPerbandingan) {
    if (kiri >= kanan) {
        return;
    }
    const int tengah = kiri + (kanan - kiri) / 2;
    mergeSortBuku(data, sementara, kiri, tengah,
                  kriteria, jumlahPerbandingan);
    mergeSortBuku(data, sementara, tengah + 1, kanan,
                  kriteria, jumlahPerbandingan);
    gabungBuku(data, sementara, kiri, tengah, kanan,
               kriteria, jumlahPerbandingan);
}

void urutkanLaluTampil(DaftarBuku& d, KriteriaUrutBuku kriteria) {
    long long jumlahSelectionSort = 0;
    long long jumlahMergeSort = 0;
    urutkanMergeDanBandingkan(d, kriteria,
                              jumlahSelectionSort, jumlahMergeSort);
    cout << "Perbandingan Selection Sort: " << jumlahSelectionSort << '\n'
         << "Perbandingan Merge Sort: " << jumlahMergeSort << '\n';
    tampilBuku(d);
}

void tampilkanBuku(const Buku& b) {
    cout << left
         << setw(10) << b.kode
         << setw(26) << b.judul
         << setw(21) << b.penulis
         << setw(10) << b.kategori
         << setw(8) << b.tahun
         << setw(7) << b.stok
         << b.totalDipinjam << '\n';
}

} // namespace

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) {
        kapasitasAwal = 1;
    }

    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!dataBukuValid(b) || cariKode(d, b.kode) != nullptr) {
        return false;
    }

    if (d.n == d.kapasitas) {
        perbesar(d);
    }

    d.data[d.n] = b;
    ++d.n;
    return true;
}

bool hapusBuku(DaftarBuku& d, const DaftarTransaksi& t,
               const string& kode) {
    if (bukuSedangDipinjam(t, kode)) {
        return false;
    }

    Buku* ditemukan = cariKode(d, kode);
    if (ditemukan == nullptr) {
        return false;
    }

    const int indeks = static_cast<int>(ditemukan - d.data);
    for (int i = indeks; i < d.n - 1; ++i) {
        d.data[i] = d.data[i + 1];
    }

    --d.n;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode,
              const Buku& dataBaru) {
    Buku* bukuLama = cariKode(d, kode);
    if (bukuLama == nullptr || !dataBukuValid(dataBaru)) {
        return false;
    }

    // Kode menjadi penghubung transaksi, jadi identitas buku tidak diubah.
    if (dataBaru.kode != kode) {
        return false;
    }

    *bukuLama = dataBaru;
    return true;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            return &d.data[i];
        }
    }
    return nullptr;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    if (kata.empty()) {
        cout << "Kata kunci judul tidak boleh kosong.\n";
        return;
    }

    const string kunci = hurufKecil(kata);
    bool ditemukan = false;

    for (int i = 0; i < d.n; ++i) {
        if (hurufKecil(d.data[i].judul).find(kunci) != string::npos) {
            if (!ditemukan) {
                cout << left
                     << setw(10) << "Kode"
                     << setw(26) << "Judul"
                     << setw(21) << "Penulis"
                     << setw(10) << "Kategori"
                     << setw(8) << "Tahun"
                     << setw(7) << "Stok"
                     << "Dipinjam\n";
                ditemukan = true;
            }
            tampilkanBuku(d.data[i]);
        }
    }

    if (!ditemukan) {
        cout << "Buku dengan judul tersebut tidak ditemukan.\n";
    }
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << "Belum ada data buku.\n";
        return;
    }

    cout << left
         << setw(10) << "Kode"
         << setw(26) << "Judul"
         << setw(21) << "Penulis"
         << setw(10) << "Kategori"
         << setw(8) << "Tahun"
         << setw(7) << "Stok"
         << "Dipinjam\n";
    for (int i = 0; i < d.n; ++i) {
        tampilkanBuku(d.data[i]);
    }
}

void urutkanJudul(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; ++i) {
        int indeksTerkecil = i;
        for (int j = i + 1; j < d.n; ++j) {
            if (hurufKecil(d.data[j].judul)
                < hurufKecil(d.data[indeksTerkecil].judul)) {
                indeksTerkecil = j;
            }
        }
        if (indeksTerkecil != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[indeksTerkecil];
            d.data[indeksTerkecil] = sementara;
        }
    }
}

void urutkanDipinjam(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; ++i) {
        int indeksTerbanyak = i;
        for (int j = i + 1; j < d.n; ++j) {
            if (d.data[j].totalDipinjam
                > d.data[indeksTerbanyak].totalDipinjam) {
                indeksTerbanyak = j;
            }
        }
        if (indeksTerbanyak != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[indeksTerbanyak];
            d.data[indeksTerbanyak] = sementara;
        }
    }
}

void urutkanKode(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; ++i) {
        int indeksTerkecil = i;
        for (int j = i + 1; j < d.n; ++j) {
            if (d.data[j].kode < d.data[indeksTerkecil].kode) {
                indeksTerkecil = j;
            }
        }

        if (indeksTerkecil != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[indeksTerkecil];
            d.data[indeksTerkecil] = sementara;
        }
    }
}

void urutkanMergeDanBandingkan(
    DaftarBuku& d, KriteriaUrutBuku kriteria,
    long long& jumlahSelectionSort, long long& jumlahMergeSort) {
    jumlahSelectionSort = 0;
    jumlahMergeSort = 0;
    if (d.n <= 1) {
        return;
    }

    const int n = d.n;
    Buku* ruangKerja = new Buku[n * 3];
    Buku* dataSelectionSort = ruangKerja;
    Buku* dataMergeSort = ruangKerja + n;
    Buku* sementara = ruangKerja + (2 * n);
    for (int i = 0; i < n; ++i) {
        dataSelectionSort[i] = d.data[i];
        dataMergeSort[i] = d.data[i];
    }

    selectionSortBuku(dataSelectionSort, n, kriteria,
                      jumlahSelectionSort);
    mergeSortBuku(dataMergeSort, sementara, 0, n - 1,
                  kriteria, jumlahMergeSort);

    // Hasil Merge Sort menjadi urutan pada daftar utama.
    for (int i = 0; i < n; ++i) {
        d.data[i] = dataMergeSort[i];
    }
    delete[] ruangKerja;
}

int binarySearchKode(const Buku arr[], int kiri, int kanan,
                     const string& kode) {
    if (kiri > kanan) {
        return -1;
    }

    const int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) {
        return tengah;
    }
    if (kode < arr[tengah].kode) {
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    }
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

void menuCariBuku(DaftarBuku& d) {
    int pilihan = -1;
    cout << "\n--- Cari Buku ---\n"
         << "1. Cari berdasarkan kode\n"
         << "2. Cari berdasarkan judul\n"
         << "Pilihan: ";
    if (!(cin >> pilihan)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (pilihan == 1) {
        string kode;
        cout << "Kode buku: ";
        getline(cin, kode);
        urutkanKode(d);
        const int indeks = binarySearchKode(d.data, 0, d.n - 1, kode);
        if (indeks < 0) {
            cout << "Buku tidak ditemukan.\n";
        } else {
            tampilBuku(DaftarBuku{d.data + indeks, 1, 1});
        }
    } else if (pilihan == 2) {
        string kata;
        cout << "Kata kunci judul: ";
        getline(cin, kata);
        cariJudul(d, kata);
    } else {
        cout << "Pilihan tidak tersedia.\n";
    }
}

void menuBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    int pilihan = -1;
    do {
        cout << "\n========== MENU BUKU ==========\n"
             << "1. Tambah buku\n2. Ubah buku\n3. Hapus buku\n"
             << "4. Tampilkan semua buku\n5. Cari buku\n"
             << "6. Urutkan berdasarkan kode\n7. Urutkan berdasarkan judul\n"
             << "8. Urutkan berdasarkan jumlah dipinjam\n0. Kembali\n"
             << "Pilihan: ";
        if (!(cin >> pilihan)) {
            if (cin.eof()) {
                return;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka.\n";
            pilihan = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1 || pilihan == 2) {
            Buku b{};
            string kodeLama;
            if (pilihan == 2) {
                cout << "Kode buku yang akan diubah: ";
                getline(cin, kodeLama);
                if (cariKode(d, kodeLama) == nullptr) {
                    cout << "Buku tidak ditemukan.\n";
                    continue;
                }
            }
            if (pilihan == 1) {
                cout << "Kode: ";
                getline(cin, b.kode);
            } else {
                b.kode = kodeLama;
            }
            cout << "Judul: "; getline(cin, b.judul);
            cout << "Penulis: "; getline(cin, b.penulis);
            cout << "Kategori (0-" << JML_KATEGORI - 1 << "): ";
            if (!(cin >> b.kategori)) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Kategori harus berupa angka.\n"; continue;
            }
            cout << "Tahun: ";
            if (!(cin >> b.tahun)) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Tahun harus berupa angka.\n"; continue;
            }
            cout << "Stok: ";
            if (!(cin >> b.stok)) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Stok harus berupa angka.\n"; continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (pilihan == 1) {
                b.totalDipinjam = 0;
                cout << (tambahBuku(d, b) ? "Buku berhasil ditambahkan.\n"
                                          : "Data tidak valid atau kode sudah digunakan.\n");
            } else {
                Buku* lama = cariKode(d, kodeLama);
                b.totalDipinjam = lama->totalDipinjam;
                cout << (ubahBuku(d, kodeLama, b) ? "Buku berhasil diubah.\n"
                                                  : "Data tidak valid atau kode sudah digunakan.\n");
            }
        } else if (pilihan == 3) {
            string kode;
            cout << "Kode buku yang akan dihapus: "; getline(cin, kode);
            if (bukuSedangDipinjam(t, kode)) {
                cout << "Gagal: buku masih dipinjam.\n";
            } else if (hapusBuku(d, t, kode)) {
                cout << "Buku berhasil dihapus.\n";
            } else {
                cout << "Buku tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            tampilBuku(d);
        } else if (pilihan == 5) {
            menuCariBuku(d);
        } else if (pilihan == 6) {
            urutkanLaluTampil(d, KriteriaUrutBuku::Kode);
        } else if (pilihan == 7) {
            urutkanLaluTampil(d, KriteriaUrutBuku::Judul);
        } else if (pilihan == 8) {
            urutkanLaluTampil(d, KriteriaUrutBuku::TotalDipinjam);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 0);
}
