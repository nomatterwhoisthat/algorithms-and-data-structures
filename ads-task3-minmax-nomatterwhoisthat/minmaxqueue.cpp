#include <iostream>
#include <fstream>
#include "Queue.h"

int main(int argc, char* argv[]) {
    std::ifstream input(argv[1]);
    if (!input.is_open()) {
        std::cerr << "Error: Unable to open input file\n";
        return 1;
    }

    std::ofstream output(argv[2]);
    if (!output.is_open()) {
        std::cerr << "Error: Unable to open output file\n";
        return 1;
    }

    int N;
    input >> N;

    Queue<int> queue;
    for (int i = 0; i < N; ++i) {
        char command;
        input >> command;
        if (command == '+') {
            int X;
            input >> X;
            queue.enqueue(X);
        }
        else if (command == '-') {
            queue.dequeue();
        }
        else if (command == '?') {
            output << queue.get_max_diff() << '\n';
        }
    }

    return 0;
}
