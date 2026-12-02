#ifndef SOLUCIONADOR_ASTAR_H
#define SOLUCIONADOR_ASTAR_H

#include "Tablero.h"
#include <queue>
#include <set>
#include <string>
#include <vector>

struct NodoAStar {
    Tablero estado;
    int g; //costo real (profundidad y movimientos realizados)
    int h; //Heuristica Manhattan
    int f; //f(n) = g(n) + h(n)
    std::vector<Tablero> camino;
    bool operator>(const NodoAStar& otro) const {
        if (f != otro.f) return f > otro.f;
        return h > otro.h;
    }
};

class SolucionadorAStar {
private:
    int limiteNodosExpandidos;
public:
    explicit SolucionadorAStar(int maxNodos = 50000);
    //resuelve desde 'inicio' hasta 'meta' y devuelve true si encontro solucion
    bool resolver(const Tablero& inicio, const Tablero& meta, std::vector<Tablero>& rutaSolucion, int& nodosVisitados) const;

    //sugiere el siguiente tablero recomendado a partir del estado actual
    bool sugerirSiguienteEstado(const Tablero& actual, const Tablero& meta, Tablero& sugerencia) const;
};

#endif
