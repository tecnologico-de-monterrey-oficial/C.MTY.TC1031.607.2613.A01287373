
//Carolina Vildósola Guzmán A01287373

#ifndef Heap_h
#define Heap_h

#include <iostream>
#include <vector>
using namespace std;

template <typename T>
class Heap {
private:
    vector<T> heap;

public:
    Heap() {}
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
};

template <typename T>
void Heap<T>::push(T data) {
    // Agrego el elemento al final
    heap.push_back(data);
    int index = heap.size() - 1;
    int father = (index - 1) / 2;

    // Comparo con el padre
    while (index > 0) {
        if (heap[index] > heap[father]) {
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
T Heap<T>::pop() {
    T data = heap[0];

    heap[0] = heap.back();
    heap.pop_back();

    int index = 0;

    // Bajo el elemento
    while (index * 2 + 1 < size()) {
        int first = index * 2 + 1;
        int second = index * 2 + 2;
        int child = first;

        if (second < size() && heap[second] > heap[first]) {
            child = second;
        }

        if (heap[child] > heap[index]) {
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
T Heap<T>::top() {
    return heap[0];
}

template <typename T>
bool Heap<T>::empty() {
    return heap.empty();
}

template <typename T>
int Heap<T>::size() {
    return heap.size();
}

template <typename T>
void Heap<T>::print() {
    for (int i = 0; i < size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

#endif