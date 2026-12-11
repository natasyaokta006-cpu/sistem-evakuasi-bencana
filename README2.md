# Panduan Belajar Program

Dokumen ini menjelaskan konsep program dengan bahasa sederhana untuk membantu memahami kode `main.cpp`.

## 1. Apa itu Graph?
Graph adalah struktur data yang terdiri dari simpul (vertex) dan sisi (edge). Dalam proyek ini:
- Simpul mewakili lokasi, misalnya Permukiman Warga dan Sekolah.
- Sisi mewakili hubungan jalan antarlokasi.

## 2. Adjacency List
Adjacency list menyimpan daftar tetangga dari setiap simpul. Contoh:
- A terhubung ke B dan C.
- B terhubung ke A dan D.
- F terhubung ke D dan E.

Representasi ini cocok untuk graph yang hanya memiliki beberapa hubungan dari setiap lokasi.

## 3. BFS dan Queue
BFS adalah penelusuran melebar. BFS menggunakan Queue dengan prinsip **FIFO** (First In, First Out): data yang masuk lebih dahulu akan diproses lebih dahulu.

Urutan sederhana:
1. Masukkan lokasi awal ke Queue.
2. Tandai lokasi awal sebagai sudah dikunjungi.
3. Ambil lokasi paling depan dari Queue.
4. Periksa tetangganya.
5. Masukkan tetangga yang belum dikunjungi.
6. Ulangi sampai tujuan ditemukan atau Queue kosong.

Pada graph tidak berbobot, BFS menemukan jalur dengan jumlah sisi paling sedikit.

## 4. DFS dan Stack
DFS adalah penelusuran mendalam. DFS menggunakan Stack dengan prinsip **LIFO** (Last In, First Out): data yang terakhir masuk akan diproses lebih dahulu.

Pada program ini, isi Stack berupa jalur sementara. Program memperpanjang jalur ke tetangga yang belum ada di jalur tersebut. Ketika sampai tujuan, jalur dicatat sebagai alternatif.

DFS tidak menjamin jalur terpendek.

## 5. Fungsi Tambahan
- `addNode()` menambah lokasi.
- `deleteNode()` menghapus lokasi beserta hubungan jalannya.
- `searchNode()` mencari lokasi berdasarkan kode.
- `addEdge()` menambah hubungan jalan dua arah.
- `setBlocked()` mengubah status jalan menjadi ditutup atau dibuka.
- `displayGraph()` menampilkan isi graph.
- `bfs()` mencari jalur menggunakan BFS.
- `dfs()` mencari beberapa jalur menggunakan DFS.

## 6. Cara Membaca Hasil
Contoh `Permukiman Warga -> Persimpangan Utara -> Sekolah -> Tempat Pengungsian` menunjukkan urutan lokasi yang dilewati. Jumlah langkah adalah banyaknya sisi yang dilewati. Perkiraan jarak merupakan penjumlahan jarak contoh pada setiap sisi.

## 7. Hal yang Perlu Diingat
Data lokasi, jarak, dan jalan pada program adalah data simulasi. Program hanya menghindari jalan yang ditandai ditutup oleh pengguna. Program bukan aplikasi navigasi atau sistem peringatan bencana nyata.
