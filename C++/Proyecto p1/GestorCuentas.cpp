#include "GestorCuentas.h"
#include "GestorNegocio.h"
#include <iostream>
#include <cstring>

GestorCuentas::GestorCuentas(Banco* banco) : banco(banco) {
}

GestorCuentas::~GestorCuentas() {
}

void GestorCuentas::procesarCuentaExistente(const std::string& id, char*& nombre, char*& apellido) {
    std::cout << "Cedula existente encontrada. Usando datos existentes:\n";
    std::cout << "Nombre: " << nombre << ", Apellido: " << apellido << ", Edad: " << banco->obtenerGestorNegocio()->obtenerEdadPorIdUsuario(banco->obtenerCuentas(), id.c_str()) << "\n";
    
    int diaNacimiento, mesNacimiento, anioNacimiento;
    bool fechaObtenida = banco->obtenerGestorNegocio()->obtenerFechaNacimientoPorIdUsuario(banco->obtenerCuentas(), id.c_str(), diaNacimiento, mesNacimiento, anioNacimiento);
    if (fechaObtenida) {
        std::cout << "Fecha de nacimiento: " << diaNacimiento << "/" << mesNacimiento << "/" << anioNacimiento << "\n";
    }
}

void GestorCuentas::procesarCuentaNueva(char*& nombre, char*& apellido) {
    std::string tempNombre = ingresar_string("Ingrese Nombre: ");
    std::string tempApellido = ingresar_apellido("Ingrese Apellido: ");
    nombre = new char[tempNombre.length() + 1];
    strcpy(nombre, tempNombre.c_str());
    apellido = new char[tempApellido.length() + 1];
    strcpy(apellido, tempApellido.c_str());
}

void GestorCuentas::obtenerDatosUsuario(const std::string& id, char*& nombre, char*& apellido) {
    bool cedulaExistente = banco->obtenerGestorNegocio()->obtenerDatosPorIdUsuario(banco->obtenerCuentas(), id.c_str(), nombre, apellido);

    if (cedulaExistente) {
        procesarCuentaExistente(id, nombre, apellido);
    } else {
        procesarCuentaNueva(nombre, apellido);
    }
}

void GestorCuentas::obtenerFechaNacimiento(const std::string& id, int& diaNacimiento, int& mesNacimiento, int& anioNacimiento) {
    char* dummyNombre = nullptr;
    char* dummyApellido = nullptr;
    bool cedulaExistente = banco->obtenerGestorNegocio()->obtenerDatosPorIdUsuario(banco->obtenerCuentas(), id.c_str(), dummyNombre, dummyApellido);
    if (dummyNombre) delete[] dummyNombre;
    if (dummyApellido) delete[] dummyApellido;
    
    if (cedulaExistente) {
        banco->obtenerGestorNegocio()->obtenerFechaNacimientoPorIdUsuario(banco->obtenerCuentas(), id.c_str(), diaNacimiento, mesNacimiento, anioNacimiento);
    } else {
        solicitarFechaNacimiento(diaNacimiento, mesNacimiento, anioNacimiento);
    }
}

void GestorCuentas::solicitarFechaNacimiento(int& diaNacimiento, int& mesNacimiento, int& anioNacimiento) {
    try {
        diaNacimiento = ingresar_entero_limitado("Ingrese dia de nacimiento (1-31): ", 1, 31);
        mesNacimiento = ingresar_entero_limitado("Ingrese mes de nacimiento (1-12): ", 1, 12);
        anioNacimiento = ingresar_entero_limitado("Ingrese anio de nacimiento (1900-2025): ", 1900, 2025);
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
        diaNacimiento = 1;
        mesNacimiento = 1;
        anioNacimiento = 2000;
    }
}

double GestorCuentas::solicitarSaldoInicial() {
    return ingresar_saldo_inicial("Ingrese Saldo Inicial: ");
}

void GestorCuentas::agregarCuentaAhorro() {
    std::string id = ingresar_cedula("Ingrese ID: ");
    char* nombre = nullptr;
    char* apellido = nullptr;
    
    obtenerDatosUsuario(id, nombre, apellido);
    
    double monto = solicitarSaldoInicial();
    int diaNacimiento = 1, mesNacimiento = 1, anioNacimiento = 2000;
    
    obtenerFechaNacimiento(id, diaNacimiento, mesNacimiento, anioNacimiento);
    
    int conteoAhorros = banco->obtenerConteoAhorros();
    banco->obtenerGestorNegocio()->agregarCuentaAhorro(banco->obtenerCuentas(), conteoAhorros, id.c_str(), nombre, apellido, monto, diaNacimiento, mesNacimiento, anioNacimiento);
    
    char* dummyNombre = nullptr;
    char* dummyApellido = nullptr;
    bool cedulaExistente = banco->obtenerGestorNegocio()->obtenerDatosPorIdUsuario(banco->obtenerCuentas(), id.c_str(), dummyNombre, dummyApellido);
    if (dummyNombre) delete[] dummyNombre;
    if (dummyApellido) delete[] dummyApellido;
    if (!cedulaExistente) {
        delete[] nombre;
        delete[] apellido;
    }
}

void GestorCuentas::agregarCuentaCorriente() {
    std::string id = ingresar_cedula("Ingrese ID: ");
    char* nombre = nullptr;
    char* apellido = nullptr;
    
    obtenerDatosUsuario(id, nombre, apellido);
    
    double monto = solicitarSaldoInicial();
    int diaNacimiento = 1, mesNacimiento = 1, anioNacimiento = 2000;
    
    obtenerFechaNacimiento(id, diaNacimiento, mesNacimiento, anioNacimiento);
    
    int conteoCorrientes = banco->obtenerConteoCorrientes();
    banco->obtenerGestorNegocio()->agregarCuentaCorriente(banco->obtenerCuentas(), conteoCorrientes, id.c_str(), nombre, apellido, monto, diaNacimiento, mesNacimiento, anioNacimiento);
    
    char* dummyNombre = nullptr;
    char* dummyApellido = nullptr;
    bool cedulaExistente = banco->obtenerGestorNegocio()->obtenerDatosPorIdUsuario(banco->obtenerCuentas(), id.c_str(), dummyNombre, dummyApellido);
    if (dummyNombre) delete[] dummyNombre;
    if (dummyApellido) delete[] dummyApellido;
    if (!cedulaExistente) {
        delete[] nombre;
        delete[] apellido;
    }
}
