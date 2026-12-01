// caro Vildosola
// A01287373

#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
#include <stdexcept>
#include <climits>
#include "Edge.h"

using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge<T>>> adjList;

    int findVertex(T vertex) {
        for (int i = 0; i < vertices.size(); i++) {
            if (vertices[i] == vertex) {
                return i;
            }
        }
        return -1;
    }

    void dfsAux(int actual, vector<bool>& visitados) {
        visitados[actual] = true;
        cout << vertices[actual] << " ";

        for (int i = 0; i < adjList[actual].size(); i++) {
            int vecino = findVertex(adjList[actual][i].target);

            if (!visitados[vecino]) {
                dfsAux(vecino, visitados);
            }
        }
    }

public:
    Graph() {};

    Graph(vector<T> lista, vector<Edge<T>> edges) {
        for (int i = 0; i < lista.size(); i++) {
            addVertex(lista[i]);
        }

        for (int i = 0; i < edges.size(); i++) {
            addEdge(edges[i]);
        }
    }

    void addVertex(T vertex) {
        if (findVertex(vertex) == -1) {
            vertices.push_back(vertex);
            adjList.push_back(vector<Edge<T>>());
        } else {
            throw invalid_argument("el vertice ya existe");
        }
    }

    void addEdge(Edge<T> edge) {
        int sourceIndex = findVertex(edge.source);
        int targetIndex = findVertex(edge.target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw invalid_argument("el vertice no existe");
        }

        if (edge.weight <= 0) {
            throw invalid_argument("el peso debe ser positivo");
        }

        // Si el arco ya existe cambiamos su peso
        for (int i = 0; i < adjList[sourceIndex].size(); i++) {
            if (adjList[sourceIndex][i].target == edge.target) {
                adjList[sourceIndex][i].weight = edge.weight;
                return;
            }
        }

        adjList[sourceIndex].push_back(edge);
    }

    void removeVertex(T vertex) {
        int pos = findVertex(vertex);

        if (pos == -1) {
            return;
        }

        // Eliminamos el vertice y sus arcos
        vertices.erase(vertices.begin() + pos);
        adjList.erase(adjList.begin() + pos);

        // Eliminamos los arcos que llegan al vertice
        for (int i = 0; i < adjList.size(); i++) {
            for (int j = 0; j < adjList[i].size(); j++) {
                if (adjList[i][j].target == vertex) {
                    adjList[i].erase(adjList[i].begin() + j);
                    j--;
                }
            }
        }
    }

    void removeEdge(T source, T target) {
        int pos = findVertex(source);

        if (pos == -1) {
            return;
        }

        for (int i = 0; i < adjList[pos].size(); i++) {
            if (adjList[pos][i].target == target) {
                adjList[pos].erase(adjList[pos].begin() + i);
                return;
            }
        }
    }

    void print() {
        for (int i = 0; i < vertices.size(); i++) {
            cout << vertices[i] << ": ";

            for (int j = 0; j < adjList[i].size(); j++) {
                cout << adjList[i][j].target << "-"
                     << adjList[i][j].weight << " ";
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
        vector<bool> visitados(vertices.size(), false);

        fila.push(inicio);
        visitados[inicio] = true;

        cout << "BFS: ";

        while (!fila.empty()) {
            int actual = fila.front();
            fila.pop();

            cout << vertices[actual] << " ";

            for (int i = 0; i < adjList[actual].size(); i++) {
                int vecino = findVertex(adjList[actual][i].target);

                if (!visitados[vecino]) {
                    visitados[vecino] = true;
                    fila.push(vecino);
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

        vector<bool> visitados(vertices.size(), false);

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

        int n = vertices.size();

        vector<long long> distancia(n, LLONG_MAX);
        vector<bool> visitados(n, false);
        vector<int> anterior(n, -1);

        distancia[inicio] = 0;

        for (int i = 0; i < n; i++) {
            int actual = -1;

            // Buscamos el vertice con menor distancia
            for (int j = 0; j < n; j++) {
                if (!visitados[j] &&
                    (actual == -1 || distancia[j] < distancia[actual])) {
                    actual = j;
                }
            }

            if (actual == -1 || distancia[actual] == LLONG_MAX) {
                break;
            }

            visitados[actual] = true;

            for (int j = 0; j < adjList[actual].size(); j++) {
                int vecino = findVertex(adjList[actual][j].target);
                int peso = adjList[actual][j].weight;

                if (distancia[actual] + peso < distancia[vecino]) {
                    distancia[vecino] = distancia[actual] + peso;
                    anterior[vecino] = actual;
                }
            }
        }

        // Mostramos las distancias y los caminos
        for (int i = 0; i < n; i++) {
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
