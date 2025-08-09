#ifndef MENU_H
#define MENU_H

#include "FechaHora.h"
#include "Validaciones.h"
#include "ArbolAVLSucursales.h"
#include "MenuUI.h"
#include "GestorCitas.h"
#include "OperacionesBancarias.h"
#include "GestorCuentas.h"

// Forward declarations
class Banco;
class ArbolAVLSucursales;
class SucursalBancaria;
class GestorSucursales;

/**
 * @brief Clase principal para gestionar la interfaz de usuario del sistema bancario
 * 
 * Esta clase coordina las diferentes responsabilidades del sistema,
 * delegando tareas específicas a clases especializadas.
 */
class Menu {
private:
    // Core dependencies
    ArbolAVLSucursales& arbolSucursales;
    SucursalBancaria* sucursalActual;
    FechaHora horaActual;
    
    // Specialized managers
    MenuUI* menuUI;
    GestorCitas* gestorCitas;
    OperacionesBancarias* operacionesBancarias;
    GestorCuentas* gestorCuentas;

    // Sucursal management
    void seleccionarSucursal();
    void procesarSeleccionSucursal(int opcion);
    void confirmarSeleccionSucursal(const std::string& codigoSucursal, const std::string& nombreSucursal);
    void salirDelSistema();

    // Menu option processing
    void procesarOpcionMenuPrincipal(int opcion);
    void procesarOperacionesBancarias(int opcion);
    void procesarOperacionesAvanzadas(int opcion);
    void procesarOperacionesCitas(int opcion);

public:
    /**
     * @brief Constructor que inicializa el menú con el árbol de sucursales
     * @param arbol Referencia al árbol de sucursales
     */
    Menu(ArbolAVLSucursales& arbol);
    
    /**
     * @brief Destructor que libera recursos
     */
    ~Menu();
    
    /**
     * @brief Muestra el menú principal del sistema
     */
    void mostrar();
};

#endif