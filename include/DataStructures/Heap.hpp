#include <vector>
#include <stdexcept>
#include <algorithm>

template <typename T>
class MinHeap {
private:
    std::vector<T> elements;

    void heapifyUp(int index) {
        while (index > 0 && elements[index] < elements[(index - 1) / 2]) {
            std::swap(elements[index], elements[(index - 1) / 2]);
            index = (index - 1) / 2;
        }
    }

    void heapifyDown(int index) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < elements.size() && elements[left] < elements[smallest]) smallest = left;
        if (right < elements.size() && elements[right] < elements[smallest]) smallest = right;

        if (smallest != index) {
            std::swap(elements[index], elements[smallest]);
            heapifyDown(smallest);
        }
    }

public:
    void insert(T val) {
        elements.push_back(val);
        heapifyUp(elements.size() - 1);
    }

    T extractMin() {
        if (elements.empty()) throw std::out_of_range("Heap is empty");
        T root = elements[0];
        elements[0] = elements.back();
        elements.pop_back();
        heapifyDown(0);
        return root;
    }

    bool isEmpty() const { return elements.empty(); }
};