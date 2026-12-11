#ifndef TGRAFO_H
#define TGRAFO_H

#include <iostream>
#include "tLista.h"

typedef int tVertice;

class tGrafo {
private:
    tLista* adj;
    int numVert;
    int numAristas;
    int* marcas;

public:
    tGrafo(int n) {
        numVert = n;
        numAristas = 0;
        adj = new tLista[n];
        marcas = new int[n];
        for (int i = 0; i < n; i++) marcas[i] = 0;
    }

    ~tGrafo() {
        delete[] adj;
        delete[] marcas;
    }

    int nVertex() {
        return numVert;
    }

    int nEdges() {
        return numAristas;
    }

    tVertice first(tVertice v) {
        if (v < 0 || v >= numVert) return numVert;
        
        adj[v].moveToStart();
        if (adj[v].currPos() >= adj[v].length()) return numVert;
        
        return adj[v].getValue();
    }

    tVertice next(tVertice v, tVertice w) {
        if (v < 0 || v >= numVert) return numVert;
        
        tLista& lista = adj[v];
        for (lista.moveToStart(); lista.currPos() < lista.length(); lista.next()) {
            if (lista.getValue() == w) {
                lista.next();
                if (lista.currPos() < lista.length()) return lista.getValue();
                break;
            }
        }
        return numVert;
    }

    void setEdge(tVertice v1, tVertice v2) {
        if (v1 < 0 || v1 >= numVert || v2 < 0 || v2 >= numVert) return;
        if (v1 == v2) return;

        if (!isEdge(v1, v2)) {
            adj[v1].append(v2);
            adj[v2].append(v1);
            numAristas++;
        }
    }

    int isEdge(tVertice v1, tVertice v2) {
        if (v1 < 0 || v1 >= numVert || v2 < 0 || v2 >= numVert) return 0;
        return adj[v1].contains(v2) ? 1 : 0;
    }

    int weight(tVertice v1, tVertice v2) {
        return isEdge(v1, v2) ? 1 : 0;
    }

    int getMark(tVertice v) {
        if (v < 0 || v >= numVert) return 0;
        return marcas[v];
    }

    void setMark(tVertice v, int marca) {
        if (v < 0 || v >= numVert) return;
        marcas[v] = marca;
    }

    void print() {
        std::cout << "Usuarios totales: " << numVert << std::endl;
        for (int v = 0; v < numVert; v++) {
            std::cout << "Usuario " << v << " -> ";
            
            adj[v].moveToStart();
            if (adj[v].length() == 0) {
                std::cout << "(sin amigos)";
            } else {
                unsigned int pos = 0;
                while (pos < adj[v].length()) {
                    int amigo = adj[v].getValue();
                    std::cout << amigo;
                    pos++;
                    adj[v].next();
                    if (pos < adj[v].length()) std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
    }

};

#endif