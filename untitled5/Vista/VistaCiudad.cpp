#include "VistaCiudad.h"
#include <iostream>

/**
 * VistaCiudad.cpp - Implementación de la interfaz de usuario
 * Maneja menús, entrada de datos y comunicación con el sistema
 */


VistaCiudad::VistaCiudad(SistemaCiudad& sistemaCiudad): sistemaCiudad(sistemaCiudad) {}

void VistaCiudad::iniciar() {
    this -> menu();
}

// Muestra el menú principal y gestiona las opciones del usuario
void VistaCiudad::menu() {
    bool menu = true;
    while (menu) {
        separador();
        std::cout<<"=======BIENVENIDO======="<<std::endl;
        separador();
        std::cout<<"=====MENU PRINCIPAL====="<<std::endl;
        separador();
        std::cout<<"1] Ver Mapa de la ciudad"<<std::endl;
        std::cout<<"2] Iniciar Recorrido"<<std::endl;
        std::cout<<"3] Salir"<<std::endl;
        separador();
        int opcion = sistemaCiudad.verificarNumero(opcion);

        switch (opcion) {
            case 1:{
                sistemaCiudad.imprimirMapaCiudad(true, true);
                break;
            }
            case 2: {
                recorrido();
                break;
            }
            case 3: {
                std::cout<<"=======HASTA LUEGO======="<<std::endl;
                exit(0);
            }
            default: {
                std::cout<<"Ingrese un numero valido"<<std::endl;
            }
        }
    }
}


// Solicita datos del recorrido
void VistaCiudad::recorrido() {
    // Variables para la estrategia
    int fila = -1, columna = -1, movimientos = -1;
    int opcionInicio =-1;
    int modoNum = -1;
    bool considerarPerros = false;
    bool considerarAlarmas = false;

    separador();
    std::cout << "======== PLANIFICAR RECORRIDO ========" << std::endl;

    // Selecciona tipo de inicio
    std::cout << "Como deseas elegir el punto de partida?" << std::endl;
    std::cout << "1] Ingresar coordenadas manualmente" << std::endl;
    std::cout << "2] Iniciar en una casa segura aleatoria" << std::endl;
    std::cout << "Opcion: ";
    opcionInicio = sistemaCiudad.verificarNumero(opcionInicio);

    // Configura estrategia: si se consideran perros
    std::cout << "Para este robo considerara casas con PERRO?" << std::endl;
    std::cout << "1] Si " << std::endl;
    std::cout << "2] No " << std::endl;
    std::cout << "Opcion: ";
    if (sistemaCiudad.verificarNumero(0) == 1) {
        considerarPerros = true;
    }

    // Configura estrategia: si se consideran alarmas
    std::cout << "Para este robo, considerara casas con ALARMA?" << std::endl;
    std::cout << "1] Si" << std::endl;
    std::cout << "2] No" << std::endl;
    std::cout << "Opcion: ";
    if (sistemaCiudad.verificarNumero(0) == 1) {
        considerarAlarmas = true;
    }
    // Selecciona modo de juego (día/noche)
    std::cout << "Seleccione el momento del dia para el robo:" << std::endl;
    std::cout << "1] De Dia" << std::endl;
    std::cout << "2] De Noche" << std::endl;
    std::cout << "Opcion: ";
    modoNum = sistemaCiudad.verificarNumero(modoNum);
    if (modoNum != 1 && modoNum != 2) {
        std::cout << "Modo invalido. Volviendo al menu." << std::endl;
        return;
    }
    separador();
    std::cout << "Este es el mapa. Elige tu punto de partida:" << std::endl;
    sistemaCiudad.imprimirMapaCiudad(considerarPerros, considerarAlarmas);
    separador();
    if (opcionInicio == 1) { // Opción Manual
        std::cout << "Ingrese la fila inicial: ";
        fila = sistemaCiudad.verificarNumero(fila);
        if (sistemaCiudad.largoFilas(fila) == 1) {
            std::cout << "Fila invalida. Volviendo al menu." << std::endl;
            return;
        }

        std::cout << "Ingrese la columna inicial: ";
        columna = sistemaCiudad.verificarNumero(columna);
        if (sistemaCiudad.largoColumnas(columna) == 1) {
            std::cout << "Columna invalida. Volviendo al menu." << std::endl;
            return;
        }
    } else if (opcionInicio == 2) {
        if (sistemaCiudad.encontrarCasaAleatoriaSegura(&fila, &columna)) {
            std::cout << "Se ha elegido una casa segura aleatoria para empezar en: (" << fila << ", " << columna << ")" << std::endl;
        } else {
            std::cout << "Error: No se encontraron casas seguras para un inicio aleatorio." << std::endl;
            return;
        }
    } else {
        std::cout << "Opcion de inicio invalida. Volviendo al menu." << std::endl;
        return;
    }

    // Solicita número de movimientos
    std::cout << "Ingrese el numero maximo de movimientos: ";
    movimientos = sistemaCiudad.verificarNumero(movimientos);
    if (movimientos <= 0) {
        std::cout << "El numero de movimientos debe ser positivo. Volviendo al menu." << std::endl;
        return;
    }
    separador();

    // Ejecuta el recorrido con los parámetros configurados
    sistemaCiudad.realizarRecorrido(fila, columna, movimientos, modoNum, considerarPerros, considerarAlarmas);
}

void VistaCiudad::separador() {
    std::cout<<"========================="<<std::endl;
}