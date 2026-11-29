
//carolina vildósola guzmán a01287373
#pragma once

template <typename T>
struct NodeT {
    T data;
    int count;
    NodeT<T>* left;
    NodeT<T>* right;

    // Constructor del nodo
    NodeT(const T& value) {
        data = value;
        count = 1;
        left = nullptr;
        right = nullptr;
    }
};
