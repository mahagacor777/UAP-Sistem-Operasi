// Kelompok_UAP_SO.cpp
// UAP Sistem Operasi - Simulasi Main Memory Management & Mass Storage Management
// Input: 10 digit NPM (satu kali). Seluruh data uji dan simulasi dibuat otomatis.

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdlib>
#include <cctype>
using namespace std;

const int JML_BLOK = 5;
const int JML_PROSES = 5;
const int JML_REQ = 8;
const int JML_SILINDER = 200;
const int HEAD_AWAL = 53;
const int ALAMAT_LOGIKA = 150;

// ---------------------------------------------------------------- Util
void garis(int n = 70, char c = '-') {
    cout << string(n, c) << "\n";
}

void judul(const string &teks) {
    cout << "\n";
    garis(70, '=');
    cout << teks << "\n";
    garis(70, '=');
}

bool npmValid(const string &s) {
    if (s.size() != 10) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

// ---------------------------------------------------------------- Memori
struct HasilAlokasi {
    int blok[JML_PROSES];      // nomor blok (1..5), 0 jika gagal
    int sisaBlok[JML_PROSES];  // sisa ruang blok setelah alokasi
    int base[JML_PROSES];      // alamat awal proses di memori (base register)
    int sisaAkhir[JML_BLOK];   // sisa tiap blok di akhir simulasi
    int berhasil;
    int gagal;
    int totalSisa;
};

HasilAlokasi alokasi(const int blokAwal[], const int alamatBlok[],
                     const int ukuran[], bool bestFit) {
    HasilAlokasi h;
    int sisa[JML_BLOK];
    for (int i = 0; i < JML_BLOK; i++) sisa[i] = blokAwal[i];
    h.berhasil = 0;
    h.gagal = 0;

    for (int p = 0; p < JML_PROSES; p++) {
        int idx = -1;
        for (int b = 0; b < JML_BLOK; b++) {
            if (sisa[b] >= ukuran[p]) {
                if (!bestFit) { idx = b; break; }               // First-Fit
                if (idx == -1 || sisa[b] < sisa[idx]) idx = b;  // Best-Fit
            }
        }
        if (idx != -1) {
            h.blok[p] = idx + 1;
            h.base[p] = alamatBlok[idx] + (blokAwal[idx] - sisa[idx]);
            sisa[idx] -= ukuran[p];
            h.sisaBlok[p] = sisa[idx];
            h.berhasil++;
        } else {
            h.blok[p] = 0;
            h.base[p] = -1;
            h.sisaBlok[p] = -1;
            h.gagal++;
        }
    }
    h.totalSisa = 0;
    for (int i = 0; i < JML_BLOK; i++) {
        h.sisaAkhir[i] = sisa[i];
        h.totalSisa += sisa[i];
    }
    return h;
}

void cetakTabelAlokasi(const string &nama, const HasilAlokasi &h, const int ukuran[]) {
    cout << "\n>> Algoritma " << nama << "\n";
    garis();
    cout << left << setw(12) << "Process ID" << setw(16) << "Ukuran (KB)"
         << setw(20) << "Blok Ditempati" << setw(22) << "Sisa Ruang Blok (KB)" << "\n";
    garis();
    for (int p = 0; p < JML_PROSES; p++) {
        cout << left << setw(12) << ("P" + to_string(p + 1)) << setw(16) << ukuran[p];
        if (h.blok[p] != 0) {
            cout << setw(20) << ("Blok " + to_string(h.blok[p])) << setw(22) << h.sisaBlok[p];
        } else {
            cout << setw(20) << "Gagal" << setw(22) << "-";
        }
        cout << "\n";
    }
    garis();
    cout << "Proses berhasil          : " << h.berhasil << "\n";
    cout << "Proses gagal             : " << h.gagal;
    if (h.gagal > 0) cout << "  (indikasi fragmentasi eksternal)";
    cout << "\n";
    cout << "Sisa tiap blok (akhir)   : ";
    for (int i = 0; i < JML_BLOK; i++)
        cout << "B" << (i + 1) << "=" << h.sisaAkhir[i] << (i < JML_BLOK - 1 ? ", " : "");
    cout << " KB\n";
    cout << "Total sisa memori kosong : " << h.totalSisa << " KB\n";
}

// ---------------------------------------------------------------- Disk
struct HasilDisk {
    vector<int> urutan;  // silinder tujuan sesuai urutan dilayani
    vector<int> jarak;   // jarak tiap langkah
    int total;
    double rata;
};

HasilDisk fcfs(const int req[], int headAwal) {
    HasilDisk d;
    int pos = headAwal;
    d.total = 0;
    for (int i = 0; i < JML_REQ; i++) {
        int j = abs(pos - req[i]);
        d.urutan.push_back(req[i]);
        d.jarak.push_back(j);
        d.total += j;
        pos = req[i];
    }
    d.rata = (double)d.total / JML_REQ;
    return d;
}

HasilDisk sstf(const int req[], int headAwal) {
    HasilDisk d;
    bool dilayani[JML_REQ] = {false};
    int pos = headAwal;
    d.total = 0;
    for (int n = 0; n < JML_REQ; n++) {
        int pilih = -1;
        for (int i = 0; i < JML_REQ; i++) {
            if (dilayani[i]) continue;
            // jarak sama -> pilih yang lebih awal di antrean
            if (pilih == -1 || abs(pos - req[i]) < abs(pos - req[pilih])) pilih = i;
        }
        int j = abs(pos - req[pilih]);
        dilayani[pilih] = true;
        d.urutan.push_back(req[pilih]);
        d.jarak.push_back(j);
        d.total += j;
        pos = req[pilih];
    }
    d.rata = (double)d.total / JML_REQ;
    return d;
}

void cetakDisk(const string &nama, const HasilDisk &d, int headAwal) {
    cout << "\n>> Algoritma " << nama << "\n";
    garis();
    cout << left << setw(8) << "Langkah" << setw(10) << "Dari" << setw(10) << "Ke"
         << setw(30) << "Perhitungan" << setw(10) << "Jarak" << "\n";
    garis();
    int pos = headAwal;
    for (size_t i = 0; i < d.urutan.size(); i++) {
        string hitung = "|" + to_string(pos) + " - " + to_string(d.urutan[i]) + "|";
        cout << left << setw(8) << (i + 1) << setw(10) << pos << setw(10) << d.urutan[i]
             << setw(30) << hitung << setw(10) << d.jarak[i] << "\n";
        pos = d.urutan[i];
    }
    garis();
    cout << "Urutan head              : " << headAwal;
    for (size_t i = 0; i < d.urutan.size(); i++) cout << " -> " << d.urutan[i];
    cout << "\n";
    cout << "Total Seek Distance      : " << d.total << " silinder\n";
    cout << fixed << setprecision(2);
    cout << "Rata-rata per permintaan : " << d.rata << " silinder\n";
}

// ---------------------------------------------------------------- Main
int main() {
    string npm;
    cout << "=== UAP SISTEM OPERASI - SIMULASI MEMORI & DISK ===\n";
    cout << "Masukkan 10 digit NPM: ";
    cin >> npm;
    while (!npmValid(npm)) {
        cout << "NPM tidak valid (harus tepat 10 digit angka). Masukkan lagi: ";
        cin >> npm;
    }

    // ---------- Data uji dari NPM ----------
    // Proses: 5 digit terakhir dari belakang ke depan (digit ke-10 = P1)
    int ukuran[JML_PROSES];
    for (int p = 0; p < JML_PROSES; p++) {
        int d = npm[9 - p] - '0';
        if (d == 0) d = 10;
        ukuran[p] = d * 50;
    }
    // Antrean disk: 8 digit terakhir dari belakang ke depan (digit ke-10 = request 1)
    int req[JML_REQ];
    for (int i = 0; i < JML_REQ; i++) {
        int d = npm[9 - i] - '0';
        req[i] = (d == 0) ? 190 : d * 19;
    }

    const int blokAwal[JML_BLOK] = {100, 500, 200, 300, 600};
    int alamatBlok[JML_BLOK];  // alamat awal tiap blok (blok berurutan di memori)
    int akum = 0;
    for (int i = 0; i < JML_BLOK; i++) {
        alamatBlok[i] = akum;
        akum += blokAwal[i];
    }

    cout << "\nNPM yang diuji: " << npm << "\n";

    // =================== 1. MAIN MEMORY MANAGEMENT ===================
    judul("1. MAIN MEMORY MANAGEMENT (First-Fit & Best-Fit)");

    cout << "\nDaftar blok memori awal (hole):\n";
    garis(40);
    cout << left << setw(10) << "Blok" << setw(16) << "Ukuran (KB)" << setw(14) << "Alamat Awal" << "\n";
    garis(40);
    for (int i = 0; i < JML_BLOK; i++)
        cout << left << setw(10) << ("Blok " + to_string(i + 1)) << setw(16) << blokAwal[i]
             << setw(14) << alamatBlok[i] << "\n";
    garis(40);

    cout << "\nDaftar proses:\n";
    garis(40);
    cout << left << setw(10) << "Proses" << setw(16) << "Ukuran (KB)" << "\n";
    garis(40);
    for (int p = 0; p < JML_PROSES; p++)
        cout << left << setw(10) << ("P" + to_string(p + 1)) << setw(16) << ukuran[p] << "\n";
    garis(40);

    HasilAlokasi ff = alokasi(blokAwal, alamatBlok, ukuran, false);
    HasilAlokasi bf = alokasi(blokAwal, alamatBlok, ukuran, true);
    cetakTabelAlokasi("First-Fit", ff, ukuran);
    cetakTabelAlokasi("Best-Fit", bf, ukuran);

    // ---------- Uji Proteksi Memori (pada hasil Best-Fit) ----------
    cout << "\n>> Uji Proteksi Memori (hasil Best-Fit, proses P1)\n";
    garis();
    if (bf.blok[0] == 0) {
        cout << "P1 gagal dialokasikan pada Best-Fit, uji proteksi tidak dapat dilakukan.\n";
    } else {
        int limit = ukuran[0];
        int base = bf.base[0];
        cout << "Base Register  : " << base << " (awal Blok " << bf.blok[0] << ")\n";
        cout << "Limit Register : " << limit << " KB (ukuran P1)\n";
        cout << "Alamat Logika  : " << ALAMAT_LOGIKA << " KB\n";
        if (ALAMAT_LOGIKA < limit) {
            cout << "Validasi       : " << ALAMAT_LOGIKA << " < " << limit << "\n";
            cout << "Status Akses   : Sah\n";
            cout << "Alamat Fisik   : " << ALAMAT_LOGIKA << " + " << base << " = "
                 << (ALAMAT_LOGIKA + base) << " KB\n";
        } else {
            cout << "Validasi       : " << ALAMAT_LOGIKA << " >= " << limit << "\n";
            cout << "Status Akses   : Error: Trap\n";
            cout << "Alamat Fisik   : tidak dihitung (akses ditolak)\n";
        }
    }
    garis();

    // =================== 2. MASS STORAGE MANAGEMENT ===================
    judul("2. MASS STORAGE MANAGEMENT (FCFS & SSTF)");

    cout << "\nJumlah silinder disk : " << JML_SILINDER << " (0-" << JML_SILINDER - 1 << ")\n";
    cout << "Posisi awal head     : silinder " << HEAD_AWAL << "\n";
    cout << "Antrean permintaan   : ";
    for (int i = 0; i < JML_REQ; i++) cout << req[i] << (i < JML_REQ - 1 ? ", " : "");
    cout << "\n";

    HasilDisk dFcfs = fcfs(req, HEAD_AWAL);
    HasilDisk dSstf = sstf(req, HEAD_AWAL);
    cetakDisk("FCFS", dFcfs, HEAD_AWAL);
    cetakDisk("SSTF", dSstf, HEAD_AWAL);

    // =================== 3. RINGKASAN EVALUASI ===================
    judul("3. RINGKASAN EVALUASI OTOMATIS");

    cout << "Evaluasi Memori : ";
    if (ff.berhasil > bf.berhasil)
        cout << "First-Fit lebih optimal (" << ff.berhasil << " proses berhasil vs "
             << bf.berhasil << " pada Best-Fit).\n";
    else if (bf.berhasil > ff.berhasil)
        cout << "Best-Fit lebih optimal (" << bf.berhasil << " proses berhasil vs "
             << ff.berhasil << " pada First-Fit).\n";
    else
        cout << "Seimbang (First-Fit dan Best-Fit sama-sama meloloskan "
             << ff.berhasil << " proses).\n";

    cout << "Evaluasi Disk   : ";
    if (dFcfs.total < dSstf.total)
        cout << "FCFS lebih optimal (Total Seek Distance " << dFcfs.total << " vs "
             << dSstf.total << " pada SSTF, selisih " << (dSstf.total - dFcfs.total)
             << " silinder).\n";
    else if (dSstf.total < dFcfs.total)
        cout << "SSTF lebih optimal (Total Seek Distance " << dSstf.total << " vs "
             << dFcfs.total << " pada FCFS, selisih " << (dFcfs.total - dSstf.total)
             << " silinder).\n";
    else
        cout << "Seimbang (kedua algoritma memiliki Total Seek Distance " << dFcfs.total
             << " silinder, selisih 0).\n";
    garis(70, '=');

    return 0;
}
