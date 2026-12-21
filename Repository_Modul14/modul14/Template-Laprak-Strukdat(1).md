# <h1 align="center">Laporan Praktikum Modul 14 – Graph</h1>
<p align="center">[Nama Mahasiswa] - [NIM]</p>

## Dasar Teori

### A. Graph

Graph atau graf merupakan struktur data nonlinier yang terdiri atas kumpulan simpul (*vertex* atau *node*) dan sisi penghubung (*edge*). Graph dapat dinotasikan sebagai G = (V, E), dengan V sebagai himpunan simpul dan E sebagai himpunan sisi. Struktur ini dapat digunakan untuk menggambarkan keterhubungan antarlokasi, jaringan komputer, maupun hubungan antardata [1][2].

#### 1. Directed Graph

Directed graph atau graph berarah merupakan graph yang setiap edge-nya memiliki arah tertentu. Jika terdapat hubungan dari node A menuju node B, belum tentu terdapat hubungan dari node B menuju node A [1].

#### 2. Undirected Graph

Undirected graph atau graph tidak berarah merupakan graph yang edge-nya tidak memiliki arah. Apabila node A terhubung dengan node B, maka node B juga terhubung dengan node A. Pada implementasi adjacency list, satu hubungan tidak berarah direpresentasikan oleh dua entri edge, masing-masing untuk kedua node tersebut [1].

### B. Representasi Graph

#### 1. Adjacency Matrix

Adjacency matrix adalah representasi graph menggunakan matriks berukuran V × V, dengan setiap elemen menunjukkan ada atau tidaknya hubungan antara dua node. Matriks ini memerlukan ruang sebesar O(V²), sehingga cocok untuk graph yang padat.

#### 2. Adjacency List (Multi Linked List)

Adjacency list menyimpan daftar node yang bertetangga dengan setiap node. Pada praktikum ini, representasi menggunakan pointer dan multilist agar node serta edge dapat ditambahkan secara dinamis [1]. Struktur ElmNode menyimpan informasi node, status visited, pointer firstEdge, dan pointer Next. Sementara itu, ElmEdge menyimpan pointer menuju node tujuan dan pointer edge berikutnya. Untuk graph tidak berarah, penyimpanan adjacency list memerlukan ruang O(V + E).

### C. Metode Penelusuran Graph

#### 1. Breadth First Search (BFS)

BFS merupakan metode penelusuran graph yang mengunjungi node berdasarkan tingkat kedekatan dari node awal. BFS menggunakan queue dengan prinsip FIFO (First In, First Out). Node ditandai sudah dikunjungi ketika dimasukkan ke queue sehingga tidak masuk berulang kali [3]. BFS dapat digunakan untuk mengetahui lintasan terpendek berdasarkan jumlah edge pada graph tanpa bobot.

#### 2. Depth First Search (DFS)

DFS merupakan metode penelusuran graph yang mengeksplorasi jalur sedalam mungkin sebelum kembali untuk menelusuri cabang lain. DFS dapat diimplementasikan menggunakan rekursi atau stack dengan prinsip LIFO (Last In, First Out). Tarjan menunjukkan bahwa DFS merupakan teknik dasar yang dapat digunakan untuk menyelesaikan berbagai permasalahan graph secara efisien [2]. Pada representasi adjacency list, BFS dan DFS memiliki kompleksitas waktu O(V + E) ketika seluruh graph terjangkau dari node awal.

#### 3. Visited

Visited merupakan penanda apakah node sudah dikunjungi. Pada program ini nilai 0 berarti node belum dikunjungi, sedangkan nilai 1 berarti node sudah dikunjungi. Penanda ini mencegah traversal mengunjungi node yang sama berulang kali, terutama pada graph yang memiliki siklus. Sebelum BFS atau DFS dimulai, seluruh status visited direset.

## Guided

Source code guided berikut berasal dari tiga file yang diberikan dan dipertahankan sesuai implementasi aslinya.

### 1. Deklarasi ADT Graph (graph.h)

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;    
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

Pada guided pertama, file `graph.h` mendefinisikan tipe data dan struktur ADT Graph. Tipe data `infoGraph` berupa char untuk menyimpan label node. Struktur `ElmNode` menyimpan data node, status visited, pointer edge pertama, dan pointer node berikutnya. Struktur `ElmEdge` menyimpan alamat node tujuan dan edge berikutnya, sedangkan `Graph` menyimpan alamat node pertama. File ini juga berisi deklarasi fungsi dan prosedur yang akan diimplementasikan pada file graph.cpp.

### 2. Implementasi ADT Graph (graph.cpp)

```C++
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

Pada guided kedua, file `graph.cpp` berisi implementasi operasi graph. Prosedur CreateGraph digunakan untuk menginisialisasi graph kosong. InsertNode menambahkan node pada akhir list utama, sedangkan FindNode mencari node berdasarkan informasinya. ConnectNode membentuk hubungan dua arah dan memasukkan edge pada awal daftar tetangga. DisconnectNode menghapus satu edge yang mengarah ke node tujuan. DeleteNode menghapus node sekaligus edge yang terkait, kemudian PrintInfoGraph menampilkan adjacency list.

Fungsi PrintBFS menggunakan queue sehingga node ditelusuri berdasarkan tingkat kedekatan, sedangkan PrintDFS menggunakan stack sehingga jalur ditelusuri lebih dalam terlebih dahulu. ResetVisited dipanggil sebelum kedua penelusuran agar hasil masing-masing tidak dipengaruhi penelusuran sebelumnya.

### 3. Pengujian ADT Graph, BFS, DFS, dan Delete Node (main.cpp)

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

Pada guided ketiga, program utama membuat enam node A sampai F kemudian menghubungkannya menjadi graph tidak berarah. Program menampilkan adjacency list, menjalankan BFS dan DFS dari node A, lalu menghapus node E beserta hubungan yang terkait. Setelah penghapusan, adjacency list dan hasil traversal ditampilkan kembali untuk memastikan node E sudah tidak ada.

#### Hasil pengujian Guided

```text
=== REPRESENTASI ADJACENCY LIST ===
Node A terhubung ke: D B 
Node B terhubung ke: E C A 
Node C terhubung ke: F E D B 
Node D terhubung ke: C A 
Node E terhubung ke: F C B 
Node F terhubung ke: E C 

=== HASIL TRAVERSAL ==
BFS Traversal: A - D - B - C - E - F - 
DFS Traversal: A - B - C - D - E - F - 

=== HAPUS NODE E ===
Node E berhasil terhapus

=== REPRESENTASI ADJACENCY LIST ===
Node A terhubung ke: D B 
Node B terhubung ke: C A 
Node C terhubung ke: F D B 
Node D terhubung ke: C A 
Node F terhubung ke: C 

=== HASIL TRAVERSAL ===
BFS Traversal: A - D - B - C - F - 
DFS Traversal: A - B - C - D - F -
```

![Hasil Output Guided](output_guided/output.png)

Berdasarkan output tersebut, BFS awal menghasilkan A–D–B–C–E–F dan DFS menghasilkan A–B–C–D–E–F. Setelah node E berhasil dihapus, BFS menghasilkan A–D–B–C–F, sedangkan DFS menghasilkan A–B–C–D–F. Hal ini menunjukkan bahwa penghapusan E pada kasus uji menghilangkan node tersebut dan semua edge yang terkait.

## Unguided

### 1. Buatlah ADT Graph tidak berarah pada file graph.h, implementasikan pada file graph.cpp, dan lakukan pengujian pada file main.cpp sesuai Gambar 14-14.

Pada latihan ini digunakan delapan node A sampai H serta sepuluh edge sesuai ilustrasi modul, yaitu A–B, A–C, B–D, B–E, C–F, C–G, D–H, E–H, F–H, dan G–H. Berbeda dari guided yang menggunakan insert first untuk edge, implementasi unguided menggunakan insert last agar urutan tetangga mengikuti urutan hubungan pada ilustrasi.

Source code terdapat pada folder `unguided/unguided1`. Ketiga file berikut dapat dikompilasi secara mandiri.

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void DestroyGraph(Graph &G);

#endif
```

#### graph.cpp

```C++
#include "graph.h"
#include <iostream>

using namespace std;

// Unguided 1: Membuat dan menampilkan ADT Graph
void CreateGraph(Graph &G) {
    G.First = NULL;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.First;
    while (P != NULL) {
        if (P->info == X) return P;
        P = P->Next;
    }
    return NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) return;

    adrNode P = new ElmNode{X, 0, NULL, NULL};
    if (G.First == NULL) {
        G.First = P;
    } else {
        adrNode Q = G.First;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

void AddEdge(adrNode N1, adrNode N2) {
    adrEdge E = N1->firstEdge;
    adrEdge Last = NULL;

    while (E != NULL) {
        if (E->Node == N2) return;
        Last = E;
        E = E->Next;
    }

    adrEdge Baru = new ElmEdge{N2, NULL};
    if (Last == NULL) {
        N1->firstEdge = Baru;
    } else {
        Last->Next = Baru;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL || N1 == N2) return;

    // Graph tidak berarah: hubungan dibuat dua arah.
    AddEdge(N1, N2);
    AddEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.First;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == NULL) cout << "(tidak ada)";
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void DestroyGraph(Graph &G) {
    while (G.First != NULL) {
        adrNode P = G.First;
        G.First = P->Next;
        while (P->firstEdge != NULL) {
            adrEdge E = P->firstEdge;
            P->firstEdge = E->Next;
            delete E;
        }
        delete P;
    }
}
```

#### main.cpp

```C++
#include "graph.h"
#include <iostream>

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    // Node sesuai Gambar 14-14 pada modul.
    for (char X = 'A'; X <= 'H'; X++) {
        InsertNode(G, X);
    }

    // Edge sesuai ilustrasi graph tidak berarah.
    const char edges[][2] = {
        {'A', 'B'}, {'A', 'C'}, {'B', 'D'}, {'B', 'E'},
        {'C', 'F'}, {'C', 'G'}, {'D', 'H'}, {'E', 'H'},
        {'F', 'H'}, {'G', 'H'}
    };

    for (const auto &E : edges) {
        ConnectNode(FindNode(G, E[0]), FindNode(G, E[1]));
    }

    cout << "=== UNGUIDED 1 - OUTPUT 1 ===" << endl;
    PrintInfoGraph(G);

    cout << "\n=== UNGUIDED 1 - OUTPUT 2 ===" << endl;
    InsertNode(G, 'I');
    PrintInfoGraph(G);

    DestroyGraph(G);
    return 0;
}
```

### Output Unguided 1 :

##### Output 1 – Graph sesuai Gambar 14-14

```text
Node A terhubung ke: B C 
Node B terhubung ke: A D E 
Node C terhubung ke: A F G 
Node D terhubung ke: B H 
Node E terhubung ke: B H 
Node F terhubung ke: C H 
Node G terhubung ke: C H 
Node H terhubung ke: D E F G
```

![Hasil Output Unguided 1-1](output_unguided/Unguided-1-1.png)

##### Output 2 – Graph dengan tambahan node I yang tidak memiliki edge

```text
Node A terhubung ke: B C 
Node B terhubung ke: A D E 
Node C terhubung ke: A F G 
Node D terhubung ke: B H 
Node E terhubung ke: B H 
Node F terhubung ke: C H 
Node G terhubung ke: C H 
Node H terhubung ke: D E F G 
Node I terhubung ke: (tidak ada)
```

![Hasil Output Unguided 1-2](output_unguided/Unguided-1-2.png)

**Penjelasan:** Program menginisialisasi graph dengan CreateGraph, kemudian menambahkan node menggunakan InsertNode. ConnectNode menghubungkan setiap pasangan node secara dua arah melalui AddEdge. PrintInfoGraph menampilkan daftar tetangga dari setiap node. Output pertama memperlihatkan hubungan yang sesuai dengan Gambar 14-14. Contohnya, node A terhubung dengan B dan C, sedangkan node H terhubung dengan D, E, F, dan G. Pada pengujian kedua, node I berhasil ditambahkan meskipun tidak memiliki hubungan dengan node lain. Dengan demikian, implementasi dapat menangani node yang terisolasi.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS menggunakan PrintDFS(Graph G, adrNode N).

Source code terdapat pada folder `unguided/unguided2`. Ketiga file berikut dapat dikompilasi secara mandiri.

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);
void DestroyGraph(Graph &G);

#endif
```

#### graph.cpp

```C++
#include "graph.h"
#include <iostream>
#include <stack>

using namespace std;

// Unguided 1: Membuat dan menampilkan ADT Graph
void CreateGraph(Graph &G) {
    G.First = NULL;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.First;
    while (P != NULL) {
        if (P->info == X) return P;
        P = P->Next;
    }
    return NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) return;

    adrNode P = new ElmNode{X, 0, NULL, NULL};
    if (G.First == NULL) {
        G.First = P;
    } else {
        adrNode Q = G.First;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

void AddEdge(adrNode N1, adrNode N2) {
    adrEdge E = N1->firstEdge;
    adrEdge Last = NULL;

    while (E != NULL) {
        if (E->Node == N2) return;
        Last = E;
        E = E->Next;
    }

    adrEdge Baru = new ElmEdge{N2, NULL};
    if (Last == NULL) {
        N1->firstEdge = Baru;
    } else {
        Last->Next = Baru;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL || N1 == N2) return;

    // Graph tidak berarah: hubungan dibuat dua arah.
    AddEdge(N1, N2);
    AddEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.First;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == NULL) cout << "(tidak ada)";
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode P = G.First;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

void DestroyGraph(Graph &G) {
    while (G.First != NULL) {
        adrNode P = G.First;
        G.First = P->Next;
        while (P->firstEdge != NULL) {
            adrEdge E = P->firstEdge;
            P->firstEdge = E->Next;
            delete E;
        }
        delete P;
    }
}

// Unguided 2: Depth First Search (DFS)
void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    if (N == NULL) return;

    stack<adrNode> S;
    S.push(N);

    cout << "DFS dari " << N->info << ": ";
    while (!S.empty()) {
        adrNode P = S.top();
        S.pop();

        if (P->visited == 0) {
            P->visited = 1;
            cout << P->info << " ";

            // Balik urutan push agar tetangga pertama dikunjungi dulu.
            stack<adrNode> Tetangga;
            adrEdge E = P->firstEdge;
            while (E != NULL) {
                if (E->Node->visited == 0) {
                    Tetangga.push(E->Node);
                }
                E = E->Next;
            }

            while (!Tetangga.empty()) {
                S.push(Tetangga.top());
                Tetangga.pop();
            }
        }
    }
    cout << endl;
}
```

#### main.cpp

```C++
#include "graph.h"
#include <iostream>

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    // Node sesuai Gambar 14-14 pada modul.
    for (char X = 'A'; X <= 'H'; X++) {
        InsertNode(G, X);
    }

    // Edge sesuai ilustrasi graph tidak berarah.
    const char edges[][2] = {
        {'A', 'B'}, {'A', 'C'}, {'B', 'D'}, {'B', 'E'},
        {'C', 'F'}, {'C', 'G'}, {'D', 'H'}, {'E', 'H'},
        {'F', 'H'}, {'G', 'H'}
    };

    for (const auto &E : edges) {
        ConnectNode(FindNode(G, E[0]), FindNode(G, E[1]));
    }

    cout << "=== UNGUIDED 2 - OUTPUT 1 ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));

    cout << "\n=== UNGUIDED 2 - OUTPUT 2 ===" << endl;
    PrintDFS(G, FindNode(G, 'H'));

    DestroyGraph(G);
    return 0;
}
```

### Output Unguided 2 :

##### Output 1 – DFS dari node A

```text
DFS dari A: A B D H E F C G
```

![Hasil Output Unguided 2-1](output_unguided/Unguided-2-1.png)

##### Output 2 – DFS dari node H

```text
DFS dari H: H D B A C F G E
```

![Hasil Output Unguided 2-2](output_unguided/Unguided-2-2.png)

**Penjelasan:** Prosedur PrintDFS terlebih dahulu mereset visited, kemudian memasukkan node awal ke stack. Node yang diambil dari stack ditampilkan jika belum dikunjungi. Tetangga yang belum dikunjungi dimasukkan melalui stack bantuan agar urutan kunjungannya mengikuti adjacency list. Proses dilakukan hingga stack kosong. Dari node A diperoleh urutan A–B–D–H–E–F–C–G, sesuai contoh pada modul. Jika node awal diganti menjadi H, urutan menjadi H–D–B–A–C–F–G–E. Keduanya mengunjungi semua delapan node tepat satu kali.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS menggunakan PrintBFS(Graph G, adrNode N).

Source code terdapat pada folder `unguided/unguided3`. Ketiga file berikut dapat dikompilasi secara mandiri.

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintBFS(Graph G, adrNode N);
void DestroyGraph(Graph &G);

#endif
```

#### graph.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue>

using namespace std;

// Unguided 1: Membuat dan menampilkan ADT Graph
void CreateGraph(Graph &G) {
    G.First = NULL;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.First;
    while (P != NULL) {
        if (P->info == X) return P;
        P = P->Next;
    }
    return NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) return;

    adrNode P = new ElmNode{X, 0, NULL, NULL};
    if (G.First == NULL) {
        G.First = P;
    } else {
        adrNode Q = G.First;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

void AddEdge(adrNode N1, adrNode N2) {
    adrEdge E = N1->firstEdge;
    adrEdge Last = NULL;

    while (E != NULL) {
        if (E->Node == N2) return;
        Last = E;
        E = E->Next;
    }

    adrEdge Baru = new ElmEdge{N2, NULL};
    if (Last == NULL) {
        N1->firstEdge = Baru;
    } else {
        Last->Next = Baru;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL || N1 == N2) return;

    // Graph tidak berarah: hubungan dibuat dua arah.
    AddEdge(N1, N2);
    AddEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.First;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == NULL) cout << "(tidak ada)";
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode P = G.First;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

void DestroyGraph(Graph &G) {
    while (G.First != NULL) {
        adrNode P = G.First;
        G.First = P->Next;
        while (P->firstEdge != NULL) {
            adrEdge E = P->firstEdge;
            P->firstEdge = E->Next;
            delete E;
        }
        delete P;
    }
}

// Unguided 3: Breadth First Search (BFS)
void PrintBFS(Graph G, adrNode N) {
    ResetVisited(G);
    if (N == NULL) return;

    queue<adrNode> Q;
    Q.push(N);
    N->visited = 1;

    cout << "BFS dari " << N->info << ": ";
    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}
```

#### main.cpp

```C++
#include "graph.h"
#include <iostream>

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    // Node sesuai Gambar 14-14 pada modul.
    for (char X = 'A'; X <= 'H'; X++) {
        InsertNode(G, X);
    }

    // Edge sesuai ilustrasi graph tidak berarah.
    const char edges[][2] = {
        {'A', 'B'}, {'A', 'C'}, {'B', 'D'}, {'B', 'E'},
        {'C', 'F'}, {'C', 'G'}, {'D', 'H'}, {'E', 'H'},
        {'F', 'H'}, {'G', 'H'}
    };

    for (const auto &E : edges) {
        ConnectNode(FindNode(G, E[0]), FindNode(G, E[1]));
    }

    cout << "=== UNGUIDED 3 - OUTPUT 1 ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));

    cout << "\n=== UNGUIDED 3 - OUTPUT 2 ===" << endl;
    PrintBFS(G, FindNode(G, 'H'));

    DestroyGraph(G);
    return 0;
}
```

### Output Unguided 3 :

##### Output 1 – BFS dari node A

```text
BFS dari A: A B C D E F G H
```

![Hasil Output Unguided 3-1](output_unguided/Unguided-3-1.png)

##### Output 2 – BFS dari node H

```text
BFS dari H: H D E F G B C A
```

![Hasil Output Unguided 3-2](output_unguided/Unguided-3-2.png)

**Penjelasan:** Prosedur PrintBFS menggunakan queue untuk menampung node yang akan dikunjungi. Node awal dimasukkan ke queue dan ditandai sudah dikunjungi. Setiap node dikeluarkan dari depan queue, ditampilkan, kemudian tetangganya yang belum dikunjungi dimasukkan ke belakang queue. Hasil BFS dari A adalah A–B–C–D–E–F–G–H, sesuai urutan tingkat pada modul. Hasil BFS dari H adalah H–D–E–F–G–B–C–A. Perbedaan hasil menunjukkan bahwa urutan traversal dipengaruhi oleh node awal dan susunan edge.

> Catatan pengujian: Semua output diambil dari eksekusi source code dengan compiler g++ (C++11). Gambar output merupakan visualisasi teks stdout yang benar-benar dihasilkan program, bukan tangkapan layar Code::Blocks. Pada butir 3 modul terdapat penulisan DFS, tetapi nama prosedurnya PrintBFS; karena itu butir tersebut dikerjakan sebagai BFS. Tipe adrEdge mengikuti struktur ElmEdge yang benar.

## Kesimpulan

Berdasarkan praktikum Modul 14, graph merupakan struktur data nonlinier yang dapat digunakan untuk merepresentasikan hubungan antarnode. Implementasi graph tidak berarah dengan multilist memungkinkan penambahan node dan edge secara dinamis. Penelusuran BFS menggunakan queue dengan prinsip FIFO, sedangkan DFS menggunakan stack dengan prinsip LIFO. Seluruh kasus pengujian menunjukkan bahwa adjacency list terbentuk sesuai hubungan pada graph, serta BFS dan DFS dapat mengunjungi setiap node yang terjangkau dari node awal tanpa menampilkan node yang sama berulang kali. Dengan demikian, operasi dasar ADT Graph dan kedua metode penelusuran berhasil diimplementasikan.

## Referensi

[1] Laboratorium Informatika, Fakultas Informatika, Telkom University. (t.t.). *Modul Praktikum Struktur Data: Modul 14 Graph* (hlm. 102–111). Bahan praktikum.

[2] Tarjan, R. (1972). Depth-first search and linear graph algorithms. *SIAM Journal on Computing, 1*(2), 146–160. https://doi.org/10.1137/0201010

[3] Morin, P. (2013). *Open Data Structures: An Introduction*. Athabasca University Press. Chapter 12, Section 12.3. https://opendatastructures.org/ods-cpp/12_3_Graph_Traversal.html
