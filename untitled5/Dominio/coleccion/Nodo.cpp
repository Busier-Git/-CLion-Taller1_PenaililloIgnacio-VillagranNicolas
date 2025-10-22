#include "Nodo.h"

/**
 * Nodo.cpp - Implementación de la clase Nodo
 * Contiene los métodos para gestionar nodos y sus enlaces en la matriz
 */

Nodo::Nodo(Casa casa,int fila,int columna) : casa(casa),fila(fila),columna(columna),izquierda(nullptr),arriba(nullptr) {
    this -> casa = casa;
    this -> fila = fila;
    this -> columna = columna;
    this -> izquierda = nullptr;
    this -> arriba = nullptr;
}

Casa Nodo::getCasa() {
    return this -> casa;
}

int Nodo::getFila() {
    return this -> fila;
}

int Nodo::getColumna() {
    return this -> columna;
}

Nodo *Nodo::getIzquierda() {
    return this->izquierda;
}

Nodo *Nodo::getArriba() {
    return this->arriba;
}

void Nodo::setIzquierda(Nodo *izquierda) {
    this ->izquierda = izquierda;
}

void Nodo::setArriba(Nodo *arriba) {
    this ->arriba = arriba;
}






