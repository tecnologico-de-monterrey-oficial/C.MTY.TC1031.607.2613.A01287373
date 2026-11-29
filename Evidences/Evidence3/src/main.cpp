
// carolina vildósola guzmán a01287373

#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#include <chrono>
#include <functional>
#include <cmath>
#include <sstream>

#include "../include/json.hpp"
#include "../include/Registro.h"
#include "../include/BST.h"
#include "../include/Heap.h"
#include "../include/HeapSort.h"

using namespace std;
using json = nlohmann::json;

// Leemos los registros del archivo
bool readFile(vector<Registro>& list, BST<uint32_t>& bst) {

    ifstream file("data/log607-3.json");

    if (!file.is_open()) {
        cout << "No se pudo abrir el archivo" << endl;
        return false;
    }

    json data;

    try {
        file >> data;
    } catch (const json::exception& e) {
        cout << "No se pudo leer el json" << endl;
        return false;
    }

    if (!data.is_array()) {
        cout << "El archivo no tiene una lista de registros" << endl;
        return false;
    }

    int total = 0;
    int valid = 0;
    int invalid = 0;

    cout << "\nLectura del archivo" << endl;

    // Recorremos los registros
    for (const auto& item : data) {

        total++;

        Registro reg;
        string reason;

        try {
            // Revisamos que esten todos los datos
            if (!item.is_object() ||
                !item.contains("month") ||
                !item.contains("day") ||
                !item.contains("year") ||
                !item.contains("time") ||
                !item.contains("ip") ||
                !item.contains("message")) {

                reason = "Faltan datos o el registro no es valido";

            } else if (!item["month"].is_string() ||
                       !item["day"].is_number_integer() ||
                       !item["year"].is_number_integer() ||
                       !item["time"].is_string() ||
                       !item["ip"].is_string() ||
                       !item["message"].is_string()) {

                reason = "Algun dato tiene un formato incorrecto";

            } else {

                reg.month = item["month"].get<string>();
                reg.day = item["day"].get<int>();
                reg.year = item["year"].get<int>();
                reg.time = item["time"].get<string>();
                reg.ip = item["ip"].get<string>();
                reg.message = item["message"].get<string>();

                if (reg.validate(reason)) {

                    // Agregamos el registro a la lista
                    list.push_back(reg);

                    // Agregamos la ip al arbol
                    bst.insert(reg.ipNumber);

                    valid++;
                    continue;
                }
            }

        } catch (const json::exception& e) {
            reason = "Error en los datos";
        }

        invalid++;

        cout << "Registro " << total
             << ": " << reason << endl;
    }

    file.close();

    cout << "\nReporte de lectura" << endl;
    cout << "Registros leidos: " << total << endl;
    cout << "Registros validos: " << valid << endl;
    cout << "Registros invalidos: " << invalid << endl;
    cout << "IPs diferentes: " << bst.size() << endl;
    cout << "Altura del BST: " << bst.height() << endl;

    return true;
}

// Leemos una opcion y revisamos que sea valida
int readOption(int minimum, int maximum) {
    string line;
    int option;
    char extra;

    while (getline(cin, line)) {
        stringstream input(line);

        if (input >> option &&
            !(input >> extra) &&
            option >= minimum &&
            option <= maximum) {
            return option;
        }

        cout << "Opcion no valida, intenta otra vez: ";
    }

    return -1;
}

// Ordenamos los registros
template <typename Compare>
void sortRecords(const vector<Registro>& list, string fileName) {

    if (list.empty()) {
        cout << "No hay registros para ordenar" << endl;
        return;
    }

    cout << "\nSi duplicamos los registros, cuantas comparaciones habra?" << endl;
    cout << "1. Las mismas" << endl;
    cout << "2. El doble" << endl;
    cout << "3. Un poco mas del doble" << endl;
    cout << "4. El cuadruple" << endl;
    cout << "Elige tu prediccion: ";

    int prediction = readOption(1, 4);

    if (prediction == -1) {
        return;
    }

    // Hacemos una copia de la lista original
    vector<Registro> copy = list;

    long long comparisons = 0;
    int height = 0;

    // Medimos el tiempo del ordenamiento
    auto start = chrono::steady_clock::now();

    heapSort<Registro, Compare>(copy, comparisons, height);

    auto end = chrono::steady_clock::now();

    double time = chrono::duration<double, milli>(
        end - start
    ).count();

    // Guardamos los registros ordenados
    ofstream file(fileName);

    if (!file.is_open()) {
        cout << "No se pudo crear el archivo" << endl;
        return;
    }

    for (int i = 0; i < copy.size(); i++) {
        file << copy[i].toString() << endl;
    }

    file.close();

    cout << "\nResultados del ordenamiento" << endl;
    cout << "Registros ordenados: " << copy.size() << endl;
    cout << "Tiempo: " << time << " ms" << endl;
    cout << "Comparaciones: " << comparisons << endl;
    cout << "Altura del heap: " << height << endl;
    cout << "Archivo guardado en: " << fileName << endl;

    // Duplicamos la lista para revisar la prediccion
    vector<Registro> doubleList = list;

    for (int i = 0; i < list.size(); i++) {
        doubleList.push_back(list[i]);
    }

    long long doubleComparisons = 0;
    int doubleHeight = 0;

    heapSort<Registro, Compare>(
        doubleList, doubleComparisons, doubleHeight
    );

    cout << "\nPrueba con el doble de registros" << endl;
    cout << "Registros: " << doubleList.size() << endl;
    cout << "Comparaciones: " << doubleComparisons << endl;

    if (comparisons == 0) {
        cout << "No hay suficientes comparaciones para evaluar" << endl;
        return;
    }

    double ratio = double(doubleComparisons) / comparisons;

    cout << "Las comparaciones aumentaron "
         << ratio << " veces" << endl;

    int result;

    if (ratio < 1.5) {
        result = 1;
    } else if (ratio <= 2.05) {
        result = 2;
    } else if (ratio < 3) {
        result = 3;
    } else {
        result = 4;
    }

    if (prediction == result) {
        cout << "La prediccion se cumplio" << endl;
    } else {
        cout << "La prediccion no se cumplio" << endl;
    }
}

// Convertimos el numero de nuevo a una ip
string ipToString(uint32_t number) {

    return to_string((number >> 24) & 255) + "." +
           to_string((number >> 16) & 255) + "." +
           to_string((number >> 8) & 255) + "." +
           to_string(number & 255);
}

// Guardamos la ip y sus apariciones
struct IPCount {
    uint32_t ip;
    int count;

    bool operator>(const IPCount& other) const {

        // Tiene prioridad la ip con mas apariciones
        if (count != other.count) {
            return count > other.count;
        }

        // Si hay empate tiene prioridad la ip menor
        return ip < other.ip;
    }
};

// Mostramos las 10 ips con mas apariciones
void top10(BST<uint32_t>& bst) {

    vector<pair<uint32_t, int>> ips = bst.inOrder();

    if (ips.empty()) {
        cout << "No hay ips para mostrar" << endl;
        return;
    }

    Heap<IPCount, greater<IPCount>> heap;

    // Agregamos las ips del arbol al MaxHeap
    for (int i = 0; i < ips.size(); i++) {

        IPCount data;

        data.ip = ips[i].first;
        data.count = ips[i].second;

        heap.push(data);
    }

    cout << "\nTop 10 de ips" << endl;

    int position = 1;
    int lastCount = 0;

    // Sacamos las primeras 10 ips
    while (!heap.empty() && position <= 10) {

        IPCount data = heap.pop();

        cout << position << ". "
             << ipToString(data.ip)
             << " - " << data.count
             << " apariciones" << endl;

        lastCount = data.count;
        position++;
    }

    // Revisamos si hay mas ips empatadas con el lugar 10
    int ties = 0;

    if (position == 11) {

        while (!heap.empty() &&
               heap.top().count == lastCount) {

            heap.pop();
            ties++;
        }
    }

    cout << "IPs empatadas fuera del top 10: "
         << ties << endl;
}

// Buscamos una ip en el BST
void searchIP(BST<uint32_t>& bst) {

    string ip;
    uint32_t number;

    cout << "\nIngresa la ip que quieres buscar: ";

    if (!getline(cin, ip)) {
        return;
    }

    if (!validIP(ip, number)) {
        cout << "IP invalida" << endl;
        return;
    }

    int comparisons = 0;

    int count = bst.search(number, comparisons);

    cout << "\nResultado de la busqueda" << endl;

    if (count > 0) {
        cout << "IP encontrada: " << ip << endl;
        cout << "Apariciones: " << count << endl;
    } else {
        cout << "No se encontro la ip" << endl;
    }

    cout << "Comparaciones: " << comparisons << endl;
    cout << "IPs diferentes: " << bst.size() << endl;
    cout << "Altura del BST: " << bst.height() << endl;

    if (bst.size() > 0) {

        int idealHeight = ceil(log2(bst.size()));

        cout << "Referencia ceil(log2(n)): "
             << idealHeight << endl;

        if (bst.height() > idealHeight) {
            cout << "El arbol tiene una altura mayor a la referencia"
                 << endl;
        } else {
            cout << "El arbol tiene una altura igual o menor a la referencia"
                 << endl;
        }
    }
}

// Comparamos la altura con un arbol de ips ordenadas
void compareTrees(BST<uint32_t>& bst) {

    vector<pair<uint32_t, int>> ips = bst.inOrder();

    BST<uint32_t> orderedBST;

    // El recorrido inOrder ya tiene las ips ordenadas
    for (int i = 0; i < ips.size(); i++) {
        orderedBST.insert(ips[i].first);
    }

    cout << "\nComparacion de arboles" << endl;
    cout << "IPs diferentes: " << bst.size() << endl;
    cout << "Altura del BST original: "
         << bst.height() << endl;
    cout << "Altura del BST con ips ordenadas: "
         << orderedBST.height() << endl;
}

int main() {

    vector<Registro> list;
    BST<uint32_t> bst;

    // Leemos el archivo y creamos el arbol
    if (!readFile(list, bst)) {
        return 1;
    }

    int option = 0;

    do {

        cout << "\nMenu principal" << endl;
        cout << "1. Ordenar de mayor a menor" << endl;
        cout << "2. Ordenar de menor a mayor" << endl;
        cout << "3. Top 10 de ips" << endl;
        cout << "4. Buscar una ip" << endl;
        cout << "5. Salir" << endl;
        cout << "Elige una opcion: ";

        option = readOption(1, 5);

        if (option == -1) {
            break;
        }

        switch (option) {

            case 1:
                cout << "\nOrdenamiento con MaxHeap" << endl;

                sortRecords<greater<Registro>>(
                    list, "out/output607-1.out"
                );

                break;

            case 2:
                cout << "\nOrdenamiento con MinHeap" << endl;

                sortRecords<less<Registro>>(
                    list, "out/output607-2.out"
                );

                break;

            case 3:
                top10(bst);
                break;

            case 4:
                searchIP(bst);
                compareTrees(bst);
                break;

            case 5:
                cout << "Saliendo del programa" << endl;
                break;
        }

    } while (option != 5);

    return 0;
}
