#ifndef TLISTA_H
#define TLISTA_H

#include <iostream>

struct tNodo {
    int info;
    tNodo* sig;

    tNodo(int elem, tNodo* siguiente = nullptr) {
        info = elem;
        sig = siguiente;
    }
};

class tLista {
private:
    tNodo* head;
    tNodo* tail;
    tNodo* curr;
    unsigned int listSize;
    unsigned int pos;

public:
    tLista() {
        head = tail = curr = new tNodo(0);
        listSize = 0;
        pos = 0;
    }

    ~tLista() {
        clear();
        delete head;
    }

    void clear() {
        while (head->sig != nullptr) {
            tNodo* temp = head->sig;
            head->sig = temp->sig;
            delete temp;
        }
        tail = curr = head;
        listSize = 0;
        pos = 0;
    }

    void append(int item) {
        tNodo* nuevo = new tNodo(item);
        tail->sig = nuevo;
        tail = nuevo;
        listSize++;
    }

    bool contains(int item) {
        tNodo* temp = head->sig;
        while (temp != nullptr) {
            if (temp->info == item) {
                return true;
            }
            temp = temp->sig;
        }
        return false;
    }

    void moveToStart() { 
        curr = head; 
        pos = 0; 
    }

    void moveToEnd() {
        curr = tail;
        pos = listSize;
    }

    void next() { 
        if (curr != tail) { 
            curr = curr->sig; 
            pos++; 
        } 
    }

    int getValue() { 
        if (curr->sig == nullptr) return -1;
        return curr->sig->info; 
    }

    unsigned int length() { 
        return listSize; 
    }

    unsigned int currPos() { 
        return pos; 
    }
    
    int erase() {
        if (curr->sig == nullptr) return -1;
        
        tNodo* temp = curr->sig;
        int val = temp->info;
        
        curr->sig = temp->sig;
        
        if (tail == temp) {
            tail = curr;
        }
        
        delete temp;
        listSize--;
        return val;
    }
};

#endif