#ifndef GESTOR_CITAS_H
#define GESTOR_CITAS_H

#include "FechaHora.h"
#include "Validaciones.h"
#include "SucursalBancaria.h"
#include "GestorSucursales.h"
#include <string>

// Forward declarations
class ArbolAVLSucursales;

/**
 * @brief Estructura para almacenar los datos de una cita
 */
struct DatosCita {
    std::string cedula;
    std::string nombre;
    std::string apellido;
    int ubicacionSeleccionada;
    FechaHora fecha;
    int hora;
};

/**
 * @brief Clase para gestionar la lógica de citas
 * 
 * Esta clase maneja toda la lógica relacionada con citas,
 * incluyendo validación, asignación de sucursales y gestión de datos.
 */
class GestorCitas {
private:
    ArbolAVLSucursales& arbolSucursales;
    GestorSucursales* gestorSucursales;

    // Data validation
    bool validarDatosCita(const DatosCita& datos);
    bool validarFechaCita(const FechaHora& fecha);
    bool validarHoraCita(int hora);
    
    // Client data management
    void obtenerDatosCliente(const std::string& cedula, std::string& nombre, std::string& apellido);
    SucursalBancaria* obtenerSucursalReferencia();
    bool buscarClienteExistente(SucursalBancaria* sucursal, const std::string& cedula, std::string& nombre, std::string& apellido);
    void mostrarDatosClienteExistente(const std::string& nombre, const std::string& apellido);
    void solicitarDatosClienteNuevo(std::string& nombre, std::string& apellido);
    
    // Appointment data collection
    DatosCita obtenerDatosCita();
    int obtenerSeleccionUbicacion();
    FechaHora obtenerFechaCita();
    
    // Branch assignment
    SucursalBancaria* asignarSucursalSegunPreferencia(const DatosCita& datos);
    SucursalBancaria* asignarSucursalNorte(const DatosCita& datos);
    SucursalBancaria* asignarSucursalCentro(const DatosCita& datos);
    SucursalBancaria* asignarSucursalSur(const DatosCita& datos);
    SucursalBancaria* asignarSucursalAutomatica(const DatosCita& datos);
    
    // Appointment confirmation
    void confirmarAsignacionCita(SucursalBancaria* sucursal, const DatosCita& datos);
    void mostrarDetallesAsignacion(SucursalBancaria* sucursal, const DatosCita& datos);
    bool solicitarConfirmacionAsignacion();
    void ejecutarAsignacionCita(SucursalBancaria* sucursal, const DatosCita& datos);
    
    // Error handling
    void mostrarErrorSucursalesNoDisponibles();
    void mostrarErrorNoSucursalesDisponibles();

public:
    GestorCitas(ArbolAVLSucursales& arbol);
    ~GestorCitas();
    
    // Main appointment methods
    void agendarCitaConAsignacionAutomatica();
    void agendarCita(SucursalBancaria* sucursalActual);
    void mostrarCitas(SucursalBancaria* sucursalActual);
    void mostrarCitasTodasSucursales();
};

#endif
