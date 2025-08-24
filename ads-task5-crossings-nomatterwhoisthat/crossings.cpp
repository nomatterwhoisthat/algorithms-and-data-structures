#include <iostream>
#include <fstream>

class Segment {
    int start_;
    int end_;
public:
    Segment() : start_(0), end_(0) {}
    Segment(int start, int end) : start_(start), end_(end) {}

    friend bool operator<(const Segment& s1, const Segment& s2) {
        return s1.end_ < s2.end_;
    }

    int getStart() const {
        return start_;
    }

    int getEnd() const {
        return end_;
    }
};
//void printSegments(const Segment* arr, int size) {
//    for (int i = 0; i < size; ++i) {
//        std::cout << "(" << arr[i].getStart() << ", " << arr[i].getEnd() << ") ";
//    }
//    std::cout << std::endl;
//}
long long Merge_by_Start(Segment* arr, Segment* tmp, int left, int mid, int right) {
    long long inv_count = 0;

    int i = left; 
    int j = mid;  
    int k = left;

    while ((i <= mid - 1) && (j <= right)) {
        if (arr[i].getStart() < arr[j].getStart()) {
            tmp[k++] = arr[i++];
        }
        else {
            tmp[k++] = arr[j++];
            inv_count += (mid - i);
        }
    }

    while (i <= mid - 1)
        tmp[k++] = arr[i++];

    while (j <= right)
        tmp[k++] = arr[j++];

    for (i = left; i <= right; i++)
        arr[i] = tmp[i];
  /*  std::cout << "Sorted subarray by start: ";
    printSegments(arr + left, right - left + 1);*/
    return inv_count;
}


void MergeSort(Segment* arr, Segment* tmp, int left, int right) {
    if (right > left) {
        int mid = (right + left) / 2;

        MergeSort(arr, tmp, left, mid);
        MergeSort(arr, tmp, mid + 1, right);

        Merge_by_Start(arr, tmp, left, mid + 1, right);
    }
}

long long Merge_by_End(Segment* arr, Segment* tmp, int left, int mid, int right) {
    long long inv_count = 0;

    int i = left;
    int j = mid;  
    int k = left;

    while ((i <= mid - 1) && (j <= right)) {
        if (arr[i].getEnd() < arr[j].getEnd()) {
            tmp[k++] = arr[i++];
        }
        else {
            tmp[k++] = arr[j++];
            inv_count += (mid - i);
        }
    }

    while (i <= mid - 1)
        tmp[k++] = arr[i++];

    while (j <= right)
        tmp[k++] = arr[j++];

    for (i = left; i <= right; i++)
        arr[i] = tmp[i];
    /*std::cout << "Sorted subarray by end: ";
    printSegments(arr + left, right - left + 1);
    std::cout << "inv_count: "<<inv_count<<'\n';*/

    return inv_count;
}

long long count_crossings(Segment* arr, Segment* tmp, int left, int right) {
    long long inv_count = 0;
    if (right > left) {
        int mid = (right + left) / 2;

        inv_count = count_crossings(arr, tmp, left, mid);
        inv_count += count_crossings(arr, tmp, mid + 1, right);

        inv_count += Merge_by_End(arr, tmp, left, mid + 1, right);
    }
    /*std::cout << "Subarray after merging by end: ";
    printSegments(arr + left, right - left + 1);*/
    return inv_count;
}

long long MergeSortRecursive(Segment* arr, int n) {
    Segment* tmp = new Segment[n];
    MergeSort(arr, tmp, 0, n - 1);
    long long inv_count = count_crossings(arr, tmp, 0, n - 1);
    delete[] tmp;
    return inv_count;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return 1;
    }
    std::ifstream inFile(argv[1]);
    if (!inFile.is_open()) {
        std::cout << "File: " << argv[1] << " could not be open" << '\n';
        return 2;
    }

    int n;
    int x;
    int y;
    inFile >> n;
    Segment* segment = new Segment[n];
    for (int i = 0; i < n; ++i) {
        inFile >> x >> y;
        segment[i] = Segment{x, y};
    }

    std::cout << MergeSortRecursive(segment, n) << '\n';

    inFile.close();
    delete[] segment;
    return 0;
}
