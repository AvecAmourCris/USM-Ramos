#include "ListaEnlazada.h"
#include <iostream>

using namespace std;

//constructor, incializa la lista como vacía.
ListaEnlazada::ListaEnlazada() {
   head = nullptr;
}

//destructor, llama a vaciar para liberar la memoria.
ListaEnlazada::~ListaEnlazada() {
    vaciar();
}

//inserta una carta al final de la lista.
void ListaEnlazada::insertar(Carta carta) {
    Nodo* nuevoNodo = new Nodo();
    nuevoNodo->carta = carta;
    nuevoNodo->sig = nullptr;

    if (head == nullptr) {
        head = nuevoNodo;
    } else {
        Nodo* actual = head;
        while (actual->sig != nullptr) {
            actual = actual->sig;
        }
        actual->sig = nuevoNodo;
    }
}

// muestra la lista
void ListaEnlazada::mostrar() {
    Nodo* actual = head;
    if (actual == nullptr) {
        cout << "La lista está vacía." << endl;
        return;
    }
    cout << "Inicio -> ";
    while (actual != nullptr) {
        cout << "[Carta] -> ";
        actual = actual->sig;
    }
    cout << "NULL" << endl;
}


//devuelve la carta en un índice específico.
Carta ListaEnlazada::obtener(int indice) {
    Nodo* actual = head;
    int posActual = 0;

    while (actual != nullptr && posActual < indice) {
        actual = actual->sig;
        posActual++;
    }

    if (actual != nullptr) {
        return actual->carta;
    } else {
        // Devuelve una carta vacía si el indice está fuera del rango
        return Carta();
    }
} 

// Elimina el nodo de un indice específico
void ListaEnlazada::eliminar(int indice) {
    if (head == nullptr) {
        return;
    }

    Nodo* nodoEliminar = nullptr;

// Caso donde  se busque eliminar la cabeza.
    if (indice == 0) {
        nodoEliminar = head;
        head = head->sig;
    } else {
// Caso donde se busque el nodo anterior al que se va a eliminar.
        Nodo* anterior = head;
        int posActual = 0;

        while (anterior != nullptr && posActual < indice - 1) {
            anterior = anterior->sig;
            posActual++;
        }
// Si el índice es válido

        if (anterior != nullptr && anterior->sig != nullptr) {
            nodoEliminar = anterior->sig;
            anterior->sig = nodoEliminar->sig;
        } else {
            return;
        }
    }
    delete nodoEliminar; //libera la memoria
}

//Elimina todos los nodos de la lista
void ListaEnlazada::vaciar() {
    Nodo* actual = head;
    Nodo* siguiente = nullptr;

    while (actual != nullptr) {
        siguiente = actual->sig;
        delete actual;
        actual = siguiente;
    }
    head = nullptr;
}

int ListaEnlazada::length() {
    int contador = 0;
    Nodo* actual = head;
    while (actual != nullptr) {
        contador++;
        actual = actual->sig;
    }
    return contador;
}