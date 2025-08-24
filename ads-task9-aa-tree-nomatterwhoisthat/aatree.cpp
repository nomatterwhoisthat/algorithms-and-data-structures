#include <fstream>
#include "aatree.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Not enough arguments.\n";
        return -1;
    }
    std::ifstream in(argv[1]);
    if (!in.is_open()) {
        std::cerr << "Something wrong with the input file.\n";
        return -2;
    }

    std::ofstream out(argv[2]);
    if (!out.is_open()) {
        std::cerr << "Something wrong with the output file.\n";
        return -3;
    }
    int command_num;
    in >> command_num;
    AATree tree;
    char command;
    int n;
    for (int i = 0; i < command_num; ++i) {
        in >> command;
        in >> n;
        switch (command) {
        case '+':
            out << tree.insert(n) << '\n';
            break;
        case '-':
            out << tree.remove(n) << '\n';
            break;
        case '?':
            out << (tree.search(n) ? "true" : "false") << '\n';
            break;
        default:
            return 0;
        }
    }
    in.close();
    out.close();
}
