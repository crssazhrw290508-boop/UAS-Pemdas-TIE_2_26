#include <iostream>
#include <string>
#include <fstream>
using namespace std;
struct Limbah {
    int id;
    string nama;
    string jenis;
    double berat;
};

Limbah daftarlimbah[100];
int jumlah = 0;

void simpanData() {
    ofstream file("limbah.txt");

    for (int i = 0; i < jumlah; i++) {
        file << daftarlimbah[i].id << endl;
        file << daftarlimbah[i].nama << endl;
        file << daftarlimbah[i].jenis << endl;
        file << daftarlimbah[i].berat << endl;
    }

    file.close();
}
void bacaData() {
    ifstream file("limbah.txt");

    if (!file) {
        return;
    }
    jumlah = 0;
    while (jumlah < 100 &&
           file >> daftarlimbah[jumlah].id) {

        file.ignore();
        getline(file, daftarlimbah[jumlah].nama);
        getline(file, daftarlimbah[jumlah].jenis);
        file >> daftarlimbah[jumlah].berat;
        file.ignore();
        jumlah++;
    }
    file.close();
}
void tambahData() {
    if (jumlah >= 100) {
        cout << "Data sudah penuh!\n";
        return;
    }
    cout << "\n=== TAMBAH LIMBAH ELEKTRONIK ===\n";
    daftarlimbah[jumlah].id = jumlah + 1;
    cout << "Nama barang  : ";
    getline(cin, daftarlimbah[jumlah].nama);
    cout << "Jenis limbah : ";
    getline(cin, daftarlimbah[jumlah].jenis);
    cout << "Berat (kg)   : ";
    cin >> daftarlimbah[jumlah].berat;
    cin.ignore();
    if (daftarlimbah[jumlah].berat <= 0) {
        cout << "Berat tidak valid!\n";
        return;
    }
    jumlah++;
    simpanData();
    cout << "Data berhasil ditambahkan!\n";
}

void tampilData() {
    cout << "\n=== DAFTAR LIMBAH ELEKTRONIK ===\n";
    if (jumlah == 0) {
        cout << "Belum ada data.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        cout << "\nID          : " << daftarlimbah[i].id;
        cout << "\nNama barang : " << daftarlimbah[i].nama;
        cout << "\nJenis       : " << daftarlimbah[i].jenis;
        cout << "\nBerat       : " << daftarlimbah[i].berat << " kg\n";
    }
}

void cariData() {
    int cari;
    bool ditemukan = false;

    cout << "\nMasukkan ID limbah: ";
    cin >> cari;
    cin.ignore();

    for (int i = 0; i < jumlah; i++) {
        if (daftarlimbah[i].id == cari) {
            cout << "\nData ditemukan!\n";
            cout << "Nama  : " << daftarlimbah[i].nama << endl;
            cout << "Jenis : " << daftarlimbah[i].jenis << endl;
            cout << "Berat : " << daftarlimbah[i].berat << " kg\n";

            ditemukan = true;
            break;
        }
    }

    if (!ditemukan) {
        cout << "Data tidak ditemukan!\n";
    }
}

double hitungBerat(int index) {
    if (index >= jumlah) {
        return 0;
    }
    return daftarlimbah[index].berat + hitungBerat(index + 1);
}
void laporan() {
    cout << "\n=== LAPORAN LIMBAH ===\n";
    cout << "Jumlah barang : " << jumlah << endl;
    cout << "Total berat   : " << hitungBerat(0) << " kg\n";
}
int main() {
    int pilihan;
    bacaData();
    do {
        cout << "\n================================\n";
        cout << "     E-WASTE MANAGEMENT SYSTEM  \n";
        cout << "================================\n";
        cout << "1. Tambah Limbah Elektronik\n";
        cout << "2. Lihat Data Limbah\n";
        cout << "3. Cari Data Limbah\n";
        cout << "4. Laporan Limbah\n";
        cout << "5. Simpan Data\n";
        cout << "0. Keluar\n";
        cout << "================================\n";

        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();
        switch (pilihan) {
            case 1:
                tambahData();
                break;
            case 2:
                tampilData();
                break;
            case 3:
                cariData();
                break;
            case 4:
                laporan();
                break;
            case 5:
                simpanData();
                cout << "Data berhasil disimpan!\n";
                break;
            case 0:
                simpanData();
                cout << "Terima kasih telah menggunakan sistem!\n";
                break;
            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    return 0;
}