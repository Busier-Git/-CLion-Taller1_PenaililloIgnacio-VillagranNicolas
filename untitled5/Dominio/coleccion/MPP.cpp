#include "MPP.h"

#include <iomanip>
#include  <iostream>

/**
 * MPP.cpp - Implementación de Matriz Poco Poblada
 * Gestiona la estructura con arreglos de cabeceras por fila y columna
 */

MPP::MPP(int filas, int columnas) {
    this ->filas = filas;
    this -> columnas = columnas;
    this -> cantidadNodos =0;
    this-> arow = new Nodo*[filas];
    this-> acol = new Nodo*[columnas];
    for (int i=0;i<filas;i++) {
        Casa casa(i,0,false,false,0);
        Nodo* nuevo = new Nodo(casa,i,0);
        nuevo ->setIzquierda(nuevo);
        nuevo ->setArriba(nuevo);
        arow[i]=nuevo;
    }
    for (int j=0;j<columnas;j++) {
        Casa casa(0,j,false,false,0);
        Nodo* nuevo = new Nodo(casa,0,j);
        nuevo ->setArriba(nuevo);
        nuevo ->setIzquierda(nuevo);
        acol[j]=nuevo;
    }
}

int MPP::getFilas() {
    return this -> filas;
}

int MPP::getColumnas() {
    return this -> columnas;
}

int MPP::getCantidadNodos() {
    return this -> cantidadNodos;
}

Nodo ** MPP::getArow() {
    return this -> arow;
}

Nodo ** MPP::getAcol() {
    return this -> acol;
}
// Inserta una casa en la posición especificada
void MPP::insertarCasa(int fila, int columna, Casa nuevaCasa) {

    Nodo* nuevo = new Nodo(nuevaCasa,fila,columna);
    Nodo* cabeceraFila = arow[fila];
    Nodo* anteriorFila = cabeceraFila;
    Nodo* colaFila = cabeceraFila->getIzquierda();

    while (colaFila != cabeceraFila && colaFila->getColumna()>columna) {
        anteriorFila = colaFila;
        colaFila = colaFila->getIzquierda();
    }
    nuevo->setIzquierda(colaFila);
    anteriorFila->setIzquierda(nuevo);

    Nodo* cabeceraColumna = acol[columna];
    Nodo* anteriorColumna = cabeceraColumna;
    Nodo* colaColumna = cabeceraColumna->getArriba();

    while (colaColumna != cabeceraColumna && colaColumna->getFila()>fila) {
        anteriorColumna = colaColumna;
        colaColumna = colaColumna->getArriba();
    }

    nuevo->setArriba(colaColumna);
    anteriorColumna->setArriba(nuevo);
    cantidadNodos++;
}

// Busca y retorna el nodo en la posición indicada
Nodo* MPP::buscar(int fila, int columna){
    // valida rango básico
    if (fila < 0 || fila >= filas || columna < 0 || columna >= columnas) return nullptr;

    Nodo* cabecera = arow[fila];
    Nodo* cola  = cabecera->getIzquierda();

    // Recorre la lista circular hacia la izquierda hasta volver a la cabecera
    while (cola != cabecera){
        if (cola->getColumna() == columna)
            // encontrado
            return cola;
        cola = cola->getIzquierda();
    }
    return nullptr;
}