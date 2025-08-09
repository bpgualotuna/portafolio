#include "Banco.h"
#include "CuentaAhorro.h"
#include "CuentaCorriente.h"
#include "Cifrado.h"
#include "OrdenadorCuentas.h"
#include "CifradoCRC32.h"
#include "Validaciones.h"
#include "GestorArchivo.h"
#include "GestorBusqueda.h"
#include "GestorNegocio.h"
#include "InterfazUsuario.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <sstream>
#include <conio.h>
#include <math.h>
#include <limits>
#include <sys/stat.h> // Para obtener metadatos del archivo

Banco::Banco(const char* codBanco, const char* codSucursal) : conteoAhorros(0), conteoCorrientes(0) {
    if (!codBanco || strlen(codBanco) != 2) throw "Codigo de banco invalido";
    if (!codSucursal || strlen(codSucursal) != 3) throw "Codigo de sucursal invalido";

    codigoBanco = new char[3];
    strcpy(codigoBanco, codBanco);
    codigoSucursal = new char[4];
    strcpy(codigoSucursal, codSucursal);
    
    // Inicializar sucursal actual con el codigo de sucursal por defecto
    sucursalActual = new char[4];
    strcpy(sucursalActual, codSucursal);

    // Generar nombres de archivos con codigo de banco y sucursal
    archivoCuentas = "cuentas_" + std::string(codBanco) + "_" + std::string(codSucursal) + ".txt";
    hashCuentasTexto = "hash_cuentas_" + std::string(codBanco) + "_" + std::string(codSucursal) + ".txt";
    prefijoHashCopiaSeguridad = "hash_copia_seguridad_" + std::string(codBanco) + "_" + std::string(codSucursal) + "_";

    struct stat fileInfo;
    if (stat(archivoCuentas.c_str(), &fileInfo) == 0) {
        ultimaModificacion = fileInfo.st_mtime;
    }

    // Inicializar gestores
    gestorArchivo = new GestorArchivo(archivoCuentas, hashCuentasTexto, prefijoHashCopiaSeguridad);
    gestorBusqueda = new GestorBusqueda();
    gestorNegocio = new GestorNegocio();
    interfazUsuario = new InterfazUsuario();

    // Cargar datos desde archivo usando el gestor
    gestorArchivo->cargarDesdeArchivo(cuentas, conteoAhorros, conteoCorrientes);
}

Banco::~Banco() {
    cuentas.recorrer([](Cuenta* cta) { delete cta; });
    delete[] codigoBanco;
    delete[] codigoSucursal;
    delete[] sucursalActual;
    delete gestorArchivo;
    delete gestorBusqueda;
    delete gestorNegocio;
    delete interfazUsuario;
}

// Financial operations (delegated to OperacionesBancarias)
void Banco::depositar(const char* idUsuario, double monto) {
    // Esta función será delegada a OperacionesBancarias
}

void Banco::retirar(const char* idUsuario, double monto) {
    // Esta función será delegada a OperacionesBancarias
}

void Banco::consultarSaldo(const char* idUsuario) {
    // Esta función será delegada a OperacionesBancarias
}

// Utility operations
void Banco::mostrarCuentas() const {
    interfazUsuario->mostrarCuentas(cuentas);
}

void Banco::establecerSucursalActual(const char* codigoSucursal) {
    if (sucursalActual) delete[] sucursalActual;
    sucursalActual = new char[strlen(codigoSucursal) + 1];
    strcpy(sucursalActual, codigoSucursal);
}

char* Banco::obtenerSucursalActual() const {
    char* copia = new char[strlen(sucursalActual) + 1];
    strcpy(copia, sucursalActual);
    return copia;
}

// Getters for manager classes
GestorArchivo* Banco::obtenerGestorArchivo() const {
    return gestorArchivo;
}

GestorBusqueda* Banco::obtenerGestorBusqueda() const {
    return gestorBusqueda;
}

GestorNegocio* Banco::obtenerGestorNegocio() const {
    return gestorNegocio;
}

InterfazUsuario* Banco::obtenerInterfazUsuario() const {
    return interfazUsuario;
}

// Getters for data
ListaDobleCircular<Cuenta*>& Banco::obtenerCuentas() {
    return cuentas;
}

int Banco::obtenerConteoAhorros() const {
    return conteoAhorros;
}

int Banco::obtenerConteoCorrientes() const {
    return conteoCorrientes;
}

char* Banco::obtenerCodigoBanco() const {
    char* copia = new char[strlen(codigoBanco) + 1];
    strcpy(copia, codigoBanco);
    return copia;
}

char* Banco::obtenerCodigoSucursal() const {
    char* copia = new char[strlen(codigoSucursal) + 1];
    strcpy(copia, codigoSucursal);
    return copia;
}