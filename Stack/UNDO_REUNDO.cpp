#include <iostream>
#include <string>
using namespace std;

// Struktur Node
struct Node {
    string data;
    Node* next;
};

// Stack Pointer
Node* top = NULL;

// Mengecek apakah stack kosong
bool isEmpty() {
    return top == NULL;
}

// Menambahkan data ke stack
void push(string aksi) {
    Node* baru = new Node;

    baru->data = aksi;
    baru->next = top;
    top = baru;

    cout << "Aksi berhasil disimpan: " << aksi << endl;
}

// Menghapus data terakhir (Undo)
void pop() {
    if (isEmpty()) {
        cout << "Tidak ada aksi yang dapat di-undo.\n";
        return;
    }

    Node* hapus = top;

    cout << "Undo aksi pada data: " << hapus->data << endl;

    top = top->next;
    delete hapus;
}

// Menampilkan seluruh data dalam stack
void traverse() {
    if (isEmpty()) {
        cout << "Stack masih kosong.\n";
        return;
    }

    Node* bantu = top;
    int jumlah = 0;

    // Menghitung jumlah node
    while (bantu != NULL) {
        jumlah++;
        bantu = bantu->next;
    }

    // Menampilkan data dengan index
    bantu = top;

    cout << "\n===== DAFTAR AKSI STACK =====\n";

    while (bantu != NULL) {
        jumlah--;

        cout << "Index [" << jumlah << "]: "
             << bantu->data;

        if (bantu == top) {
            cout << " <- TOP (Aksi terakhir)";
        }

        cout << endl;

        bantu = bantu->next;
    }
}

// Menghapus seluruh data dalam stack
void clearStack() {
    while (!isEmpty()) {
        Node* hapus = top;
        top = top->next;
        delete hapus;
    }
}

int main() {
    int pilihan;
    string aksi;

    do {
        cout << "\n===== PROGRAM UNDO DENGAN STACK =====\n";
        cout << "1. Push (Tambah aksi)\n";
        cout << "2. Pop (Undo aksi)\n";
        cout << "3. Traverse (Lihat data)\n";
        cout << "4. isEmpty (Cek stack kosong)\n";
        cout << "0. Keluar\n";

        // Menampilkan Stack Pointer
        if (top == NULL) {
            cout << "Stack Pointer (top): NULL\n";
        } else {
            cout << "Stack Pointer (top): "
                 << top->data << endl;
        }

        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore(10000, '\n');

        switch (pilihan) {
            case 1:
                cout << "Masukkan aksi: ";
                getline(cin, aksi);
                push(aksi);
                break;

            case 2:
                pop();
                break;

            case 3:
                traverse();
                break;

            case 4:
                if (isEmpty()) {
                    cout << "Stack kosong.\n";
                } else {
                    cout << "Stack tidak kosong.\n";
                }
                break;

            case 0:
                clearStack();
                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    return 0;
}
