#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include "transaksi.h"

using namespace std;
using namespace chrono;

extern long long jumlahPerbandingan;
extern int kedalamanMaks;

void merge(vector<CreditCardTransaction>& a, vector<CreditCardTransaction>& tmp,
           int kiri, int tengah, int kanan);
void mergeSortRekursif(vector<CreditCardTransaction>& a, vector<CreditCardTransaction>& tmp,
                       int kiri, int kanan, int level);
void mergeSortIteratif(vector<CreditCardTransaction>& a, vector<CreditCardTransaction>& tmp, int n);

string bersihkan(string s) {
    string r;
    for (char c : s) if (c != '"' && c != '\r') r += c;
    return r;
}

vector<CreditCardTransaction> bacaCSV(const string& namaFile, int batas) {
    vector<CreditCardTransaction> data;
    ifstream file(namaFile);
    if (!file) { cerr << "File tidak bisa dibuka: " << namaFile << "\n"; exit(1); }
    string baris;
    getline(file, baris); // melewati baris header
    while (getline(file, baris) && (batas <= 0 || (int)data.size() < batas)) {
        stringstream ss(baris);
        string sel;
        vector<string> kol;
        while (getline(ss, sel, ',')) kol.push_back(bersihkan(sel));
        if (kol.size() < 31) continue;

        CreditCardTransaction t;
        t.Time        = stod(kol[0]);
        t.V1          = stod(kol[1]);
        t.V2          = stod(kol[2]);
        t.V3          = stod(kol[3]);
        t.V4          = stod(kol[4]);
        t.V5          = stod(kol[5]);
        t.V6          = stod(kol[6]);
        t.V7          = stod(kol[7]);
        t.V8          = stod(kol[8]);
        t.V9          = stod(kol[9]);
        t.V10         = stod(kol[10]);
        t.V11         = stod(kol[11]);
        t.V12         = stod(kol[12]);
        t.V13         = stod(kol[13]);
        t.V14         = stod(kol[14]);
        t.V15         = stod(kol[15]);
        t.V16         = stod(kol[16]);
        t.V17         = stod(kol[17]);
        t.V18         = stod(kol[18]);
        t.V19         = stod(kol[19]);
        t.V20         = stod(kol[20]);
        t.V21         = stod(kol[21]);
        t.V22         = stod(kol[22]);
        t.V23         = stod(kol[23]);
        t.V24         = stod(kol[24]);
        t.V25         = stod(kol[25]);
        t.V26         = stod(kol[26]);
        t.V27         = stod(kol[27]);
        t.V28         = stod(kol[28]);
        t.Amount      = stod(kol[29]);
        t.Class       = stoi(kol[30]);


        data.push_back(t);
    }
    return data;
}

bool sudahTerurut(const vector<CreditCardTransaction>& a) {
    for (size_t i = 1; i < a.size(); i++)
        if (a[i-1].Amount > a[i].Amount) {
            return false;
        }
    return true;
}

int main(int argc, char* argv[]) {
    string file = (argc > 1) ? argv[1] : "creditcard.csv";
    int batas   = (argc > 2) ? stoi(argv[2]) : 0;

    vector<CreditCardTransaction> dataAsli = bacaCSV(file, batas);
    int n = dataAsli.size();
    cout << "Jumlah data transaksi : " << n << "\n";
    cout << fixed << setprecision(3);

    // 1. Jalankan Merge Sort Rekursif
    vector<CreditCardTransaction> dataRek = dataAsli;
    vector<CreditCardTransaction> tmpRek(n);
    jumlahPerbandingan = 0;
    kedalamanMaks = 0;

    auto mulaiRek = high_resolution_clock::now();
    mergeSortRekursif(dataRek, tmpRek, 0, n - 1, 1);
    auto selesaiRek = high_resolution_clock::now();

    double msRek = duration<double, milli>(selesaiRek - mulaiRek).count();
    cout << "\n=== MERGE SORT REKURSIF ===\n";
    cout << "Waktu eksekusi        : " << msRek << " ms\n";
    cout << "Jumlah perbandingan   : " << jumlahPerbandingan << "\n";
    cout << "Kedalaman rekursi     : " << kedalamanMaks << "\n";
    cout << "Hasil terurut?        : " << (sudahTerurut(dataRek) ? "YA" : "TIDAK") << "\n";

    // 2. Jalankan Merge Sort Iteratif
    vector<CreditCardTransaction> dataIter = dataAsli;
    vector<CreditCardTransaction> tmpIter(n);
    jumlahPerbandingan = 0;
    kedalamanMaks = 0;

    auto mulaiIter = high_resolution_clock::now();
    mergeSortIteratif(dataIter, tmpIter, n);
    auto selesaiIter = high_resolution_clock::now();

    double msIter = duration<double, milli>(selesaiIter - mulaiIter).count();
    cout << "\n=== MERGE SORT ITERATIF ===\n";
    cout << "Waktu eksekusi        : " << msIter << " ms\n";
    cout << "Jumlah perbandingan   : " << jumlahPerbandingan << "\n";
    cout << "Jumlah pass/level     : " << kedalamanMaks << "\n";
    cout << "Hasil terurut?        : " << (sudahTerurut(dataIter) ? "YA" : "TIDAK") << "\n";

    // 3. Tampilkan Sampel Hasil Terurut
    cout << "\n5 transaksi terkecil:\n";
    for (int i = 0; i < 5 && i < n; i++)
        cout << "  Time " << dataIter[i].Time << " | Amount " << dataIter[i].Amount << " | Class " << dataIter[i].Class << "\n";

    int awalAkhir = n - 5;
    if (awalAkhir < 0) awalAkhir = 0;
    cout << "5 transaksi terbesar:\n";
    for (int i = awalAkhir; i < n; i++)
        cout << "  Time " << dataIter[i].Time << " | Amount " << dataIter[i].Amount << " | Class " << dataIter[i].Class << "\n";

    return 0;
}