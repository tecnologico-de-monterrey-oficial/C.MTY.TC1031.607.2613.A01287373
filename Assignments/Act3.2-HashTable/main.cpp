// caro vildosola a01287373


#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;

// funciones hash
int hashMatricula(string k, int m, int tipo = 0) {
    if (tipo == 0) {
        return stoi(k.substr(1)) % m;
    }

    int h = 0;
    int base = 31;

    // mi funcion usa una base diferente
    if (tipo == 2) {
        base = 37;
    }

    for (char c : k) {
        h = (h * base + c) % m;
    }

    return h;
}

class TablaEncadenamiento {
private:
    vector<list<string>> tabla;
    int m;
    int n;
    int tipo;

public:
    TablaEncadenamiento(int tam, int funcion = 0) {
        m = tam;
        n = 0;
        tipo = funcion;
        tabla.resize(m);
    }

    bool buscar(string k, int &comparaciones) {
        int h = hashMatricula(k, m, tipo);
        comparaciones = 0;

        for (string dato : tabla[h]) {
            comparaciones++;

            if (dato == k) {
                return true;
            }
        }

        return false;
    }

    bool insertar(string k, int &comparaciones, int &pos) {
        pos = hashMatricula(k, m, tipo);

        if (buscar(k, comparaciones)) {
            return false;
        }

        tabla[pos].push_back(k);
        n++;
        return true;
    }

    // elimina la matrícula de su lista
    bool eliminar(string k) {
        int h = hashMatricula(k, m, tipo);

        for (auto it = tabla[h].begin(); it != tabla[h].end(); it++) {
            if (*it == k) {
                tabla[h].erase(it);
                n--;
                return true;
            }
        }

        return false;
    }

    void imprimir(ostream &out) {
        for (int i = 0; i < m; i++) {
            out << "[" << i << "] ";

            if (tabla[i].empty()) {
                out << "-";
            } else {
                bool primero = true;

                for (string k : tabla[i]) {
                    if (!primero) {
                        out << " -> ";
                    }

                    out << k;
                    primero = false;
                }
            }

            out << endl;
        }
    }

    int vacias() {
        int total = 0;

        for (int i = 0; i < m; i++) {
            if (tabla[i].empty()) {
                total++;
            }
        }

        return total;
    }

    int listaMasLarga() {
        int mayor = 0;

        for (int i = 0; i < m; i++) {
            mayor = max(mayor, (int)tabla[i].size());
        }

        return mayor;
    }

    double promedio() {
        int total = 0;

        for (int i = 0; i < m; i++) {
            for (string k : tabla[i]) {
                int comparaciones;
                buscar(k, comparaciones);
                total += comparaciones;
            }
        }

        if (n == 0) {
            return 0;
        }

        return (double)total / n;
    }

    void estadisticas(ostream &out) {
        int colisiones = 0;

        for (int i = 0; i < m; i++) {
            if (tabla[i].size() > 1) {
                colisiones += tabla[i].size() - 1;
            }
        }

        out << fixed << setprecision(2);
        out << "n: " << n << endl;
        out << "m: " << m << endl;
        out << "factor de carga: " << (double)n / m << endl;
        out << "vacias: " << vacias() << endl;
        out << "colisiones: " << colisiones << endl;
        out << "lista mas larga: " << listaMasLarga() << endl;
        out << "promedio de comparaciones: " << promedio() << endl;
    }

    // cambia el tamaño y vuelve a insertar los datos
    void rehash(int nuevoM) {
        vector<list<string>> anterior = tabla;

        m = nuevoM;
        n = 0;
        tabla.clear();
        tabla.resize(m);

        for (auto lista : anterior) {
            for (string k : lista) {
                int comparaciones, pos;
                insertar(k, comparaciones, pos);
            }
        }
    }
};

enum Estado {
    VACIA,
    OCUPADA,
    BORRADA
};

struct Casilla {
    string matricula;
    Estado estado = VACIA;
};

class TablaSondeoLineal {
private:
    vector<Casilla> tabla;
    int m;
    int n;
    int tipo;
    bool lapidas;

public:
    TablaSondeoLineal(int tam, int funcion = 0, bool usarLapidas = true) {
        m = tam;
        n = 0;
        tipo = funcion;
        lapidas = usarLapidas;
        tabla.resize(m);
    }

    int buscar(string k, int &sondeos) {
        int h = hashMatricula(k, m, tipo);
        sondeos = 0;

        for (int i = 0; i < m; i++) {
            int pos = (h + i) % m;
            sondeos++;

            if (tabla[pos].estado == VACIA) {
                return -1;
            }

            if (tabla[pos].estado == OCUPADA &&
                tabla[pos].matricula == k) {
                return pos;
            }
        }

        return -1;
    }

    bool insertar(string k, int &sondeos, int &pos) {
        int h = hashMatricula(k, m, tipo);
        int primeraBorrada = -1;
        sondeos = 0;
        pos = -1;

        for (int i = 0; i < m; i++) {
            int actual = (h + i) % m;
            sondeos++;

            // revisa que no este repetida
            if (tabla[actual].estado == OCUPADA &&
                tabla[actual].matricula == k) {
                pos = actual;
                return false;
            }

            // guarda la primera lapida pero sigue buscando
            if (tabla[actual].estado == BORRADA &&
                primeraBorrada == -1) {
                primeraBorrada = actual;
            }

            if (tabla[actual].estado == VACIA) {
                if (primeraBorrada != -1) {
                    pos = primeraBorrada;
                } else {
                    pos = actual;
                }

                break;
            }
        }

        if (pos == -1) {
            pos = primeraBorrada;
        }

        if (pos == -1) {
            return false;
        }

        tabla[pos].matricula = k;
        tabla[pos].estado = OCUPADA;
        n++;

        return true;
    }

    bool eliminar(string k) {
        int sondeos;
        int pos = buscar(k, sondeos);

        if (pos == -1) {
            return false;
        }

        tabla[pos].matricula = "";

        // modo con y sin lápidas
        if (lapidas) {
            tabla[pos].estado = BORRADA;
        } else {
            tabla[pos].estado = VACIA;
        }

        n--;
        return true;
    }

    void imprimir(ostream &out) {
        for (int i = 0; i < m; i++) {
            out << "[" << i << "] ";

            if (tabla[i].estado == VACIA) {
                out << "VACIA";
            } else if (tabla[i].estado == BORRADA) {
                out << "BORRADA";
            } else {
                string k = tabla[i].matricula;

                out << k << " (h="
                    << hashMatricula(k, m, tipo) << ")";
            }

            out << endl;
        }
    }

    int vacias() {
        int total = 0;

        for (Casilla c : tabla) {
            if (c.estado == VACIA) {
                total++;
            }
        }

        return total;
    }

    int borradas() {
        int total = 0;

        for (Casilla c : tabla) {
            if (c.estado == BORRADA) {
                total++;
            }
        }

        return total;
    }

    int bloqueMasLargo() {
        int mayor = 0;
        int actual = 0;

        // revisa tambien si el bloque cruza al inicio
        for (int i = 0; i < 2 * m; i++) {
            if (tabla[i % m].estado != VACIA) {
                actual++;
                mayor = max(mayor, actual);
            } else {
                actual = 0;
            }
        }

        return min(mayor, m);
    }

    double promedio() {
        int total = 0;

        for (Casilla c : tabla) {
            if (c.estado == OCUPADA) {
                int sondeos;
                buscar(c.matricula, sondeos);
                total += sondeos;
            }
        }

        if (n == 0) {
            return 0;
        }

        return (double)total / n;
    }

    void estadisticas(ostream &out) {
        int colisiones = 0;

        for (int i = 0; i < m; i++) {
            if (tabla[i].estado == OCUPADA) {
                int h = hashMatricula(tabla[i].matricula, m, tipo);

                if (i != h) {
                    colisiones++;
                }
            }
        }

        out << fixed << setprecision(2);
        out << "n: " << n << endl;
        out << "m: " << m << endl;
        out << "factor de carga: " << (double)n / m << endl;
        out << "vacias: " << vacias() << endl;
        out << "colisiones: " << colisiones << endl;
        out << "borradas: " << borradas() << endl;
        out << "bloque mas largo: " << bloqueMasLargo() << endl;
        out << "promedio de sondeos: " << promedio() << endl;
    }

    // las lapidas no se pasan a la nueva tabla
    void rehash(int nuevoM) {
        if (nuevoM < n || nuevoM <= 0) {
            return;
        }

        vector<Casilla> anterior = tabla;

        m = nuevoM;
        n = 0;
        tabla.clear();
        tabla.resize(m);

        for (Casilla c : anterior) {
            if (c.estado == OCUPADA) {
                int sondeos, pos;
                insertar(c.matricula, sondeos, pos);
            }
        }
    }
};

// imprime las tablas y estadísticas
void mostrar(TablaEncadenamiento &e, TablaSondeoLineal &s,
             ostream &outE, ostream &outS) {
    outE << "encadenamiento" << endl;
    e.imprimir(outE);
    e.estadisticas(outE);

    outS << "sondeo lineal" << endl;
    s.imprimir(outS);
    s.estadisticas(outS);
}

// ejecuta los pasos de la actividad
void ejecutar(vector<string> alumnos, ostream &outE, ostream &outS) {
    TablaEncadenamiento e(31);
    TablaSondeoLineal s(31);
    TablaSondeoLineal sinLapidas(31, 0, false);

    int comparaciones, sondeos, pos;

    outE << "\npaso 1: cargar alumnos" << endl;
    outS << "\npaso 1: cargar alumnos" << endl;

    for (string k : alumnos) {
        e.insertar(k, comparaciones, pos);
        s.insertar(k, sondeos, pos);
        sinLapidas.insertar(k, sondeos, pos);
    }

    mostrar(e, s, outE, outS);

    double promedioE = e.promedio();
    double promedioS = s.promedio();

    // paso 2: bajas
    vector<string> bajas = {
        "A01287161",
        "A01287044",
        "A00844802"
    };

    outE << "\npaso 2: bajas" << endl;
    outS << "\npaso 2: bajas" << endl;

    for (string k : bajas) {
        e.eliminar(k);
        s.eliminar(k);
        sinLapidas.eliminar(k);
    }

    e.imprimir(outE);
    s.imprimir(outS);

    // paso 3: búsquedas
    vector<string> busquedas = {
        "A01724225",
        "A00846007",
        "A00844457",
        "A00845422",
        "A00843645",
        "A01287161"
    };

    outE << "\npaso 3: busquedas" << endl;
    outS << "\npaso 3: busquedas" << endl;

    int fallas = 0;

    for (string k : busquedas) {
        bool encontrado = e.buscar(k, comparaciones);

        outE << k << ": "
             << (encontrado ? "encontrada" : "no encontrada")
             << ", comparaciones: " << comparaciones << endl;

        pos = s.buscar(k, sondeos);

        outS << k << ": "
             << (pos != -1 ? "encontrada" : "no encontrada")
             << ", casilla: " << pos
             << ", sondeos: " << sondeos << endl;

        int posSin = sinLapidas.buscar(k, sondeos);

        outS << "sin lapidas: "
             << (posSin != -1 ? "encontrada" : "no encontrada")
             << ", casilla: " << posSin
             << ", sondeos: " << sondeos << endl;

        if (pos != -1 && posSin == -1) {
            fallas++;
        }
    }

    outS << "fallas sin lapidas: " << fallas << endl;

    // paso 4: altas
    vector<string> altas = {
        "A00846007",
        "A01700026",
        "A01287161",
        "A01700009"
    };

    outE << "\npaso 4: altas" << endl;
    outS << "\npaso 4: altas" << endl;

    for (string k : altas) {
        bool insertada = e.insertar(k, comparaciones, pos);

        outE << k << ": "
             << (insertada ? "insertada" : "rechazada")
             << ", casilla: " << pos
             << ", comparaciones: " << comparaciones << endl;

        insertada = s.insertar(k, sondeos, pos);

        outS << k << ": "
             << (insertada ? "insertada" : "rechazada")
             << ", casilla: " << pos
             << ", sondeos: " << sondeos << endl;
    }

    // paso 5: compara los promedios
    outE << "\npaso 5: estadisticas" << endl;
    outS << "\npaso 5: estadisticas" << endl;

    e.estadisticas(outE);
    s.estadisticas(outS);

    outE << "promedio anterior: " << promedioE << endl;
    outE << "promedio actual: " << e.promedio() << endl;

    outS << "promedio anterior: " << promedioS << endl;
    outS << "promedio actual: " << s.promedio() << endl;

    // paso 6: rehash
    outE << "\npaso 6: rehash a 67" << endl;
    outS << "\npaso 6: rehash a 67" << endl;

    e.rehash(67);
    s.rehash(67);

    mostrar(e, s, outE, outS);
}

// compara las tres funciones con los alumnos originales
void compararFunciones(vector<string> alumnos) {
    string nombres[] = {
        "numero mod m",
        "polinomial base 31",
        "mi funcion base 37"
    };

    int tamanos[] = {31, 67};

    cout << "\ncomparacion de funciones hash" << endl;

    cout << "funcion | m | vacias enc. | vacias sondeo"
         << " | lista mas larga | bloque mas largo" << endl;

    for (int tipo = 0; tipo < 3; tipo++) {
        for (int m : tamanos) {
            TablaEncadenamiento e(m, tipo);
            TablaSondeoLineal s(m, tipo);

            int costo, pos;

            for (string k : alumnos) {
                e.insertar(k, costo, pos);
                s.insertar(k, costo, pos);
            }

            cout << nombres[tipo] << " | "
                 << m << " | "
                 << e.vacias() << " | "
                 << s.vacias() << " | "
                 << e.listaMasLarga() << " | "
                 << s.bloqueMasLargo() << endl;
        }
    }
}

int main() {
    ifstream archivo("Students.csv");

    if (!archivo.is_open()) {
        cout << "no se pudo abrir Students.csv" << endl;
        return 1;
    }

    vector<string> alumnos;
    string k;

    // lee las matriculas en el orden del csv
    while (getline(archivo, k)) {
        if (!k.empty() && k.back() == '\r') {
            k.pop_back();
        }

        if (k.size() == 9 && k[0] == 'A' &&
            k.substr(1).find_first_not_of("0123456789") == string::npos) {
            alumnos.push_back(k);
        }
    }

    archivo.close();

    if (alumnos.size() != 28) {
        cout << "el csv debe tener 28 matriculas" << endl;
        return 1;
    }

    ofstream outE("encadenamiento.out");
    ofstream outS("sondeo.out");

    if (!outE.is_open() || !outS.is_open()) {
        cout << "no se pudieron crear los archivos out" << endl;
        return 1;
    }

    ejecutar(alumnos, outE, outS);

    outE.close();
    outS.close();

    // muestra los mismos resultados en pantalla
    ifstream resultadoE("encadenamiento.out");
    ifstream resultadoS("sondeo.out");

    cout << resultadoE.rdbuf() << endl;
    cout << resultadoS.rdbuf() << endl;

    compararFunciones(alumnos);

    cout << "\nlisto, se generaron los archivos out" << endl;

    return 0;
}
