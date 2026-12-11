# Sistem Pencarian Jalur Evakuasi Bencana

**Judul:** Sistem Pencarian Jalur Evakuasi Bencana Menggunakan Struktur Data Graph dengan Kombinasi Algoritma BFS dan DFS.

## Gambaran Proyek
Program C++ ini merupakan simulasi pencarian jalur evakuasi banjir di lingkungan permukiman warga. Graph digunakan untuk merepresentasikan lokasi dan hubungan jalan. Program menyediakan pencarian BFS dan penelusuran jalur alternatif DFS.

## Lokasi pada Graph

| Kode | Lokasi | Keterangan |
|---|---|---|
| A | Permukiman Warga | Titik awal |
| B | Persimpangan Utara | Persimpangan |
| C | Balai Desa | Fasilitas umum |
| D | Sekolah | Fasilitas umum |
| E | Puskesmas | Fasilitas kesehatan |
| F | Tempat Pengungsian | Titik tujuan |

## Hubungan Jalan Simulasi

| Dari | Ke | Jarak |
|---|---|---:|
| A | B | 100 m |
| A | C | 150 m |
| B | D | 120 m |
| C | D | 100 m |
| C | E | 200 m |
| D | F | 180 m |
| E | F | 120 m |

Jarak di atas adalah data contoh untuk simulasi, bukan hasil pengukuran lapangan.

## Struktur Data dan Algoritma
- **Graph:** menyimpan kumpulan lokasi (vertex) dan hubungan jalan (edge).
- **Adjacency List:** setiap lokasi menyimpan daftar lokasi yang terhubung.
- **Queue:** struktur FIFO yang digunakan BFS.
- **Stack:** struktur LIFO yang digunakan DFS.
- **Visited:** menandai lokasi yang sudah dikunjungi pada BFS.
- **Parent:** menyimpan asal kunjungan untuk membentuk kembali jalur BFS.

**BFS (Breadth-First Search)** menelusuri graph per tingkat dan menemukan jalur dengan jumlah sisi paling sedikit pada graph tidak berbobot. Jarak meter hanya dihitung sebagai informasi, bukan dasar pemilihan BFS.

**DFS (Depth-First Search)** menelusuri satu cabang lebih dalam sebelum mencoba cabang lain. Program menampilkan maksimal delapan jalur sederhana sebagai alternatif. DFS tidak menjamin jalur terpendek.

## Fitur Program
1. Menampilkan data lokasi dan hubungan jalan.
2. Mencari jalur menggunakan BFS.
3. Menampilkan jalur alternatif menggunakan DFS.
4. Menambah dan menghapus lokasi.
5. Mencari lokasi berdasarkan kode.
6. Menambah hubungan jalan.
7. Memblokir atau membuka hubungan jalan untuk simulasi banjir.

## Cara Kompilasi dan Menjalankan

Pastikan compiler C++ yang mendukung C++17 sudah terpasang.

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o evakuasi
```

Jalankan di Linux/macOS:

```bash
./evakuasi
```

Jalankan di Windows:

```bash
evakuasi.exe
```

Jika menggunakan MinGW pada Windows, perintah kompilasinya:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o evakuasi.exe
```

## Contoh Pengujian
Untuk menguji BFS dari A ke F:
1. Pilih menu `2`.
2. Masukkan kode awal `A`.
3. Masukkan kode tujuan `F`.

Salah satu jalur yang ditemukan adalah A → B → D → F, dengan tiga sisi dan total jarak contoh 400 meter. Hasil dapat mengikuti urutan hubungan jalan yang tersimpan pada adjacency list.

## Dokumentasi
- [Panduan belajar (README2)](README2.md)
- [Flowchart](docs/flowchart.md)
- [Use Case Diagram](docs/use-case.md)
- [Class Diagram](docs/class-diagram.md)

## Batasan
Program ini merupakan simulasi pembelajaran struktur data. Program tidak memperoleh data kondisi jalan secara langsung dan tidak menentukan keamanan rute di dunia nyata. Status jalan ditutup harus dimasukkan pengguna. Dalam keadaan darurat, ikuti arahan petugas dan informasi resmi setempat.
