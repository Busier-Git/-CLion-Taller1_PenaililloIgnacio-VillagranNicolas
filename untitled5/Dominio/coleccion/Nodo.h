#ifndef UNTITLED5_NODO_H
#define UNTITLED5_NODO_H
#include "../ciudad/Casa.h"

/**
 * Nodo.h - Declaración de la clase Nodo
 * Representa un nodo en la matriz poco poblada con enlaces a izquierda y arriba
 */

class Nodo {
private:
    Casa casa;
    int fila;
    int columna;
    Nodo* izquierda;
    Nodo* arriba;
public:
    Nodo(Casa casa,int fila,int columna);
    Casa getCasa();
    int getFila();
    int getColumna();
    Nodo* getIzquierda();
    Nodo* getArriba();
    void setIzquierda(Nodo* izquierda);
    void setArriba(Nodo* arriba);
    ~Nodo() = default;
};


#endif //UNTITLED5_NODO_H