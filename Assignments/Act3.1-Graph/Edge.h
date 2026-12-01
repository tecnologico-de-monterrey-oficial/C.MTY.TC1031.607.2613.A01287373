#pragma once
#include <string>

using namespace std;

template <typename T>
struct Edge {
    T source;
    T target;
    int weight;

    Edge() : source(), target(), weight(0) {};

    Edge(T s, T t, int w) {
        source = s;
        target = t;
        weight = w;
    }
};
