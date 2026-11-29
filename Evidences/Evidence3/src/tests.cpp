
//carolina vildósola guzmán a01287373

#include <iostream>
#include <vector>
#include <functional>
#include <stdexcept>

#include "../include/BST.h"
#include "../include/Heap.h"
#include "../include/HeapSort.h"

using namespace std;

// Mostrar el resultado de cada prueba
void check(string name, bool result) {
    cout << name << ": ";

    if (result) {
        cout << "OK" << endl;
    } else {
        cout << "ERROR" << endl;
    }
}

int main() {

    cout << " PRUEBAS MAXHEAP " << endl;

    Heap<int, greater<int>> maxHeap;

    check("Heap vacio", maxHeap.empty());
    check("Altura vacia", maxHeap.height() == 0);

    maxHeap.push(10);

    check("Un elemento", maxHeap.top() == 10);
    check("Altura de un elemento", maxHeap.height() == 1);

    maxHeap.push(30);
    maxHeap.push(20);
    maxHeap.push(30);

    check("Mayor elemento", maxHeap.top() == 30);
    check("Cantidad de elementos", maxHeap.size() == 4);
    check("Altura del heap", maxHeap.height() == 3);

    check("Primera extraccion", maxHeap.pop() == 30);
    check("Elemento repetido", maxHeap.pop() == 30);
    check("Tercera extraccion", maxHeap.pop() == 20);
    check("Ultima extraccion", maxHeap.pop() == 10);
    check("Heap nuevamente vacio", maxHeap.empty());

    try {
        maxHeap.pop();
        check("Pop vacio", false);
    } catch (const out_of_range& e) {
        check("Pop vacio", true);
    }

    try {
        maxHeap.top();
        check("Top vacio", false);
    } catch (const out_of_range& e) {
        check("Top vacio", true);
    }

    cout << "\n PRUEBAS MINHEAP " << endl;

    Heap<int, less<int>> minHeap;

    check("MinHeap vacio", minHeap.empty());

    minHeap.push(30);
    minHeap.push(10);
    minHeap.push(20);
    minHeap.push(10);

    check("Menor elemento", minHeap.top() == 10);
    check("Primera extraccion", minHeap.pop() == 10);
    check("Elemento repetido", minHeap.pop() == 10);
    check("Tercera extraccion", minHeap.pop() == 20);
    check("Ultima extraccion", minHeap.pop() == 30);
    check("MinHeap vacio", minHeap.empty());

    cout << "\n PRUEBAS BST " << endl;

    BST<int> bst;
    int comparisons = 0;

    check("Arbol vacio", bst.size() == 0);
    check("Altura vacia", bst.height() == 0);
    check("Busqueda vacia", bst.search(10, comparisons) == 0);

    bst.insert(20);

    check("Un nodo", bst.size() == 1);
    check("Altura de un nodo", bst.height() == 1);

    bst.insert(10);
    bst.insert(30);
    bst.insert(20);
    bst.insert(20);

    check("Nodos diferentes", bst.size() == 3);
    check("Dato repetido", bst.search(20, comparisons) == 3);
    check("Dato existente", bst.search(10, comparisons) == 1);
    check("Dato inexistente", bst.search(50, comparisons) == 0);
    check("Altura del arbol", bst.height() == 2);

    vector<pair<int, int>> result = bst.inOrder();

    vector<pair<int, int>> expected = {
        {10, 1}, {20, 3}, {30, 1}
    };

    check("Recorrido inOrder", result == expected);

    // Arbol con datos insertados en orden
    BST<int> orderedBST;

    orderedBST.insert(10);
    orderedBST.insert(20);
    orderedBST.insert(30);
    orderedBST.insert(40);

    check("Arbol desbalanceado", orderedBST.height() == 4);

    cout << "\n PRUEBAS HEAP SORT " << endl;

    vector<int> list = {15, 7, 3, 9, 12, 5, 2, 7};

    vector<int> ascending = {2, 3, 5, 7, 7, 9, 12, 15};
    vector<int> descending = {15, 12, 9, 7, 7, 5, 3, 2};

    long long sortComparisons;
    int height;

    heapSort<int, greater<int>>(list, sortComparisons, height);

    check("Orden descendente", list == descending);
    check("Contador de comparaciones", sortComparisons > 0);
    check("Altura del heap completo", height == 4);

    heapSort<int, less<int>>(list, sortComparisons, height);

    check("Orden ascendente", list == ascending);

    vector<int> emptyList;

    heapSort<int, less<int>>(
        emptyList, sortComparisons, height
    );

    check("Lista vacia", emptyList.empty());
    check("Comparaciones lista vacia", sortComparisons == 0);

    vector<int> singleList = {5};

    heapSort<int, greater<int>>(
        singleList, sortComparisons, height
    );

    check("Lista de un elemento", singleList[0] == 5);

    cout << "\n FIN DE LAS PRUEBAS " << endl;

    return 0;
}