#ifndef RING_BUFFER
#define RING_BUFFER

template <typename T>
class Ring {
private:
	T* arr_;
	int beg_;
	int end_;
	int size_;
	int count_el_;
public:
	Ring(int size);
	Ring(const Ring& other);
	Ring& operator=(const Ring& other);
	Ring(Ring&& other)noexcept;
	Ring& operator=(Ring&& other)noexcept;
	~Ring();

	bool isEmpty()const;
	void push(const T& n);
    T pop();
   // void print() const;
};

template<typename T>
Ring<T>::Ring(int size) : beg_(0), end_(0), size_(size), count_el_(0) {
    arr_ = new T[size];
}

template <typename T>
Ring<T>::Ring(const Ring& other) {
    beg_ = other.beg_;
    end_ = other.end_;
    size_ = other.size_;
    count_el_ = other.count_el_;
    arr_ = new T[size_];
    for (int i = 0; i < size_; ++i) {
        arr_[i] = other.arr_[i];
    }
}

template <typename T>
Ring<T>& Ring<T> :: operator=(const Ring& other) {
    if (this != &other) {
        delete[] arr_;
        beg_ = other.beg_;
        end_ = other.end_;
        size_ = other.size_;
        count_el_ = other.count_el_;
        arr_ = new T[size_];
        for (int i = 0; i < size_; ++i) {
            arr_[i] = other.arr_[i];
        }
    }
    return *this;
}

template <typename T>
Ring<T>::Ring(Ring&& other)noexcept {
    arr_ = other.arr_;
    beg_ = other.beg_;
    end_ = other.end_;
    size_ = other.size_;
    count_el_ = other.count_el_;
    other.arr_ = nullptr;
}

template <typename T>
Ring<T>& Ring<T>::operator=(Ring&& other)noexcept {
    if (this != &other) {
        delete[] arr_;
        beg_ = other.beg_;
        end_ = other.end_;
        size_ = other.size_;
        count_el_ = other.count_e_;
        arr_ = other.arr_;
        other.arr_ = nullptr;
    }
    return *this;
}


template<typename T>
Ring<T>::~Ring() {
    delete[] arr_;
}

template<typename T>
bool Ring<T>::isEmpty()const {
    return (count_el_ == 0);
}

template<typename T>
void Ring<T>::push(const T& n) {
    arr_[end_] = n;
    end_ = (end_ + 1) % size_;
    ++count_el_;
}

template<typename T>
T Ring<T>::pop() {
    T first = arr_[beg_];
    beg_ = (beg_ + 1) % size_;
    --count_el_;
    return first;
}
//
//template<typename T>
//void Ring<T>::print() const {
//    int tmp_beg = beg_;
//    int tmp_end = end_;
//    if (tmp_beg == tmp_end && count_el_ != 0) {
//        std::cout << arr_[tmp_beg] << ' ';
//        tmp_beg = (tmp_beg + 1) % size_;
//    }
//    std::cout << "buff:";
//    while (tmp_beg != tmp_end) {
//        std::cout << arr_[tmp_beg] << ' ';
//        tmp_beg = (tmp_beg + 1) % size_;
//    }
//    std::cout << '\n';
//}

#endif
