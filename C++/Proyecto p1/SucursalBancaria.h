#ifndef SUCURSAL_BANCARIA_H
#define SUCURSAL_BANCARIA_H

#include <cstring>
#include <string>
#include "Banco.h"
#include "Cita.h"
#include <vector>

// Declaración anticipada de Banco
class Banco;

class SucursalBancaria {
private:
    char* codigoBanco;   // 2 dígitos, e.g., "01"
    char* codigoSucursal; // 3 dígitos, e.g., "001"
    char* nombre;        // Nombre de la sucursal, e.g., "Sucursal Central"
    Banco* banco;        // Referencia a la instancia compartida de Banco
    std::vector<Cita> citas;
    int contadorTurnos;  // Contador para asignar números de turno únicos

    // Nuevos métodos privados para manejo de turnos
    int calcularTurnoParaFecha(const FechaHora& fecha) const;
    int obtenerCantidadCitasParaFecha(const FechaHora& fecha) const;
    std::vector<int> obtenerHorasOcupadasParaFecha(const FechaHora& fecha) const;
    int calcularTurnoPorHora(int hora, const std::vector<int>& horasOcupadas) const;
    void recalcularTurnosParaFecha(const FechaHora& fecha);

public:
    SucursalBancaria(const char* codBanco, const char* codSucursal, const char* nombreSucursal, Banco* bancoCompartido);
    ~SucursalBancaria();
    char* obtenerCodigoBanco() const;
    char* obtenerCodigoSucursal() const;
    char* obtenerNombre() const;
    Banco* obtenerBanco() const;
    bool operator<(const SucursalBancaria& otra) const;
    bool operator==(const SucursalBancaria& otra) const;
    bool agendarCita(const std::string& cedula, const std::string& nombre, const std::string& apellido, 
                     const FechaHora& fecha, int hora);
    void mostrarCitas() const;
    void guardarCitasEnArchivo() const;
    void cargarCitasDesdeArchivo();
    int obtenerContadorTurnos() const;
    void incrementarContadorTurnos();
    bool tieneDisponibilidad(const FechaHora& fecha, int hora) const;
    int obtenerCantidadCitas() const;
    void limpiarCitasInvalidas(); // Nuevo método para limpiar citas inválidas
    void probarCalculoTurnos() const; // Método de prueba para debugging
    void recalcularTurnosExistentes(); // Método para recalcular turnos existentes
};

#endif