#ifndef PRIORITYQUEUE_HPP
#define PRIORITYQUEUE_HPP

#include "Heap.hpp"

template <typename T>
class PriorityQueue {
private:
    MinHeap<T> heap;
public:
    void push(T element) { heap.insert(element); }
    T pop() { return heap.extractMin(); }
    bool empty() const { return heap.isEmpty(); }
};

#endif