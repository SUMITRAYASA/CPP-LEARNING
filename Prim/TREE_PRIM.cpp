#include <iostream>
#include <vector>
using namespace std;

int main() {

    const int INF = 999999;

    int V;

    cout << "================================\n";
    cout << "       ALGORITMA PRIM\n";
    cout << "================================\n";

    // INPUT 1: JUMLAH VERTEX
    cout << "\nMasukkan jumlah vertex: ";
    cin >> V;

    if (V < 2) {
        cout << "Jumlah vertex minimal 2!\n";
        return 1;
    }

    // INPUT 2: NAMA VERTEX
    vector<char> vertex(V);

    cout << "\nMasukkan nama setiap vertex:\n";

    for (int i = 0; i < V; i++) {
        cout << "Vertex ke-" << i + 1 << ": ";
        cin >> vertex[i];

        // Memeriksa nama vertex duplikat
        for (int j = 0; j < i; j++) {
            if (vertex[i] == vertex[j]) {
                cout << "Nama vertex tidak boleh sama!\n";
                return 1;
            }
        }
    }

    // INPUT 3: MATRIKS BOBOT
    vector<vector<int> > graph(V, vector<int>(V, INF));

    for (int i = 0; i < V; i++) {
        graph[i][i] = 0;
    }

    cout << "\nMasukkan bobot antar vertex.\n";
    cout << "Masukkan -1 jika tidak ada hubungan langsung.\n";

    for (int i = 0; i < V; i++) {

        for (int j = i + 1; j < V; j++) {

            int bobot;

            cout << "\nBobot " << vertex[i]
                 << " - " << vertex[j] << ": ";

            cin >> bobot;

            if (bobot == -1) {
                graph[i][j] = INF;
                graph[j][i] = INF;
            }
            else if (bobot >= 0) {
                graph[i][j] = bobot;
                graph[j][i] = bobot;
            }
            else {
                cout << "Bobot tidak valid!\n";
                return 1;
            }
        }
    }

    // INPUT 4: VERTEX AWAL
    char awal;
    int indeksAwal = -1;

    cout << "\nMasukkan vertex awal: ";
    cin >> awal;

    for (int i = 0; i < V; i++) {

        if (vertex[i] == awal) {
            indeksAwal = i;
            break;
        }
    }

    if (indeksAwal == -1) {
        cout << "Vertex awal tidak ditemukan!\n";
        return 1;
    }

    // TAMPILKAN MATRIKS BOBOT
    cout << "\n=== MATRIKS BOBOT ===\n\n";

    cout << "\t";

    for (int i = 0; i < V; i++) {
        cout << vertex[i] << "\t";
    }

    cout << endl;

    for (int i = 0; i < V; i++) {

        cout << vertex[i] << "\t";

        for (int j = 0; j < V; j++) {

            if (graph[i][j] == INF) {
                cout << "INF\t";
            }
            else {
                cout << graph[i][j] << "\t";
            }
        }

        cout << endl;
    }

    // INISIALISASI
    vector<bool> visited(V, false);

    int totalWeight = 0;

    // MULAI DARI VERTEX PILIHAN
    visited[indeksAwal] = true;

    cout << "\n================================\n";
    cout << "       PROSES ALGORITMA PRIM\n";
    cout << "================================\n";

    // MST MEMBUTUHKAN V - 1 EDGE
    for (int tahap = 1; tahap < V; tahap++) {

        int minWeight = INF;
        int asal = -1;
        int tujuan = -1;

        cout << "\nTAHAP " << tahap << endl;
        cout << "Kandidat jalur:\n";

        // MENCARI SEMUA KANDIDAT JALUR
        for (int i = 0; i < V; i++) {

            if (visited[i]) {

                for (int j = 0; j < V; j++) {

                    if (!visited[j] &&
                        graph[i][j] != INF) {

                        cout << vertex[i] << " - "
                             << vertex[j] << " = "
                             << graph[i][j] << endl;

                        // MENCARI BOBOT TERKECIL
                        if (graph[i][j] < minWeight) {

                            minWeight = graph[i][j];
                            asal = i;
                            tujuan = j;
                        }
                    }
                }
            }
        }

        // CEK GRAF TERHUBUNG
        if (tujuan == -1) {

            cout << "\nGraf tidak terhubung!\n";
            cout << "MST tidak dapat dibentuk.\n";

            return 0;
        }

        // MEMASUKKAN VERTEX BARU
        visited[tujuan] = true;

        totalWeight += minWeight;

        cout << "----------------------------\n";

        cout << "Weight terkecil: "
             << minWeight << endl;

        cout << "Jalur terpilih: "
             << vertex[asal] << " - "
             << vertex[tujuan] << endl;

        cout << "Total sementara: "
             << totalWeight << endl;
    }

    // HASIL AKHIR
    cout << "\n================================\n";
    cout << "       HASIL AKHIR MST\n";
    cout << "================================\n";

    cout << "Total Minimum Weight: "
         << totalWeight << endl;

    cout << "Jumlah edge MST: "
         << V - 1 << endl;

    return 0;
}

