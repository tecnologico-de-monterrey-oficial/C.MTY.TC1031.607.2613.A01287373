// caro vildósola a01287373
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "../include/HashTable.h"
#include "../include/MinHeap.h"
#include "../include/Graph.h"
#include "../include/Sort.h"
#include "../include/Utils.h"

using namespace std;

int passed = 0;
int failed = 0;

// comparar el resultado con lo esperado
void check(string name, bool correct) {
    cout << name << ": ";

    if (correct) {
        cout << "ok" << endl;
        passed++;
    } else {
        cout << "error" << endl;
        failed++;
    }
}

void testHash() {
    cout << "\npruebas hash" << endl;

    HashTable hash;

    hash.insert("madrid", 0);
    hash.insert("barcelona", 1);
    hash.insert("malaga", 2);

    check("buscar madrid", hash.search("madrid") == 0);
    check("buscar barcelona", hash.search("barcelona") == 1);
    check("ciudad inexistente", hash.search("otra") == -1);

    hash.insert("madrid", 10);

    check("no insertar duplicados",
          hash.getN() == 3 && hash.search("madrid") == 0);

    for (int i = 0; i < 10; i++) {
        hash.insert("ciudad" + to_string(i), i + 3);
    }

    check("rehash", hash.getM() == 23);
    check("elementos despues del rehash", hash.getN() == 13);
    check("buscar despues del rehash", hash.search("malaga") == 2);
    check("factor de carga", hash.loadFactor() <= 0.75);

    // las dos claves empiezan con la misma letra
    HashTable collision(true);

    collision.insert("madrid", 0);
    collision.insert("malaga", 1);

    int comparisons;
    int result = collision.search("malaga", comparisons);

    check("colisiones", collision.longestList() == 2);
    check("comparaciones", result == 1 && comparisons == 2);
}

void testHeap() {
    cout << "\npruebas min heap" << endl;

    MinHeap heap;

    heap.push(0, 20);
    heap.push(1, 5);
    heap.push(2, 10);
    heap.push(3, 2);

    check("tamaño del heap", heap.size() == 4);
    check("top", heap.top().cost == 2);

    check("primer pop", heap.pop().cost == 2);
    check("segundo pop", heap.pop().cost == 5);
    check("tercer pop", heap.pop().cost == 10);
    check("cuarto pop", heap.pop().cost == 20);
    check("heap vacio", heap.empty());

    heap.push(3, 10);
    heap.push(1, 10);

    check("empate de costos", heap.pop().vertex == 1);
}

void testSort() {
    cout << "\npruebas de ordenamiento" << endl;

    vector<string> cities = {
        "Östersund", "Madrid", "Málaga", "Barcelona"
    };

    vector<string> expected = {
        "Barcelona", "Madrid", "Málaga", "Östersund"
    };

    int comparisons;

    sortCities(cities, comparisons);

    check("merge sort", cities == expected);
    check("contador de comparaciones", comparisons > 0);

    vector<string> empty;
    sortCities(empty, comparisons);

    check("vector vacio", empty.empty() && comparisons == 0);
}

void testUtils() {
    cout << "\npruebas de validacion" << endl;

    check("normalizar Malaga", normalize("Málaga") == "malaga");
    check("normalizar Ostersund",
          normalize("Östersund") == "ostersund");

    check("mayusculas y espacios",
          normalize("  MADRID  ") == "madrid");

    int minutes;
    int distance;

    check("tiempo valido",
          validTime("2:30", minutes) && minutes == 150);

    check("duracion mayor a 24 horas",
          validTime("25:10", minutes) && minutes == 1510);

    check("tiempo invalido", !validTime("2:70", minutes));
    check("distancia invalida", !validDistance("-5", distance));
    check("distancia cero", !validDistance("0", distance));

    check("formato de tiempo", formatTime(150) == "2:30");

    Ruta route;
    string error;

    check("ruta valida",
          validateRoute(
              splitCSV("A,B,1:00,100,2:00,150"),
              route, error));

    check("medio inexistente",
          validateRoute(
              splitCSV("A,B,,,2:00,150"),
              route, error) && route.trainTime == -1);

    check("ruta incompleta",
          !validateRoute(
              splitCSV("A,B,1:00,,2:00,150"),
              route, error));

    check("misma ciudad",
          !validateRoute(
              splitCSV("A,A,1:00,100,2:00,150"),
              route, error));

    check("sin conexiones",
          !validateRoute(
              splitCSV("A,B,,,,"),
              route, error));

    check("campos incorrectos",
          !validateRoute(
              splitCSV("A,B,1:00"),
              route, error));

    vector<Ruta> routes;

    validateRoute(
        splitCSV("A,B,1:00,100,2:00,150"),
        route, error);

    routes.push_back(route);

    check("ruta duplicada", isDuplicate(routes, route));
}

void testGraph() {
    cout << "\npruebas del grafo" << endl;

    Graph graph;

    int a = graph.addVertex("A", "a");
    int b = graph.addVertex("B", "b");
    int c = graph.addVertex("C", "c");
    int d = graph.addVertex("D", "d");
    int e = graph.addVertex("E", "e");

    // grafo pequeño con resultados conocidos
    graph.addEdge(a, c, 20, 20, 15, 30);
    graph.addEdge(a, b, 5, 10, 10, 10);
    graph.addEdge(b, c, 5, 3, 10, 10);
    graph.addEdge(b, d, 2, 30, 20, 30);
    graph.addEdge(c, d, 10, 4, 5, 5);
    graph.addEdge(d, e, -1, -1, 5, 10);

    graph.sortNeighbors();

    check("arista existente", graph.hasEdge(a, b));
    check("grafo dirigido", !graph.hasEdge(b, a));

    vector<int> levels;

    vector<int> bfs = graph.BFS(a, levels);
    vector<int> dfs = graph.DFS(a);

    vector<int> expectedBFS = {a, b, c, d, e};
    vector<int> expectedDFS = {a, b, c, d, e};
    vector<int> expectedLevels = {0, 1, 1, 2, 3};

    check("BFS", bfs == expectedBFS);
    check("niveles BFS", levels == expectedLevels);
    check("DFS", dfs == expectedDFS);

    // ruta mas corta en tren
    RouteResult shortest = graph.dijkstra(a, d, true, false);

    vector<int> expectedShortest = {a, b, c, d};

    check("dijkstra distancia",
          shortest.found && shortest.distance == 17);

    check("camino por distancia",
          shortest.path == expectedShortest);

    check("tiempo de ruta corta", shortest.time == 20);
    check("tramos de ruta corta", shortest.segments == 3);

    // ruta mas rapida en tren
    RouteResult fastest = graph.dijkstra(a, d, true, true);

    vector<int> expectedFastest = {a, b, d};

    check("dijkstra tiempo",
          fastest.found && fastest.time == 7);

    check("camino por tiempo",
          fastest.path == expectedFastest);

    check("distancia de ruta rapida", fastest.distance == 40);

    check("rutas diferentes", shortest.path != fastest.path);

    check("pop descartados", shortest.discarded > 0);

    check("contador push y pop",
          shortest.pushes == shortest.pops);

    check("contador relajaciones",
          shortest.pushes == shortest.relaxations + 1);

    RouteResult car = graph.dijkstra(a, e, false, false);

    check("ruta en carro", car.found && car.distance == 35);

    RouteResult noTrain = graph.dijkstra(a, e, true, false);

    check("sin ruta en tren", !noTrain.found);

    RouteResult noRoute = graph.dijkstra(e, a, false, false);

    check("sin ruta de regreso", !noRoute.found);
}

// experimento con las dos funciones hash
bool hashExperiment() {
    cout << "\nexperimento de funciones hash" << endl;

    ifstream file("data/EuropeCities2026.csv");

    if (!file.is_open()) {
        cout << "no se pudo abrir el csv" << endl;
        return false;
    }

    HashTable polynomial;
    HashTable simple(true);

    vector<Ruta> routes;
    string line;

    getline(file, line);

    while (getline(file, line)) {
        Ruta route;
        string error;

        if (!validateRoute(splitCSV(line), route, error))
            continue;

        if (isDuplicate(routes, route))
            continue;

        routes.push_back(route);
    }

    file.close();

    string prediction;

    cout << "prediccion de lista mas larga con base 31: ";

    if (!getline(cin, prediction))
        return false;

    cout << "prediccion con el primer caracter: ";

    if (!getline(cin, prediction))
        return false;

    // insertar las mismas ciudades en las dos tablas
    for (Ruta route : routes) {
        string origin = normalize(route.origin);
        string destination = normalize(route.destination);

        if (polynomial.search(origin) == -1) {
            int index = polynomial.getN();

            polynomial.insert(origin, index);
            simple.insert(origin, index);
        }

        if (polynomial.search(destination) == -1) {
            int index = polynomial.getN();

            polynomial.insert(destination, index);
            simple.insert(destination, index);
        }
    }

    cout << "\nhash polinomial base 31" << endl;
    polynomial.printStats();

    cout << "\nhash con el primer caracter" << endl;
    simple.printStats();

    check("mismos elementos",
          polynomial.getN() == simple.getN());

    check("mismo tamaño final",
          polynomial.getM() == simple.getM());

    return true;
}

int main() {
    testHash();
    testHeap();
    testSort();
    testUtils();
    testGraph();

    bool experimentDone = hashExperiment();

    cout << "\nresultados" << endl;
    cout << "pruebas correctas: " << passed << endl;
    cout << "pruebas incorrectas: " << failed << endl;

    if (failed == 0 && experimentDone) {
        cout << "todo bien" << endl;
        return 0;
    }

    cout << "hay cosas pendientes por revisar" << endl;

    return 1;
}
