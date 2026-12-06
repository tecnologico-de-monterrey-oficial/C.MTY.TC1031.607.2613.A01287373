// caro a01287373

#ifndef MINHEAP_H
#define MINHEAP_H

#include <vector>
#include <utility>
#include <stdexcept>

using namespace std;

struct HeapNode {
    int vertex;
    long long cost;
};

class MinHeap {
private:
    vector<HeapNode> heap;

    // comparar los costos
    bool smaller(HeapNode a, HeapNode b) const {
        if (a.cost == b.cost)
            return a.vertex < b.vertex;

        return a.cost < b.cost;
    }

    // subir el elemento
    void up(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;

            if (smaller(heap[i], heap[parent])) {
                swap(heap[i], heap[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }

    // bajar el elemento
    void down(int i) {
        int n = heap.size();

        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < n && smaller(heap[left], heap[smallest])) {
                smallest = left;
            }

            if (right < n && smaller(heap[right], heap[smallest])) {
                smallest = right;
            }

            if (smallest == i)
                break;

            swap(heap[i], heap[smallest]);
            i = smallest;
        }
    }

public:
    bool empty() const {
        return heap.empty();
    }

    int size() const {
        return heap.size();
    }

    // agregar un elemento al heap
    void push(int vertex, long long cost) {
        HeapNode node;
        node.vertex = vertex;
        node.cost = cost;

        heap.push_back(node);
        up(heap.size() - 1);
    }

    // regresar el de menor costo
    HeapNode top() const {
        if (heap.empty())
            throw out_of_range("heap vacio");

        return heap[0];
    }

    // quitar el menor
    HeapNode pop() {
        if (heap.empty())
            throw out_of_range("heap vacio");

        HeapNode first = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty()) {
            down(0);
        }

        return first;
    }
};

#endif
