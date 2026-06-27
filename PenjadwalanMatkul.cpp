#include <bits/stdc++.h>
using namespace std;

int N;
int M;
vector<vector<int>> bentrok;
vector<int> slotTerpilih;
vector<string> namaMK;
vector<string> namaSlot;

bool VERBOSE = true;
long long langkahDicoba = 0;

bool isValid(int mk, int slot) {
    for (int lain = 0; lain < N; lain++) {
        if (bentrok[mk][lain] == 1 && slotTerpilih[lain] == slot) {
            return false;
        }
    }
    return true;
}

bool backtrack(int mk) {
    if (mk == N) {
        return true;
    }

    for (int slot = 0; slot < M; slot++) {
        langkahDicoba++;
        if (VERBOSE) {
            cout << "  Coba MK-" << namaMK[mk]
                 << " -> " << namaSlot[slot] << " ... ";
        }

        if (isValid(mk, slot)) {
            slotTerpilih[mk] = slot;
            if (VERBOSE) cout << "OK, lanjut ke MK berikutnya\n";

            if (backtrack(mk + 1)) {
                return true;
            }

            if (VERBOSE) {
                cout << "  << BACKTRACK: MK-" << namaMK[mk]
                     << " di " << namaSlot[slot]
                     << " menyebabkan jalan buntu, batalkan & coba slot lain\n";
            }
            slotTerpilih[mk] = -1;
        } else {
            if (VERBOSE) cout << "BENTROK, coba slot lain\n";
        }
    }

    return false;
}

void cetakHasil(bool berhasil) {
    cout << "\n===================== HASIL =====================\n";
    if (!berhasil) {
        cout << "TIDAK DITEMUKAN jadwal yang memenuhi semua constraint\n";
        cout << "dengan " << M << " slot waktu yang tersedia.\n";
        cout << "(Coba tambah jumlah slot waktu M)\n";
        return;
    }
    for (int i = 0; i < N; i++) {
        cout << "MK-" << namaMK[i] << "  ->  "
             << namaSlot[slotTerpilih[i]] << "\n";
    }
    cout << "Total percobaan slot (langkah backtracking) : "
         << langkahDicoba << "\n";
}

void setupData() {
    namaMK   = {"A", "B", "C", "D", "E", "F"};
    namaSlot = {"Pagi", "Siang", "Sore"};

    N = namaMK.size();
    M = namaSlot.size();

    bentrok.assign(N, vector<int>(N, 0));
    slotTerpilih.assign(N, -1);

    vector<pair<int,int>> daftarBentrok = {
        {0,1},
        {0,2},
        {1,2},
        {1,3},
        {1,4},
        {2,4},
        {3,4},
        {4,5},
        {3,5}
    };

    for (auto &p : daftarBentrok) {
        bentrok[p.first][p.second] = 1;
        bentrok[p.second][p.first] = 1;
    }
}

int main() {
    setupData();

    cout << "================================================\n";
    cout << " SIMULASI PENJADWALAN UJIAN DENGAN BACKTRACKING\n";
    cout << "================================================\n";
    cout << "Jumlah Mata Kuliah : " << N << "\n";
    cout << "Jumlah Slot Waktu  : " << M << "\n\n";

    cout << "Daftar konflik (tidak boleh di slot yang sama):\n";
    for (int i = 0; i < N; i++)
        for (int j = i+1; j < N; j++)
            if (bentrok[i][j]) cout << "  MK-" << namaMK[i] << " >< MK-" << namaMK[j] << "\n";

    cout << "\n--- JEJAK PROSES BACKTRACKING ---\n";
    bool berhasil = backtrack(0);

    cetakHasil(berhasil);
    return 0;
}