#ifndef NODO_H
#define NODO_H
#include "Carta.h"

// Estructura básica de un árbol.
struct Nodo {
    Carta carta;
    Nodo* sig = nullptr;
    Nodo* izq = nullptr;
    Nodo* der = nullptr;
};

#endif
