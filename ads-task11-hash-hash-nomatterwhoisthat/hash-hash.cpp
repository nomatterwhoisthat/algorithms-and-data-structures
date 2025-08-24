#include <iostream>
#include <fstream>


class HashTable {
private:
    struct Bucket {
        int data;
        bool is_occupied;

        Bucket() : data(0), is_occupied(false) {}
    };

    Bucket* buckets;
    int size;
    int capacity;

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
    HashTable(int size) : size(0), capacity(find_prime_num(size)) {
        buckets = new Bucket[capacity];
    }

    ~HashTable() { delete[] buckets; }

    bool insert(int n) {
        int pos;
        for (int i = 0; i < capacity; ++i) {
            pos = (h1(n) + i * h2(n)) % capacity;
            if (!buckets[pos].is_occupied) {
                buckets[pos].data = n;
                buckets[pos].is_occupied = true;
                size++;
                return true;
            }
        }
        return false;
    }

    bool search(int n) const {
        int i = 0;
        int pos = (h1(n) + i * h2(n)) % capacity;
        while (buckets[pos].is_occupied && i < capacity) {
            if (buckets[pos].data == n) {
                return true;
            }
            i++;
            pos = (h1(n) + i * h2(n)) % capacity;
        }
        return false;
    }

    bool remove(int n) {
        int pos = h1(n);
        for (int i = 0; i < capacity; ++i) {
            if (buckets[pos].is_occupied && buckets[pos].data == n) {
                buckets[pos].is_occupied = false;
                size--;
                return true;
            }
            pos = (h1(n) + i * h2(n)) % capacity;
        }
        return false;
    }
};

int main(int argc, char* argv[]) {
    int n;
    std::ifstream in(argv[1]);

    in >> n;
    std::ofstream out(argv[2]);
    HashTable hashTable(n);

    for (int i = 0; i < n; ++i) {
        char op;
        int x;
        in >> op >> x;

        if (op == '+') {
            hashTable.insert(x);
        }
        else if (op == '-') {
            hashTable.remove(x);
        }
        else if (op == '?') {
            out << (hashTable.search(x) ? "true" : "false") << '\n';
        }
    }

    return 0;
}
