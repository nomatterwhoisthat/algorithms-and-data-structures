#ifndef GAME_STACK
#define GAME_STACK
#include <iostream>
template <typename T>
class Stack {
private:
    T* arr_;
    int size_;
    int capacity_;
public:
    Stack(int capacity);
    Stack(const Stack& other);
    Stack(Stack&& other) noexcept;
    ~Stack();

    Stack& operator=(const Stack& other);
    Stack& operator=(Stack&& other) noexcept;

    void push(const T& el);
    T pop();
    T top() const;
    int size() const;
  //  void print() const;
};

template <typename T>
Stack<T>::Stack(int capacity) :size_(0), capacity_(capacity) {
    arr_ = new T[capacity];
}

template <typename T>
Stack<T>::Stack(const Stack& other) {
    size_ = other.size_;
    capacity_ = other.capacity_;
    arr_ = new T[capacity_];
    for (int i = 0; i < size_; ++i) {
        arr_[i] = arr_[i].other;
    }
}

template<typename T>
Stack<T>& Stack<T>::operator=(const Stack& other) {
    if (this != &other) {
        delete[] arr_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        arr_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            arr_[i] = other.arr_[i];
        }
    }
    return *this;
}



template<typename T>
Stack<T>::Stack(Stack&& other) noexcept {
    size_ = other.size_;
    capacity_ = other.capacity_;
    arr_ = other.arr_;
    other.arr_ = nullptr;
}


template<typename T>
Stack<T>& Stack<T>::operator=(Stack&& other) noexcept {
    if (this != &other) {
        delete[] arr_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        arr_ = other.arr_;
        other.arr_ = nullptr;
    }
    return *this;
}

template<typename T>
Stack<T>::~Stack() {
    delete[] arr_;
}


template<typename T>
void Stack<T>::push(const T& el) {
    arr_[size_++] = el;
}

template<typename T>
T Stack<T>::pop() {
    return arr_[--size_];
}

template<typename T>
T Stack<T>::top() const {
    return arr_[size_ - 1];
}

template<typename T>
int Stack<T>::size() const {
    return size_;
}
//
//template<typename T>
//void Stack<T>::print() const {
//    for (int i = 0; i < size_; ++i) {
//        std::cout <<"stack:"<< arr_[i] << ' ';
//    }
//    std::cout << '\n';
//}
#endif
