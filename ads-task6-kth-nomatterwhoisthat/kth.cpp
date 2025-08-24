#include <iostream>
#include <fstream>
int partition(int* arr, int l, int r) {
    int pivot = arr[ l +(r - l) / 2];
    while (true) {

        while (arr[r] > pivot) {
            --r;
        }
        while (arr[l] < pivot) {
            ++l;
        }
        
        if (l < r) {
            int tmp = arr[l];
            arr[l] = arr[r];
            arr[r] = tmp;
            --r;
            ++l;
        }
        else {
            return r;
        }
    }
    return r;
}


void quickSelect(int* arr, int l, int r, int k1, int k2) {
    if (l < r) {
        int pivot_ind = partition(arr, l, r);
        if (pivot_ind >= k2) {
            quickSelect(arr, l, pivot_ind, k1, k2);
        }
        else if (pivot_ind < k1) {
            quickSelect(arr, pivot_ind + 1, r, k1, k2);
        }
        else {
            quickSelect(arr, l, pivot_ind, k1, k2);
            quickSelect(arr, pivot_ind + 1, r, k1, k2);
        }
    }
}

int main(int argc, char* argv[]) {

    std::ifstream in(argv[1]);

    if (!in.is_open()) {
        std::cout << "File " << argv[1] << " cannot be opened\n";
        return -2;
    }

    int n, k1, k2;
    in >> n >> k1 >> k2;
    int A, B, C, x1, x2;
    in >> A >> B >> C >> x1 >> x2;
    int* arr = new int[n];
    arr[0] = x1;
    arr[1] = x2;

    for (int i = 2; i < n; ++i) {
        arr[i] = A * arr[i - 2] + B * arr[i - 1] + C;
    }

    std::ofstream out(argv[2]);

    quickSelect(arr, 0, n - 1, k1 - 1, k2 - 1);
    for (int i = k1 - 1; i < k2; ++i) {
        if (i != k2 - 1) {
            out << arr[i] << ' ';
        }
        else {
            out << arr[i];
        }
    }

    delete[] arr;
    in.close();
    out.close();
    return 0;
}
