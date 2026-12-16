# UAP Sistem Operasi — Simulasi Main Memory & Mass Storage Management
Disusun untuk memenuhi tugas Ujian Akhir Praktikum (UAP) Sistem Operasi

Disusun Oleh :
Gusti Made Michael Mahatma (2517051003)
Habiburahman Al Qomairi (2517051004)
Khalid Al Hafidza (2517051021)
Chalilaika Novikri(2517051026)

Program C++ terintegrasi untuk menyimulasikan dua subsistem manajemen sumber daya sistem operasi (**Main Memory Management** dan **Mass Storage Management**) dengan pembangkitan data uji otomatis berbasis **10 digit Nomor Pokok Mahasiswa (NPM)**.

---

## Fitur & Subsistem Simulasi

### 1. Main Memory Management
- **Konfigurasi Memori Tetap (5 Hole Berurutan):**
  - Blok 1: `100 KB` (Base: `0`)
  - Blok 2: `500 KB` (Base: `100`)
  - Blok 3: `200 KB` (Base: `600`)
  - Blok 4: `300 KB` (Base: `800`)
  - Blok 5: `600 KB` (Base: `1100`)
- **Algoritma Alokasi:** Membandingkan metode **First-Fit** dan **Best-Fit** untuk 5 proses (`P1`–`P5`), lengkap dengan pelacakan sisa ruang tiap blok, jumlah proses berhasil, dan indikasi fragmentasi eksternal (proses gagal).
- **Uji Proteksi Memori:** Validasi otomatis terhadap proses `P1` pada hasil **Best-Fit** menggunakan konstanta `Alamat Logika = 150 KB` terhadap `Limit Register` (ukuran `P1`), menghasilkan status akses (`Sah` atau `Error: Trap`) serta perhitungan `Alamat Fisik = Alamat Logika + Base Register`.

### 2. Mass Storage Management
- **Spesifikasi Disk:** 200 silinder (`0`–`199`) dengan posisi awal *read/write head* di silinder `53`.
- **Algoritma Penjadwalan Disk:** Membandingkan **FCFS (First-Come, First-Served)** dan **SSTF (Shortest Seek Time First)** untuk 8 antrean permintaan silinder, menghitung jarak perpindahan tiap langkah ($\vert{}\text{silinder\_sekarang} - \text{silinder\_tujuan}\vert{}$), **Total Seek Distance**, dan rata-rata perpindahan per permintaan.

### 3. Ringkasan Evaluasi Otomatis
Menampilkan kesimpulan komparatif di akhir eksekusi untuk menentukan algoritma yang lebih optimal pada masing-masing subsistem berdasarkan data uji NPM yang dimasukkan.

---

## Aturan Konversi Data Uji dari NPM

Program menerima input 10 digit NPM ($d_1 d_2 \dots d_{10}$) satu kali di awal:

| Subsistem | Sumber Digit NPM | Aturan Perhitungan | Penanganan Digit `0` |
| :--- | :--- | :--- | :--- |
| **Ukuran Proses (`P1`–`P5`)** | 5 digit terakhir dari belakang ke depan ($d_{10} \rightarrow P_1$, $d_9 \rightarrow P_2$, dst.) | $\text{digit} \times 50\text{ KB}$ | Diubah menjadi `10` ($\rightarrow 500\text{ KB}$) |
| **Antrean Silinder (8 Request)** | 8 digit terakhir dari belakang ke depan ($d_{10} \rightarrow \text{Req } 1$, $d_9 \rightarrow \text{Req } 2$, dst.) | $\text{digit} \times 19$ | Diubah menjadi silinder `190` |

---

## Struktur Repositori

```text
UAP-Sistem-Operasi/
├── Kelompok_UAP_SO.cpp    # Source code utama program simulasi (C++ standar)
└── README.md              # Dokumentasi proyek
