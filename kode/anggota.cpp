// anggota.cpp - Modul Anggota (Mahasiswa B)
#include "sipus.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <iomanip>

using namespace std;

// ======================================================
// FUNGSI INTERNAL UNTUK MEMBESARKAN ARRAY ANGGOTA
// ======================================================

static void perbesarAnggota(DaftarAnggota& d) {
    int kapasitasBaru = d.kapasitas * 2;

    Anggota* dataBaru = new Anggota[kapasitasBaru];

    for (int i = 0; i < d.n; i++) {
        dataBaru[i] = d.data[i];
    }

    delete[] d.data;

    d.data = dataBaru;
    d.kapasitas = kapasitasBaru;
}

// ======================================================
// INISIALISASI
// ======================================================

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) {
        kapasitasAwal = 1;
    }

    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// ======================================================
// MEMBEBASKAN MEMORI
// ======================================================

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;

    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// ======================================================
// VALIDASI FORMAT ID ANGGOTA
// Format: AG-xxx
// Contoh: AG-001
// ======================================================

bool formatIdAnggotaValid(const string& id) {
    if (id.length() != 6) {
        return false;
    }

    if (id[0] != 'A' || id[1] != 'G') {
        return false;
    }

    if (id[2] != '-') {
        return false;
    }

    for (int i = 3; i < 6; i++) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) {
            return false;
        }
    }

    return true;
}

// ======================================================
// MENCARI ANGGOTA BERDASARKAN ID
// ======================================================

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }

    return nullptr;
}

// ======================================================
// MENAMBAHKAN ANGGOTA
// ======================================================

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    // Validasi format ID
    if (!formatIdAnggotaValid(a.id)) {
        return false;
    }

    // Nama dan prodi tidak boleh kosong
    if (a.nama.empty() || a.prodi.empty()) {
        return false;
    }

    // ID tidak boleh duplikat
    if (cariAnggota(d, a.id) != nullptr) {
        return false;
    }

    // Jika penuh, perbesar kapasitas
    if (d.n == d.kapasitas) {
        perbesarAnggota(d);
    }

    d.data[d.n] = a;

    // Anggota baru selalu mulai dari 0 buku
    d.data[d.n].sedangPinjam = 0;

    d.n++;

    return true;
}

// ======================================================
// MENGUBAH DATA ANGGOTA
// ======================================================

bool ubahAnggota(DaftarAnggota& d,
                 const string& id,
                 const string& namaBaru,
                 const string& prodiBaru) {
    Anggota* a = cariAnggota(d, id);

    if (a == nullptr) {
        return false;
    }

    // Nama dan prodi tidak boleh kosong
    if (namaBaru.empty() || prodiBaru.empty()) {
        return false;
    }

    a->nama = namaBaru;
    a->prodi = prodiBaru;

    return true;
}

// ======================================================
// MENAMPILKAN DATA ANGGOTA
// ======================================================

void tampilAnggota(const DaftarAnggota& d) {
    if (d.n == 0) {
        cout << "\nBelum ada data anggota.\n";
        return;
    }

    cout << "\n================ DATA ANGGOTA ================\n";

    cout << left
         << setw(5) << "No"
         << setw(10) << "ID"
         << setw(21) << "Nama"
         << setw(19) << "Prodi"
         << "Pinjam\n";

    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < d.n; i++) {
        cout << left
             << setw(5) << (i + 1)
             << setw(10) << d.data[i].id
             << setw(21) << d.data[i].nama
             << setw(19) << d.data[i].prodi
             << d.data[i].sedangPinjam
             << "\n";
    }

    cout << "--------------------------------------------------------------\n";
    cout << "Jumlah anggota : " << d.n << "\n";
    cout << "Kapasitas      : " << d.kapasitas << "\n";
}

// ======================================================
// MENU ANGGOTA
// ======================================================

void menuAnggota(DaftarAnggota& d) {
    int pilihan = -1;

    do {
        cout << "\n========== MENU ANGGOTA ==========\n";
        cout << "1. Tambah Anggota\n";
        cout << "2. Ubah Anggota\n";
        cout << "3. Cari Anggota\n";
        cout << "4. Tampilkan Anggota\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Input harus berupa angka.\n";

            pilihan = -1;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {

        case 1: {
            Anggota a;

            cout << "\n--- Tambah Anggota ---\n";

            cout << "ID Anggota : ";
            getline(cin, a.id);

            if (!formatIdAnggotaValid(a.id)) {
                cout << "Gagal: format ID harus AG-xxx.\n";
                cout << "Contoh: AG-001\n";
                break;
            }

            cout << "Nama       : ";
            getline(cin, a.nama);

            if (a.nama.empty()) {
                cout << "Gagal: nama tidak boleh kosong.\n";
                break;
            }

            cout << "Prodi      : ";
            getline(cin, a.prodi);

            if (a.prodi.empty()) {
                cout << "Gagal: prodi tidak boleh kosong.\n";
                break;
            }

            a.sedangPinjam = 0;

            if (tambahAnggota(d, a)) {
                cout << "Anggota berhasil ditambahkan.\n";
            } else {
                cout << "Gagal menambahkan anggota.\n";
                cout << "Kemungkinan ID sudah digunakan.\n";
            }

            break;
        }

        case 2: {
            string id;
            string namaBaru;
            string prodiBaru;

            cout << "\n--- Ubah Anggota ---\n";

            cout << "ID Anggota : ";
            getline(cin, id);

            Anggota* a = cariAnggota(d, id);

            if (a == nullptr) {
                cout << "Anggota tidak ditemukan.\n";
                break;
            }

            cout << "Nama lama  : " << a->nama << "\n";
            cout << "Nama baru  : ";
            getline(cin, namaBaru);

            if (namaBaru.empty()) {
                cout << "Gagal: nama tidak boleh kosong.\n";
                break;
            }

            cout << "Prodi lama : " << a->prodi << "\n";
            cout << "Prodi baru : ";
            getline(cin, prodiBaru);

            if (prodiBaru.empty()) {
                cout << "Gagal: prodi tidak boleh kosong.\n";
                break;
            }

            if (ubahAnggota(d, id, namaBaru, prodiBaru)) {
                cout << "Data anggota berhasil diubah.\n";
            } else {
                cout << "Gagal mengubah data anggota.\n";
            }

            break;
        }

        case 3: {
            string id;

            cout << "\n--- Cari Anggota ---\n";
            cout << "ID Anggota : ";
            getline(cin, id);

            Anggota* a = cariAnggota(d, id);

            if (a == nullptr) {
                cout << "Anggota tidak ditemukan.\n";
            } else {
                cout << "\nAnggota ditemukan:\n";
                cout << "ID            : " << a->id << "\n";
                cout << "Nama          : " << a->nama << "\n";
                cout << "Prodi         : " << a->prodi << "\n";
                cout << "Sedang pinjam : "
                     << a->sedangPinjam << " buku\n";
            }

            break;
        }

        case 4:
            tampilAnggota(d);
            break;

        case 0:
            cout << "Kembali ke menu utama.\n";
            break;

        default:
            cout << "Pilihan tidak tersedia.\n";
            break;
        }

    } while (pilihan != 0);
}