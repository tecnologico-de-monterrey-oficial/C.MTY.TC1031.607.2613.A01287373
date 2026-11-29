

//carolina vildósola guzmán a01287373

#ifndef Heap_h
#define Heap_h

#include <vector>
#include <functional>
#include <stdexcept>

template <typename T, typename Compare = std::greater<T>>
class Heap {
private:
    std::vector<T> heap;
    Compare compare;
    long long comparisons;

    void swap(int a, int b);
    void shiftUp(int index);
    void shiftDown(int aux);
    bool priority(T a, T b);

public:
    Heap();

    void push(T data);
    T pop();
    T top();
    int size();
    bool empty();
    int height();

    long long getComparisons();
    void resetComparisons();
};

// Constructor
template <typename T, typename Compare>
Heap<T, Compare>::Heap() {
    comparisons = 0;
}

// Comparamos la prioridad de dos elementos
template <typename T, typename Compare>
bool Heap<T, Compare>::priority(T a, T b) {
    comparisons++;
    return compare(a, b);
}

// Intercambiar dos elementos
template <typename T, typename Compare>
void Heap<T, Compare>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// Insertar un elemento
template <typename T, typename Compare>
void Heap<T, Compare>::push(T data) {
    heap.push_back(data);

    int index = heap.size() - 1;

    shiftUp(index);
}

// Subir el elemento hasta su posicion
template <typename T, typename Compare>
void Heap<T, Compare>::shiftUp(int index) {

    while (index > 0) {
        // Calculamos el indice del padre
        int father = (index - 1) / 2;

        if (priority(heap[index], heap[father])) {
            swap(index, father);
            index = father;
        } else {
            return;
        }
    }
}

// Bajar el elemento hasta su posicion
template <typename T, typename Compare>
void Heap<T, Compare>::shiftDown(int aux) {

    int lastParent = size() / 2 - 1;

    while (aux <= lastParent) {
        // Calculamos el primer hijo
        int first = aux * 2 + 1;
        int second = aux * 2 + 2;

        int elder = first;

        // Validamos si tiene dos hijos
        if (second < size()) {
            if (priority(heap[second], heap[first])) {
                elder = second;
            }
        }

        // Comparamos el hijo con el padre
        if (priority(heap[elder], heap[aux])) {
            swap(aux, elder);
            aux = elder;
        } else {
            return;
        }
    }
}

// Sacar el elemento de mayor prioridad
template <typename T, typename Compare>
T Heap<T, Compare>::pop() {

    if (empty()) {
        throw std::out_of_range("Heap vacio");
    }

    T data = heap[0];

    heap[0] = heap[heap.size() - 1];
    heap.pop_back();

    if (!empty()) {
        shiftDown(0);
    }

    return data;
}

// Consultar el primer elemento
template <typename T, typename Compare>
T Heap<T, Compare>::top() {
    if (empty()) {
        throw std::out_of_range("Heap vacio");
    }

    return heap[0];
}

// Cantidad de elementos
template <typename T, typename Compare>
int Heap<T, Compare>::size() {
    return heap.size();
}

// Validar si esta vacio
template <typename T, typename Compare>
bool Heap<T, Compare>::empty() {
    return heap.empty();
}

// Calcular la altura del heap
template <typename T, typename Compare>
int Heap<T, Compare>::height() {
    int n = size();
    int h = 0;

    while (n > 0) {
        h++;
        n = n / 2;
    }

    return h;
}

// Regresar el contador de comparaciones
template <typename T, typename Compare>
long long Heap<T, Compare>::getComparisons() {
    return comparisons;
}

template <typename T, typename Compare>
void Heap<T, Compare>::resetComparisons() {
    comparisons = 0;
}

#endif