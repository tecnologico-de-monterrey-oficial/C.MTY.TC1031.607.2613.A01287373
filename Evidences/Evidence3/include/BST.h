

//carolina vildósola guzmán a01287373
#ifndef BST_H
#define BST_H

#include <vector>
#include <utility>
#include "NodeT.h"

template <typename T>
class BST {
private:
    NodeT<T>* root;
    int nodes;

    int heightTree(NodeT<T>* node);
    void inOrder(NodeT<T>* node,
                 std::vector<std::pair<T, int>>& list);
    void clear(NodeT<T>* node);

public:
    BST();
    ~BST();

    void insert(T data);
    int search(T data, int& comparisons);
    int size();
    int height();
    std::vector<std::pair<T, int>> inOrder();
};

// Constructor
template <typename T>
BST<T>::BST() {
    root = nullptr;
    nodes = 0;
}

// Insertar un dato
template <typename T>
void BST<T>::insert(T data) {
    // Validamos si el arbol esta vacio
    if (root == nullptr) {
        root = new NodeT<T>(data);
        nodes++;
        return;
    }

    NodeT<T>* aux = root;
    NodeT<T>* father = root;

    while (aux != nullptr) {
        // Si el dato ya existe aumentamos su contador
        if (aux->data == data) {
            aux->count++;
            return;
        }

        father = aux;

        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }

    // Insertamos el nuevo nodo
    if (data < father->data) {
        father->left = new NodeT<T>(data);
    } else {
        father->right = new NodeT<T>(data);
    }

    nodes++;
}

// Buscar un dato y regresar sus apariciones
template <typename T>
int BST<T>::search(T data, int& comparisons) {
    comparisons = 0;
    NodeT<T>* aux = root;

    while (aux != nullptr) {
        comparisons++;

        if (aux->data == data) {
            return aux->count;
        }

        comparisons++;

        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }

    // No se encontro el dato
    return 0;
}

// Cantidad de nodos diferentes
template <typename T>
int BST<T>::size() {
    return nodes;
}

// Altura del arbol
template <typename T>
int BST<T>::height() {
    return heightTree(root);
}

template <typename T>
int BST<T>::heightTree(NodeT<T>* node) {
    if (node == nullptr) {
        return 0;
    }

    int leftHeight = heightTree(node->left);
    int rightHeight = heightTree(node->right);

    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    }

    return rightHeight + 1;
}

// Recorrido in Order
template <typename T>
void BST<T>::inOrder(
    NodeT<T>* node,
    std::vector<std::pair<T, int>>& list) {

    if (node != nullptr) {
        inOrder(node->left, list);

        // Guardamos el dato y sus apariciones
        list.push_back(
            std::make_pair(node->data, node->count)
        );

        inOrder(node->right, list);
    }
}

template <typename T>
std::vector<std::pair<T, int>> BST<T>::inOrder() {
    std::vector<std::pair<T, int>> list;
    inOrder(root, list);
    return list;
}

// Liberamos la memoria del arbol
template <typename T>
void BST<T>::clear(NodeT<T>* node) {
    if (node != nullptr) {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

template <typename T>
BST<T>::~BST() {
    clear(root);
}

#endif