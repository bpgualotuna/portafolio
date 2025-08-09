#ifndef BANCO_H
#define BANCO_H

#include "ListaDobleCircular.h"
#include "Cuenta.h"
#include "FechaHora.h"
#include <fstream>
#include <string>
#include <functional>

// Forward declarations
class OrdenadorCuentas;
class CifradoCRC32;
class GestorArchivo;
class GestorBusqueda;
class GestorNegocio;
class InterfazUsuario;

/**
 * @brief Clase principal para gestionar las operaciones bancarias
 * 
 * Esta clase maneja todas las operaciones relacionadas con cuentas bancarias,
 * incluyendo creación, depósitos, retiros, búsquedas y gestión de archivos.
 */
class Banco {
private:
    // Core data structures
    ListaDobleCircular<Cuenta*> cuentas;
    int conteoAhorros;
    int conteoCorrientes;
    
    // Bank identification
    char* codigoBanco;      // 2 dígitos, e.g., "01"
    char* codigoSucursal;   // 3 dígitos, e.g., "001"
    char* sucursalActual;   // 3 dígitos para la sucursal en uso actual
    
    // File management
    std::string archivoCuentas;
    std::string hashCuentasTexto;
    std::string prefijoHashCopiaSeguridad;
    std::time_t ultimaModificacion;

    // Manager classes
    GestorArchivo* gestorArchivo;
    GestorBusqueda* gestorBusqueda;
    GestorNegocio* gestorNegocio;
    InterfazUsuario* interfazUsuario;

public:
    /**
     * @brief Constructor que inicializa el banco con códigos específicos
     * @param codBanco Código del banco (2 dígitos)
     * @param codSucursal Código de la sucursal (3 dígitos)
     */
    Banco(const char* codBanco, const char* codSucursal);
    
    /**
     * @brief Destructor que libera recursos
     */
    ~Banco();

    // Financial operations (delegated to OperacionesBancarias)
    void depositar(const char* idUsuario, double monto);
    void retirar(const char* idUsuario, double monto);
    void consultarSaldo(const char* idUsuario);

    // Utility operations
    void mostrarCuentas() const;
    void establecerSucursalActual(const char* codigoSucursal);
    char* obtenerSucursalActual() const;
    
    // Getters for manager classes
    GestorArchivo* obtenerGestorArchivo() const;
    GestorBusqueda* obtenerGestorBusqueda() const;
    GestorNegocio* obtenerGestorNegocio() const;
    InterfazUsuario* obtenerInterfazUsuario() const;
    
    // Getters for data
    ListaDobleCircular<Cuenta*>& obtenerCuentas();
    int obtenerConteoAhorros() const;
    int obtenerConteoCorrientes() const;
    char* obtenerCodigoBanco() const;
    char* obtenerCodigoSucursal() const;
};

#endif