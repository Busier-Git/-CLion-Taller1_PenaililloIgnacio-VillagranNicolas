/**
* Taller 1: El ladrón de la ciudad
 * Estructura de Datos - II Semestre 2025
 * Universidad Católica del Norte
 *
 * Integrantes:
 * - Ignacio Peñailillo (ignacio.penailillo@alumnos.ucn.cl)
 * - Nicolas Villagran (nicolas.villagran@alumnos.ucn.cl)
 *
 * Profesor: Pablo Julio Vitalic
 * Ayudante: Edgardo Ortiz González
 * Fecha: Octubre 2025
 */

#include <iostream>

#include "Servicio/SistemaCiudad.h"
#include "Vista/VistaCiudad.h"

int main() {
    SistemaCiudad parteTrasera;
    VistaCiudad parteFrontal(parteTrasera);
    parteFrontal.iniciar();
    return 0;
}
