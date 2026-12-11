#ifndef JUEGO_H
#define JUEGO_H

#include "Carta.h"
#include "ListaEnlazada.h"
#include "ArbolBinario.h"

// mueve cantidad de cartas del mazo a la mano
void repartirCartas(ListaEnlazada& mazo, ListaEnlazada& mano, int cantidad);

// muestra la interfaz de juego (puntaje, mano, etc.)
void mostrarInterfaz(int puntaje, int pozo, ListaEnlazada& mazo, ListaEnlazada& mano, int manos, int descartes);

// calcula y devuelve el puntaje de una mano jugada
int calcularPuntaje(ListaEnlazada& manojugada);




#endif