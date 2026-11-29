
```cpp
// Caro Vildósola
// A01287373

#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stdexcept>
#include "Edge.h"

using namespace std;

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
    int findVertex(string vertex);

public:
    Graph() {};
    void addVertex(string vertex);
    void addEdge(Edge edge);
    void print();
    void BFS(string vertex);
};

int Graph::findVertex(string vertex) {
    // Buscamos el vertice en el vector
    auto it = find(vertices.begin(), vertices.end(), vertex);

    if (it != vertices.end()) {
        return it - vertices.begin();
    }

    return -1;
}

void Graph::addVertex(string vertex) {
    // Revisamos si el vertice ya existe
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector<Edge>());
    } else {
        throw invalid_argument("el vertice ya existe");
    }
}

void Graph::addEdge(Edge edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    // Revisamos que los dos vertices existan
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("la fuente o el destino no existen");
    }

    adjList[sourceIndex].push_back(edge);
}

void Graph::BFS(string vertex) {

    // Buscamos desde donde vamos a empezar el recorrido
    int inicio = findVertex(vertex);

    if (inicio == -1) {
        cout << "El vertice no existe" << endl;
        return;
    }

    // Creamos la fila y el vector de visitados
    queue<int> fila;
    vector<bool> visitados(vertices.size(), false);

    // Agregamos el primer vertice
    fila.push(inicio);
    visitados[inicio] = true;

    cout << "Recorrido BFS: ";

    // Repetimos mientras haya vertices en la fila
    while (!fila.empty()) {

        // Sacamos el primero de la fila
        int actual = fila.front();
        fila.pop();

        cout << vertices[actual] << " ";

        // Revisamos los vecinos del vertice actual
        for (int i = 0; i < adjList[actual].size(); i++) {

            string vecino = adjList[actual][i].target;
            int posicion = findVertex(vecino);

            // Si no lo visitamos, lo agregamos a la fila
            if (posicion != -1 && !visitados[posicion]) {
                visitados[posicion] = true;
                fila.push(posicion);
            }
        }
    }

    cout << endl;
}

void Graph::print() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";

        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-"
                 << adjList[i][j].weight;

            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }

        cout << endl;
    }
}

#endif /* Graph_h */
```
