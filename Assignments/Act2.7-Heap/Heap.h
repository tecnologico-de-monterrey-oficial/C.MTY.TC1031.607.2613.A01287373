
//Carolina Vildósola Guzmán A01287373

ifndef Head.h
#define Head.h


template <typename T>
class Heap {
private:
    vector<T> heap;
public:
    Heap() 
    void push(T data);
    void print();

};

template <typename T>
void Heap<T>::push(T data) {
    // agrego el elemento al final de la lista
    // determino el indice del elemento agregado
    //encuntro el indice del padrre
    int father = (index - 1) / 2;
    //itero mientras el indice del padre sea mayor o igual a 0
    while (father >= 0) {

    //comparo si el valor del indice es mayor al del padre
    if (heap[index] > heap[father]) {

    //si es mayor
    //intercmabuo valores
    //hago que el indice sea igual al padre
    //calculo el nuevo padre

    // else

    //No es mayor
    // me salo de la funcion
   


}