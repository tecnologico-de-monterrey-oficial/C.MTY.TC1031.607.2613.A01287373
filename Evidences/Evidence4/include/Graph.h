// Caro Vildosola  a01287373
#ifndef GRAPH_H
#define GRAPH_H


#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include "MinHeap.h"

using namespace std;

// datos de cada conexión
struct Edge {
    int destination;
    int trainTime;
    int trainDistance;
    int carTime;
    int carDistance;
};

// resultado de dijkstra
struct RouteResult {
    bool found = false;
    vector<int> path;
    long long distance = 0;
    long long time = 0;
    int segments = 0;
    int pushes = 0;
    int pops = 0;
    int discarded = 0;
    int relaxations = 0;
};

class Graph {
private:
    vector<string> cities;
    vector<string> keys;
    vector<vector<Edge>> adj;

    // comparar vecinos por nombre
    bool comesBefore(int a, int b) const {
        if (keys[a] == keys[b])
            return cities[a] < cities[b];

        return keys[a] < keys[b];
    }

    // recorrido dfs recursivo
    void dfsHelper(int current, vector<bool> &visited,
                   vector<int> &order) const {

        visited[current] = true;
        order.push_back(current);

        for (Edge edge : adj[current]) {
            int next = edge.destination;

            if (!visited[next]) {
                dfsHelper(next, visited, order);
            }
        }
    }

public:

    // agregar una ciudad al grafo
    int addVertex(string name, string key) {
        cities.push_back(name);
        keys.push_back(key);
        adj.push_back(vector<Edge>());

        return cities.size() - 1;
    }

    int size() const {
        return cities.size();
    }

    string getCity(int index) const {
        return cities[index];
    }

    string getKey(int index) const {
        return keys[index];
    }

    const vector<Edge>& getEdges(int index) const {
        return adj[index];
    }

    // checar si ya existe la conexion
    bool hasEdge(int origin, int destination) const {
        for (Edge edge : adj[origin]) {
            if (edge.destination == destination)
                return true;
        }

        return false;
    }

    // agregar arista dirigida
    void addEdge(int origin, int destination,
                 int trainTime, int trainDistance,
                 int carTime, int carDistance) {

        Edge edge;

        edge.destination = destination;
        edge.trainTime = trainTime;
        edge.trainDistance = trainDistance;
        edge.carTime = carTime;
        edge.carDistance = carDistance;

        adj[origin].push_back(edge);
    }

    // ordenar vecinos alfabeticamente
    // usamos insertion sort
    void sortNeighbors() {
        for (int i = 0; i < adj.size(); i++) {

            for (int j = 1; j < adj[i].size(); j++) {

                Edge temp = adj[i][j];
                int k = j - 1;

                while (k >= 0 &&
                       comesBefore(temp.destination,
                                   adj[i][k].destination)) {

                    adj[i][k + 1] = adj[i][k];
                    k--;
                }

                adj[i][k + 1] = temp;
            }
        }
    }

    // recorrido por niveles
    vector<int> BFS(int start, vector<int> &levels) const {

        vector<int> order;
        levels.assign(size(), -1);

        if (start < 0 || start >= size())
            return order;

        queue<int> q;

        q.push(start);
        levels[start] = 0;

        while (!q.empty()) {

            int current = q.front();
            q.pop();

            order.push_back(current);

            for (Edge edge : adj[current]) {

                int next = edge.destination;

                if (levels[next] == -1) {

                    levels[next] = levels[current] + 1;
                    q.push(next);
                }
            }
        }

        return order;
    }

    // recorrido en profundidad
    vector<int> DFS(int start) const {

        vector<int> order;
        vector<bool> visited(size(), false);

        if (start < 0 || start >= size())
            return order;

        dfsHelper(start, visited, order);

        return order;
    }

    // buscar la mejor ruta
    // train = true para tren, false para carro
    // byTime = true para minutos, false para km

    RouteResult dijkstra(int origin, int destination,
                         bool train, bool byTime) const {

        RouteResult result;

        if (origin < 0 || origin >= size() ||
            destination < 0 || destination >= size()) {

            return result;
        }

        const long long INF = LLONG_MAX;

        vector<long long> dist(size(), INF);
        vector<int> previous(size(), -1);
        vector<int> previousEdge(size(), -1);

        MinHeap heap;

        dist[origin] = 0;

        heap.push(origin, 0);
        result.pushes++;

        while (!heap.empty()) {

            HeapNode node = heap.pop();
            result.pops++;

            int current = node.vertex;

            // ignorar costos que ya no son los mejores
            if (node.cost != dist[current]) {

                result.discarded++;
                continue;
            }

            for (int i = 0; i < adj[current].size(); i++) {

                Edge edge = adj[current][i];

                int next = edge.destination;
                int time;
                int distance;

                if (train) {
                    time = edge.trainTime;
                    distance = edge.trainDistance;
                } else {
                    time = edge.carTime;
                    distance = edge.carDistance;
                }

                // -1 significa que no existe ese medio
                if (time == -1 || distance == -1)
                    continue;

                int weight;

                if (byTime)
                    weight = time;
                else
                    weight = distance;

                if (dist[current] > INF - weight)
                    continue;

                long long newCost = dist[current] + weight;

                // relajación de la arista
                if (newCost < dist[next]) {

                    dist[next] = newCost;
                    previous[next] = current;
                    previousEdge[next] = i;

                    heap.push(next, newCost);

                    result.pushes++;
                    result.relaxations++;
                }
            }
        }

        // no encontramos una ruta
        if (dist[destination] == INF)
            return result;

        result.found = true;

        // reconstruir el camino desde el destino
        vector<int> reversePath;

        int current = destination;

        while (current != -1) {

            reversePath.push_back(current);

            int parent = previous[current];

            if (parent != -1) {

                Edge edge = adj[parent][previousEdge[current]];

                if (train) {
                    result.time += edge.trainTime;
                    result.distance += edge.trainDistance;
                } else {
                    result.time += edge.carTime;
                    result.distance += edge.carDistance;
                }

                result.segments++;
            }

            current = parent;
        }

        // poner la ruta en el orden correcto
        for (int i = (int)reversePath.size() - 1; i >= 0; i--) {
            result.path.push_back(reversePath[i]);
        }

        return result;
    }
};

#endif
