# Alur Program

## Flowchart menu utama

```mermaid
flowchart TD
    A([Mulai]) --> B[muatData]
    B --> C[/Tampilkan menu, input pilih/]
    C --> D{pilih}
    D -- 1 --> E{Login berhasil?}
    E -- Ya --> F[menuUser] --> C
    E -- Tidak --> C
    D -- 2 --> G[registrasi] --> C
    D -- 3 --> H{Login admin benar?}
    H -- Ya --> I[menuAdmin] --> C
    H -- Tidak --> C
    D -- 4 --> K[Lihat katalog] --> C
    D -- 5 --> M[cariJudul] --> C
    D -- 6 --> L[ubahTanggal] --> C
    D -- 0 --> J([Selesai])
    D -- lainnya --> C
```

## Flowchart pinjam buku

```mermaid
flowchart TD
    A([Mulai]) --> B{Sudah mencapai batas sesuai skor?}
    B -- Ya --> X([Ditolak])
    B -- Tidak --> C{Ada yang terlambat?}
    C -- Ya --> X
    C -- Tidak --> D[/Input ID buku/]
    D --> E{Buku ada dan bisa dipinjam?}
    E -- Tidak --> X
    E -- Ya --> F{Sedang dipinjam sendiri?}
    F -- Ya --> X
    F -- Tidak --> G[Catat pinjaman, kurangi stok, hapus reservasi, simpan]
    G --> H([Berhasil])
```

## Pseudocode

```
hitungSkor(nim)
    skor <- 100
    untuk tiap pinjaman milik nim:
        jika terlambat: skor - 20
        jika kembali tepat waktu: skor + 5
        jaga skor di antara 0 dan 100

prosesKlaim()
    untuk tiap reservasi:
        jika sudah hangus: lewati (tidak dihapus)
        jika baru siap: catat waktunya

hangus(i)
    benar jika sudah siap diambil lebih dari 2 hari

kembalikanBuku(nim)
    tampilkan pinjaman aktif; jika kosong, selesai
    input id
    cari pinjaman aktif dengan id dan nim; jika tidak ada, tolak
    tanggal kembali <- sekarang
    stok buku bertambah 1
    simpan, tampilkan denda

hitungDenda(i)
    akhir <- tanggal kembali, atau sekarang jika belum kembali
    telat <- (akhir - jatuh tempo) / 1 hari
    jika telat > 0 maka telat * 1000, selain itu 0

cariBuku(id, i)          // rekursif
    jika i >= jumlahBuku : hasil -1
    jika buku ke-i ber-ID id : hasil i
    selain itu : hasil cariBuku(id, i + 1)
```

## Letak setiap materi

| Materi | Contoh |
|---|---|
| Variabel, tipe data, operator | `config.h`, `hitungDenda` |
| If dan switch case | `registrasi`, menu di `main.cpp` |
| For, while, do while | `muatData` (while), menu (do while), tabel (for) |
| Nested looping | `mengandung`, `hapusBuku` |
| Array dan array multi dimensi | `models.h` |
| Fungsi void dan non-void | `tampilBuku`, `hitungDenda` |
| Rekursif | `cariBuku`, `cariMhs` |
