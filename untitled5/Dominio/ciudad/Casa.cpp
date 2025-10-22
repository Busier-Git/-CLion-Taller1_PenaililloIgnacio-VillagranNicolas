#include "Casa.h"

/**
 * Casa.cpp - Implementación de la clase Casa
 * Contiene los métodos para acceder a los datos de cada casa
 */


Casa::Casa(int fila, int columna, bool perro, bool alarma, int valor) {
    this -> fila = fila;
    this -> columna = columna;
    this -> perro = perro;
    this -> alarma = alarma;
    this -> valor = valor;
}

int Casa::getFila() {
    return this -> fila;
}

int Casa::getColumna() {
    return this -> columna;
}

bool Casa::getPerro() {
    return this -> perro;
}

bool Casa::getAlarma() {
    return this -> alarma;
}

int Casa::getValor() {
    return this -> valor;
}
