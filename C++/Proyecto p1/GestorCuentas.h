#ifndef GESTOR_CUENTAS_H
#define GESTOR_CUENTAS_H

#include "Banco.h"
#include "Validaciones.h"
#include <string>

/**
 * @brief Clase para manejar la creación y gestión de cuentas
 * 
 * Esta clase se encarga de la creación de cuentas de ahorro y corriente,
 * incluyendo validación de datos y gestión de usuarios existentes.
 */
class GestorCuentas {
private:
    Banco* banco;

    // Account creation utilities
    void procesarCuentaExistente(const std::string& id, char*& nombre, char*& apellido);
    void procesarCuentaNueva(char*& nombre, char*& apellido);
    void obtenerDatosUsuario(const std::string& id, char*& nombre, char*& apellido);
    void obtenerFechaNacimiento(const std::string& id, int& diaNacimiento, int& mesNacimiento, int& anioNacimiento);
    void solicitarFechaNacimiento(int& diaNacimiento, int& mesNacimiento, int& anioNacimiento);
    double solicitarSaldoInicial();

public:
    GestorCuentas(Banco* banco);
    ~GestorCuentas();
    
    // Main account creation methods
    void agregarCuentaAhorro();
    void agregarCuentaCorriente();
};

#endif
