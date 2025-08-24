#ifndef MST
#define MST
#include <iostream>

//Использовала идею этой статьи при реализации
//https://habr.com/ru/articles/104772/

class Edge {
private:
    int beg_vertex_;
    int end_vertex_;
    int weight_;

public:
    Edge() : beg_vertex_(0), end_vertex_(0), weight_(0) {}
    Edge(int beg_vertex, int end_vertex, int weight) : beg_vertex_(beg_vertex), end_vertex_(end_vertex), weight_(weight) {}

    int get_beg_vertex() const {
        return beg_vertex_;
    }
    int get_end_vertex() const {
        return end_vertex_;
    }
    int get_weight() const {
        return weight_;
    }

    void set(int a, int b, int c) {
        beg_vertex_ = a;
        end_vertex_ = b;
        weight_ = c;
    }
};

class DisjointSet {
public:
    int num_of_elements;
    int* parent;
    int* rank;

    DisjointSet(int num_of_elements_) : num_of_elements(num_of_elements_) {
        parent = new int[num_of_elements];
        rank = new int[num_of_elements];
        for (int i = 0; i < num_of_elements; ++i) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    ~DisjointSet() {
        delete[] parent;
        delete[] rank;
    }

    int find(int element);
    void union_set(int first, int second);
    void quick_sort(Edge* M, int left, int right);
    int kruskal(Edge* edges, int edge_num);
};

int DisjointSet::find(int element) {
    if (parent[element] == element) {
        return element;
    }
    parent[element] = find(parent[element]);
    return parent[element];
}

void DisjointSet::union_set(int first, int second) {
    int first_set = find(first);
    int second_set = find(second);
    if (first_set != second_set) {
        if (rank[first_set] > rank[second_set]) {
            parent[second_set] = first;
            if (rank[first] == rank[second]) {
                ++rank[first];
            }
        }
        else {
            parent[first_set] = second;
            if (rank[first] == rank[second]) {
                ++rank[second];
            }
        }
    }
}

void DisjointSet::quick_sort(Edge* M, int left, int right) {
    int i = left;
    int j = right;
    Edge pivot = M[left + (right-left) / 2];

    while (i <= j) {
        while (M[i].get_weight() < pivot.get_weight()) {
            i++;
        }
        while (M[j].get_weight() > pivot.get_weight()) {
            j--;
        }
        if (i <= j) {
            std::swap(M[i], M[j]);
            i++;
            j--;
        }
    }

    if (left < j) {
        quick_sort(M, left, j);
    }

    if (i < right) {
        quick_sort(M, i, right);
    }
}

int DisjointSet::kruskal(Edge* edges, int edge_num) {
    int min_weight = 0;
    quick_sort(edges, 0, edge_num - 1);
    for (int i = 0; i < edge_num; ++i) {
        if (find(edges[i].get_beg_vertex()) != find(edges[i].get_end_vertex())) {
            union_set(edges[i].get_beg_vertex(), edges[i].get_end_vertex());
            min_weight += edges[i].get_weight();
        }
    }
    return min_weight;
}

#endif
