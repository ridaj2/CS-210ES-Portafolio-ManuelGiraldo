/**
 * ============================================================================
 * UNIVERSIDAD: Southern New Hampshire University (SNHU)
 * CURSO: CS-210ES Lenguajes de Programación
 * ACTIVIDAD: 7-3 Proyecto III - Rastreador de Artículos (Corner Grocer)
 * ARCHIVO: main.cpp
 * DESARROLLADOR: Manuel Giraldo
 * FECHA: Diciembre de 2026
 * ============================================================================
 */

#include "RastreadorComestibles.h"
#include <iostream>
#include <limits>
#include <string>

void mostrarMenuPrincipal();
int leerOpcionMenuValidada();
std::string leerTextoNoVacio(const std::string& mensaje);

int main() {
    std::cout << "======================================================\n";
    std::cout << "    SISTEMA DE SEGUIMIENTO DE ARTÍCULOS - CORNER GROCER\n";
    std::cout << "======================================================\n";

    RastreadorComestibles rastreador("CS210_Project_Three_Input_File.txt", "frequency.dat");

    if (!rastreador.cargarDatosDesdeArchivo()) {
        std::cerr << "Verifique que 'CS210_Project_Three_Input_File.txt' esté en el directorio.\n";
        return 1;
    }

    if (rastreador.guardarRespaldoFrecuencias()) {
        std::cout << "[INFO] Respaldo de datos generado automáticamente en 'frequency.dat'.\n";
    }

    int opcionSeleccionada = 0;

    do {
        mostrarMenuPrincipal();
        opcionSeleccionada = leerOpcionMenuValidada();

        switch (opcionSeleccionada) {
            case 1: {
                std::string articulo = leerTextoNoVacio("\nIngrese el nombre del artículo a buscar (ej. Spinach, Potatoes): ");
                int frecuencia = rastreador.obtenerFrecuenciaArticulo(articulo);

                std::cout << "\n------------------------------------------------------\n";
                if (frecuencia > 0) {
                    std::cout << "Resultado: El artículo '" << articulo
                              << "' fue comprado " << frecuencia << " veces.\n";
                } else {
                    std::cout << "Resultado: El artículo '" << articulo
                              << "' no registra compras en el archivo del día (Frecuencia: 0).\n";
                }
                std::cout << "------------------------------------------------------\n";
                break;
            }

            case 2:
                rastreador.imprimirFrecuenciasGenerales();
                break;

            case 3:
                rastreador.imprimirHistograma();
                break;

            case 4:
                std::cout << "\nCerrando el Sistema de Seguimiento de Corner Grocer. ¡Hasta pronto!\n";
                break;

            default:
                std::cout << "\n[ERROR] Opción no válida. Seleccione un número entre 1 y 4.\n";
                break;
        }
    } while (opcionSeleccionada != 4);

    return 0;
}

void mostrarMenuPrincipal() {
    std::cout << "\n-------------------- MENÚ PRINCIPAL ------------------\n";
    std::cout << "1. Buscar frecuencia de un artículo específico\n";
    std::cout << "2. Imprimir lista de frecuencia de todos los artículos\n";
    std::cout << "3. Imprimir histograma de frecuencia de artículos\n";
    std::cout << "4. Salir del programa\n";
    std::cout << "------------------------------------------------------\n";
    std::cout << "Seleccione una opción (1-4): ";
}

int leerOpcionMenuValidada() {
    int opcion = 0;
    while (true) {
        if (std::cin >> opcion && opcion >= 1 && opcion <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return opcion;
        }
        std::cout << "[ENTRADA INVÁLIDA] Por favor ingrese un número entero entre 1 y 4: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string leerTextoNoVacio(const std::string& mensaje) {
    std::string entrada;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, entrada);
        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        size_t fin = entrada.find_last_not_of(" \t\r\n");
        if (inicio != std::string::npos && fin != std::string::npos) {
            return entrada.substr(inicio, fin - inicio + 1);
        }
        std::cout << "[ENTRADA INVÁLIDA] El nombre del artículo no puede estar vacío.\n";
    }
}
