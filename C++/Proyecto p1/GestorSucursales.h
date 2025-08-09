#ifndef GESTOR_SUCURSALES_H
#define GESTOR_SUCURSALES_H

#include "ArbolAVLSucursales.h"
#include "SucursalBancaria.h"
#include "FechaHora.h"
#include <string>

class GestorSucursales {
private:
    ArbolAVLSucursales* arbolSucursales;
    
    // Estructura para información de ubicación de sucursales
    struct UbicacionSucursal {
        char* codigoSucursal;
        char* nombreSucursal;
        int zona; // 1: Norte, 2: Centro, 3: Sur
        int prioridad; // Prioridad de asignación (menor = mayor prioridad)
    };
    
    UbicacionSucursal* ubicaciones;
    int cantidadSucursales;
    
    void inicializarUbicaciones();
    void liberarUbicaciones();
    SucursalBancaria* buscarSucursalPorCodigo(const char* codigo);
    int determinarZonaCliente(const std::string& cedula); // Algoritmo simple basado en cédula

public:
    GestorSucursales(ArbolAVLSucursales* arbol);
    ~GestorSucursales();
    
    // Método principal para asignar sucursal automáticamente
    SucursalBancaria* asignarSucursalAutomatica(const std::string& cedula, const FechaHora& fecha, int hora);
    
    // Métodos auxiliares
    void mostrarSucursalesDisponibles(const FechaHora& fecha, int hora);
    SucursalBancaria* obtenerSucursalMenosCargada(const FechaHora& fecha, int hora);
    bool hayDisponibilidadEnSucursal(const char* codigoSucursal, const FechaHora& fecha, int hora);
};

#endif 