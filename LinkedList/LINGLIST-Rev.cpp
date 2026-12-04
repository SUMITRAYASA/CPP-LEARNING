#include <iostream>
using namespace std;

struct node {
    int nilai;
    node *link;
};

node *start = NULL;
int jumlahData = 0;

// CREATE LIST
void Create_List() {
    while (start != NULL) {
        node *tmp = start;
        start = start->link;
        delete tmp;
    }
    jumlahData = 0;
}

// ADD AT LAST
void AddAtLast(int data) {
    node *tmp = new node{data, NULL};

    if (start == NULL) start = tmp;
    else {
        node *q = start;
        while (q->link != NULL) q = q->link;
        q->link = tmp;
    }
    jumlahData++;
}

// ADD AT BEGINNING
void AddAtBeg(int data) {
    start = new node{data, start};
    jumlahData++;
}

// ADD AFTER POSITION
void AddAfter(int data, int pos) {
    node *q = start;

    for (int i = 1; q != NULL && i < pos; i++)
        q = q->link;

    if (q == NULL) {
        cout << "\nPosisi tidak ditemukan.";
        return;
    }

    q->link = new node{data, q->link};
    jumlahData++;
}

// DELETE FIRST
void DeleteFirst() {
    if (start == NULL) {
        cout << "\nList masih kosong.";
        return;
    }

    node *tmp = start;
    start = start->link;
    delete tmp;
    jumlahData--;

    cout << "\nNode pertama berhasil dihapus.";
}

// DELETE LAST
void DeleteLast() {
    if (start == NULL) {
        cout << "\nList masih kosong.";
        return;
    }

    if (start->link == NULL) {
        delete start;
        start = NULL;
    } else {
        node *q = start;
        while (q->link->link != NULL) q = q->link;

        delete q->link;
        q->link = NULL;
    }

    jumlahData--;
    cout << "\nNode terakhir berhasil dihapus.";
}

// DELETE SPECIFIC
void DeleteSpecific(int data) {
    node *q = start, *tmp;

    if (start == NULL) {
        cout << "\nList masih kosong.";
        return;
    }

    if (start->nilai == data) {
        tmp = start;
        start = start->link;
    } else {
        while (q->link != NULL && q->link->nilai != data)
            q = q->link;

        if (q->link == NULL) {
            cout << "\nNilai tidak ditemukan.";
            return;
        }

        tmp = q->link;
        q->link = tmp->link;
    }

    delete tmp;
    jumlahData--;
    cout << "\nNilai berhasil dihapus.";
}

// DISPLAY
void Display() {
    if (start == NULL) {
        cout << "\nList masih kosong.";
        return;
    }

    cout << "\nIsi Linked List: ";
    for (node *q = start; q != NULL; q = q->link)
        cout << q->nilai << " ";
    cout << "\nTotal data: " << jumlahData;
}

// COUNT
int Count() {
    return jumlahData;
}

// MINIMUM
void Minimum() {
    if (start == NULL) {
        cout << "\nList masih kosong.";
        return;
    }

    int min = start->nilai;
    for (node *q = start; q != NULL; q = q->link)
        if (q->nilai < min) min = q->nilai;

    cout << "\nNilai Minimum = " << min;
}

// MAXIMUM
void Maximum() {
    if (start == NULL) {
        cout << "\nList masih kosong.";
        return;
    }

    int max = start->nilai;
    for (node *q = start; q != NULL; q = q->link)
        if (q->nilai > max) max = q->nilai;

    cout << "\nNilai Maximum = " << max;
}

// AVERAGE
void Average() {
    if (start == NULL) {
        cout << "\nList masih kosong.";
        return;
    }

    int jumlah = 0;
    for (node *q = start; q != NULL; q = q->link)
        jumlah += q->nilai;

    cout << "\nJumlah nilai = " << jumlah
         << "\nBanyak data = " << jumlahData
         << "\nRata-rata = " << (double)jumlah / jumlahData;
}

// SEARCH
void Search(int data) {
    int pos = 1;

    for (node *q = start; q != NULL; q = q->link, pos++) {
        if (q->nilai == data) {
            cout << "\nNilai ditemukan pada posisi " << pos;
            return;
        }
    }

    cout << "\nNilai tidak ditemukan.";
}

// MAIN
int main() {
    int choice, nilai, position;

    while (true) {
        cout << "\n\n====================================="
             << "\n       SINGLY LINKED LIST NILAI"
             << "\n====================================="
             << "\n1. Create List"
             << "\n2. Add at Beginning"
             << "\n0. Add at Last"
             << "\n3. Add After"
             << "\n4. Delete First"
             << "\n5. Delete Last"
             << "\n6. Delete Specific"
             << "\n7. Display"
             << "\n8. Count"
             << "\n9. Minimum"
             << "\n10. Maximum"
             << "\n11. Average"
             << "\n12. Search"
             << "\n13. Quit"
             << "\n====================================="
             << "\nMasukkan pilihan: ";
        cin >> choice;

        switch (choice) {
            case 1:
                Create_List();
                cout << "\nList berhasil dibuat.";
                break;

            case 2:
                cout << "Masukkan nilai: ";
                cin >> nilai;
                AddAtBeg(nilai);
                break;

            case 0:
                cout << "Masukkan nilai: ";
                cin >> nilai;
                AddAtLast(nilai);
                break;

            case 3:
                cout << "Masukkan nilai: ";
                cin >> nilai;
                cout << "Posisi setelah node ke: ";
                cin >> position;
                AddAfter(nilai, position);
                break;

            case 4: DeleteFirst(); break;
            case 5: DeleteLast(); break;

            case 6:
                cout << "Nilai yang ingin dihapus: ";
                cin >> nilai;
                DeleteSpecific(nilai);
                break;

            case 7: Display(); break;
            case 8: cout << "\nJumlah node = " << Count(); break;
            case 9: Minimum(); break;
            case 10: Maximum(); break;
            case 11: Average(); break;

            case 12:
                cout << "Nilai yang dicari: ";
                cin >> nilai;
                Search(nilai);
                break;

            case 13:
                Create_List();
                cout << "\nProgram selesai.";
                return 0;

            default:
                cout << "\nPilihan tidak tersedia.";
        }
    }
}

