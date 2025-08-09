#ifndef NODO_H
#define NODO_H

template<typename T>
class Nodoavl {
private:
    T dato;
    NodoAVL<T>* siguiente;
    
public:
    // Constructor
    NodoAVL(T valor);
    
    // Getters y setters
    T getDato() const;
    void setDato(T valor);
    NodoAVL<T>* getSiguiente() const;
    void setSiguiente(NodoAVL<T>* sig);
    
    // Destructor
    ~NodoAVL();
};

// Implementación de métodos inline
template<typename T>
NodoAVL<T>::NodoAVL(T valor) : dato(valor), siguiente(nullptr) {}

template<typename T>
T NodoAVL<T>::getDato() const {
    return dato;
}

template<typename T>
void NodoAVL<T>::setDato(T valor) {
    dato = valor;
}

template<typename T>
NodoAVL<T>* NodoAVL<T>::getSiguiente() const {
    return siguiente;
}

template<typename T>
void NodoAVL<T>::setSiguiente(NodoAVL<T>* sig) {
    siguiente = sig;
}

template<typename T>
NodoAVL<T>::~NodoAVL() {
    // El destructor no elimina el siguiente nodo
    // para evitar eliminación en cascada no deseada
}

#endif 