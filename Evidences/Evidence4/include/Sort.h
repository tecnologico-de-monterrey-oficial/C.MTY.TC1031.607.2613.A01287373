 // Carolina Vildosola
#ifndef SORT_H
#define SORT_H

#include <vector>
#include <string>
#include "Utils.h"

using namespace std;

// compara los nombres sin acentos
inline bool compareNames(const string &a, const string &b, int &comparisons) {
    comparisons++;

    string nameA = normalize(a);
    string nameB = normalize(b);

    if (nameA == nameB) {
        return a < b;
    }

    return nameA < nameB;
}

// junta las dos partes ordenadas
inline void mergeNames(vector<string> &cities, int left, int mid,
                       int right, int &comparisons) {

    vector<string> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (compareNames(cities[j], cities[i], comparisons)) {
            temp.push_back(cities[j]);
            j++;
        } else {
            temp.push_back(cities[i]);
            i++;
        }
    }

    while (i <= mid) {
        temp.push_back(cities[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(cities[j]);
        j++;
    }

    for (int k = 0; k < temp.size(); k++) {
        cities[left + k] = temp[k];
    }
}

// divide el vector en partes más pequeñas
inline void mergeSort(vector<string> &cities, int left,
                      int right, int &comparisons) {

    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(cities, left, mid, comparisons);
    mergeSort(cities, mid + 1, right, comparisons);

    mergeNames(cities, left, mid, right, comparisons);
}

// ordena todas las ciudades
inline void sortCities(vector<string> &cities, int &comparisons) {
    comparisons = 0;

    if (!cities.empty()) {
        mergeSort(cities, 0, cities.size() - 1, comparisons);
    }
}

#endif
