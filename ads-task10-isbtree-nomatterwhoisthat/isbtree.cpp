#include <fstream>
#include <iostream>
#include "isbtree.h"
#include <climits>

void parse(std::ifstream& in, BTreeNode** nodes, int N, int t, int min, int max, int root, bool* is_correct) {
    char ch;
    std::string word;
    int min_keys = 2 * t - 1;
    int max_keys = 2 * t;

    for (int i = 0; i < N; i++) {
        nodes[i] = new BTreeNode();
        nodes[i]->degree = t;
        in >> word;
        switch (word[0]) {
        case 'l':
            nodes[i]->is_leaf = true;
            in >> ch;
            in >> ch;
            in >> nodes[i]->ind;
            in >> ch;
            in >> nodes[i]->key_num;
            in >> ch;

            nodes[i]->keys = new int[min_keys];
            nodes[i]->arr_ = new BTreeNode* [max_keys];

            for (int j = 0; j < nodes[i]->key_num; j++) {
                if (nodes[i]->keys != nullptr) {
                    in >> nodes[i]->keys[j];
                    if (nodes[i]->keys[j] < min) {
                        min = nodes[i]->keys[j];
                    }
                    else if (nodes[i]->keys[j] > max) {
                        max = nodes[i]->keys[j];
                    }
                }
            }
            break;
        case 'b':
            nodes[i]->is_leaf = false;
            in >> ch;
            in >> ch;
            in >> nodes[i]->ind;
            in >> ch;
            in >> nodes[i]->key_num;
            in >> ch;

            nodes[i]->keys = new int[min_keys];
            nodes[i]->arr_ = new BTreeNode* [max_keys];

            for (int j = 0; j < nodes[i]->key_num; j++) {
                in >> nodes[i]->keys[j];
                if (nodes[i]->keys[j] < min) {
                    min = nodes[i]->keys[j];
                }
                else if (nodes[i]->keys[j] > max) {
                    max = nodes[i]->keys[j];
                }
            }

            in >> ch;
            in >> ch;
            in >> nodes[i]->children_num;
            in >> ch;

            nodes[i]->child_ind = new int[max_keys];
            for (int j = 0; j < nodes[i]->children_num; j++) {
                in >> nodes[i]->child_ind[j];
            }
            break;
        default:
            break;
        }

        if (nodes[i]->ind == root) {
            if (nodes[i]->key_num > min_keys || (nodes[i]->key_num < 1 && N > 1) || (!nodes[i]->is_leaf && (nodes[i]->children_num > max_keys || nodes[i]->children_num < 2))) {
                *is_correct = true;
                std::cout << "no";
                return;
            }
        }
        else {
            if (nodes[i]->key_num < t - 1 || nodes[i]->key_num > min_keys || (!nodes[i]->is_leaf && nodes[i]->key_num != nodes[i]->children_num - 1)) {
                *is_correct = true;
                std::cout << "no";
                return;
            }
        }

        in >> ch;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Error: Not enough arguments!\n";
        return -1;
    }
    std::ifstream in(argv[1]);
    if (!in.is_open()) {
        std::cout << "Error: Unable to open file.\n";
        return -2;
    }

    int N;
    int t;
    int root;
    in >> N;
    in >> t;
    in >> root;
    BTreeNode** nodes = new BTreeNode* [N];
    int max = INT_MAX;
    int min = INT_MIN;
    bool is_correct = false;
    parse(in, nodes, N, t, min, max, root, &is_correct);
    if (!is_correct) {
        BTreeNode::quick_sort(nodes, 0, N - 1);
        if (BTreeNode::is_validTree(nodes[BTreeNode::binary_search(nodes, N, root)], nodes, N, min, max, 1)) {
            std::cout << "yes";
        }
        else {
            std::cout << "no";
        }
    }

    for (int i = 0; i < N; i++) {
        delete nodes[i];
    }
    delete[] nodes;
    in.close();
    return 0;
}
