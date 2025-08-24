#ifndef HEAP
#define HEAP
#include <iostream>
#include <fstream>
class HashTable {
private:
    struct Bucket {
        int key;
        int value;
        Bucket* next;
    };
    Bucket** buckets;
    int size;
    int capacity;
    int dummy;
    int h1(int k) const { return (k < 0 ? -k : k) % capacity; }

    int h2(int k) const { return 1 + ((k < 0 ? -k : k) % (capacity - 1)); }

    bool is_prime(int number) const {
        if (number <= 1) return false;
        for (int i = 2; i * i <= number; i++) {
            if (number % i == 0) return false;
        }
        return true;
    }

    int find_prime_num(int n) const {
        int current = n + 1;
        while (!is_prime(current)) current++;
        return current;
    }
public:
    HashTable();
    HashTable(int capacity);
    ~HashTable();

    bool find(int key) const;
    void insert(int key, int value);
    int& operator[](int key);
    int operator[](int key) const;
};

HashTable::HashTable() : size(0), capacity(256), dummy(0) {
    buckets = new Bucket* [capacity] {nullptr};
}

HashTable::HashTable(int capacity) : size(0), capacity(capacity), dummy(0) {
    buckets = new Bucket* [capacity] {nullptr};
}

bool HashTable::find(int key) const {
    int pos;
    for (int i = 0; i < capacity; ++i) {
        pos = (h1(key) + i * h2(key)) % capacity;
        if (buckets[pos] == nullptr) {
            return false;
        }
        else if (buckets[pos]->key == key) {
            return true;
        }
    }
    return false;
}

void HashTable::insert(int key, int value) {
    if (!find(key)) {
        int pos;
        for (int i = 0; i < capacity; ++i) {
            pos = (h1(key) + i * h2(key)) % capacity;
            if (buckets[pos] == nullptr) {
                buckets[pos] = new Bucket{ key, value, nullptr };
                ++size;
                return;
            }
        }
    }
}

int HashTable::operator[](int key) const {
    int pos;
    for (int i = 0; i < capacity; ++i) {
        pos = (h1(key) + i * h2(key)) % capacity;
        if (buckets[pos] == nullptr) {
            return 0;
        }
        else if (buckets[pos]->key == key) {
            return buckets[pos]->value;
        }
    }
    return 0;
}

int& HashTable::operator[](int key) {
    int pos;
    for (int i = 0; i < capacity; ++i) {
        pos = (h1(key) + i * h2(key)) % capacity;
        if (buckets[pos] == nullptr) {
            return dummy;
        }
        else if (buckets[pos]->key == key) {
            return buckets[pos]->value;
        }
    }
    return dummy;
}


HashTable::~HashTable() {
    for (int i = 0; i < capacity; ++i) {
        if (buckets[i] != nullptr) {
            Bucket* tmp = buckets[i];
            Bucket* next;
            while (tmp != nullptr) {
                next = tmp->next;
                delete tmp;
                tmp = next;
            }
        }
    }
    delete[] buckets;
}

class Heap {
private:
    int* arr_;
    HashTable indexes;
    bool is_less_;
    int size_;
    int capacity_;

    void up(int ind);
    void down(int ind, int n);
public:
    Heap();
    Heap(bool cmp, int* elems, int size);
    ~Heap();
    void push(int elem);
    void pop(std::ofstream& out);
    void decrease_key(int key, int new_value);
    void print() const;
};

Heap::Heap() : indexes(100000), is_less_(true), size_(0), capacity_(256) {
    arr_ = new int[capacity_];
}

Heap::Heap(bool cmp, int* elems, int size) : arr_(elems), indexes(100000), is_less_(cmp), size_(size), capacity_(size) {
    for (int i = 0; i < size_; ++i) {
        indexes.insert(arr_[i], i);
    }
    int n = size_ / 2 - 1;
    for (int i = n; i >= 0; --i) {
        down(i, size_);
    }
}

Heap::~Heap() {
    delete[] arr_;
}


void Heap::down(int ind, int n) {
    while (ind * 2 + 1 < n) {
        int child = ind * 2 + 1;
        bool less = is_less_ ? arr_[child + 1] < arr_[child] : !(arr_[child] < arr_[child + 1]);
        if (child + 1 < n && less) {
            child = child + 1;
        }
        less = is_less_ ? arr_[child] < arr_[ind] : !(arr_[ind] < arr_[child]);
        if (!less) {
            break;
        }
        indexes[arr_[ind]] = child;
        indexes[arr_[child]] = ind;
        std::swap(arr_[ind], arr_[child]);
        ind = child;
    }
}

void Heap::up(int ind) {
    while (ind > 0) {
        int parent = (ind - 1) / 2;
        bool less = is_less_ ? arr_[ind] < arr_[parent] : !(arr_[parent] < arr_[ind]);
    
        if (!less) {
            break;
        }
        indexes[arr_[ind]] = parent;
        indexes[arr_[parent]] = ind;
        std::swap(arr_[ind], arr_[parent]);
        ind = parent;
    }
}

void Heap::pop(std::ofstream& out) {
    if (size_ != 0) {
        int n = size_ - 1;
        indexes[arr_[0]] = n;
        indexes[arr_[n]] = 0;
        std::swap(arr_[0], arr_[n]);
        down(0, n);
        out << arr_[n] << '\n';
        --size_;
    }
    else {
        out << "*\n";
    }
}

void Heap::push(int elem) {
    if (size_ >= capacity_) {
        int new_capacity = capacity_ * 2;
        int* new_arr = new int[new_capacity];
        if (arr_ != nullptr) {
            for (int i = 0; i < size_; ++i) {
                new_arr[i] = arr_[i];
            }
            delete[] arr_;
        }
        arr_ = new_arr;
        capacity_ = new_capacity;
    }

    arr_[size_] = elem;
    indexes.insert(elem, size_);
    up(size_);
    size_++;
}

void Heap::decrease_key(int key, int new_value) {
    int index = indexes[key];
    arr_[indexes[key]] = new_value;
    up(indexes[key]);
}

void Heap::print() const {
    std::cout << "Heap: ";
    for (int i = 0; i < size_; ++i) {
        std::cout << arr_[i] << ' ';
    }
    std::cout << "\n";
}
#endif
