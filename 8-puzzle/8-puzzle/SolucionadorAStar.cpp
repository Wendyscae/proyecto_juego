#include "SolucionadorAStar.h"

SolucionadorAStar::SolucionadorAStar(int maxNodos)
    : limiteNodosExpandidos(maxNodos) {
}

bool SolucionadorAStar::resolver(const Tablero& inicio, const Tablero& meta, std::vector<Tablero>& rutaSolucion,
    int& nodosVisitados) const {
    rutaSolucion.clear();
    nodosVisitados = 0;
    if (inicio.esIgualA(meta)) {
        rutaSolucion.push_back(inicio);
        return true;
    }
    std::priority_queue<NodoAStar, std::vector<NodoAStar>, std::greater<NodoAStar>> abierta;
    std::set<std::string> cerrados;

    NodoAStar raiz;
    raiz.estado = inicio;
    raiz.g = 0;
    raiz.h = inicio.calcularManhattan(meta);
    raiz.f = raiz.g + raiz.h;
    raiz.camino.push_back(inicio);
    abierta.push(raiz);
    while (!abierta.empty() && nodosVisitados < limiteNodosExpandidos) {
        NodoAStar actual = abierta.top();
        abierta.pop();
        std::string claveActual = actual.estado.serializar();
        if (cerrados.count(claveActual) > 0) {
            continue;
        }
        cerrados.insert(claveActual);
        ++nodosVisitados;
        if (actual.estado.esIgualA(meta)) {
            rutaSolucion = actual.camino;
            return true;
        }
        std::vector<Tablero> sucesores = actual.estado.generarSucesores();
        for (const auto& sig : sucesores) {
            std::string claveSig = sig.serializar();
            if (cerrados.count(claveSig) > 0) {
                continue;
            }
            NodoAStar hijo;
            hijo.estado = sig;
            hijo.g = actual.g + 1;
            hijo.h = sig.calcularManhattan(meta);
            hijo.f = hijo.g + hijo.h;
            hijo.camino = actual.camino;
            hijo.camino.push_back(sig);
            abierta.push(hijo);
        }
    }
    return false;
}

bool SolucionadorAStar::sugerirSiguienteEstado(const Tablero& actual,
    const Tablero& meta,
    Tablero& sugerencia) const {
    std::vector<Tablero> ruta;
    int visitados = 0;
    if (!resolver(actual, meta, ruta, visitados) || ruta.size() < 2) {
        return false;
    }
    sugerencia = ruta[1];
    return true;
}
