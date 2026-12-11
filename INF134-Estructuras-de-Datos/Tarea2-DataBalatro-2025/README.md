# Tarea 2 - DataBalatro (INF-134)

Proyecto de implementación del juego "Balatro" estilo solitario, utilizando estructuras de datos como Listas Enlazadas y Árboles Binarios de Búsqueda.


## 1. Integrantes y Roles

* Integrante 1 (Uteau): CRISTÓBAL ALONSO UTEAU GONZÁLEZ
* Integrante 2 (Alarcón): SOFÍA CATALINA ALARCÓN VELOZO


## 2. Características Técnicas

* Lenguaje: C++ (Estándar C++11)
* Sistema Operativo (Desarrollo): macOS, Windows
* Sistema Operativo (Compilación): g++ en Linux
* Librerías Permitidas: `<iostream>`, `<ctime>`, `<cstdlib>`


## 3. Características de Funcionamiento

El programa implementa el juego Balatro siguiendo el flujo descrito en las reglas.

1.  Estructuras de Datos:
    * `ArbolBinario`: Se usa para crear un arreglo de 4 árboles (`mazosporpalo`), uno por cada pinta (C, E, D, T). Estos se usan para la acción "M" (Ver Mazos).
    * `ListaEnlazada`: Se usa para dos propósitos: el mazo principal barajado (`mazobarajado`) y la mano del jugador (`manojugador`).
    * `Carta.h` / `Nodo.h`: Definen las estructuras básicas de datos.

2.  Flujo del Juego:
    * El `main.cpp` inicia el juego, crea las 52 cartas (con As = 11 pts) y las baraja en `mazobarajado` usando un arreglo temporal y el algoritmo Fisher-Yates.
    * El juego corre en un bucle `for` de 3 rondas (Ciegas).
    * Dentro, un bucle `while` maneja cada turno (Jugar, Descartar, Ver Mazos).
    * Toda la lógica auxiliar (repartir, mostrar interfaz, calcular puntaje) fue modularizada en `juego.cpp`.

3.  Modificador de Ciega Jefe:
    * Se implementó el modificador "La serpiente".
    * Durante la Ciega Jefe, después de jugar o descartar, al jugador siempre se le entregan 3 cartas, en lugar de rellenar su mano a 8.

4.  Sistema de Puntuación (`calcularPuntaje`):
    * Implementado en `juego.cpp`.
    * Para evitar errores, la función convierte la mano (lista enlazada) a un arreglo temporal.
    * Este arreglo se ordena por categoría para facilitar la detección de manos (Par, Tercia, etc.).
    * Se revisan las manos en orden de jerarquía (de Póker para abajo) para asignar el puntaje correcto y evitar duplicados (ej: una Tercia no puntúa como Par).


## 4. Compilación y Ejecución

El proyecto incluye un `MAKEFILE` y se compila usando `g++`.

Comandos:

* `make`: Compila el proyecto y crea el ejecutable `balatro`.
* `make run`: Ejecuta el programa (`./balatro`).
* `make clean`: Elimina los archivos objeto (`.o`) y el ejecutable.