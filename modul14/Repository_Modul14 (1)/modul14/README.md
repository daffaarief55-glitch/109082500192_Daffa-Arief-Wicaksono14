# Modul 14 – Graph

[Buka laporan praktikum](Template-Laprak-Strukdat%281%29.md)

| Program | Kode C++ | Hasil pengujian |
| --- | --- | --- |
| Guided | [Operasi graph dan traversal](guided/) | [Output program](output_guided/output.png) |
| Unguided 1 | [ADT Graph tidak berarah](unguided/unguided1/) | [Daftar tetangga](output_unguided/output1.png) |
| Unguided 2 | [Depth First Search](unguided/unguided2/) | [DFS dari A dan H](output_unguided/output2.png) |
| Unguided 3 | [Breadth First Search](unguided/unguided3/) | [BFS dari A dan H](output_unguided/output3.png) |

## Menjalankan program

Buka terminal PowerShell di folder program yang dipilih. Pastikan `main.cpp`, `graph.cpp`, dan `graph.h` berada di folder tersebut.

```powershell
g++ -std=c++11 main.cpp graph.cpp -o main
.\main.exe
```

Setiap program dikompilasi secara terpisah. Folder `output_unguided` memuat tangkapan layar PowerShell untuk dua pengujian per soal. Folder `output_guided` memuat teks dan visualisasi hasil eksekusi program guided.
