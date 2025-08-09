#include "GestorSucursales.h"
#include <cstring>
#include <iostream>

GestorSucursales::GestorSucursales(ArbolAVLSucursales* arbol) : arbolSucursales(arbol) {
    cantidadSucursales = 3; // Central, Norte, Sur
    ubicaciones = new UbicacionSucursal[cantidadSucursales];
    inicializarUbicaciones();
}

GestorSucursales::~GestorSucursales() {
    liberarUbicaciones();
    delete[] ubicaciones;
}

void GestorSucursales::inicializarUbicaciones() {
    // Sucursal Central (001)
    ubicaciones[0].codigoSucursal = new char[4];
    strcpy(ubicaciones[0].codigoSucursal, "001");
    ubicaciones[0].nombreSucursal = new char[20];
    strcpy(ubicaciones[0].nombreSucursal, "Sucursal Central");
    ubicaciones[0].zona = 2; // Centro
    ubicaciones[0].prioridad = 1; // Mayor prioridad
    
    // Sucursal Norte (002)
    ubicaciones[1].codigoSucursal = new char[4];
    strcpy(ubicaciones[1].codigoSucursal, "002");
    ubicaciones[1].nombreSucursal = new char[20];
    strcpy(ubicaciones[1].nombreSucursal, "Sucursal Norte");
    ubicaciones[1].zona = 1; // Norte
    ubicaciones[1].prioridad = 2;
    
    // Sucursal Sur (003)
    ubicaciones[2].codigoSucursal = new char[4];
    strcpy(ubicaciones[2].codigoSucursal, "003");
    ubicaciones[2].nombreSucursal = new char[20];
    strcpy(ubicaciones[2].nombreSucursal, "Sucursal Sur");
    ubicaciones[2].zona = 3; // Sur
    ubicaciones[2].prioridad = 3;
}

void GestorSucursales::liberarUbicaciones() {
    for (int i = 0; i < cantidadSucursales; i++) {
        delete[] ubicaciones[i].codigoSucursal;
        delete[] ubicaciones[i].nombreSucursal;
    }
}

SucursalBancaria* GestorSucursales::buscarSucursalPorCodigo(const char* codigo) {
    return arbolSucursales->buscar(codigo);
}

int GestorSucursales::determinarZonaCliente(const std::string& cedula) {
    // Algoritmo simple: usar el último dígito de la cédula para determinar zona
    if (cedula.empty()) return 2; // Por defecto centro
    
    char ultimoDigito = cedula[cedula.length() - 1];
    int digito = ultimoDigito - '0';
    
    if (digito >= 0 && digito <= 3) return 1; // Norte
    else if (digito >= 4 && digito <= 6) return 2; // Centro
    else return 3; // Sur
}

SucursalBancaria* GestorSucursales::asignarSucursalAutomatica(const std::string& cedula, const FechaHora& fecha, int hora) {
    int zonaCliente = determinarZonaCliente(cedula);
    
    // Primero intentar con la zona preferida del cliente
    for (int i = 0; i < cantidadSucursales; i++) {
        if (ubicaciones[i].zona == zonaCliente) {
            SucursalBancaria* sucursal = buscarSucursalPorCodigo(ubicaciones[i].codigoSucursal);
            if (sucursal && sucursal->tieneDisponibilidad(fecha, hora)) {
                std::cout << "Sucursal asignada automáticamente: " << ubicaciones[i].nombreSucursal 
                          << " (Zona preferida del cliente)\n";
                return sucursal;
            }
        }
    }
    
    // Si no hay disponibilidad en la zona preferida, buscar en cualquier sucursal disponible
    for (int i = 0; i < cantidadSucursales; i++) {
        SucursalBancaria* sucursal = buscarSucursalPorCodigo(ubicaciones[i].codigoSucursal);
        if (sucursal && sucursal->tieneDisponibilidad(fecha, hora)) {
            std::cout << "Sucursal asignada automáticamente: " << ubicaciones[i].nombreSucursal 
                      << " (Disponibilidad encontrada)\n";
            return sucursal;
        }
    }
    
    // Si no hay disponibilidad en ninguna sucursal, retornar la menos cargada
    SucursalBancaria* sucursalMenosCargada = obtenerSucursalMenosCargada(fecha, hora);
    if (sucursalMenosCargada) {
        std::cout << "Sucursal asignada automáticamente: " << sucursalMenosCargada->obtenerNombre() 
                  << " (Menos cargada)\n";
    }
    return sucursalMenosCargada;
}

void GestorSucursales::mostrarSucursalesDisponibles(const FechaHora& fecha, int hora) {
    std::cout << "\n=== SUCURSALES DISPONIBLES ===\n";
    for (int i = 0; i < cantidadSucursales; i++) {
        SucursalBancaria* sucursal = buscarSucursalPorCodigo(ubicaciones[i].codigoSucursal);
        if (sucursal) {
            bool disponible = sucursal->tieneDisponibilidad(fecha, hora);
            std::cout << ubicaciones[i].nombreSucursal << " (" << ubicaciones[i].codigoSucursal << "): ";
            std::cout << (disponible ? "DISPONIBLE" : "OCUPADA") << "\n";
        }
    }
    std::cout << "===============================\n";
}

SucursalBancaria* GestorSucursales::obtenerSucursalMenosCargada(const FechaHora& fecha, int hora) {
    (void)fecha; // Marcar como no utilizado
    (void)hora;  // Marcar como no utilizado
    
    SucursalBancaria* sucursalMenosCargada = nullptr;
    int menorCantidadCitas = INT_MAX;
    
    for (int i = 0; i < cantidadSucursales; i++) {
        SucursalBancaria* sucursal = buscarSucursalPorCodigo(ubicaciones[i].codigoSucursal);
        if (sucursal) {
            int cantidadCitas = sucursal->obtenerCantidadCitas();
            if (cantidadCitas < menorCantidadCitas) {
                menorCantidadCitas = cantidadCitas;
                sucursalMenosCargada = sucursal;
            }
        }
    }
    
    return sucursalMenosCargada;
}

bool GestorSucursales::hayDisponibilidadEnSucursal(const char* codigoSucursal, const FechaHora& fecha, int hora) {
    SucursalBancaria* sucursal = buscarSucursalPorCodigo(codigoSucursal);
    return sucursal ? sucursal->tieneDisponibilidad(fecha, hora) : false;
} 