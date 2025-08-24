#include <iostream>
#include <fstream>
#include "kruskal.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Not enough files.\n" ;
        return 1;
    }

    std::ifstream in(argv[1]);
    if (!in.is_open()) {
        std::cerr << "Error: Unable to open input file: " << argv[1] << '\n';
        return 2;
    }

    int num_vertex;
    int num_edge;
    int A;
    int B;
    int weight;
    in >> num_vertex >> num_edge;
    Edge* edges = new Edge[num_edge];
    DisjointSet set(num_vertex);
    for (int i = 0; i < num_edge; ++i) {
        in >> A >> B >> weight;
        edges[i].set(A, B, weight);
    }

    int min_weight = set.kruskal(edges, num_edge);

    std::cout << min_weight;

    delete[] edges;
    return 0;
}
