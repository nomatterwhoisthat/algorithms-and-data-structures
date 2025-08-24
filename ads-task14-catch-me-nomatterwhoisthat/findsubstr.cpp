#include <fstream>
#include <iostream>
#include <cstring>
//#include <chrono>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Not enough arguments!" << '\n';
        return 1;
    }

    const char* substring = argv[1];
    const char* filename = argv[2];
    int size_sub = static_cast<int>(strlen(substring));

 //   auto start = std::chrono::high_resolution_clock::now();

    int* pi = new int[size_sub];
    pi[0] = 0;
    int i = 1;
    int j = 0;
    while (i < size_sub) {
        if (substring[i] == substring[j]) {
            pi[i] = j + 1;
            ++i;
            ++j;
        }
        else if (j > 0) {
            j = pi[j - 1];
        }
        else {
            pi[i] = 0;
            ++i;
        }
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file." << '\n';
        delete[] pi;
        return 1;
    }

    const int MAX_LENGTH = 300000 + 1024;
    char buffer[MAX_LENGTH];

    int totalCount = 0;
    bool out = false;
    int size = 0;

    while (!out) {
        if (!file.read(buffer, 300000)) {
            out = true;
        }
        size = file.gcount();
        file.getline(buffer + 300000, 1024);
        size += file.gcount();
        if (size > 0) {
            int i = 0, j = 0;
            while (i < size) {
                if (buffer[i] == substring[j]) {
                    ++i;
                    ++j;
                    if (j == size_sub) {
                        ++totalCount;
                        j = pi[j - 1];
                    }
                }
                else if (j > 0) {
                    j = pi[j - 1];
                }
                else {
                    ++i;
                }
            }
        }
    }

    file.close();
    delete[] pi;

    
   // auto end = std::chrono::high_resolution_clock::now();
   // std::chrono::duration<double> duration = end - start;

    std::cout << totalCount << '\n';
    //std::cout << "Execution Time: " << duration.count() << " seconds\n";

    return 0;
}
