#include "juego.h"
#include <iostream>

using namespace std;

// mueve una cantidad de cartas (aleatorio) desde el mazo a la mano del jugador.
void repartirCartas(ListaEnlazada& mazo, ListaEnlazada& mano, int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        if (mazo.length() == 0) {
            cout << "¡El mazo se ha acabado!" << endl;
            break;
        }
        Carta cartaARepartir = mazo.obtener(0); 
        mano.insertar(cartaARepartir);
        mazo.eliminar(0);
    }
}


//imprime la interfaz principal del juego en la consola

void mostrarInterfaz(int puntaje, int pozo, ListaEnlazada& mazo, 
                     ListaEnlazada& mano, int manos, int descartes) {
    
    cout << puntaje << " / " << pozo << " fichas" << endl;
    cout << mazo.length() << " / 52 cartas" << endl;
    cout << manos << "J / " << descartes << "D" << endl;
    
    int n = mano.length();
    if (n == 0) {
        cout << "(Mano vacía)" << endl;
        return;
    }

// Copia la mano a un arreglo temporal para ordenarla.
    Carta manoTemp[8]; 
    for(int i = 0; i < n; i++) {
        manoTemp[i] = mano.obtener(i);
    }

// Ordena el arreglo (As = 14, K = 13, ..., 2 = 2) para mostrar
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            
            int poderA = manoTemp[j].Categoria;
            int poderB = manoTemp[j+1].Categoria;

            if (poderA == 1) poderA = 14; // siendo As el valor mas alto conseguido
            if (poderB == 1) poderB = 14;

            if (poderA < poderB) {
                Carta temp = manoTemp[j];
                manoTemp[j] = manoTemp[j+1];
                manoTemp[j+1] = temp;
            }
        }
    }

//imprime la mano ordenada.
    for(int i = 0; i < n; i++) {
        Carta c = manoTemp[i];
        cout << c.Categoria << c.Palo << " ";
    }
    cout << endl;
}

// Suma las categorías de las cartas en la mano (esto sirve para Escalera y Color)
int sumarCategorias(Carta mano[], int n) {
    int suma = 0;
    for (int i = 0; i < n; i++) {
        suma += mano[i].Categoria;
    }
    return suma;
}

//revisa si la mano tiene un póker (4 iguales)
bool esPoker(Carta mano[], int n, int& categoria) {
    if (n < 4) return false;
//esto se logró revisando 4 cartas desde el indice 0 y 4 cartas desde el indice 1 donde la mano tiene 5 cartas 
    if (mano[0].Categoria == mano[1].Categoria && 
        mano[1].Categoria == mano[2].Categoria && 
        mano[2].Categoria == mano[3].Categoria) {
        categoria = mano[0].Categoria;
        return true;
    }
    if (n == 5 && mano[1].Categoria == mano[2].Categoria && 
        mano[2].Categoria == mano[3].Categoria && 
        mano[3].Categoria == mano[4].Categoria) {
        categoria = mano[1].Categoria;
        return true;
    }
    return false;
}

//Revisa si la mano es Color (5 cartas del mismo palo)
bool esColor(Carta mano[], int n) {
    if (n != 5) return false;
    char palo = mano[0].Palo;
    for (int i = 1; i < n; i++) {
        if (mano[i].Palo != palo) {
            return false;
        }
    }
    return true;
}

//Revisa si la mano es Escalera (5 categorías consecutivas, donde la mano no puede tener valor distinto de 5)
bool esEscalera(Carta mano[], int n) {
    if (n != 5) return false;

//caso de la escalera normal (2-3-4-5-6)
    bool esNormal = true;
    for (int i = 0; i < n - 1; i++) {
        if (mano[i+1].Categoria != mano[i].Categoria + 1) {
            esNormal = false;
            break;
        }
    }
    if (esNormal) return true;
//Caso 2: escalera con un A, (A-2-3-4-5) donde la mano ordenada sería 1-2-3-4-5

    bool esAsCinco = mano[0].Categoria == 1 && mano[1].Categoria == 2 && 
                     mano[2].Categoria == 3 && mano[3].Categoria == 4 && 
                     mano[4].Categoria == 5;
    if (esAsCinco) return true;

//Caso 3: Escalera de la forma (10-J-Q-K-A) donde la mano ordenada sería 1-10-11-12-13 
    bool esAsDiez = mano[0].Categoria == 1 && mano[1].Categoria == 10 && 
                    mano[2].Categoria == 11 && mano[3].Categoria == 12 && 
                    mano[4].Categoria == 13;
    if (esAsDiez) return true;

    return false;
}

//Revisa si la mano (ya ordenada) tiene Tercia (3 iguales)
bool esTercia(Carta mano[], int n, int& categoria) {
    if (n < 3) return false;
    for (int i = 0; i < n - 2; i++) {
        if (mano[i].Categoria == mano[i+1].Categoria && 
            mano[i+1].Categoria == mano[i+2].Categoria) {
            categoria = mano[i].Categoria;
            return true;
        }
    }
    return false;
}

//Revisa si tiene doble par

bool esDoblePar(Carta mano[], int n, int& cat1, int& cat2) {
    if (n < 4) return false;

//Caso 1: donde sea AA BB C
    if (mano[0].Categoria == mano[1].Categoria && 
        mano[2].Categoria == mano[3].Categoria) {
        cat1 = mano[0].Categoria; cat2 = mano[2].Categoria; return true;
    }

//Caso 2: AA B BB
    if (n == 5 && mano[0].Categoria == mano[1].Categoria && 
        mano[3].Categoria == mano[4].Categoria) {
        cat1 = mano[0].Categoria; cat2 = mano[3].Categoria; return true;
    }

//Caso 3: A BB CC
    if (n == 5 && mano[1].Categoria == mano[2].Categoria && 
        mano[3].Categoria == mano[4].Categoria) {
        cat1 = mano[1].Categoria; cat2 = mano[3].Categoria; return true;
    }
    return false;
}

//Revisa si la mano tiene un par (2 iguales)
bool esPar(Carta mano[], int n, int& categoria) {
    if (n < 2) return false;
    for (int i = 0; i < n - 1; i++) {
        if (mano[i].Categoria == mano[i+1].Categoria) {
            categoria = mano[i].Categoria;
            return true;
        }
    }
    return false;
}


//Probablemente la función mas importante, la función principal de puntuación
int calcularPuntaje(ListaEnlazada& manojugada) {
    
    int n = manojugada.length();
    if (n == 0) {
        return 0;
    }

// Copio la lista a un arreglo normal

    Carta mano[5];
    for (int i = 0; i < n; i++) {
        mano[i] = manojugada.obtener(i);
    }

//Ordeno el arreglo por Categoría (asi puedo clasificar mejor)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (mano[j].Categoria > mano[j+1].Categoria) {
                Carta temp = mano[j];
                mano[j] = mano[j+1];
                mano[j+1] = temp;
            }
        }
    }

    int puntajeBase = 0;
    int puntosExtra = 0;
    int cat = 0, cat1 = 0, cat2 = 0;

// Reviso la jerarquía de las cartas (segú el enunciado de la rubríca, ordenados por su jerarquía)

    if (esPoker(mano, n, cat)) {
        cout << "Mano jugada: Poker" << endl;
        puntajeBase = 400;
        puntosExtra = cat * 4;
        return puntajeBase + puntosExtra;
    }
    
    if (esColor(mano, n)) {
        cout << "Mano jugada: Color" << endl;
        puntajeBase = 200;
        puntosExtra = sumarCategorias(mano, n);
        return puntajeBase + puntosExtra;
    }

    if (esEscalera(mano, n)) {
        cout << "Mano jugada: Escalera" << endl;
        puntajeBase = 150;
        puntosExtra = sumarCategorias(mano, n);
        return puntajeBase + puntosExtra;
    }
    
    if (esTercia(mano, n, cat)) {
        cout << "Mano jugada: Tercia" << endl;
        puntajeBase = 120;
        puntosExtra = cat * 3;
        return puntajeBase + puntosExtra;
    }
    
    if (esDoblePar(mano, n, cat1, cat2)) {
        cout << "Mano jugada: Doble Par" << endl;
        puntajeBase = 80;
        puntosExtra = (cat1 * 2) + (cat2 * 2);
        return puntajeBase + puntosExtra;
    }

    if (esPar(mano, n, cat)) {
        cout << "Mano jugada: Par" << endl;
        puntajeBase = 40;
        puntosExtra = cat * 2;
        return puntajeBase + puntosExtra;
    }

//Si no es nada más, será la carta más Alta
    cout << "Mano jugada: Carta mas alta" << endl;
    puntajeBase = 50;

// Si hay un As, es la mas alta por regla.

    if (mano[0].Categoria == 1) {
        puntosExtra = 1;
    } else {
        // Si no, la más alta será la última elegida del arreglo.
        puntosExtra = mano[n-1].Categoria;
    }
    
    return puntajeBase + puntosExtra;
}