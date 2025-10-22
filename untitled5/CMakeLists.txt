cmake_minimum_required(VERSION 4.0)
project(untitled5)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled5 main.cpp
        Dominio/coleccion/Nodo.cpp
        Dominio/coleccion/Nodo.h
        Dominio/ciudad/casa.cpp
        Dominio/ciudad/Casa.h
        Servicio/SistemaCiudad.cpp
        Servicio/SistemaCiudad.h
        Vista/VistaCiudad.cpp
        Vista/VistaCiudad.h
        Dominio/coleccion/MPP.cpp
        Dominio/coleccion/MPP.h)
