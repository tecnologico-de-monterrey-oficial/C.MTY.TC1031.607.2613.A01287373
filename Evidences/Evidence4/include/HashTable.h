
// Carolina Vildosola
#ifndef HASHTABLE_H
#define HASHTABLE_H


#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

class HashTable {
private:
    struct Node {
        string key;
        int value;
    };

    vector<list<Node>> table;
    int m;
    int n;
    int rehashes;
    bool simple;

    // función hash
    int hash(string key) const {
        if (simple) {
            if (key.empty())
                return 0;

            return (unsigned char)key[0] % m;
        }

        int h = 0;

        for (unsigned char c : key) {
            h = (h * 31LL + c) % m;
        }

        return h;
    }

    // checar si es primo
    bool isPrime(int num) {
        if (num < 2)
            return false;

        for (int i = 2; i <= num / i; i++) {
            if (num % i == 0)
                return false;
        }

        return true;
    }

    int nextPrime(int num) {
        while (!isPrime(num)) {
            num++;
        }

        return num;
    }

    // aumentar el tamaño de la tabla
    void rehash() {
        vector<list<Node>> old = table;

        m = nextPrime(m * 2);

        table.clear();
        table.resize(m);

        for (int i = 0; i < old.size(); i++) {
            for (Node node : old[i]) {
                int pos = hash(node.key);
                table[pos].push_back(node);
            }
        }

        rehashes++;
    }

public:
    HashTable(bool useSimple = false) {
        m = 11;
        n = 0;
        rehashes = 0;
        simple = useSimple;

        table.resize(m);
    }

    // buscar una ciudad y contar comparaciones
    int search(string key, int &comparisons) const {
        comparisons = 0;

        int pos = hash(key);

        for (Node node : table[pos]) {
            comparisons++;

            if (node.key == key)
                return node.value;
        }

        return -1;
    }

    int search(string key) const {
        int comparisons;
        return search(key, comparisons);
    }

    // insertar sin repetir ciudades
    void insert(string key, int value) {
        if (search(key) != -1)
            return;

        int pos = hash(key);

        Node node;
        node.key = key;
        node.value = value;

        table[pos].push_back(node);
        n++;

        if (loadFactor() > 0.75) {
            rehash();
        }
    }

    double loadFactor() const {
        return (double)n / m;
    }

    int getM() const {
        return m;
    }

    int getN() const {
        return n;
    }

    int getRehashes() const {
        return rehashes;
    }

    int emptyBuckets() const {
        int empty = 0;

        for (int i = 0; i < m; i++) {
            if (table[i].empty())
                empty++;
        }

        return empty;
    }

    // encontrar la lista mas larga
    int longestList() const {
        int longest = 0;

        for (int i = 0; i < m; i++) {
            int size = table[i].size();

            if (size > longest)
                longest = size;
        }

        return longest;
    }

    double averageComparisons() const {
        if (n == 0)
            return 0;

        long long total = 0;

        for (int i = 0; i < m; i++) {
            for (Node node : table[i]) {
                int comparisons;
                search(node.key, comparisons);
                total += comparisons;
            }
        }

        return (double)total / n;
    }

    // mostrar estadísticas
    void printStats(ostream &out = cout) const {
        out << "tamaño de la tabla: " << m << endl;
        out << "elementos: " << n << endl;
        out << "factor de carga: " << loadFactor() << endl;
        out << "casillas vacias: " << emptyBuckets() << endl;
        out << "lista mas larga: " << longestList() << endl;
        out << "rehashes: " << rehashes << endl;
        out << "promedio de comparaciones: "
            << averageComparisons() << endl;
    }
};

#endif
