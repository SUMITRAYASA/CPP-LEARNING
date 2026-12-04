#include <iostream>
#include <string>
#include <cctype>

using namespace std;

void selectionSort(string kartu[], int nilai[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int minIndex = i;

        for (int searchIndex = i + 1;
             searchIndex < jumlah;
             searchIndex++) {

            if (nilai[searchIndex] < nilai[minIndex]) {
                minIndex = searchIndex;
            }
        }

        // Menukar nilai kartu
        int bantuNilai = nilai[i];
        nilai[i] = nilai[minIndex];
        nilai[minIndex] = bantuNilai;

        // Menukar nama kartu
        string bantuKartu = kartu[i];
        kartu[i] = kartu[minIndex];
        kartu[minIndex] = bantuKartu;

        // Menampilkan hasil setiap iterasi
        for (int k = 0; k < jumlah; k++) {
            cout << kartu[k] << " ";
        }
        cout << endl;
    }
}

int main() {
    int jumlah;

    cout << "=== SELECTION SORT KARTU REMI ===" << endl;
    cout << "Masukkan jumlah kartu: ";
    cin >> jumlah;

    if (jumlah < 1) {
        cout << "Jumlah kartu harus lebih dari 0!" << endl;
        return 0;
    }

    // Membuat array sesuai input pengguna
    string *kartu = new string[jumlah];
    int *nilai = new int[jumlah];

    cout << "\nPilihan kartu: AS, 2-9, 10, J, Q, K" << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << "Kartu ke-" << i + 1 << ": ";
        cin >> kartu[i];

        // Mengubah kartu menjadi huruf kecil
		for (int j = 0; j < kartu[i].length(); j++) {
		    kartu[i][j] = toupper(kartu[i][j]);
		}
		
		// Mengecek nilai kartu
		if (kartu[i] == "AS") {
		    nilai[i] = 1;
		}
		else if (kartu[i] == "J") {
		    nilai[i] = 11;
		}
		else if (kartu[i] == "Q") {
		    nilai[i] = 12;
		}
		else if (kartu[i] == "K") {
		    nilai[i] = 13;
		}
		else if (kartu[i] == "10") {
		    nilai[i] = 10;
		}
		else if (kartu[i].length() == 1 &&
		         kartu[i][0] >= '2' &&
		         kartu[i][0] <= '9') {
		    nilai[i] = kartu[i][0] - '0';
		}
		else {
		    cout << "Kartu tidak valid!" << endl;
		
		    delete[] kartu;
		    delete[] nilai;
		
		    return 0;
		}
    }

    cout << "\nKartu sebelum sorting:" << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << kartu[i] << " ";
    }
    cout << endl;

    cout << "\nProses sorting:" << endl;
    selectionSort(kartu, nilai, jumlah);

    cout << "\nKartu setelah sorting:" << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << kartu[i] << " ";
    }
    cout << endl;

    // Membebaskan memori
    delete[] kartu;
    delete[] nilai;

    return 0;
}
