#include "Tablero.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <set>

Tablero::Tablero() {
    matriz = { {
        {{1, 2, 3}},
        {{4, 5, 6}},
        {{7, 8, 0}}
    } };
}

Tablero::Tablero(const std::array<std::array<int, 3>, 3>& estadoInicial)
    : matriz(estadoInicial) {
}

void Tablero::establecerMatriz(const std::array<std::array<int, 3>, 3>& nuevaMatriz) {
    matriz = nuevaMatriz;
}

std::array<std::array<int, 3>, 3> Tablero::obtenerMatriz() const {
    return matriz;
}

void Tablero::obtenerPosicionVacio(int& fila, int& col) const {
    for (int f = 0; f < 3; ++f) {
        for (int c = 0; c < 3; ++c) {
            if (matriz[f][c] == 0) {
                fila = f;
                col = c;
                return;
            }
        }
    }
    fila = -1;
    col = -1;
}

bool Tablero::esMovimientoValido(int nuevaFila, int nuevaCol) const {
    return (nuevaFila >= 0 && nuevaFila < 3 && nuevaCol >= 0 && nuevaCol < 3);
}

bool Tablero::moverVacio(int nuevaFila, int nuevaCol, std::string& descripcionMovimiento) {
    int filaVacio = -1, colVacio = -1;
    obtenerPosicionVacio(filaVacio, colVacio);
    if (filaVacio == -1 || !esMovimientoValido(nuevaFila, nuevaCol)) {
        return false;
    }
    int diffFila = std::abs(nuevaFila - filaVacio);//solo se puede mover a casilla ortogonalmente adyacentes
    int diffCol = std::abs(nuevaCol - colVacio);
    if (diffFila + diffCol != 1) {
        return false;
    }
    int fichaMovida = matriz[nuevaFila][nuevaCol];
    matriz[filaVacio][colVacio] = fichaMovida;
    matriz[nuevaFila][nuevaCol] = 0;

    if (nuevaFila < filaVacio) {
        descripcionMovimiento = "Mover ficha " + std::to_string(fichaMovida) + " hacia ABAJO";
    }
    else if (nuevaFila > filaVacio) {
        descripcionMovimiento = "Mover ficha " + std::to_string(fichaMovida) + " hacia ARRIBA";
    }
    else if (nuevaCol < colVacio) {
        descripcionMovimiento = "Mover ficha " + std::to_string(fichaMovida) + " hacia DERECHA";
    }
    else {
        descripcionMovimiento = "Mover ficha " + std::to_string(fichaMovida) + " hacia IZQUIERDA";
    }
    return true;
}

int Tablero::contarInversiones() const {
    std::vector<int> lineal;
    for (int f = 0; f < 3; ++f) {
        for (int c = 0; c < 3; ++c) {
            if (matriz[f][c] != 0) {
                lineal.push_back(matriz[f][c]);
            }
        }
    }
    int inversiones = 0;
    for (size_t i = 0; i < lineal.size(); ++i) {
        for (size_t j = i + 1; j < lineal.size(); ++j) {
            if (lineal[i] > lineal[j]) {
                ++inversiones;
            }
        }
    }
    return inversiones;
}

void Tablero::generarAleatorioResoluble(int movimientosMezcla) {
    //va de la meta estandar y aplicamos movimientos validos aleatorios para que el estado resultamte siempre tenga solucion
    *this = Tablero();
    std::string dummy;
    const int dFila[4] = { -1, 1, 0, 0 };
    const int dCol[4] = { 0, 0, -1, 1 };
    int ultimoOpuesto = -1;
    for (int i = 0; i < movimientosMezcla; ++i) {
        int fv = -1, cv = -1;
        obtenerPosicionVacio(fv, cv);
        std::vector<int> opciones;
        for (int dir = 0; dir < 4; ++dir) {
            int nf = fv + dFila[dir];
            int nc = cv + dCol[dir];
            if (esMovimientoValido(nf, nc)) {
                opciones.push_back(dir);
            }
        }
        if (!opciones.empty()) {
            int elegido = opciones[std::rand() % opciones.size()];
            int nf = fv + dFila[elegido];
            int nc = cv + dCol[elegido];
            moverVacio(nf, nc, dummy);
        }
    }
    Tablero metaEstandar;//hace que no inicie ya resuleto
    if (esIgualA(metaEstandar)) {
        generarAleatorioResoluble(movimientosMezcla + 5);
    }
}

bool Tablero::esIgualA(const Tablero& meta) const {
    return matriz == meta.matriz;
}

int Tablero::calcularManhattan(const Tablero& meta) const {
    int distanciaTotal = 0;
    for (int f = 0; f < 3; ++f) {
        for (int c = 0; c < 3; ++c) {
            int valor = matriz[f][c];
            if (valor == 0) continue; //el espacio vacio no cuenta
            int metaF = -1, metaC = -1;//localiza la posi objetivo de 'valor' en la  meta
            for (int mf = 0; mf < 3; ++mf) {
                for (int mc = 0; mc < 3; ++mc) {
                    if (meta.matriz[mf][mc] == valor) {
                        metaF = mf;
                        metaC = mc;
                        break;
                    }
                }
            }
            distanciaTotal += std::abs(f - metaF) + std::abs(c - metaC);
        }
    }
    return distanciaTotal;
}

std::vector<Tablero> Tablero::generarSucesores() const {
    std::vector<Tablero> sucesores;
    int fv = -1, cv = -1;
    obtenerPosicionVacio(fv, cv);
    const int dFila[4] = { -1, 1, 0, 0 };
    const int dCol[4] = { 0, 0, -1, 1 };
    std::string desc;
    for (int dir = 0; dir < 4; ++dir) {
        int nf = fv + dFila[dir];
        int nc = cv + dCol[dir];
        if (esMovimientoValido(nf, nc)) {
            Tablero copia = *this;
            if (copia.moverVacio(nf, nc, desc)) {
                sucesores.push_back(copia);
            }
        }
    }
    return sucesores;
}

std::string Tablero::serializar() const {
    std::string clave;
    clave.reserve(9);
    for (int f = 0; f < 3; ++f) {
        for (int c = 0; c < 3; ++c) {
            clave.push_back(static_cast<char>('0' + matriz[f][c]));
        }
    }
    return clave;
}

void Tablero::imprimir() const {
    std::cout << "+---+---+---+\n";
    for (int f = 0; f < 3; ++f) {
        std::cout << "|";
        for (int c = 0; c < 3; ++c) {
            if (matriz[f][c] == 0) {
                std::cout << "   |";
            }
            else {
                std::cout << " " << matriz[f][c] << " |";
            }
        }
        std::cout << "\n+---+---+---+\n";
    }
}
