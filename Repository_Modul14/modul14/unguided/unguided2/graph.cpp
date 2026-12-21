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
