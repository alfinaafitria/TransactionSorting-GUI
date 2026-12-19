#include <vector>
#include "transaksi.h"

using namespace std;

long long jumlahPerbandingan = 0;
int kedalamanMaks = 0;

void merge(vector<CreditCardTransaction>& a, vector<CreditCardTransaction>& tmp,
           int kiri, int tengah, int kanan) {
    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan) {
        jumlahPerbandingan++;
        if (a[i].Amount <= a[j].Amount) tmp[k++] = a[i++];
        else                            tmp[k++] = a[j++];
    }
    while (i <= tengah) tmp[k++] = a[i++];
    while (j <= kanan)  tmp[k++] = a[j++];
    for (int x = kiri; x <= kanan; x++) a[x] = tmp[x];
}

void mergeSortRekursif(vector<CreditCardTransaction>& a, vector<CreditCardTransaction>& tmp,
                       int kiri, int kanan, int level) {
    if (level > kedalamanMaks) kedalamanMaks = level;
    if (kiri >= kanan) return;

    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortRekursif(a, tmp, kiri, tengah, level + 1);
    mergeSortRekursif(a, tmp, tengah + 1, kanan, level + 1);
    merge(a, tmp, kiri, tengah, kanan);
}