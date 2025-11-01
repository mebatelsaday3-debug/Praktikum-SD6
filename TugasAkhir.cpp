#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

struct Node {
    string nama;
    string nomor;
    Node* next;
};

Node* tabel[SIZE] = {nullptr};

int hashFunction(string nama) {
    int sum = 0;
    for (char c : nama) sum += c;
    return sum % SIZE;
}

void tambahKontak(string nama, string nomor) {
    int index = hashFunction(nama);
    Node* baru = new Node{nama, nomor, nullptr};
    baru->next = tabel[index];
    tabel[index] = baru;
    cout << " Kontak " << nama << " disimpan di indeks " << index << endl;
}

void cariKontak(string nama) {
    int index = hashFunction(nama);
    Node* cur = tabel[index];
    while (cur != nullptr) {
        if (cur->nama == nama) {
            cout << " Nomor " << nama << " adalah " << cur->nomor << endl;
            return;
        }
        cur = cur->next;
    }
    cout << " Kontak tidak ditemukan.\n";
}

void hapusKontak(string nama) {
    int index = hashFunction(nama);
    Node* cur = tabel[index];
    Node* prev = nullptr;

    while (cur != nullptr) {
        if (cur->nama == nama) {
            if (prev == nullptr)
                tabel[index] = cur->next;
            else
                prev->next = cur->next;

            delete cur;
            cout << "  Kontak " << nama << " dihapus dari indeks " << index << endl;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    cout << " Kontak " << nama << " tidak ditemukan, tidak ada yang dihapus.\n";
}

void tampilkanSemua() {
    cout << "\n Daftar kontak:\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "[" << i << "] ";
        Node* cur = tabel[i];
        if (!cur) {
            cout << "Kosong\n";
            continue;
        }
        while (cur != nullptr) {
            cout << cur->nama << "(" << cur->nomor << ") -> ";
            cur = cur->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    int pilihan;
    string nama, nomor;

    do {
        cout << "\n=== MENU KONTAK ===\n";
        cout << "1. Tambah Kontak\n";
        cout << "2. Cari Kontak\n";
        cout << "3. Hapus Kontak\n";
        cout << "4. Tampilkan Semua Kontak\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu (1-5): ";
        cin >> pilihan;
        cin.ignore(); 

        switch (pilihan) {
            case 1:
                cout << "Masukkan nama: ";
                getline(cin, nama);
                cout << "Masukkan nomor: ";
                getline(cin, nomor);
                tambahKontak(nama, nomor);
                break;

            case 2:
                cout << "Masukkan nama yang dicari: ";
                getline(cin, nama);
                cariKontak(nama);
                break;

            case 3:
                cout << "Masukkan nama yang akan dihapus: ";
                getline(cin, nama);
                hapusKontak(nama);
                break;

            case 4:
                tampilkanSemua();
                break;

            case 5:
                cout << " Keluar dari program.\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 5);

    return 0;
}
