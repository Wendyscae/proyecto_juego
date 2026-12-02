#ifndef TABLERO_H
#define TABLERO_H

#include <array>
#include <string>
#include <vector>

class Tablero {
private:
    std::array<std::array<int, 3>, 3> matriz; //0 es el espacio vacio
    int contarInversiones() const;//cuenta inversiones para ver si un estado es resoluble
public:
    Tablero();
    explicit Tablero(const std::array<std::array<int, 3>, 3>& estadoInicial);
    void establecerMatriz(const std::array<std::array<int, 3>, 3>& nuevaMatriz);
    std::array<std::array<int, 3>, 3> obtenerMatriz() const;
    
    void obtenerPosicionVacio(int& fila, int& col) const;//busca coordenadas del espacio vacio
    
    bool esMovimientoValido(int nuevaFila, int nuevaCol) const;//verifica si intercambiar el vacio con nuevaFila y nuevaCola valido
    
    bool moverVacio(int nuevaFila, int nuevaCol, std::string& descripcionMovimiento);//si es valido hace el se mueve y da true
    
    void generarAleatorioResoluble(int movimientosMezcla = 25);//genera un tablero aleatorio resoluble
    
    bool esIgualA(const Tablero& meta) const;//compara si el tablero actual coincide con la meta
    
    int calcularManhattan(const Tablero& meta) const;//calcula la heuristica de Distancia Manhattan a un tablero meta
    
    std::vector<Tablero> generarSucesores() const;//genera todos los tableros sucesores validos a partir del estado  actual
    
    std::string serializar() const;//serializa el estado a cadena (util para conjuntos de visitados)
    
    void imprimir() const;//muestra  el tablero
};

#endif
