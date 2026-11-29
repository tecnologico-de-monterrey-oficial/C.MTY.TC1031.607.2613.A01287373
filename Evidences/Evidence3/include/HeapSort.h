

//carolina vildósola guzmán a01287373
#ifndef HeapSort_h
#define HeapSort_h

#include <vector>
#include "Heap.h"

template <typename T, typename Compare>
void heapSort(std::vector<T>& list,
              long long& comparisons,
              int& height) {

    Heap<T, Compare> heap;

    // Insertamos todos los elementos
    for (int i = 0; i < list.size(); i++) {
        heap.push(list[i]);
    }

    // Guardamos la altura del heap completo
    height = heap.height();

    // Sacamos los elementos en orden
    for (int i = 0; i < list.size(); i++) {
        list[i] = heap.pop();
    }

    comparisons = heap.getComparisons();
}

#endif