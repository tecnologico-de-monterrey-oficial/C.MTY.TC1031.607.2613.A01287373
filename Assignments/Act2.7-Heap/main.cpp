//caro

#include <iostream>
#include "Heap.h"
#include "MinHeap.h"
#include "HeapSort.h"
using namespace std;

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;

    int option;
    int type;
    int data;

    vector<int> list = {8, 3, 10, 2, 5};

    do {
        cout << endl;
        cout << "1. Insertar valor" << endl;
        cout << "2. Eliminar tope" << endl;
        cout << "3. Consultar tope" << endl;
        cout << "4. Ver si esta vacio" << endl;
        cout << "5. Ver tamaño" << endl;
        cout << "6. Heap Sort" << endl;
        cout << "7. Salir" << endl;
        cout << "Elige una opcion: ";
        cin >> option;

        if (option >= 1 && option <= 5) {
            cout << "1. MaxHeap" << endl;
            cout << "2. MinHeap" << endl;
            cout << "Elige un heap: ";
            cin >> type;

            if (type != 1 && type != 2) {
                cout << "Opcion invalida" << endl;
                continue;
            }
        }

        switch (option) {
            case 1:
                cout << "Ingresa un numero: ";
                cin >> data;

                if (type == 1) {
                    maxHeap.push(data);
                } else {
                    minHeap.push(data);
                }

                cout << "Valor agregado" << endl;
                break;

            case 2:
                if (type == 1 && !maxHeap.empty()) {
                    cout << "Se elimino: " << maxHeap.pop() << endl;
                } else if (type == 2 && !minHeap.empty()) {
                    cout << "Se elimino: " << minHeap.pop() << endl;
                } else {
                    cout << "El heap esta vacio" << endl;
                }
                break;

            case 3:
                if (type == 1 && !maxHeap.empty()) {
                    cout << "Tope: " << maxHeap.top() << endl;
                } else if (type == 2 && !minHeap.empty()) {
                    cout << "Tope: " << minHeap.top() << endl;
                } else {
                    cout << "El heap esta vacio" << endl;
                }
                break;

            case 4:
                if (type == 1) {
                    cout << (maxHeap.empty() ? "Esta vacio" : "No esta vacio") << endl;
                } else {
                    cout << (minHeap.empty() ? "Esta vacio" : "No esta vacio") << endl;
                }
                break;

            case 5:
                if (type == 1) {
                    cout << "Tamaño: " << maxHeap.size() << endl;
                } else {
                    cout << "Tamaño: " << minHeap.size() << endl;
                }
                break;

            case 6:
                cout << "Lista original: 8 3 10 2 5" << endl;
                heapSort(list);
                break;

            case 7:
                cout << "Adios" << endl;
                break;

            default:
                cout << "Opcion invalida" << endl;
        }

    } while (option != 7);

    return 0;
}