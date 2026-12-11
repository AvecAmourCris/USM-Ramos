#include <iostream>
#include <ctime>
#include <cstdlib> 

#include "Carta.h"
#include "ListaEnlazada.h"
#include "ArbolBinario.h"
#include "Juego.h"

using namespace std;

int main() { 

// Cabe recalcar que el algoritmo Fisher - Yates Shuffle fue una sugerencia de la IA, es un metodo que mezcla aleatoriamente una secuencia de elementos,
// como los de un array, garantizando que cada elemento en un orden, tenga la misma probabilidad de ocurrir.
// se ocupó la libreria ctime y stdlib y fue permitido por el ayudante coordinador.

    srand(time(NULL));

// Crear las estructuras de datos.

    ArbolBinario mazosporpalo[4]; // 4 árboles, uno por palo.
    ListaEnlazada mazobarajado; // Mazo principal del juego.

    Carta mazocompleto[52]; //Este es un arreglo temporal que ocuparemos para barajar.
    char palos[] = {'C', 'E', 'D', 'T'};
    int k = 0; //Un indice que recorre el arreglo temporal.

// Se crean las cartas y se asignan los valores de AS, J, Q, K.

    for (int i = 0; i < 4; i++){
        for (int j = 1; j <= 13; j++){

            Carta nuevacarta;
            nuevacarta.Palo = palos[i];
            nuevacarta.Categoria = j;
            nuevacarta.Jugada = false;

            if (j == 1){
                nuevacarta.Valor = 11;
            }
            else if (j > 10){
                nuevacarta.Valor = 10;  
            }
            else{
                nuevacarta.Valor = j;
            }

// Se guarda en el árbol del palo

            mazosporpalo[i].insertar(nuevacarta);

// Se guarda en el arreglo temporal (para posteriormente barajar)  

            mazocompleto[k] = nuevacarta;
            k++;
        }
    }

// Barajar el arreglo temporal 

    for (int i = 51; i > 0; i--){
        int j = rand() % (i + 1);
        Carta temp = mazocompleto[i];
        mazocompleto[i] = mazocompleto[j];
        mazocompleto[j] = temp;
    } 

// Movemos las cartas barajadas a la lista Enlazada.

    for (int i = 0; i < 52; i++){
        mazobarajado.insertar(mazocompleto[i]);
    }

    cout << "Bienvenido al maravilloso juego de DataBalatro!" << endl;

// Se definen las rondas.

    int pozos[3] = {250, 350, 500};
    char nombresciega[3][20] = {"Ciega Pequeña", "Ciega Grande", "Ciega Jefe"};
    bool jugadorperdio = false;

// Bucle que recorre las tres rondas.

    for (int i = 0; i < 3; i++){
        cout << "Comienza la " << nombresciega[i] << ", pozo a vencer: " << pozos[i] << " fichas" << endl;

// Variables de la ronda actual.

        int pozoactual = pozos[i];
        int puntajeronda = 0;
        int manosrestantes = 4;
        int descartesrestantes = 3;
        bool esciegajefe = (i==2); //Esto solo pasa en la 3ra ronda.
        ListaEnlazada manojugador;

        repartirCartas(mazobarajado, manojugador, 8);
        
        bool rondaactiva = true;

//Este ciclo WHILE es para los turnos mientras la ronda está activa.

        while (rondaactiva){
            mostrarInterfaz(puntajeronda, pozoactual, mazobarajado, manojugador, manosrestantes, descartesrestantes);
            
            cout << "Juega: ";
            char accion;
            cin >> accion;

            if (accion == 'j'){
                accion = 'J';
            }
            else if (accion == 'd'){
                accion = 'D';
            }
            else if (accion == 'm'){
                accion = 'M';
            }

            if (accion == 'M'){
                cout << "Disponibles -" << endl;
                for(int p=0; p<4; p++) {
                    mazosporpalo[p].recorridoInorden();
                }
                cout << "No disponibles -" << endl;
                continue;
            }

            if ((accion == 'D' && descartesrestantes <= 0) || (accion == 'J' && manosrestantes <= 0)){
                cout << "¡No te quedan movimientos de ese tipo!" << endl;
                continue;
            }

// Pide la cantidad e indice de las cartas.

            int numcartas;
            cin >> numcartas;
            if (numcartas < 1 || numcartas > 5) {
                cout << "Cantidad inválida. Debes jugar entre 1 y 5 cartas." << endl;
                continue;
            }

            int indices[5];
            for(int c=0; c<numcartas; c++) {
                cin >> indices[c];  
            }
// Ordena los indices de mayor a menor para evitar errores al eliminar.

            for (int p = 0; p < numcartas - 1; p++) {
                for (int q = 0; q < numcartas - p - 1; q++) {
                    if (indices[q] < indices[q+1]) { 
                        int temp = indices[q];
                        indices[q] = indices[q+1];
                        indices[q+1] = temp;
                    }
                }
            }

// Mueve las cartas seleciconadas de la mano a una lista temporal.

            ListaEnlazada cartasseleccionadas;
            for(int c=0; c<numcartas; c++) {
                cartasseleccionadas.insertar( manojugador.obtener(indices[c]) );
                manojugador.eliminar(indices[c]);
            }

//Procesa la orden, jugar o descartar.

            if (accion == 'D') {
                descartesrestantes--;
            } 
            else if (accion == 'J') {
                manosrestantes--;

// Calculamos puntaje.

                int puntajemano = calcularPuntaje(cartasseleccionadas);
                puntajeronda += puntajemano;
                
                cout << "Fichas anotadas: " << puntajemano << endl;
            }

// Rellenamos la mano del jugador, en este caso, ocupamos el modificador de "La serpiente", por lo tanto, la mano del jugador se rellena a 8 max, y se le resta la longitud de su mano,
//logrando que en cada ronda se le entreguen 3 cartas.

            int cartasnecesarias = 0;
            if (esciegajefe) {
                cartasnecesarias = 3; 
            } else {
                cartasnecesarias = 8 - manojugador.length();
            }
            
            repartirCartas(mazobarajado, manojugador, cartasnecesarias);

            if (puntajeronda >= pozoactual) {
                cout << nombresciega[i] << " vencida: " << puntajeronda << " / " << pozoactual << " fichas" << endl;
                rondaactiva = false;
            } 
            else if (manosrestantes == 0) {
                cout << "¡Oh no! Te quedaste sin manos." << endl;
                rondaactiva = false;
                jugadorperdio = true;
            }
        
        }

        if (jugadorperdio) {
            break; 
        }

    } 

    if (jugadorperdio) {
        cout << "\n--- FIN DEL JUEGO: HAS PERDIDO ---" << endl;
    } else {
        cout << "\n--- ¡¡FELICIDADES!! ¡HAS GANADO EL JUEGO! ---" << endl;
    }

    return 0;
}