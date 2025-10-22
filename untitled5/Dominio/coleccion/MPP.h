#ifndef UNTITLED5_MPP_H
#define UNTITLED5_MPP_H
#include "Nodo.h"

/**
 * MPP.h - Declaración de la clase Matriz Poco Poblada
 * Define la estructura de la matriz con nodos enlazados por fila y columna
 */

class MPP {
private:
    int filas;
    int columnas;
    Nodo** arow;
    Nodo** acol;
    int cantidadNodos;
public:
    MPP(int filas,int columnas);
    int getFilas();
    int getColumnas();
    int getCantidadNodos();
    Nodo** getArow();
    Nodo** getAcol();
    void setArow(Nodo** fila);
    void setAcol(Nodo** columna);
    void insertarCasa(int fila, int columna, Casa nuevaCasa);
    Nodo* buscar(int fila, int columna);
    ~MPP() = default;

};

#endif //UNTITLED5_MPP_H