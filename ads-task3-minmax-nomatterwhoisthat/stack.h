#ifndef STACK_H
#define STACK_H
#include <iostream>

template <typename T>
struct Node {
	T val_;
	Node* next_;
};

template <typename T>
class Stack {
private:
	Node<T>* head_;
public:
	Stack();
	~Stack();
	void push(const T& val);
	T pop();
	T top()const;
	bool isEmpty()const;
};

template <typename T>
Stack<T>::Stack(){
	head_ = nullptr;
}
template <typename T>
Stack<T>::~Stack() {
	Node<T>* cur = head_;
	while (cur != nullptr) {
		Node<T>* next = cur->next_;
		delete cur;
		cur = next;
	}
	head_ = nullptr;
}

template <typename T>
void Stack<T>::push(const T& val) {
	Node<T>* new_node = new Node<T>{ val,nullptr };
	if (head_ != nullptr) {
		new_node->next_ = head_;
		head_ = new_node;
	}
	else if (head_ == nullptr) {
		head_ = new_node;
	}
}

template <typename T>
T Stack<T>::pop() {
	if (head_ != nullptr) {
		T tmp = head_->val_;
		Node<T>* next = head_->next_;
		delete head_;
		head_ = next;
		return tmp;
	}
	return T();
}

template <typename T>
T Stack<T>::top()const {
	if (head_ != nullptr) {
		T tmp = head_->val_;
		return tmp;
	}
	return T();
}

template <typename T>
bool Stack<T>::isEmpty()const {
	return (head_ == nullptr);
}
#endif
