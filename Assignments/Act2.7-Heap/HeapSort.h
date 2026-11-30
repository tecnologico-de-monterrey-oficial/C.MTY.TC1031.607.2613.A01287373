
#ifndef HeapSort_h
#define HeapSort_h

#include "Heap.h"
#include "MinHeap.h"

template <typename T>
void heapSort(vector<T> list) {
    Heap<T> maxHeap;
    MinHeap<T> minHeap;

    for (int i = 0; i < list.size(); i++) {
        maxHeap.push(list[i]);
        minHeap.push(list[i]);
    }

    cout << "De menor a mayor: ";

    while (!minHeap.empty()) {
        cout << minHeap.pop() << " ";
    }

    cout << endl;

    cout << "De mayor a menor: ";

    while (!maxHeap.empty()) {
        cout << maxHeap.pop() << " ";
    }

    cout << endl;
}

#endif