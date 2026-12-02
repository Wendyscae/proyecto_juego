#include "Tablero.h"
#include "SolucionadorAStar.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {
    // Lee un entero validando que no truenen las capturas si el usuario escribe letras
    int leerEntero(const std::string& mensaje) {
        int valor = 0;
        while (true) {
            std::cout << mensaje;
            if (std::cin >> valor) {
                return valor;
            }
            std::cout << "Entrada invalida. Escribe un numero entero.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Tablero actual;
    actual.generarAleatorioResoluble(20);
    Tablero meta; // Meta por defecto: 1-8 y espacio (0) al final
    SolucionadorAStar solucionador(50000);
    int opcion = -1;
    do {
        std::cout << "\n=== 8-PUZZLE (BASE INICIAL) ===\n";
        std::cout << "Distancia Manhattan actual a la meta: " << actual.calcularManhattan(meta) << "\n";
        actual.imprimir();
        std::cout << "\n1. Mover espacio vacio (fila y columna destino)\n";
        std::cout << "2. Generar nuevo tablero aleatorio\n";
        std::cout << "3. Sugerir siguiente movimiento (A* / Manhattan)\n";
        std::cout << "4. Resolver paso a paso desde estado actual a la meta\n";
        std::cout << "0. Salir\n";
        opcion = leerEntero("Elige una opcion: ");
        if (opcion == 1) {
            int f = leerEntero("Fila destino (0-2): ");
            int c = leerEntero("Columna destino (0-2): ");
            std::string desc;
            if (actual.moverVacio(f, c, desc)) {
                std::cout << "Movimiento realizado: " << desc << "\n";
            }
            else {
                std::cout << "Movimiento no valido. Debe estar adyacente al espacio vacio (0-2).\n";
            }
        }
        else if (opcion == 2) {
            actual.generarAleatorioResoluble(25);
            std::cout << "Nuevo tablero aleatorio generado.\n";
        }
        else if (opcion == 3) {
            Tablero sugerencia;
            if (solucionador.sugerirSiguienteEstado(actual, meta, sugerencia)) {
                std::cout << "Sugerencia de siguiente estado:\n";
                sugerencia.imprimir();
            }
            else {
                std::cout << "No se pudo encontrar sugerencia dentro del limite de nodos.\n";
            }
        }
        else if (opcion == 4) {
            std::vector<Tablero> ruta;
            int visitados = 0;
            if (solucionador.resolver(actual, meta, ruta, visitados)) {
                std::cout << "Solucion encontrada en " << (ruta.size() > 0 ? ruta.size() - 1 : 0)
                    << " pasos (nodos visitados: " << visitados << "):\n";
                for (size_t i = 0; i < ruta.size(); ++i) {
                    std::cout << "--- Paso " << i << " ---\n";
                    ruta[i].imprimir();
                }
            }
            else {
                std::cout << "No se encontro traza de solucion dentro del limite de nodos.\n";
            }
        }
        else if (opcion != 0) {
            std::cout << "Opcion fuera de rango.\n";
        }
    } while (opcion != 0);
    return 0;
}
