#ifndef CARTA_H
#define CARTA_H


// Estructura que almacenará toda la información de una carta
struct Carta{
    char Palo; // C, E, D, T
    int Categoria; //1 As a 13K
    int Valor; //Puntos para el puntaje
    bool Jugada; //Marca si ya se usó en la ronda 
};

#endif