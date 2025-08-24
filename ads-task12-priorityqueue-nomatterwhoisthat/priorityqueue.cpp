#include <iostream>
#include <fstream>
#include <cstring>
#include "heap.h"

void parsing(const char* in, int len, char* operation, int& operation_size, char* x, int& x_size, char* y, int& y_size) {
    int i = 0;
    while (in[i] != ' ' && in[i] != '\0') {
        operation[i] = in[i];
        i++;
    }
    operation[i] = '\0';
    operation_size = i;

    if (in[i] == '\0') {
        x_size = 0;
        y_size = 0;
        return;
    }
    i++;

    if (std::strncmp(operation, "push", operation_size) == 0) {
        int j = 0;
        while (in[i] != '\0') {
            x[j++] = in[i++];
        }
        x[j] = '\0';
        x_size = j;
        y_size = 0;
    }
    else if (std::strncmp(operation, "extract-min", operation_size) == 0) {
        x_size = 0;
        y_size = 0;
    }
    else if (std::strncmp(operation, "decrease-key", operation_size) == 0) {
        int j = 0;
        while (in[i] != ' ') {
            x[j++] = in[i++];
        }
        x[j] = '\0';
        x_size = j;
        i++; 

        int k = 0;
        while (in[i] != '\0') {
            y[k++] = in[i++];
        }
        y[k] = '\0';
        y_size = k;
    }
    else {
        std::cout << "Error with parsing first work\n";
        exit(1);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Not enough files\n";
        return -1;
    }

    std::ifstream in(argv[1]);
    if (!in.is_open()) {
        std::cout << "Something wrong with input file.\n";
        return -1;
    }

    std::ofstream out(argv[2]);
    if (!out.is_open()) {
        std::cout << "Something wtong with output file.\n";
        return -1;
    }
    int count_strings = 0;
    HashTable ht(1000000);
    Heap h;
    while (true) {
        char input[256] = { 0 };
        in.getline(input, 256);
        if (input[0] == '\0') {
            break;
        }

        char operation[20] = { 0 };
        int operation_size = 0;
        char x[256] = { 0 };
        int x_size = 0;
        char y[256] = { 0 };
        int y_size = 0;

        parsing(input, 256, operation, operation_size, x, x_size, y, y_size);

        if (std::strncmp(operation, "push", operation_size) == 0) {
            int val = atoi(x);
            ht.insert(count_strings, val);
           // std::cout << "count_strings: " << count_strings << "ht_val: " << ht[count_strings] << '\n';
            h.push(val);
        }
        else if (std::strncmp(operation, "extract-min", operation_size) == 0) {
            h.pop(out);
        }
        else if (std::strncmp(operation, "decrease-key", operation_size) == 0) {
            int x_val = atoi(x);
            int y_val = atoi(y);
            int ht_val = ht[x_val - 1];
            h.decrease_key(ht_val, y_val);
        }
        else {
            std::cout << "ERROR: parse line\n";
            exit(1);
        }
        ++count_strings;
    }

    in.close();
    out.close();

    return 0;
}
