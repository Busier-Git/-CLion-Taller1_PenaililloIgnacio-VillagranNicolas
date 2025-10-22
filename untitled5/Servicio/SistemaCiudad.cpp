#include "SistemaCiudad.h"
#include <fstream>
#include <iomanip>
#include <iosfwd>
#include <iostream>
#include <limits>
#include <sstream>

#include "../Dominio/coleccion/Nodo.h"

/**
 * SistemaCiudad.cpp - Implementación del sistema de gestión de la ciudad
 * Maneja la lectura del archivo, carga de datos, recorrido del ladrón, eventos y visualización del mapa
 */

SistemaCiudad::SistemaCiudad() {
    //Tamaño de mpp hasta 14 sin problemas
    int tamaño = 14;
    mpp = new MPP(14,14);
    lecturaArchivoYCargaMpp(*mpp);
    inhabilitadasFila = new int[tamaño];
    inhabilitadasColumnas = new int[tamaño];
    inhabilitadasContador =0;
}

// Lee el archivo ciudad.txt y carga los datos en la matriz poco poblada
void SistemaCiudad::lecturaArchivoYCargaMpp(MPP &mpp) {
    std::ifstream archivo("ciudad.txt");
    std::string linea;
    if (!archivo.is_open()) {
        std::cerr <<"No se pudo leer el archivo."<<std::endl;
        return;
    }

    std::getline(archivo,linea); // Descarta encabezado

    int capacidadInicial = 64;
    int n = 0;

    // Arreglos dinámicos para almacenar datos temporales
    int* filas = new int[capacidadInicial];
    int* columnas = new int[capacidadInicial];
    int* valores = new int[capacidadInicial];
    bool* perros = new bool[capacidadInicial];
    bool* alarmas = new bool[capacidadInicial];

    int maxFilas = 0;
    int maxColumnas =0;

    // Lee línea por línea del archivo
    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;
        std::stringstream ss(linea);
        int fila;
        int columna;
        int valor;
        bool perro;
        bool alarma;
        char coma;

        ss >> fila >> coma >> columna >> coma >> perro >> coma >> alarma >> coma >> valor;

        // Redimensiona arreglos si es necesario
        if (n == capacidadInicial) {
            int nuevaCapacidad = capacidadInicial*2;

            int*  nuevaFila = new int[nuevaCapacidad];
            int*  nuevaColumna = new int[nuevaCapacidad];
            int*  nuevoValor = new int[nuevaCapacidad];
            bool* nuevoPerro = new bool[nuevaCapacidad];
            bool* nuevaAlarma = new bool[nuevaCapacidad];
            for (int i = 0; i < n; i++) {
                nuevaFila[i] = filas[i];  nuevaColumna[i] = columnas[i];  nuevoValor[i] = valores[i];
                nuevoPerro[i] = perros[i]; nuevaAlarma[i] = alarmas[i];
            }
            delete[] filas;  delete[] columnas;  delete[] valores;
            delete[] perros; delete[] alarmas;

            filas = nuevaFila; columnas = nuevaColumna; valores = nuevoValor; perros = nuevoPerro; alarmas = nuevaAlarma;
            capacidadInicial = nuevaCapacidad;
        }

        filas[n] = fila;
        columnas[n] = columna;
        valores[n] = valor;
        perros[n]  = perro;
        alarmas[n] = alarma;
        n++;

        if (fila > maxFilas) maxFilas = fila;
        if (columna > maxColumnas) maxColumnas = columna;
    }
    archivo.close();

    // Crea matriz común temporal
    Casa*** matrizComun = new Casa**[maxFilas];
    for (int i = 0; i < maxFilas; i++) {
        matrizComun[i] = new Casa*[maxColumnas];
        for (int j = 0; j < maxColumnas; j++) {
            matrizComun[i][j] = nullptr;
        }
    }

    // Llena matriz común con los datos leídos
    for (int k = 0; k < n; k++) {
        int f = filas[k], c = columnas[k];
        if (f >= 0 && f < maxFilas && c >= 0 && c < maxColumnas) {
            if (matrizComun[f][c] != nullptr) {
                delete matrizComun[f][c];
            }
            matrizComun[f][c] = new Casa(f, c, perros[k], alarmas[k], valores[k]);
        }
    }

    // Traspasa datos de matriz común a MPP
    for (int i = 0; i < maxFilas; i++) {
        for (int j = 0; j < maxColumnas; j++) {
            if (matrizComun[i][j] != nullptr) {
                if (i < mpp.getFilas() && j < mpp.getColumnas()) {
                    mpp.insertarCasa(i, j, *matrizComun[i][j]);
                }
            }
        }
    }

    // Libera memoria de matriz común y arreglos temporales
    for (int i = 0; i < maxFilas; i++) {
        for (int j = 0; j < maxColumnas; j++) {
            delete matrizComun[i][j];
        }
        delete[] matrizComun[i];
    }
    delete[] matrizComun;

    delete[] filas; delete[] columnas; delete[] valores; delete[] perros; delete[] alarmas;
}


// Ejecuta el recorrido del ladrón
void SistemaCiudad::realizarRecorrido(int filaInicial, int columnaInicial, int maxMovimientos, int modoJuego, bool considerarPerros, bool considerarAlarmas) {
    // Reinicia casas inhabilitadas para nuevo recorrido
    inhabilitadasContador = 0;

    Nodo* nodoActual = mpp->buscar(filaInicial,columnaInicial);

    if (!nodoActual) {
        std::cout << "La posicion inicial (" << filaInicial << "," << columnaInicial << ") esta vacia." << std::endl;
        return;
    }
    if (nodoActual->getCasa().getPerro() || nodoActual->getCasa().getAlarma()) {
        std::cout << "No se puede iniciar en una casa con perro o alarma." << std::endl;
        return;
    }

    // Inicializa variables del recorrido
    int botinTotal = 0;
    int movimientosRealizados = 0;
    int filaActual = filaInicial;
    int columnaActual = columnaInicial;
    int maxCasas = maxMovimientos + 1;
    Nodo** camino = new Nodo*[maxCasas];
    int* visitadosFila = new int[maxCasas];
    int* visitadosColumna = new int[maxCasas];
    int casasVisitadas = 0;

    // Robo de la casa inicial
    botinTotal += nodoActual->getCasa().getValor();
    camino[casasVisitadas] = nodoActual;
    visitadosFila[casasVisitadas] = filaActual;
    visitadosColumna[casasVisitadas] = columnaActual;
    casasVisitadas++;

    std::cout << "Iniciando recorrido en (" << filaActual << "," << columnaActual << ")..." << std::endl;

    // Bucle principal de movimientos
    while (movimientosRealizados < maxMovimientos) {
        Nodo* mejorSiguiente = nullptr;
        int maxValor = -1;

        int movimientoFila[] = {-1, -1, -1,  0, 0,  1, 1, 1};
        int movimientoColumna[] = {-1,  0,  1, -1, 1, -1, 0, 1};

        // Busca la mejor casa vecina disponible
        for (int i=0; i<8; i++) {
            int nuevaFila = filaActual + movimientoFila[i];
            int nuevaColumna = columnaActual + movimientoColumna[i];

            if (nuevaFila < 0 || nuevaFila >= mpp->getFilas() || nuevaColumna < 0 || nuevaColumna >= mpp->getColumnas()) {
                continue;
            }

            bool yaVisitada = false;
            for (int j=0; j<casasVisitadas; j++) {
                if (visitadosFila[j] == nuevaFila && visitadosColumna[j] == nuevaColumna) {
                    yaVisitada = true;
                    break;
                }
            }

            bool estaInhabilitada = false;
            for (int k = 0; k < inhabilitadasContador; k++) {
                if (inhabilitadasFila[k] == nuevaFila && inhabilitadasColumnas[k] == nuevaColumna) {
                    estaInhabilitada = true;
                    break;
                }
            }

            if (yaVisitada || estaInhabilitada) {
                continue;
            }

            Nodo* nodoVecino = mpp->buscar(nuevaFila, nuevaColumna);
            if (nodoVecino) {
                Casa casaVecina = nodoVecino->getCasa();

                // Filtra casas según estrategia del usuario
                bool esCasaValida = true;
                if (casaVecina.getPerro() && !considerarPerros) {
                    esCasaValida = false;
                }
                if (casaVecina.getAlarma() && !considerarAlarmas) {
                    esCasaValida = false;
                }

                // Selección: elige la casa con mayor valor
                if (esCasaValida && casaVecina.getValor() > maxValor) {
                    maxValor = casaVecina.getValor();
                    mejorSiguiente = nodoVecino;
                }
            }
        }

        if (mejorSiguiente) {
            movimientosRealizados++;
            Casa casaElegida = mejorSiguiente->getCasa();
            filaActual = casaElegida.getFila();
            columnaActual = casaElegida.getColumna();

            std::cout << "Mov. " << movimientosRealizados << ": Robando en (" << filaActual << "," << columnaActual << ")... Exito!" << std::endl;
            imprimirMapaCiudad(considerarPerros, considerarAlarmas, filaActual, columnaActual);
            std::cout << "Presione Enter para seguir con el recorrido..."<< std::endl;
            std::cin.get();

            // Registra el robo exitoso
            botinTotal += maxValor;
            camino[casasVisitadas] = mejorSiguiente;
            visitadosFila[casasVisitadas] = filaActual;
            visitadosColumna[casasVisitadas] = columnaActual;
            casasVisitadas++;

            // Activa eventos de área tras el robo
            if (casaElegida.getAlarma()) {
                alarma(filaActual, columnaActual,modoJuego);
            }
            if (casaElegida.getPerro()) {
                perros(filaActual, columnaActual);
            }
            vecinos(filaActual, columnaActual,modoJuego);
        } else {
            std::cout << "El ladron esta atrapado. No hay mas movimientos validos." << std::endl;
            break;
        }
    }

    // Imprime reporte final del recorrido
    std::cout << "======= REPORTE DEL BOTIN =======" << std::endl;
    std::cout << "Movimientos realizados: " << movimientosRealizados << std::endl;
    std::cout << "Botin total recogido: " << botinTotal << std::endl;
    std::cout << "Total de casas robadas: " << casasVisitadas << std::endl;
    std::cout << "Camino seguido (fila, columna) -> valor:" << std::endl;
    for (int i = 0; i < casasVisitadas; ++i) {
        Nodo* nodo = camino[i];
        std::cout << "Paso " << i << ": (" << nodo->getFila() << ", " << nodo->getColumna() << ") -> " << nodo->getCasa().getValor() << std::endl;
    }
    std::cout << "=================================" << std::endl;

    delete[] camino;
    delete[] visitadosFila;
    delete[] visitadosColumna;
}

// Valida que la entrada del usuario sea un número válido
int SistemaCiudad::verificarNumero(int numero) {
    while (true) {
        if (std::cin >> numero) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return numero;
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return -1;
        }
    }
}

// Muestra el mapa de la ciudad con las casas y la posición del ladrón
void SistemaCiudad::imprimirMapaCiudad(bool considerarPerros, bool considerarAlarmas, int ladronFila, int ladronCol) {
    MPP* mapa = this->mpp;
    if (!mapa) { return; }

    int filas = mapa->getFilas();
    int columnas = mapa->getColumnas();
    int anchoCelda = 8;

    std::cout << "================ MAPA CIUDAD ==============="<< std::endl;
    std::cout << "(@ = Ladron, X = Descartada, P = Perro, A = Alarma, (.) = Vacio)"<< std::endl;

    // Imprime encabezado de columnas
    std::cout << "    |";
    for (int j = 0; j < columnas; ++j) { std::cout << std::setw(anchoCelda) << j; }
    std::cout << "\n----|";
    for (int j = 0; j < columnas; ++j) {
        for(int k=0; k<anchoCelda; ++k) {
            std::cout << "-";
        }
    }
    std::cout << "\n";

    // Imprime cada fila del mapa
    for (int i = 0; i < filas; ++i) {
        std::cout << std::setw(3) << i << " |";
        for (int j = 0; j < columnas; ++j) {

            // Dibuja al ladrón si está en esta posición
            if (i == ladronFila && j == ladronCol) {
                std::cout << std::setw(anchoCelda) << "@";
                continue;
            }

            Nodo* n = mapa->buscar(i, j);
            if (n) {
                Casa casa = n->getCasa();
                bool tienePerro = casa.getPerro();
                bool tieneAlarma = casa.getAlarma();

                // Marca con X las casas descartadas según estrategia
                if ((tienePerro && !considerarPerros) || (tieneAlarma && !considerarAlarmas)) {
                    std::cout << std::setw(anchoCelda) << "X";
                } else {
                    std::stringstream ss;
                    ss << casa.getValor();
                    if (tienePerro) ss << " P";
                    if (tieneAlarma) ss << " A";
                    std::cout << std::setw(anchoCelda) << ss.str();
                }
            } else {
                std::cout << std::setw(anchoCelda) << ".";
            }
        }
        std::cout << "\n";
    }
     std::cout << "==========================================="<< std::endl;
}

// Valida que la fila esté dentro del rango
int SistemaCiudad::largoFilas(int fila) {
    if (fila < 0 || fila >= mpp->getFilas()) {
        return 1;
    }
    return 0;
}

// Valida que la columna esté dentro del rango
int SistemaCiudad::largoColumnas(int columna) {
    if (columna < 0 || columna >= mpp->getColumnas()) {
        return 1;
    }
    return 0;
}

// Agrega una casa a la lista de inhabilitadas
void SistemaCiudad::inhabilitarCasa(int fila, int columna) {
    // Verifica si ya está inhabilitada
    for (int i = 0; i < inhabilitadasContador; i++) {
        if (inhabilitadasFila[i] == fila && inhabilitadasColumnas[i] == columna) {
            return;
        }
    }

    // Añade la nueva casa inhabilitada
    inhabilitadasFila[inhabilitadasContador] = fila;
    inhabilitadasColumnas[inhabilitadasContador] = columna;
    inhabilitadasContador++;
}

// Activa evento de alarma según probabilidad del modo de juego
void SistemaCiudad::alarma(int filaActivacion, int colActivacion, int modoJuego) {
    int probActivacion = 0;
    if (modoJuego == 1) {
        probActivacion = 30;
    } else {
        probActivacion = 100;
    }

    if ((rand() % 100) < probActivacion) {
        std::cout << " La ALARMA se activo! Inhabilitando casas en un radio de 2..." << std::endl;
        // Inhabilita casas en forma de cruz con radio 2
        int df[] = {-1, -2, 1, 2, 0, 0, 0, 0};
        int dc[] = {0, 0, 0, 0, -1, -2, 1, 2};
        for (int i = 0; i < 8; i++) {
            int f = filaActivacion + df[i];
            int c = colActivacion + dc[i];
            if (f >= 0 && f < mpp->getFilas() && c >= 0 && c < mpp->getColumnas()) {
                inhabilitarCasa(f, c);
            }
        }
    }
}

// Activa evento de perros con 30% de probabilidad
void SistemaCiudad::perros(int filaActivacion, int colActivacion) {
    if ((rand() % 100) < 30) {
        std::cout << " Los PERROS ladraron! Inhabilitando casas adyacentes..." << std::endl;
        // Inhabilita casas en forma de cruz con radio 1
        int df[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};
        for (int i = 0; i < 4; i++) {
            int f = filaActivacion + df[i];
            int c = colActivacion + dc[i];
            if (f >= 0 && f < mpp->getFilas() && c >= 0 && c < mpp->getColumnas()) {
                inhabilitarCasa(f, c);
            }
        }
    }
}

// Activa evento de vecinos según probabilidad del modo de juego
void SistemaCiudad::vecinos(int filaActivacion, int colActivacion, int modoJuego) {
    int probSerVisto = 0;
    if (modoJuego == 1) {
        probSerVisto = 10;
    } else {
        probSerVisto = 1;
    }

    if ((rand() % 100) < probSerVisto) {
        bool aLaDerecha = (rand() % 2) == 0;
        if (aLaDerecha) {
            std::cout << " Un VECINO te vio! Inhabilitando la fila hacia la derecha..." << std::endl;
            for (int c = colActivacion + 1; c < mpp->getColumnas(); c++) {
                inhabilitarCasa(filaActivacion, c);
            }
        } else {
            std::cout << " Un VECINO te vio! Inhabilitando la fila hacia la izquierda..." << std::endl;
            for (int c = colActivacion - 1; c >= 0; c--) {
                inhabilitarCasa(filaActivacion, c);
            }
        }
    }
}

// Busca una casa aleatoria sin perro ni alarma
bool SistemaCiudad::encontrarCasaAleatoriaSegura(int *fila, int *columna) {
    int capacidad = 200;
    int* filasSeguras = new int[capacidad];
    int* columnasSeguras = new int[capacidad];
    int contadorSeguras = 0;

    // Recorre todas las casas buscando las seguras
    for (int i = 0; i < mpp->getFilas(); i++) {
        for (int j = 0; j < mpp->getColumnas(); j++) {
            Nodo* n = mpp->buscar(i, j);
            if (n) {
                if (!n->getCasa().getPerro() && !n->getCasa().getAlarma()) {
                    if (contadorSeguras < capacidad) {
                        filasSeguras[contadorSeguras] = i;
                        columnasSeguras[contadorSeguras] = j;
                        contadorSeguras++;
                    }
                }
            }
        }
    }

    // Si no hay casas seguras, retorna false
    if (contadorSeguras == 0) {
        delete[] filasSeguras;
        delete[] columnasSeguras;
        return false;
    }

    // Elige una casa aleatoria de las seguras encontradas
    int Aleatorio = rand() % contadorSeguras;
    *fila = filasSeguras[Aleatorio];
    *columna = columnasSeguras[Aleatorio];

    delete[] filasSeguras;
    delete[] columnasSeguras;

    return true;
}
