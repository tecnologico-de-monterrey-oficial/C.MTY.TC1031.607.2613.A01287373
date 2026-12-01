// caro Vildosola // A01287373

#ifndef GraphM_h
#define GraphM_h

#include <iostream>
#include <vector>
#include <queue>
#include <stdexcept>
#include <climits>
#include "Edge.h"

using namespace std;

template <typename T>
class GraphM {
private:
    int matrix[8][8];
    T vertices[8];
    int size;

    int findVertex(T vertex) {
        for (int i = 0; i < size; i++) {
            if (vertices[i] == vertex) {
                return i;
            }
        }

        return -1;
    }

    void dfsAux(int actual, vector<bool>& visitados) {
        visitados[actual] = true;
        cout << vertices[actual] << " ";

        for (int i = 0; i < size; i++) {
            if (matrix[actual][i] != 0 && !visitados[i]) {
                dfsAux(i, visitados);
            }
        }
    }

public:
    GraphM() {
        size = 0;

        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                matrix[i][j] = 0;
            }
        }
    }

    GraphM(vector<T> lista, vector<Edge<T>> edges) : GraphM() {
        for (int i = 0; i < lista.size(); i++) {
            addVertex(lista[i]);
        }

        for (int i = 0; i < edges.size(); i++) {
            addEdge(edges[i]);
        }
    }

    void addVertex(T vertex) {
        if (findVertex(vertex) != -1) {
            throw invalid_argument("el vertice ya existe");
        }

        if (size < 8) {
            vertices[size] = vertex;
            size++;
        } else {
            throw out_of_range("la matriz ya esta llena");
        }
    }

    void addEdge(T source, T target, int weight) {
        int sourceIndex = findVertex(source);
        int targetIndex = findVertex(target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw invalid_argument("el vertice no existe");
        }

        if (weight <= 0) {
            throw invalid_argument("el peso debe ser positivo");
        }

        matrix[sourceIndex][targetIndex] = weight;
    }

    void addEdge(Edge<T> edge) {
        addEdge(edge.source, edge.target, edge.weight);
    }

    void removeVertex(T vertex) {
        int pos = findVertex(vertex);

        if (pos == -1) {
            return;
        }

        // Movemos los vertices
        for (int i = pos; i < size - 1; i++) {
            vertices[i] = vertices[i + 1];
        }

        // Movemos las filas
        for (int i = pos; i < size - 1; i++) {
            for (int j = 0; j < size; j++) {
                matrix[i][j] = matrix[i + 1][j];
            }
        }

        // Movemos las columnas
        for (int j = pos; j < size - 1; j++) {
            for (int i = 0; i < size; i++) {
                matrix[i][j] = matrix[i][j + 1];
            }
        }

        size--;

        // Limpiamos la ultima fila y columna
        for (int i = 0; i < 8; i++) {
            matrix[size][i] = 0;
            matrix[i][size] = 0;
        }
    }

    void removeEdge(T source, T target) {
        int a = findVertex(source);
        int b = findVertex(target);

        if (a != -1 && b != -1) {
            matrix[a][b] = 0;
        }
    }

    void print() {
        cout << "\t";

        for (int i = 0; i < size; i++) {
            cout << vertices[i] << "\t";
        }

        cout << endl;

        for (int i = 0; i < size; i++) {
            cout << vertices[i] << "\t";

            for (int j = 0; j < size; j++) {
                cout << matrix[i][j] << "\t";
            }

            cout << endl;
        }
    }

    void BFS(T vertex) {
        int inicio = findVertex(vertex);

        if (inicio == -1) {
            cout << "El vertice no existe" << endl;
            return;
        }

        queue<int> fila;
        vector<bool> visitados(size, false);

        fila.push(inicio);
        visitados[inicio] = true;

        cout << "BFS: ";

        while (!fila.empty()) {
            int actual = fila.front();
            fila.pop();

            cout << vertices[actual] << " ";

            for (int i = 0; i < size; i++) {
                if (matrix[actual][i] != 0 && !visitados[i]) {
                    visitados[i] = true;
                    fila.push(i);
                }
            }
        }

        cout << endl;
    }

    void DFS(T vertex) {
        int inicio = findVertex(vertex);

        if (inicio == -1) {
            cout << "El vertice no existe" << endl;
            return;
        }

        vector<bool> visitados(size, false);

        cout << "DFS: ";
        dfsAux(inicio, visitados);
        cout << endl;
    }

    void dijkstra(T vertex) {
        int inicio = findVertex(vertex);

        if (inicio == -1) {
            cout << "El vertice no existe" << endl;
            return;
        }

        vector<long long> distancia(size, LLONG_MAX);
        vector<bool> visitados(size, false);
        vector<int> anterior(size, -1);

        distancia[inicio] = 0;

        for (int i = 0; i < size; i++) {
            int actual = -1;

            for (int j = 0; j < size; j++) {
                if (!visitados[j] &&
                    (actual == -1 || distancia[j] < distancia[actual])) {
                    actual = j;
                }
            }

            if (actual == -1 || distancia[actual] == LLONG_MAX) {
                break;
            }

            visitados[actual] = true;

            for (int j = 0; j < size; j++) {
                if (matrix[actual][j] != 0 &&
                    distancia[actual] + matrix[actual][j] < distancia[j]) {

                    distancia[j] = distancia[actual] + matrix[actual][j];
                    anterior[j] = actual;
                }
            }
        }

        for (int i = 0; i < size; i++) {
            cout << vertex << " a " << vertices[i] << ": ";

            if (distancia[i] == LLONG_MAX) {
                cout << "No hay camino";
            } else {
                cout << distancia[i] << " | ";

                vector<int> camino;

                for (int j = i; j != -1; j = anterior[j]) {
                    camino.push_back(j);
                }

                for (int j = camino.size() - 1; j >= 0; j--) {
                    cout << vertices[camino[j]] << " ";
                }
            }

            cout << endl;
        }
    }
};

#endif
