#ifndef UNTITLED5_VISTACIUDAD_H
#define UNTITLED5_VISTACIUDAD_H
#include "../Servicio/SistemaCiudad.h"

/**
 * VistaCiudad.h - Declaración de la clase VistaCiudad
 * Gestiona la interfaz de usuario y la interacción con el sistema
 */

class VistaCiudad {
private:
    SistemaCiudad& sistemaCiudad;
public:
    VistaCiudad(SistemaCiudad& sistemaCiudad);
    void iniciar();
    void menu();
    void recorrido();
    void separador();
};



#endif //UNTITLED5_VISTACIUDAD_H