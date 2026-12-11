#include "ArbolBinario.h"
#include <iostream>
using namespace std;


// Función auxiliar recursiva para insertar un nodo en el árbol
void insertarRecursivo(Nodo*& nodo, Carta carta) {
    if (nodo == nullptr) {
        nodo = new Nodo();
        nodo->carta = carta;
        return;
    }

    if (carta.Valor < nodo->carta.Valor) {
        insertarRecursivo(nodo->izq, carta);
    } else {
        insertarRecursivo(nodo->der, carta);
    }
}


// Función auxiliar recursiva apra imprimir el árbol en in-orden (ordenado).
void recorridoInordenRecursivo(Nodo* nodo) {
    if (nodo == nullptr) {
        return;
    }
    recorridoInordenRecursivo(nodo->izq);
    cout << nodo->carta.Categoria << nodo->carta.Palo << " ";
    recorridoInordenRecursivo(nodo->der);
}

// Función auxiliar recursiva apra liberar la memoria de todos los nodos.
void destruirRecursivo(Nodo* nodo) {
    if (nodo == nullptr) {
        return;
    }
    destruirRecursivo(nodo->izq);
    destruirRecursivo(nodo->der);
    delete nodo;
}


// Constructor que inicializa la raiz como nula.
ArbolBinario::ArbolBinario() {
    raiz = nullptr;
}


// El destructor que llama a la función recursiva para borrar el árbol.
ArbolBinario::~ArbolBinario() {
    destruirRecursivo(raiz);
}


// Función para insertar una carta.
void ArbolBinario::insertar(Carta carta) {
    insertarRecursivo(raiz, carta);
}


// Función para imprimir el recorrido in-orden.
void ArbolBinario::recorridoInorden() {
    recorridoInordenRecursivo(raiz);
}