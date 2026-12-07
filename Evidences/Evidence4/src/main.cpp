// caro vildósola a01287373

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include "../include/HashTable.h"
#include "../include/MinHeap.h"
#include "../include/Graph.h"
#include "../include/Sort.h"
#include "../include/Utils.h"

using namespace std;

// agregar una ciudad si todavía no existe
int addCity(Graph &graph, HashTable &hash, string name) {
    string key = normalize(name);
    int index = hash.search(key);

    if (index == -1) {
        index = graph.addVertex(name, key);
        hash.insert(key, index);
    }

    return index;
}

// cargar los datos del csv
bool loadData(Graph &graph, HashTable &hash) {
    ifstream file("data/EuropeCities2026.csv");

    if (!file.is_open()) {
        cout << "no se pudo abrir el csv" << endl;
        return false;
    }

    string line;
    vector<Ruta> routes;

    int lineNumber = 1;
    int valid = 0;
    int invalid = 0;

    getline(file, line);

    while (getline(file, line)) {
        lineNumber++;

        vector<string> fields = splitCSV(line);
        Ruta route;
        string error;

        if (!validateRoute(fields, route, error)) {
            cout << "linea " << lineNumber
                 << ": " << error << endl;
            invalid++;
            continue;
        }

        if (isDuplicate(routes, route)) {
            cout << "linea " << lineNumber
                 << ": conexion duplicada" << endl;
            invalid++;
            continue;
        }

        routes.push_back(route);
        valid++;
    }

    file.close();

    // construir el grafo con las rutas validas
    for (Ruta route : routes) {
        int origin = addCity(graph, hash, route.origin);
        int destination = addCity(graph, hash, route.destination);

        graph.addEdge(origin, destination,
                      route.trainTime, route.trainDistance,
                      route.carTime, route.carDistance);
    }

    graph.sortNeighbors();

    cout << "\ncarga del csv" << endl;
    cout << "renglones leidos: " << valid + invalid << endl;
    cout << "renglones validos: " << valid << endl;
    cout << "renglones descartados: " << invalid << endl;
    cout << "ciudades: " << graph.size() << endl;

    hash.printStats();

    return true;
}

// obtener las ciudades ordenadas
vector<string> orderedCities(const Graph &graph, int &comparisons) {
    vector<string> cities;

    for (int i = 0; i < graph.size(); i++) {
        cities.push_back(graph.getCity(i));
    }

    sortCities(cities, comparisons);

    return cities;
}

// pedir una ciudad hasta que exista
int askCity(const HashTable &hash, string message) {
    string name;

    while (true) {
        cout << message;

        if (!getline(cin, name))
            return -1;

        int comparisons;
        int index = hash.search(normalize(name), comparisons);

        if (index != -1) {
            cout << "comparaciones hash: "
                 << comparisons << endl;
            return index;
        }

        cout << "esa ciudad no existe, intenta otra vez" << endl;
    }
}

// opcion 1
void showCities(const Graph &graph) {
    string prediction;

    cout << "donde crees que quedaran Málaga y Östersund?" << endl;
    getline(cin, prediction);

    cout << "que pasaria si comparamos los nombres originales?" << endl;
    getline(cin, prediction);

    int comparisons;
    vector<string> cities = orderedCities(graph, comparisons);

    ofstream file("out/output602-1.out");

    if (!file.is_open()) {
        cout << "no se pudo crear el archivo" << endl;
        return;
    }

    cout << "\nciudades en orden alfabetico" << endl;

    for (int i = 0; i < cities.size(); i++) {
        cout << i + 1 << ". " << cities[i] << endl;
        file << cities[i] << endl;
    }

    cout << "\nalgoritmo: merge sort" << endl;
    cout << "ciudades: " << cities.size() << endl;
    cout << "comparaciones: " << comparisons << endl;

    file.close();

    cout << "archivo guardado: output602-1.out" << endl;
}

// opcion 2
void showAdjacency(const Graph &graph, const HashTable &hash) {
    int comparisons;
    vector<string> cities = orderedCities(graph, comparisons);

    ofstream file("out/output602-2.out");

    if (!file.is_open()) {
        cout << "no se pudo crear el archivo" << endl;
        return;
    }

    for (string city : cities) {
        int index = hash.search(normalize(city));

        string line = city + " -> ";
        const vector<Edge> &edges = graph.getEdges(index);

        if (edges.empty()) {
            line += "-";
        }

        for (int i = 0; i < edges.size(); i++) {
            Edge edge = edges[i];

            line += graph.getCity(edge.destination);
            line += " (tren ";
            line += formatTransport(edge.trainTime,
                                    edge.trainDistance);
            line += " | carro ";
            line += formatTransport(edge.carTime,
                                    edge.carDistance);
            line += ")";

            if (i < edges.size() - 1) {
                line += ", ";
            }
        }

        cout << line << endl;
        file << line << endl;
    }

    file.close();

    cout << "\nestadisticas de la tabla hash" << endl;
    hash.printStats();

    cout << "archivo guardado: output602-2.out" << endl;
}

// obtener las ciudades que no se visitaron
string unreachable(const Graph &graph, const vector<int> &order) {
    vector<bool> visited(graph.size(), false);
    vector<string> missing;

    for (int index : order) {
        visited[index] = true;
    }

    for (int i = 0; i < graph.size(); i++) {
        if (!visited[i]) {
            missing.push_back(graph.getCity(i));
        }
    }

    int comparisons;
    sortCities(missing, comparisons);

    string result = "No alcanzables: ";

    if (missing.empty()) {
        result += "-";
    }

    for (int i = 0; i < missing.size(); i++) {
        result += missing[i];

        if (i < missing.size() - 1) {
            result += ", ";
        }
    }

    return result;
}

// opcion 3
void showTraversals(const Graph &graph, const HashTable &hash) {
    int start = askCity(hash, "ciudad de inicio: ");

    if (start == -1)
        return;

    vector<int> levels;
    vector<int> bfs = graph.BFS(start, levels);
    vector<int> dfs = graph.DFS(start);

    ofstream bfsFile("out/output602-3.out");
    ofstream dfsFile("out/output602-4.out");

    if (!bfsFile.is_open() || !dfsFile.is_open()) {
        cout << "no se pudieron crear los archivos" << endl;
        return;
    }

    cout << "\nBFS" << endl;

    for (int index : bfs) {
        cout << graph.getCity(index)
             << " | nivel: " << levels[index] << endl;

        bfsFile << graph.getCity(index) << endl;
    }

    string missingBFS = unreachable(graph, bfs);

    cout << missingBFS << endl;
    bfsFile << missingBFS << endl;

    cout << "\nDFS" << endl;

    for (int i = 0; i < dfs.size(); i++) {
        cout << i + 1 << ". "
             << graph.getCity(dfs[i]) << endl;

        dfsFile << graph.getCity(dfs[i]) << endl;
    }

    string missingDFS = unreachable(graph, dfs);

    cout << missingDFS << endl;
    dfsFile << missingDFS << endl;

    if (!bfs.empty()) {
        cout << "\nultima ciudad BFS: "
             << graph.getCity(bfs.back()) << endl;
    }

    if (!dfs.empty()) {
        cout << "ultima ciudad DFS: "
             << graph.getCity(dfs.back()) << endl;
    }

    bfsFile.close();
    dfsFile.close();

    cout << "archivos guardados: output602-3.out y output602-4.out"
         << endl;
}

// mostrar el resultado de dijkstra
void showRoute(const Graph &graph, const RouteResult &result,
               int origin, int destination,
               string transport, string metric) {

    cout << "\n" << transport << " por " << metric << endl;

    if (!result.found) {
        cout << "no hay ruta en " << transport
             << " de " << graph.getCity(origin)
             << " a " << graph.getCity(destination) << endl;
    } else {
        cout << "ruta: ";

        for (int i = 0; i < result.path.size(); i++) {
            cout << graph.getCity(result.path[i]);

            if (i < result.path.size() - 1) {
                cout << " -> ";
            }
        }

        cout << endl;
        cout << "distancia: " << result.distance << " km" << endl;
        cout << "tiempo: " << formatTime(result.time) << endl;
        cout << "tramos: " << result.segments << endl;
    }

    cout << "push: " << result.pushes << endl;
    cout << "pop: " << result.pops << endl;
    cout << "pop descartados: " << result.discarded << endl;
    cout << "relajaciones: " << result.relaxations << endl;
}

// opcion 4
void findRoutes(const Graph &graph, const HashTable &hash) {
    int origin = askCity(hash, "ciudad de origen: ");

    if (origin == -1)
        return;

    int destination = askCity(hash, "ciudad de destino: ");

    if (destination == -1)
        return;

    while (origin == destination) {
        cout << "el origen y destino son iguales" << endl;

        destination = askCity(hash, "otra ciudad de destino: ");

        if (destination == -1)
            return;
    }

    string prediction;

    cout << "crees que la ruta mas corta y rapida seran iguales? ";
    getline(cin, prediction);

    cout << "crees que sera mas rapido el tren o el carro? ";
    getline(cin, prediction);

    // calcular las cuatro rutas
    RouteResult trainDistance =
        graph.dijkstra(origin, destination, true, false);

    RouteResult trainTime =
        graph.dijkstra(origin, destination, true, true);

    RouteResult carDistance =
        graph.dijkstra(origin, destination, false, false);

    RouteResult carTime =
        graph.dijkstra(origin, destination, false, true);

    showRoute(graph, trainDistance, origin, destination,
              "tren", "distancia");

    showRoute(graph, trainTime, origin, destination,
              "tren", "tiempo");

    showRoute(graph, carDistance, origin, destination,
              "carro", "distancia");

    showRoute(graph, carTime, origin, destination,
              "carro", "tiempo");

    // comparar las rutas obtenidas
    if (trainDistance.found && trainTime.found) {
        if (trainDistance.path != trainTime.path) {
            cout << "\nen tren las rutas son diferentes" << endl;
        } else {
            cout << "\nen tren las rutas son iguales" << endl;
        }
    }

    if (carDistance.found && carTime.found) {
        if (carDistance.path != carTime.path) {
            cout << "en carro las rutas son diferentes" << endl;
        } else {
            cout << "en carro las rutas son iguales" << endl;
        }
    }

    if (trainTime.found && carTime.found) {
        if (trainTime.time < carTime.time) {
            cout << "el tren es mas rapido" << endl;
        } else if (carTime.time < trainTime.time) {
            cout << "el carro es mas rapido" << endl;
        } else {
            cout << "los dos tardan lo mismo" << endl;
        }
    }
}

int main() {
    Graph graph;
    HashTable hash;

    if (!loadData(graph, hash)) {
        return 1;
    }

    string option;

    while (true) {
        cout << "\nmenu" << endl;
        cout << "1. ciudades en orden alfabetico" << endl;
        cout << "2. lista de adyacencias" << endl;
        cout << "3. BFS y DFS" << endl;
        cout << "4. buscar rutas" << endl;
        cout << "5. salir" << endl;
        cout << "elige una opcion: ";

        if (!getline(cin, option))
            break;

        option = trim(option);

        if (option == "1") {
            showCities(graph);
        } else if (option == "2") {
            showAdjacency(graph, hash);
        } else if (option == "3") {
            showTraversals(graph, hash);
        } else if (option == "4") {
            findRoutes(graph, hash);
        } else if (option == "5") {
            cout << "listo, adios" << endl;
            break;
        } else {
            cout << "opcion invalida, intenta otra vez" << endl;
        }
    }

    return 0;
}
