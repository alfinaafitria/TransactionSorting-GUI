#include <windows.h>
#include <commctrl.h>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include "transaksi.h"

using namespace std;
using namespace chrono;

// ID Kontrol GUI
#define ID_INPUT_N      101
#define ID_RADIO_BOTH   102
#define ID_RADIO_ITER   103
#define ID_RADIO_REC    104
#define ID_BTN_RUN      105
#define ID_BTN_PRESET   106
#define ID_BTN_CLEAR    107
#define ID_LIST_TABLE   108

// Variabel metrik dari kode aslimu
long long jumlahPerbandingan = 0;
int kedalamanMaks = 0;

struct BenchmarkResult {
    int n;
    double timeIterMs; // -1 jika tidak dijalankan
    double timeRecMs;  // -1 jika tidak dijalankan
};

// Data global
vector<CreditCardTransaction> datasetTransaksi;
vector<BenchmarkResult> results;
HWND hInputN, hRadioBoth, hRadioIter, hRadioRec, hListTable, hStatusLabel;

// --- LOGIKA DARI KODE ASLIMU ---
string bersihkan(string s) {
    string r;
    for (char c : s) if (c != '"' && c != '\r') r += c;
    return r;
}

void bacaCSVGUI(const string& namaFile) {
    datasetTransaksi.clear();
    ifstream file(namaFile);
    if (!file) return;

    string baris;
    getline(file, baris); // melewati baris header
    while (getline(file, baris)) {
        stringstream ss(baris);
        string sel;
        vector<string> kol;
        while (getline(ss, sel, ',')) kol.push_back(bersihkan(sel));
        if (kol.size() < 31) continue;

        CreditCardTransaction t;
        t.Time   = stod(kol[0]);
        t.V1     = stod(kol[1]);
        t.V2     = stod(kol[2]);
        t.V3     = stod(kol[3]);
        t.V4     = stod(kol[4]);
        t.V5     = stod(kol[5]);
        t.V6     = stod(kol[6]);
        t.V7     = stod(kol[7]);
        t.V8     = stod(kol[8]);
        t.V9     = stod(kol[9]);
        t.V10    = stod(kol[10]);
        t.V11    = stod(kol[11]);
        t.V12    = stod(kol[12]);
        t.V13    = stod(kol[13]);
        t.V14    = stod(kol[14]);
        t.V15    = stod(kol[15]);
        t.V16    = stod(kol[16]);
        t.V17    = stod(kol[17]);
        t.V18    = stod(kol[18]);
        t.V19    = stod(kol[19]);
        t.V20    = stod(kol[20]);
        t.V21    = stod(kol[21]);
        t.V22    = stod(kol[22]);
        t.V23    = stod(kol[23]);
        t.V24    = stod(kol[24]);
        t.V25    = stod(kol[25]);
        t.V26    = stod(kol[26]);
        t.V27    = stod(kol[27]);
        t.V28    = stod(kol[28]);
        t.Amount = stod(kol[29]);
        t.Class  = stoi(kol[30]);

        datasetTransaksi.push_back(t);
    }
}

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

// --- BENCHMARK & TAMPILAN GUI ---
void RunBenchmark(int n, int mode) {
    if (datasetTransaksi.empty() || n <= 0) return;
    if (n > (int)datasetTransaksi.size()) n = (int)datasetTransaksi.size();

    BenchmarkResult res;
    res.n = n;
    res.timeIterMs = -1.0;
    res.timeRecMs = -1.0;

    if (mode == 0 || mode == 1) { // Keduanya atau Iteratif
        vector<CreditCardTransaction> dataIter(datasetTransaksi.begin(), datasetTransaksi.begin() + n);
        vector<CreditCardTransaction> tmpIter(n);
        jumlahPerbandingan = 0;
        kedalamanMaks = 0;

        auto mulaiIter = high_resolution_clock::now();
        mergeSortIteratif(dataIter, tmpIter, n);
        auto selesaiIter = high_resolution_clock::now();
        res.timeIterMs = duration<double, milli>(selesaiIter - mulaiIter).count();
    }

    if (mode == 0 || mode == 2) { // Keduanya atau Rekursif
        vector<CreditCardTransaction> dataRek(datasetTransaksi.begin(), datasetTransaksi.begin() + n);
        vector<CreditCardTransaction> tmpRek(n);
        jumlahPerbandingan = 0;
        kedalamanMaks = 0;

        auto mulaiRek = high_resolution_clock::now();
        mergeSortRekursif(dataRek, tmpRek, 0, n - 1, 1);
        auto selesaiRek = high_resolution_clock::now();
        res.timeRecMs = duration<double, milli>(selesaiRek - mulaiRek).count();
    }

    results.push_back(res);
    sort(results.begin(), results.end(), [](const BenchmarkResult& a, const BenchmarkResult& b) {
        return a.n < b.n;
    });
}

void RefreshTable() {
    ListView_DeleteAllItems(hListTable);
    for (int i = 0; i < (int)results.size(); i++) {
        char bufN[32], bufIter[32], bufRec[32];
        sprintf(bufN, "%d", results[i].n);

        if (results[i].timeIterMs >= 0) sprintf(bufIter, "%.3f ms", results[i].timeIterMs);
        else sprintf(bufIter, "-");

        if (results[i].timeRecMs >= 0) sprintf(bufRec, "%.3f ms", results[i].timeRecMs);
        else sprintf(bufRec, "-");

        LVITEMA item = {};
        item.mask = LVIF_TEXT;
        item.iItem = i;
        item.pszText = bufN;
        ListView_InsertItem(hListTable, &item);
        ListView_SetItemText(hListTable, i, 1, bufIter);
        ListView_SetItemText(hListTable, i, 2, bufRec);
    }
}

void DrawChart(HDC hdc, RECT area) {
    HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(hdc, &area, whiteBrush);
    DeleteObject(whiteBrush);
    FrameRect(hdc, &area, (HBRUSH)GetStockObject(BLACK_BRUSH));

    int padL = 65, padR = 25, padT = 40, padB = 45;
    int gx = area.left + padL;
    int gy = area.top + padT;
    int gw = (area.right - area.left) - padL - padR;
    int gh = (area.bottom - area.top) - padT - padB;

    SetBkMode(hdc, TRANSPARENT);
    const char* title = "Grafik Perbandingan Running Time (ms)";
    TextOutA(hdc, area.left + 15, area.top + 10, title, (int)strlen(title));

    HPEN penIter = CreatePen(PS_SOLID, 2, RGB(0, 102, 204));  // Biru = Iteratif
    HPEN penRec  = CreatePen(PS_SOLID, 2, RGB(220, 40, 40));  // Merah = Rekursif
    HPEN penAxis = CreatePen(PS_SOLID, 1, RGB(80, 80, 80));

    SelectObject(hdc, penIter);
    MoveToEx(hdc, area.right - 220, area.top + 16, NULL);
    LineTo(hdc, area.right - 195, area.top + 16);
    TextOutA(hdc, area.right - 190, area.top + 9, "Iteratif", 8);

    SelectObject(hdc, penRec);
    MoveToEx(hdc, area.right - 115, area.top + 16, NULL);
    LineTo(hdc, area.right - 90, area.top + 16);
    TextOutA(hdc, area.right - 85, area.top + 9, "Rekursif", 8);

    SelectObject(hdc, penAxis);
    MoveToEx(hdc, gx, gy, NULL);
    LineTo(hdc, gx, gy + gh);
    LineTo(hdc, gx + gw, gy + gh);

    if (results.empty()) {
        const char* emptyMsg = "Belum ada data pengujian.";
        TextOutA(hdc, gx + gw / 2 - 90, gy + gh / 2, emptyMsg, (int)strlen(emptyMsg));
        DeleteObject(penIter); DeleteObject(penRec); DeleteObject(penAxis);
        return;
    }

    int maxN = 1;
    double maxTime = 0.001;
    for (const auto& r : results) {
        if (r.n > maxN) maxN = r.n;
        if (r.timeIterMs > maxTime) maxTime = r.timeIterMs;
        if (r.timeRecMs > maxTime) maxTime = r.timeRecMs;
    }

    char maxYLabel[32], maxXLabel[32];
    sprintf(maxYLabel, "%.2f ms", maxTime);
    sprintf(maxXLabel, "n=%d", maxN);
    TextOutA(hdc, area.left + 8, gy, maxYLabel, (int)strlen(maxYLabel));
    TextOutA(hdc, area.left + 25, gy + gh - 10, "0", 1);
    TextOutA(hdc, gx + gw - 45, gy + gh + 8, maxXLabel, (int)strlen(maxXLabel));
    TextOutA(hdc, gx + gw / 2 - 35, gy + gh + 22, "Input Size (n)", 14);

    SelectObject(hdc, penIter);
    bool firstIter = true;
    for (const auto& r : results) {
        if (r.timeIterMs < 0) continue;
        int px = gx + (int)((double)r.n / maxN * gw);
        int py = gy + gh - (int)(r.timeIterMs / maxTime * gh);
        if (firstIter) { MoveToEx(hdc, px, py, NULL); firstIter = false; }
        else { LineTo(hdc, px, py); }
        Ellipse(hdc, px - 3, py - 3, px + 3, py + 3);
    }

    SelectObject(hdc, penRec);
    bool firstRec = true;
    for (const auto& r : results) {
        if (r.timeRecMs < 0) continue;
        int px = gx + (int)((double)r.n / maxN * gw);
        int py = gy + gh - (int)(r.timeRecMs / maxTime * gh);
        if (firstRec) { MoveToEx(hdc, px, py, NULL); firstRec = false; }
        else { LineTo(hdc, px, py); }
        Ellipse(hdc, px - 3, py - 3, px + 3, py + 3);
    }

    DeleteObject(penIter);
    DeleteObject(penRec);
    DeleteObject(penAxis);
}

int GetSelectedMode() {
    if (SendMessageA(hRadioIter, BM_GETCHECK, 0, 0) == BST_CHECKED) return 1;
    if (SendMessageA(hRadioRec, BM_GETCHECK, 0, 0) == BST_CHECKED) return 2;
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            bacaCSVGUI("creditcard.csv");

            CreateWindowA("STATIC", "Algoritma:", WS_VISIBLE | WS_CHILD,
                20, 20, 80, 20, hwnd, NULL, NULL, NULL);

            hRadioBoth = CreateWindowA("BUTTON", "Keduanya (Iteratif & Rekursif)",
                WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP,
                105, 18, 220, 24, hwnd, (HMENU)ID_RADIO_BOTH, NULL, NULL);
            hRadioIter = CreateWindowA("BUTTON", "Iteratif (Bottom-Up)",
                WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
                335, 18, 160, 24, hwnd, (HMENU)ID_RADIO_ITER, NULL, NULL);
            hRadioRec = CreateWindowA("BUTTON", "Rekursif (Top-Down)",
                WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
                505, 18, 170, 24, hwnd, (HMENU)ID_RADIO_REC, NULL, NULL);
            SendMessageA(hRadioBoth, BM_SETCHECK, BST_CHECKED, 0);

            CreateWindowA("STATIC", "Input Size (n):", WS_VISIBLE | WS_CHILD,
                20, 56, 95, 20, hwnd, NULL, NULL, NULL);

            hInputN = CreateWindowA("EDIT", "1000",
                WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
                120, 53, 100, 24, hwnd, (HMENU)ID_INPUT_N, NULL, NULL);

            CreateWindowA("BUTTON", "Jalankan",
                WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                235, 51, 100, 28, hwnd, (HMENU)ID_BTN_RUN, NULL, NULL);

            CreateWindowA("BUTTON", "Uji Otomatis (100 - 10.000)",
                WS_VISIBLE | WS_CHILD,
                345, 51, 185, 28, hwnd, (HMENU)ID_BTN_PRESET, NULL, NULL);

            CreateWindowA("BUTTON", "Reset Data",
                WS_VISIBLE | WS_CHILD,
                540, 51, 95, 28, hwnd, (HMENU)ID_BTN_CLEAR, NULL, NULL);

            char statusBuf[160];
            if (datasetTransaksi.empty()) {
                sprintf(statusBuf, "Peringatan: creditcard.csv tidak ditemukan di folder ini!");
            } else {
                sprintf(statusBuf, "Dataset siap: %d baris transaksi dimuat (CreditCardTransaction)", (int)datasetTransaksi.size());
            }
            hStatusLabel = CreateWindowA("STATIC", statusBuf, WS_VISIBLE | WS_CHILD,
                20, 90, 750, 20, hwnd, NULL, NULL, NULL);

            hListTable = CreateWindowExA(WS_EX_CLIENTEDGE, WC_LISTVIEWA, "",
                WS_VISIBLE | WS_CHILD | LVS_REPORT | LVS_SINGLESEL,
                20, 120, 340, 410, hwnd, (HMENU)ID_LIST_TABLE, NULL, NULL);

            LVCOLUMNA col = {};
            col.mask = LVCF_TEXT | LVCF_WIDTH;
            col.pszText = (LPSTR)"Input (n)"; col.cx = 90;
            ListView_InsertColumn(hListTable, 0, &col);
            col.pszText = (LPSTR)"Iteratif"; col.cx = 120;
            ListView_InsertColumn(hListTable, 1, &col);
            col.pszText = (LPSTR)"Rekursif"; col.cx = 120;
            ListView_InsertColumn(hListTable, 2, &col);
            break;
        }

        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            if (wmId == ID_BTN_RUN) {
                char buf[32];
                GetWindowTextA(hInputN, buf, 32);
                int n = atoi(buf);
                if (n > 0) {
                    RunBenchmark(n, GetSelectedMode());
                    RefreshTable();
                    InvalidateRect(hwnd, NULL, TRUE);
                }
            } else if (wmId == ID_BTN_PRESET) {
                int presets[] = {100, 500, 1000, 2500, 5000, 10000};
                int mode = GetSelectedMode();
                for (int n : presets) {
                    RunBenchmark(n, mode);
                }
                RefreshTable();
                InvalidateRect(hwnd, NULL, TRUE);
            } else if (wmId == ID_BTN_CLEAR) {
                results.clear();
                RefreshTable();
                InvalidateRect(hwnd, NULL, TRUE);
            }
            break;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT chartArea = {380, 120, 950, 530};
            DrawChart(hdc, chartArea);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    InitCommonControls();
    const char CLASS_NAME[] = "MergeSortBenchmarkGUI";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0, CLASS_NAME, "Analisis Merge Sort (Iteratif vs Rekursif) - Credit Card Fraud Dataset",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 990, 600,
        NULL, NULL, hInstance, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}