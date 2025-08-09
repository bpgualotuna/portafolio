#ifndef ARBOLAVL_H
#define ARBOLAVL_H

#include <iostream>
#include <string>
#include <vector>

struct NodoAVLEdad {
    double dato;
    NodoAVLEdad* izquierda;
    NodoAVLEdad* derecha;
    NodoAVLEdad* padre;
    int factorEquilibrio;
    int alturaIzquierda;
    int alturaDerecha;
    
    NodoAVLEdad(double valor) : dato(valor), izquierda(nullptr), derecha(nullptr), 
                           padre(nullptr), factorEquilibrio(0), alturaIzquierda(0), alturaDerecha(0) {}
};

class ArbolAVL {
private:
    NodoAVLEdad* raiz;
    
    // Métodos auxiliares para el balanceo
    int calcularAltura(NodoAVLEdad* nodo);
    void actualizarFactorEquilibrio(NodoAVLEdad* nodo);
    NodoAVLEdad* buscarNodoDesequilibrado(NodoAVLEdad* nodo);
    
    // Rotaciones
    void rotacionIzquierdaIzquierda(NodoAVLEdad* nodo);
    void rotacionDerechaDerecha(NodoAVLEdad* nodo);
    void rotacionIzquierdaDerecha(NodoAVLEdad* nodo);
    void rotacionDerechaIzquierda(NodoAVLEdad* nodo);
    
    // Métodos auxiliares
    void balancearArbol(NodoAVLEdad* nodo);
    void limpiarArbol(NodoAVLEdad* nodo);
    void mostrarArbolRecursivo(NodoAVLEdad* nodo, int nivel) const;
    
    // Métodos para manejo de edades desde archivo
    int extraerEdadDeLinea(const std::string& linea);
    
public:
    ArbolAVL();
    ~ArbolAVL();
    
    // Métodos principales
    void insertar(double dato);
    void mostrarArbol() const;
    void limpiar();
    bool estaVacio() const;
    int obtenerAltura() const;
    void mostrarFactorEquilibrio() const;
    void mostrarFactorEquilibrioRecursivo(NodoAVLEdad* nodo) const;
    
    // Método para el visualizador
    NodoAVLEdad* obtenerRaiz() const;
    
    // Método para poblar desde archivo de edades
    void poblarDesdeArchivoEdades(const char* nombreArchivo);
};

#endif 