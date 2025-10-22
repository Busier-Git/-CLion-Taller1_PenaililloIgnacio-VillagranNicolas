#ifndef UNTITLED5_SISTEMACIUDAD_H
#define UNTITLED5_SISTEMACIUDAD_H
#include <string>

#include "../Dominio/coleccion/MPP.h"

/**
 * SistemaCiudad.h - Declaración de la clase SistemaCiudad
 * Gestiona la lógica del sistema: lectura de archivos, recorrido del ladrón y visualización
 */


class SistemaCiudad {
private:
    MPP* mpp;
    int* inhabilitadasFila;
    int* inhabilitadasColumnas;
    int inhabilitadasContador;
public:
    SistemaCiudad();
    void lecturaArchivoYCargaMpp(MPP &mpp);
    void realizarRecorrido(int filaInicial,int columnaInicial,int maxMovimientos, int modoJuego, bool considerarPerros, bool considerarAlarmas);
    int verificarNumero(int numero);
    void imprimirMapaCiudad(bool considerarPerros, bool considerarAlarmas, int ladronFila = -1, int ladronCol = -1);
    int largoFilas(int fila);
    int largoColumnas(int columna);
    void inhabilitarCasa(int fila,int columna);
    void alarma(int filaActivacion, int colActivacion,int modoJuego);
    void perros(int filaActivacion, int colActivacion);
    void vecinos(int filaActivacion, int colActivacion,int modoJuego);
    bool encontrarCasaAleatoriaSegura(int* fila, int* columna);
    ~SistemaCiudad() = default;
};


#endif //UNTITLED5_SISTEMACIUDAD_H