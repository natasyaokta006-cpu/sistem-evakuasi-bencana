# Use Case Diagram

```mermaid
flowchart LR
    P([Pengguna])
    subgraph Sistem["Sistem Pencarian Jalur Evakuasi"]
      U1([Melihat data lokasi dan jalur])
      U2([Mencari jalur evakuasi dengan BFS])
      U3([Mencari jalur alternatif dengan DFS])
      U4([Menambah lokasi])
      U5([Menghapus lokasi])
      U6([Mencari lokasi])
      U7([Menambah hubungan jalan])
      U8([Memblokir atau membuka jalan])
    end
    P --- U1
    P --- U2
    P --- U3
    P --- U4
    P --- U5
    P --- U6
    P --- U7
    P --- U8
```

**Aktor:** Pengguna.

**Penjelasan:** Pengguna dapat melihat graph, menjalankan pencarian BFS dan DFS, serta mengelola data lokasi dan hubungan jalan.
