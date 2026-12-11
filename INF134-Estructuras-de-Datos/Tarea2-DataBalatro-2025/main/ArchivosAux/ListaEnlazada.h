#ifndef LISTAENLAZADA_H
#define LISTAENLAZADA_H
#include "Nodo.h"

class ListaEnlazada {
    private:
    Nodo* head; // Puntero al primer nodo de la lista.

    public:

// Constructor.
    ListaEnlazada();

// Destructor.
    ~ListaEnlazada();

// Inserta una carta al final.
    void insertar(Carta carta);

// Elimina una carta por su índice.
    void eliminar(int indice);

// Obtiene una carta por su índice.    
    Carta obtener(int indice);

// Muestra la lista.    
    void mostrar();

// Vacía la lista y libera memoria.
    void vaciar();

// Devuelve la cnatidad de elementos en la lista.   
    int length();
};

#endif
