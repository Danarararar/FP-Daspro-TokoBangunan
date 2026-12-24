Final Project Dasar Pemrograman - Inventory Toko Bangunan

Kelas: C
Nama: Danar Abdi Manaf Hamid
NRP: 5025261164

Aplikasi berbahasa C untuk mengelola daftar inventory sebuah toko bangunan. Data disimpan dalam file teks (data.txt), sehingga tetap ada walaupun program ditutup.

Barang dikelompokkan menjadi 5 kelompok: Semen, Cat, Keramik, Sanitasi, dan Elektronik.

Fitur
Menu	Tombol	Fungsi
Tambah Data	T	Menambah satu barang ke kelompok tertentu
Ubah Data	U	Mengubah nama, deskripsi, atau harga satu barang
Hapus Data	H	Menghapus satu barang
Tampilkan Data	L	Menampilkan seluruh barang, dikelompokkan per kelompok
Keluar	K	Menutup program

Menu dapat dipilih dengan panah atas/bawah + Enter, atau langsung menekan huruf yang diberi kurung.

Informasi setiap barang: kelompok, nama, deskripsi, dan harga.

Isi Repository
File	Keterangan
toko_scanf.c	Source code program
data.txt	File data barang
toko_scanf.exe	Aplikasi hasil compile (Windows)
Cara Menjalankan

Program memakai conio.h, sehingga hanya berjalan di Windows.

Letakkan toko_scanf.exe dan data.txt di folder yang sama.
Double-click toko_scanf.exe.

Untuk compile sendiri dari source (dengan GCC):

gcc toko_scanf.c -o toko_scanf.exe

Jalankan lewat jendela console (double-click atau terminal), bukan lewat tombol Run/debug di editor, karena getch() dan system("cls") tidak berjalan baik di debug console.

Format data.txt

Setiap barang ditulis dalam 4 baris:

0                     <- kelompok (0=Semen, 1=Cat, 2=Keramik, 3=Sanitasi, 4=Elektronik)
Semen Gresik 40kg     <- nama
Semen serbaguna       <- deskripsi
55000                 <- harga

Jika data.txt belum ada, program mulai dengan data kosong dan membuat file baru saat data pertama disimpan.

Cara Kerja Singkat
Data disimpan di array of struct Barang selama program berjalan.
muatData() membaca data.txt ke array saat program dimulai.
simpanData() menulis ulang seluruh isi array ke data.txt setiap kali ada tambah, ubah, atau hapus.
Menu panah memakai getch(): tombol panah menghasilkan dua kode (kode pembuka 224 atau 0, lalu 72 untuk atas dan 80 untuk bawah).
