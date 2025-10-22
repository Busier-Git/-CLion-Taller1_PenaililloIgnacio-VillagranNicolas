#ifndef UNTITLED5_CASA_H
#define UNTITLED5_CASA_H

/**
 * Casa.h - Declaración de la clase Casa
 * Define la estructura de una casa con su ubicación y características
 */

class Casa {
private:
    int fila;
    int columna;
    bool perro;
    bool alarma;
    int valor;
public:
    Casa(int fila,int columna,bool perro,bool alarma,int valor);
    int getFila();
    int getColumna();
    bool getPerro();
    bool getAlarma();
    int getValor();
};


#endif //UNTITLED5_CASA_H