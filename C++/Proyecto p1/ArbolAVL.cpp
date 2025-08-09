#include "ArbolAVL.h"
#include <algorithm>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>

// Constructor
ArbolAVL::ArbolAVL() : raiz(nullptr) {}

// Destructor
ArbolAVL::~ArbolAVL() {
    limpiar();
}

// Verificar si el arbol esta vacio
bool ArbolAVL::estaVacio() const {
    return raiz == nullptr;
}

// Calcular altura de un nodo
int ArbolAVL::calcularAltura(NodoAVLEdad* nodo) {
    if (nodo == nullptr) {
        return 0;
    }
    
    nodo->alturaIzquierda = calcularAltura(nodo->izquierda);
    nodo->alturaDerecha = calcularAltura(nodo->derecha);
    nodo->factorEquilibrio = nodo->alturaDerecha - nodo->alturaIzquierda;
    
    return std::max(nodo->alturaIzquierda, nodo->alturaDerecha) + 1;
}

// Actualizar factor de equilibrio
void ArbolAVL::actualizarFactorEquilibrio(NodoAVLEdad* nodo) {
    if (nodo != nullptr) {
        calcularAltura(nodo);
    }
}

// Buscar nodo desequilibrado
NodoAVLEdad* ArbolAVL::buscarNodoDesequilibrado(NodoAVLEdad* nodo) {
    if (nodo == nullptr) {
        return nullptr;
    }
    
    NodoAVLEdad* desequilibrado = buscarNodoDesequilibrado(nodo->izquierda);
    if (desequilibrado != nullptr) {
        return desequilibrado;
    }
    
    if (nodo->factorEquilibrio > 1 || nodo->factorEquilibrio < -1) {
        return nodo;
    }
    
    return buscarNodoDesequilibrado(nodo->derecha);
}

// Rotacion Izquierda-Izquierda
void ArbolAVL::rotacionIzquierdaIzquierda(NodoAVLEdad* nodo) {
    NodoAVLEdad* hijo = nodo->izquierda;
    
    if (nodo == raiz) {
        raiz = hijo;
        hijo->padre = nullptr;
    } else {
        NodoAVLEdad* padre = nodo->padre;
        if (padre->izquierda == nodo) {
            padre->izquierda = hijo;
        } else {
            padre->derecha = hijo;
        }
        hijo->padre = padre;
    }
    
    nodo->izquierda = hijo->derecha;
    if (hijo->derecha != nullptr) {
        hijo->derecha->padre = nodo;
    }
    
    hijo->derecha = nodo;
    nodo->padre = hijo;
}

// Rotacion Derecha-Derecha
void ArbolAVL::rotacionDerechaDerecha(NodoAVLEdad* nodo) {
    NodoAVLEdad* hijo = nodo->derecha;
    
    if (nodo == raiz) {
        raiz = hijo;
        hijo->padre = nullptr;
    } else {
        NodoAVLEdad* padre = nodo->padre;
        if (padre->izquierda == nodo) {
            padre->izquierda = hijo;
        } else {
            padre->derecha = hijo;
        }
        hijo->padre = padre;
    }
    
    nodo->derecha = hijo->izquierda;
    if (hijo->izquierda != nullptr) {
        hijo->izquierda->padre = nodo;
    }
    
    hijo->izquierda = nodo;
    nodo->padre = hijo;
}

// Rotacion Izquierda-Derecha
void ArbolAVL::rotacionIzquierdaDerecha(NodoAVLEdad* nodo) {
    NodoAVLEdad* hijo = nodo->izquierda;
    NodoAVLEdad* nieto = hijo->derecha;
    
    if (nodo == raiz) {
        raiz = nieto;
        nieto->padre = nullptr;
    } else {
        NodoAVLEdad* padre = nodo->padre;
        if (padre->izquierda == nodo) {
            padre->izquierda = nieto;
        } else {
            padre->derecha = nieto;
        }
        nieto->padre = padre;
    }
    
    hijo->derecha = nieto->izquierda;
    if (nieto->izquierda != nullptr) {
        nieto->izquierda->padre = hijo;
    }
    
    nodo->izquierda = nieto->derecha;
    if (nieto->derecha != nullptr) {
        nieto->derecha->padre = nodo;
    }
    
    nieto->izquierda = hijo;
    nieto->derecha = nodo;
    hijo->padre = nieto;
    nodo->padre = nieto;
}

// Rotacion Derecha-Izquierda
void ArbolAVL::rotacionDerechaIzquierda(NodoAVLEdad* nodo) {
    NodoAVLEdad* hijo = nodo->derecha;
    NodoAVLEdad* nieto = hijo->izquierda;
    
    if (nodo == raiz) {
        raiz = nieto;
        nieto->padre = nullptr;
    } else {
        NodoAVLEdad* padre = nodo->padre;
        if (padre->izquierda == nodo) {
            padre->izquierda = nieto;
        } else {
            padre->derecha = nieto;
        }
        nieto->padre = padre;
    }
    
    hijo->izquierda = nieto->derecha;
    if (nieto->derecha != nullptr) {
        nieto->derecha->padre = hijo;
    }
    
    nodo->derecha = nieto->izquierda;
    if (nieto->izquierda != nullptr) {
        nieto->izquierda->padre = nodo;
    }
    
    nieto->derecha = hijo;
    nieto->izquierda = nodo;
    hijo->padre = nieto;
    nodo->padre = nieto;
}

// Balancear arbol
void ArbolAVL::balancearArbol(NodoAVLEdad* nodo) {
    if (nodo == nullptr) return;
    
    actualizarFactorEquilibrio(nodo);
    NodoAVLEdad* desequilibrado = buscarNodoDesequilibrado(nodo);
    
    if (desequilibrado != nullptr) {
        if (desequilibrado->factorEquilibrio > 1) {
            // Desbalance a la derecha
            if (desequilibrado->derecha->factorEquilibrio >= 0) {
                // Rotacion Derecha-Derecha
                rotacionDerechaDerecha(desequilibrado);
            } else {
                // Rotacion Derecha-Izquierda
                rotacionDerechaIzquierda(desequilibrado);
            }
        } else if (desequilibrado->factorEquilibrio < -1) {
            // Desbalance a la izquierda
            if (desequilibrado->izquierda->factorEquilibrio <= 0) {
                // Rotacion Izquierda-Izquierda
                rotacionIzquierdaIzquierda(desequilibrado);
            } else {
                // Rotacion Izquierda-Derecha
                rotacionIzquierdaDerecha(desequilibrado);
            }
        }
        
        // Recalcular alturas despues de la rotacion
        actualizarFactorEquilibrio(raiz);
    }
}

// Insertar nodo
void ArbolAVL::insertar(double dato) {
    NodoAVLEdad* nuevo = new NodoAVLEdad(dato);
    
    if (raiz == nullptr) {
        raiz = nuevo;
        return;
    }
    
    NodoAVLEdad* actual = raiz;
    NodoAVLEdad* padre = nullptr;
    
    // Encontrar posicion de insercion
    while (actual != nullptr) {
        padre = actual;
        if (dato < actual->dato) {
            actual = actual->izquierda;
        } else {
            actual = actual->derecha;
        }
    }
    
    // Insertar nodo
    if (dato < padre->dato) {
        padre->izquierda = nuevo;
    } else {
        padre->derecha = nuevo;
    }
    nuevo->padre = padre;
    
    // Balancear arbol
    balancearArbol(raiz);
}

// Mostrar arbol recursivamente
void ArbolAVL::mostrarArbolRecursivo(NodoAVLEdad* nodo, int nivel) const {
    if (nodo == nullptr) {
        return;
    }
    
    mostrarArbolRecursivo(nodo->derecha, nivel + 1);
    
    for (int i = 0; i < nivel; i++) {
        std::cout << "    ";
    }
    
    std::cout << nodo->dato << std::endl;
    
    mostrarArbolRecursivo(nodo->izquierda, nivel + 1);
}

// Mostrar arbol
void ArbolAVL::mostrarArbol() const {
    if (estaVacio()) {
        std::cout << "El arbol esta vacio." << std::endl;
        return;
    }
    
    std::cout << "\n=== ARBOL AVL (ROTADO 90 GRADOS A LA IZQUIERDA) ===" << std::endl;
    mostrarArbolRecursivo(raiz, 0);
    std::cout << "==================================================" << std::endl;
}

// Mostrar factor de equilibrio recursivamente
void ArbolAVL::mostrarFactorEquilibrioRecursivo(NodoAVLEdad* nodo) const {
    if (nodo != nullptr) {
        std::cout << "Dato: " << nodo->dato << " | FE: " << nodo->factorEquilibrio 
                  << " | Altura Izq: " << nodo->alturaIzquierda 
                  << " | Altura Der: " << nodo->alturaDerecha << std::endl;
        mostrarFactorEquilibrioRecursivo(nodo->izquierda);
        mostrarFactorEquilibrioRecursivo(nodo->derecha);
    }
}

// Mostrar factor de equilibrio
void ArbolAVL::mostrarFactorEquilibrio() const {
    if (estaVacio()) {
        std::cout << "El arbol esta vacio." << std::endl;
        return;
    }
    
    std::cout << "\n=== FACTORES DE EQUILIBRIO ===" << std::endl;
    mostrarFactorEquilibrioRecursivo(raiz);
    std::cout << "=============================" << std::endl;
}

// Obtener altura del arbol
int ArbolAVL::obtenerAltura() const {
    if (estaVacio()) {
        return 0;
    }
    return std::max(raiz->alturaIzquierda, raiz->alturaDerecha) + 1;
}

// Limpiar arbol recursivamente
void ArbolAVL::limpiarArbol(NodoAVLEdad* nodo) {
    if (nodo != nullptr) {
        limpiarArbol(nodo->izquierda);
        limpiarArbol(nodo->derecha);
        delete nodo;
    }
}

// Limpiar arbol
void ArbolAVL::limpiar() {
    limpiarArbol(raiz);
    raiz = nullptr;
}

// Obtener raiz del arbol
NodoAVLEdad* ArbolAVL::obtenerRaiz() const {
    return raiz;
} 

// Nuevo: extraer edad desde una linea del archivo
int ArbolAVL::extraerEdadDeLinea(const std::string& linea) {
    // El campo de fecha de nacimiento es el septimo (indice 6, separado por comas)
    std::istringstream ss(linea);
    std::string token;
    int campo = 0;
    std::string fechaNacimiento;
    while (std::getline(ss, token, ',')) {
        if (campo == 6) {
            fechaNacimiento = token;
            break;
        }
        campo++;
    }
    // Formato esperado: DD-MM-AAAA
    int dia = 1, mes = 1, anio = 2000;
    if (sscanf(fechaNacimiento.c_str(), "%d-%d-%d", &dia, &mes, &anio) == 3) {
        // Obtener anio actual
        time_t t = time(nullptr);
        struct tm* now = localtime(&t);
        int anioActual = now->tm_year + 1900;
        int mesActual = now->tm_mon + 1;
        int diaActual = now->tm_mday;
        int edad = anioActual - anio;
        if (mesActual < mes || (mesActual == mes && diaActual < dia)) {
            edad--;
        }
        return edad;
    }
    return -1; // Error
}

// Nuevo: poblar el arbol con edades desde un archivo
void ArbolAVL::poblarDesdeArchivoEdades(const char* nombreArchivo) {
    std::ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir el archivo de cuentas: " << nombreArchivo << std::endl;
        return;
    }
    std::string linea;
    while (std::getline(archivo, linea)) {
        int edad = extraerEdadDeLinea(linea);
        if (edad > 0) {
            insertar(edad);
        }
    }
    archivo.close();
} 