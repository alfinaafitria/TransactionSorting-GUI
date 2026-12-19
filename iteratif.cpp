#include <vector>
#include "transaksi.h"

using namespace std;

extern long long jumlahPerbandingan;
extern int kedalamanMaks;

void merge(vector<CreditCardTransaction>& a, vector<CreditCardTransaction>& tmp,
           int kiri, int tengah, int kanan);

void mergeSortIteratif(vector<CreditCardTransaction>& a, vector<CreditCardTransaction>& tmp, int n) {
    kedalamanMaks = 0;
    if (n <= 1) {
        kedalamanMaks = 1;
        return;
    }

    int iterasiLevel = 0;
    for (int ukuran = 1; ukuran < n; ukuran = ukuran * 2) {
        iterasiLevel++;
        for (int kiri = 0; kiri < n - ukuran; kiri = kiri + 2 * ukuran) {
            int tengah = kiri + ukuran - 1;
            int kanan = kiri + 2 * ukuran - 1;
            if (kanan >= n) {
                kanan = n - 1;
            }
            merge(a, tmp, kiri, tengah, kanan);
        }
    }
    kedalamanMaks = iterasiLevel;
}