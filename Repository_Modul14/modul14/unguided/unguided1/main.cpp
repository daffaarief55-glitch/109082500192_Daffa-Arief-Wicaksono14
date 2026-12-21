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
