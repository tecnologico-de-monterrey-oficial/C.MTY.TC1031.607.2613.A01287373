#ifndef MinHeap_h
#define MinHeap_h

#include <iostream>
#include <vector>
using namespace std;

template <typename T>
class MinHeap {
private:
    vector<T> heap;

public:
    MinHeap() {}
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
};

template <typename T>
void MinHeap<T>::push(T data) {
    heap.push_back(data);
    int index = heap.size() - 1;
    int father = (index - 1) / 2;

    // Comparo con el padre
    while (index > 0) {
        if (heap[index] < heap[father]) {
            T aux = heap[index];
            heap[index] = heap[father];
            heap[father] = aux;

            index = father;
            father = (index - 1) / 2;
        } else {
            return;
        }
    }
}

template <typename T>
T MinHeap<T>::pop() {
    T data = heap[0];

    heap[0] = heap.back();
    heap.pop_back();

    int index = 0;

    // Bajo el elemento
    while (index * 2 + 1 < size()) {
        int first = index * 2 + 1;
        int second = index * 2 + 2;
        int child = first;

        if (second < size() && heap[second] < heap[first]) {
            child = second;
        }

        if (heap[child] < heap[index]) {
            T aux = heap[index];
            heap[index] = heap[child];
            heap[child] = aux;

            index = child;
        } else {
            break;
        }
    }

    return data;
}

template <typename T>
T MinHeap<T>::top() {
    return heap[0];
}

template <typename T>
bool MinHeap<T>::empty() {
    return heap.empty();
}

template <typename T>
int MinHeap<T>::size() {
    return heap.size();
}

template <typename T>
void MinHeap<T>::print() {
    for (int i = 0; i < size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

#endif