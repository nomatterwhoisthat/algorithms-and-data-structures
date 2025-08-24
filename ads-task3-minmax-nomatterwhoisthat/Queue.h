#ifndef QUEUE_H
#define QUEUE_H

#include "stack.h"

template<typename T>
class Queue {
private:
    struct QueueNode {
        T val_;
        T max_;
        T min_;
    };
    Stack<QueueNode> enqueue_stack;
    Stack<QueueNode> dequeue_stack;
public:
    Queue() {}
    ~Queue() {}

    void enqueue(const T& value);
    void dequeue();
    T get_max_diff() const;
};

template<typename T>
void Queue<T>::enqueue(const T& value) {
    QueueNode new_node = QueueNode{ value,value,value };
    if (!enqueue_stack.isEmpty()) {
        QueueNode top = enqueue_stack.top();
        if (new_node.val_ < top.min_) {
            new_node.max_ = top.max_;
        }
        else if (new_node.val_ > top.max_) {
            new_node.min_ = top.min_;
        }
        else {
            new_node.max_ = top.max_;
            new_node.min_ = top.min_;
        }
        enqueue_stack.push(new_node);
    }
    else if (enqueue_stack.isEmpty()) {
        enqueue_stack.push(new_node);
    }
}

template<typename T>
void Queue<T>::dequeue() {
    if (dequeue_stack.isEmpty()) {
        while (!enqueue_stack.isEmpty()) {
            QueueNode new_node = enqueue_stack.pop();
            if (!dequeue_stack.isEmpty()) {
                QueueNode top = dequeue_stack.top();
                if (new_node.val_ < top.min_) {
                    new_node.max_ = top.max_;
                    new_node.min_ = new_node.val_;
                }
                else if (new_node.val_ > top.max_) {
                    new_node.min_ = top.min_;
                    new_node.max_ = new_node.val_;
                }
                else {
                    new_node.max_ = top.max_;
                    new_node.min_ = top.min_;
                }
                dequeue_stack.push(new_node);
            }
            else if (dequeue_stack.isEmpty()) {
                new_node.max_ = new_node.val_;
                new_node.min_ = new_node.val_;
                dequeue_stack.push(new_node);
            }
        }
    }
    dequeue_stack.pop();
}
template <typename T>
T Queue<T>::get_max_diff() const {
    if (enqueue_stack.isEmpty() && dequeue_stack.isEmpty()) {
        return 0;
    }
    else if (enqueue_stack.isEmpty()) {
        QueueNode dequeue_top = dequeue_stack.top();
        return dequeue_top.max_ - dequeue_top.min_;
    }
    else if (dequeue_stack.isEmpty()) {
        QueueNode enqueue_top = enqueue_stack.top();
        return enqueue_top.max_ - enqueue_top.min_;
    }
    else {
        QueueNode enqueue_top = enqueue_stack.top();
        QueueNode dequeue_top = dequeue_stack.top();
        T enqueue_diff = enqueue_top.max_ - enqueue_top.min_;
        T dequeue_diff = dequeue_top.max_ - dequeue_top.min_;
        return std::max(enqueue_diff, dequeue_diff);
    }
}

#endif 
