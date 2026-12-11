#ifndef ARBOLBINARIO_H
#define ARBOLBINARIO_H
#include "Nodo.h"

class ArbolBinario {
    private:
    Nodo* raiz; //puntero al nodo raíz del árbol.

    public:
    //constructor.
    ArbolBinario();

    //destructor.
    ~ArbolBinario();


//insertar una nueva carta en el árbol, manteniendo el orden.
    void insertar (Carta carta);

// muestra el árbol en recorrido in.orden (ordenado por valor).
    void recorridoInorden();

    

};

#endif