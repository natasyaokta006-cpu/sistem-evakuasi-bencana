# Flowchart Sistem

Dokumen ini berisi rancangan alur program. Cocokkan kembali dengan flowchart gambar yang sudah dibuat untuk laporan.

## 1. Flowchart Utama

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi Graph dan Data Lokasi]
    B --> C[Tampilkan Menu Utama]
    C --> D{Pilih Menu}
    D -->|Tampilkan Graph| E[Tampilkan Lokasi dan Jalur]
    D -->|BFS| F[Proses Pencarian BFS]
    D -->|DFS| G[Proses Pencarian DFS]
    D -->|Kelola Lokasi/Jalan| H[Proses Operasi Data]
    D -->|Keluar| I([Selesai])
    E --> C
    F --> J[Tampilkan Hasil]
    G --> J
    H --> J
    J --> C
```

## 2. Flowchart Input Graph

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi Graph Kosong]
    B --> C[Input Data Lokasi]
    C --> D[Simpan Simpul]
    D --> E[Input Hubungan Jalan]
    E --> F[Simpan Sisi pada Adjacency List]
    F --> G{Masih ada jalan?}
    G -->|Ya| E
    G -->|Tidak| H[Graph Siap Digunakan]
    H --> I([Selesai])
```

## 3. Flowchart Traversal BFS

```mermaid
flowchart TD
    A([Mulai]) --> B[Input Lokasi Awal dan Tujuan]
    B --> C[Siapkan Queue, Visited, dan Parent]
    C --> D[Masukkan Lokasi Awal ke Queue]
    D --> E{Queue Kosong?}
    E -->|Ya| F[Jalur Tidak Ditemukan]
    E -->|Tidak| G[Ambil Elemen Depan Queue]
    G --> H{Apakah Tujuan?}
    H -->|Ya| I[Susun Jalur dari Parent]
    H -->|Tidak| J[Periksa Tetangga]
    J --> K[Masukkan Tetangga yang Belum Dikunjungi]
    K --> E
    I --> L[Tampilkan Jalur]
    F --> M([Selesai])
    L --> M
```

## 4. Flowchart Traversal DFS

```mermaid
flowchart TD
    A([Mulai]) --> B[Input Lokasi Awal dan Tujuan]
    B --> C[Siapkan Stack]
    C --> D[Masukkan Jalur Awal ke Stack]
    D --> E{Stack Kosong atau Batas Hasil Tercapai?}
    E -->|Ya| F[Tampilkan Jalur Alternatif]
    E -->|Tidak| G[Ambil Jalur Teratas]
    G --> H{Lokasi Terakhir adalah Tujuan?}
    H -->|Ya| I[Simpan Jalur]
    H -->|Tidak| J[Periksa Tetangga]
    J --> K[Push Tetangga yang Belum Ada pada Jalur]
    K --> E
    I --> E
    F --> L([Selesai])
```

## 5. Flowchart Operasi Node dan Output

```mermaid
flowchart TD
    A([Mulai]) --> B[Pilih Operasi Node]
    B --> C{Operasi}
    C -->|Tambah| D[Input dan Simpan Lokasi]
    C -->|Hapus| E[Input Kode dan Hapus Lokasi]
    C -->|Cari| F[Input Kode dan Cari Lokasi]
    D --> G[Tampilkan Status Operasi]
    E --> G
    F --> G
    G --> H[Tampilkan Data atau Hasil]
    H --> I([Selesai])
```
