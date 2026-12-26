# Inventory Toko Bangunan

Final Project Dasar Pemrograman, Kelas C
Danar Abdi Manaf Hamid - 5025261164

## 1. Deskripsi Aplikasi

Aplikasi ini dibuat untuk membantu toko bangunan mengelola daftar inventory-nya dengan lebih mudah. Lewat aplikasi, pemilik toko bisa menambah barang baru, mengubah data barang, menghapus barang yang sudah tidak dijual, dan melihat seluruh barang yang ada. Semua data disimpan di file teks, jadi tidak hilang walaupun program ditutup.

Barang dikelompokkan menjadi 5 kelompok: **Semen, Cat, Keramik, Sanitasi, dan Elektronik**. Setiap barang punya informasi: kelompok, nama, deskripsi, dan harga.

Aplikasi ditulis dalam bahasa C, berjalan di console.

## 2. Daftar File

| File | Fungsi |
|---|---|
| `toko_scanf.c` | Source code program. Berisi semua fungsi: membaca/menyimpan file, tambah, ubah, hapus, tampilkan data, dan menu. |
| `toko_scanf.exe` | Aplikasi hasil compile, siap dijalankan di Windows. |
| `data.txt` | File data. Tempat semua barang disimpan, dibaca saat program mulai dan ditulis ulang setiap ada perubahan. |
| `README.md` | Dokumentasi ini. |

### Format isi `data.txt`

Satu barang ditulis dalam **4 baris**, berurutan:

```
0                     <- baris 1: kode kelompok
Semen Gresik 40kg     <- baris 2: nama barang
Semen serbaguna       <- baris 3: deskripsi
55000                 <- baris 4: harga (rupiah, bilangan bulat)
```

Kode kelompok:

| Kode | Kelompok |
|---|---|
| 0 | Semen |
| 1 | Cat |
| 2 | Keramik |
| 3 | Sanitasi |
| 4 | Elektronik |

Barang berikutnya langsung ditulis di baris setelahnya, tanpa baris kosong di antaranya. Contoh isi file dengan dua barang:

```
0
Semen Gresik 40kg
Semen serbaguna
55000
1
Cat Tembok 5kg
Cat interior warna putih
120000
```

Kalau `data.txt` belum ada, program mulai dengan data kosong dan membuat file-nya sendiri saat ada data yang disimpan.

## 3. Cara Memakai Aplikasi

### a. Kompilasi

Butuh compiler GCC. Buka terminal di folder project, lalu jalankan:

```
gcc toko_scanf.c -o toko_scanf.exe
```

Kalau sudah ada `toko_scanf.exe`, langkah ini boleh dilewati.

### b. Menjalankan

Pastikan `toko_scanf.exe` dan `data.txt` ada di **folder yang sama**, lalu double-click `toko_scanf.exe` (atau jalankan `toko_scanf.exe` dari terminal).

> Jangan jalankan lewat tombol Run/debug di editor. Tombol panah dan tampilan menu bisa berantakan di debug console.

### c. Memilih menu

Menu utama punya 5 pilihan. Ada dua cara memilihnya:

- **Panah atas/bawah** untuk menggeser sorotan (tanda `>`), lalu tekan **Enter**.
- Langsung tekan **huruf yang diberi kurung** di menu.

| Menu | Tombol | Fungsi |
|---|---|---|
| (T)ambah Data | `T` | Menambah satu barang |
| (U)bah Data | `U` | Mengubah satu barang |
| (H)apus Data | `H` | Menghapus satu barang |
| Tampi(l)kan Data | `L` | Menampilkan semua barang per kelompok |
| (K)eluar | `K` | Menutup program |

### d. Tambah Data (`T`)

1. Pilih kelompok dengan mengetik angka 1-5 (1 = Semen, 2 = Cat, 3 = Keramik, 4 = Sanitasi, 5 = Elektronik). Ketik `0` untuk batal.
2. Ketik nama barang, lalu Enter.
3. Ketik deskripsi, lalu Enter.
4. Ketik harga (angka saja, harus lebih dari 0), lalu Enter.
5. Data langsung tersimpan ke `data.txt`.

### e. Ubah Data (`U`)

1. Muncul daftar semua barang dengan nomor. Ketik nomor barang yang mau diubah (`0` untuk batal).
2. Pilih bagian yang diubah: `1` nama, `2` deskripsi, atau `3` harga (`0` untuk batal).
3. Ketik nilai barunya, lalu Enter. Perubahan langsung tersimpan.

### f. Hapus Data (`H`)

1. Ketik nomor barang yang mau dihapus (`0` untuk batal).
2. Program menanyakan konfirmasi. Ketik `y` untuk menghapus, atau `n` untuk membatalkan.
3. Kalau `y`, barang terhapus dan file langsung diperbarui.

### g. Tampilkan Data (`L`)

Menampilkan seluruh barang, dikelompokkan per kelompok (Semen, Cat, Keramik, Sanitasi, Elektronik). Kelompok yang belum punya barang ditulis `(kosong)`. Tekan sembarang tombol untuk kembali ke menu.

### h. Keluar (`K`)

Menutup program. Data sudah tersimpan otomatis setiap kali ada perubahan, jadi tidak perlu menyimpan manual.

## 4. Sekilas Cara Kerja

Saat program mulai, `muatData()` membaca `data.txt` ke array of `struct Barang`. Selama program berjalan, semua perubahan dilakukan di array itu. Setiap tambah, ubah, atau hapus, `simpanData()` menulis ulang seluruh isi array ke `data.txt`, sehingga file selalu sama dengan data di program.

Menu panah memakai `getch()`. Tombol panah menghasilkan dua kode: kode pembuka (224 atau 0), lalu kode arah (72 untuk atas, 80 untuk bawah).
