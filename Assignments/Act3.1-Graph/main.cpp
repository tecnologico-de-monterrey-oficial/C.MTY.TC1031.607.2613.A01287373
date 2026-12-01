// caro Vildosola
// A01287373

#include <iostream>
#include <string>
#include <vector>
#include "Graph.h"
#include "GraphM.h"

using namespace std;

template <typename G>
void menu(G& grafo) {
    int opcion = 0;
    string vertex, source, target;
    int weight;

    while (opcion != 9) {
        cout << endl;
        cout << "1. Agregar vertice" << endl;
        cout << "2. Agregar arco" << endl;
        cout << "3. Eliminar vertice" << endl;
        cout << "4. Eliminar arco" << endl;
        cout << "5. Imprimir grafo" << endl;
        cout << "6. BFS" << endl;
        cout << "7. DFS" << endl;
        cout << "8. Dijkstra" << endl;
        cout << "9. Salir" << endl;
        cout << "Elige una opcion: ";

        if (!(cin >> opcion)) {
            return;
        }

        try {
            switch (opcion) {
                case 1:
                    cout << "Vertice: ";
                    cin >> vertex;
                    grafo.addVertex(vertex);
                    break;

                case 2:
                    cout << "Origen: ";
                    cin >> source;
                    cout << "Destino: ";
                    cin >> target;
                    cout << "Peso: ";
                    if (!(cin >> weight)) {
                        return;
                    }
                    grafo.addEdge(Edge<string>(source, target, weight));
                    break;

                case 3:
                    cout << "Vertice a eliminar: ";
                    cin >> vertex;
                    grafo.removeVertex(vertex);
                    break;

                case 4:
                    cout << "Origen: ";
                    cin >> source;
                    cout << "Destino: ";
                    cin >> target;
                    grafo.removeEdge(source, target);
                    break;

                case 5:
                    grafo.print();
                    break;

                case 6:
                    cout << "Vertice inicial: ";
                    cin >> vertex;
                    grafo.BFS(vertex);
                    break;

                case 7:
                    cout << "Vertice inicial: ";
                    cin >> vertex;
                    grafo.DFS(vertex);
                    break;

                case 8:
                    cout << "Vertice inicial: ";
                    cin >> vertex;
                    grafo.dijkstra(vertex);
                    break;

                case 9:
                    cout << "Saliendo" << endl;
                    break;

                default:
                    cout << "Opcion invalida" << endl;
            }
        } catch (const exception& e) {
            cout << e.what() << endl;
        }
    }
}

int main() {
    vector<string> vertices = {"A", "B", "C", "D"};

    vector<Edge<string>> edges = {
        Edge<string>("A", "B", 2),
        Edge<string>("A", "C", 5),
        Edge<string>("B", "C", 1),
        Edge<string>("B", "D", 4),
        Edge<string>("C", "D", 2)
    };

    int tipo;

    cout << "1. Lista de adyacencias" << endl;
    cout << "2. Matriz de adyacencias" << endl;
    cout << "Elige el grafo: ";
    cin >> tipo;

    if (tipo == 1) {
        Graph<string> grafo(vertices, edges);
        menu(grafo);
    } else if (tipo == 2) {
        GraphM<string> grafo(vertices, edges);
        menu(grafo);
    } else {
        cout << "Opcion invalida" << endl;
    }

    return 0;
}


// Esta actividad me ayudo a entender mejor las 2 formas de representar un grafo y cómo podemos recorrerlo de diferentes maneras. 
