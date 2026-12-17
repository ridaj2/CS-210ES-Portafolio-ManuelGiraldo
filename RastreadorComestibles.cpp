/**
 * ============================================================================
 * UNIVERSIDAD: Southern New Hampshire University (SNHU)
 * CURSO: CS-210ES Lenguajes de Programación
 * ACTIVIDAD: 7-3 Proyecto III - Rastreador de Artículos (Corner Grocer)
 * ARCHIVO: RastreadorComestibles.cpp
 * DESARROLLADOR: Manuel Giraldo
 * FECHA: Diciembre de 2026
 * ============================================================================
 */

#include "RastreadorComestibles.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>

RastreadorComestibles::RastreadorComestibles(const std::string& rutaEntrada,
                                             const std::string& rutaRespaldo)
    : archivoEntrada(rutaEntrada), archivoRespaldo(rutaRespaldo) {}

std::string RastreadorComestibles::normalizarPalabra(const std::string& palabra) const {
    if (palabra.empty()) {
        return "";
    }
    std::string resultado = palabra;
    resultado[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(resultado[0])));
    for (size_t i = 1; i < resultado.size(); ++i) {
        resultado[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(resultado[i])));
    }
    return resultado;
}

bool RastreadorComestibles::cargarDatosDesdeArchivo() {
    std::ifstream flujoEntrada(archivoEntrada);
    if (!flujoEntrada.is_open()) {
        std::cerr << "[ERROR CRÍTICO] No se pudo abrir el archivo de entrada: "
                  << archivoEntrada << "\n";
        return false;
    }

    frecuenciasArticulos.clear();
    std::string producto;

    while (flujoEntrada >> producto) {
        std::string productoNormalizado = normalizarPalabra(producto);
        frecuenciasArticulos[productoNormalizado]++;
    }

    flujoEntrada.close();
    return true;
}

bool RastreadorComestibles::guardarRespaldoFrecuencias() const {
    std::ofstream flujoSalida(archivoRespaldo);
    if (!flujoSalida.is_open()) {
        std::cerr << "[ERROR] No se pudo crear el archivo de respaldo: "
                  << archivoRespaldo << "\n";
        return false;
    }

    for (const auto& par : frecuenciasArticulos) {
        flujoSalida << par.first << " " << par.second << "\n";
    }

    flujoSalida.close();
    return true;
}

int RastreadorComestibles::obtenerFrecuenciaArticulo(const std::string& articulo) const {
    std::string claveBuscada = normalizarPalabra(articulo);
    auto iterador = frecuenciasArticulos.find(claveBuscada);

    if (iterador != frecuenciasArticulos.end()) {
        return iterador->second;
    }
    return 0;
}

void RastreadorComestibles::imprimirFrecuenciasGenerales() const {
    std::cout << "\n======================================================\n";
    std::cout << "       FRECUENCIA GENERAL DE ARTÍCULOS COMPRADOS      \n";
    std::cout << "======================================================\n";
    std::cout << std::left << std::setw(22) << "ARTÍCULO" << "FRECUENCIA\n";
    std::cout << "------------------------------------------------------\n";

    int totalUnidades = 0;
    for (const auto& par : frecuenciasArticulos) {
        std::cout << std::left << std::setw(22) << par.first << par.second << "\n";
        totalUnidades += par.second;
    }

    std::cout << "------------------------------------------------------\n";
    std::cout << "Total de artículos distintos: " << frecuenciasArticulos.size()
              << " | Unidades vendidas: " << totalUnidades << "\n";
    std::cout << "======================================================\n";
}

void RastreadorComestibles::imprimirHistograma() const {
    std::cout << "\n======================================================\n";
    std::cout << "         HISTOGRAMA DE FRECUENCIA DE ARTÍCULOS        \n";
    std::cout << "======================================================\n";

    for (const auto& par : frecuenciasArticulos) {
        std::cout << std::left << std::setw(16) << par.first << " ";
        for (int i = 0; i < par.second; ++i) {
            std::cout << "*";
        }
        std::cout << " (" << par.second << ")\n";
    }

    std::cout << "======================================================\n";
}
