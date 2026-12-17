/**
 * ============================================================================
 * UNIVERSIDAD: Southern New Hampshire University (SNHU)
 * CURSO: CS-210ES Lenguajes de Programación
 * ACTIVIDAD: 7-3 Proyecto III - Rastreador de Artículos (Corner Grocer)
 * ARCHIVO: RastreadorComestibles.h
 * DESARROLLADOR: Manuel Giraldo
 * FECHA: Diciembre de 2026
 * ============================================================================
 */

#ifndef RASTREADOR_COMESTIBLES_H
#define RASTREADOR_COMESTIBLES_H

#include <string>
#include <map>

class RastreadorComestibles {
private:
    std::map<std::string, int> frecuenciasArticulos;
    std::string archivoEntrada;
    std::string archivoRespaldo;

    std::string normalizarPalabra(const std::string& palabra) const;

public:
    RastreadorComestibles(const std::string& rutaEntrada = "CS210_Project_Three_Input_File.txt",
                          const std::string& rutaRespaldo = "frequency.dat");

    bool cargarDatosDesdeArchivo();
    bool guardarRespaldoFrecuencias() const;
    int obtenerFrecuenciaArticulo(const std::string& articulo) const;
    void imprimirFrecuenciasGenerales() const;
    void imprimirHistograma() const;
};

#endif // RASTREADOR_COMESTIBLES_H
