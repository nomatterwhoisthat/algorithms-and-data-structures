#include <iostream>
#include <fstream>


void heapify(int arr[], int n, int i) {
    int largest = i; // Initialize largest as root
    int l = 2 * i + 1; // left = 2*i + 1
    int r = 2 * i + 2; // right = 2*i + 2

    while (l < n) {
        // If left child is larger than root
        if (arr[l] > arr[largest]) {
            largest = l;
        }

        // If right child is larger than largest so far
        if (r < n && arr[r] > arr[largest]) {
            largest = r;
        }

        // If largest is not root
        if (largest != i) {
            int tmp = arr[i];
            arr[i] = arr[largest];
            arr[largest] = tmp;
            // Update i and move to the next level
            i = largest;
            l = 2 * i + 1;
            r = 2 * i + 2;
        }
        else {
            break; // No need to continue
        }
    }
}

void buildHeap(int arr[], int n) {
    // Index of last non-leaf node
    int startIdx = (n / 2) - 1;

    // Perform reverse level order traversal
    // and heapify all the internal nodes
    for (int i = startIdx; i >= 0; i--) {
        heapify(arr, n, i);
    }
}

void heapSort(int arr[], int n) {
    //buildHeap(arr, n);

    // One by one extract an element from heap
    for (int i = n - 1; i > 0; i--) {
        // Move current root to end
        int tmp = arr[0];
        arr[0] = arr[i];
        arr[i] = tmp;
        //std::swap(arr[0], arr[i]);

        // call max heapify on the reduced heap
        heapify(arr, i, 0);
    }
}

int main(int argc, char* argv[]) {
    std::ifstream in(argv[1]);
    if (!in.is_open()) {
        std::cerr << "File can not be opened!\n";
        return -1;
    }

    std::ofstream out(argv[2]);
    if (!out.is_open()) {
        std::cerr << "File can not be opened!\n";
        return -2;
    }

    int n, k1, k2;
    in >> n >> k1 >> k2;
    int A, B, C, x1, x2;
    in >> A >> B >> C >> x1 >> x2;

    int* arr = new int[k2];

    arr[0] = x1;
    arr[1] = x2;
    for (int i = 2; i < k2; ++i) {
        arr[i] = A * arr[i - 2] + B * arr[i - 1] + C;
    }

    int b1 = arr[k2 - 2];
    int b2 = arr[k2 - 1];
    int b3;

    buildHeap(arr, k2);

    for (int i = 0; i < n - k2; ++i) {
        b3 = A * b1 + B * b2 + C;
        if (b3 < arr[0]) {
            arr[0] = b3;
            heapify(arr, k2, 0);
        }
        b1 = b2;
        b2 = b3;
    }
   
    heapSort(arr, k2);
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
