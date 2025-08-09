#ifndef GESTOR_NEGOCIO_H
#define GESTOR_NEGOCIO_H
#include <string>
#include "Cuenta.h"
#include "ListaDobleCircular.h"
#include "FechaHora.h"

class GestorNegocio {
public:
    GestorNegocio();
    void agregarCuentaAhorro(ListaDobleCircular<Cuenta*>& cuentas, int& conteoAhorros, const char* idUsuario, const char* nombre, const char* apellido, double saldoInicial, int diaNacimiento, int mesNacimiento, int anioNacimiento);
    void agregarCuentaCorriente(ListaDobleCircular<Cuenta*>& cuentas, int& conteoCorrientes, const char* idUsuario, const char* nombre, const char* apellido, double saldoInicial, int diaNacimiento, int mesNacimiento, int anioNacimiento);
    bool cuentaExiste(const ListaDobleCircular<Cuenta*>& cuentas, const char* idCuenta);
    int calcularDigitoVerificador(const std::string& numeroCuenta);
    std::string generarIdUnico(const char* tipo, int conteo, const char* codigoBanco, const char* sucursalActual);
    bool obtenerDatosPorIdUsuario(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario, char*& nombre, char*& apellido);
    bool obtenerFechaNacimientoPorIdUsuario(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario, int& dia, int& mes, int& anio);
    int obtenerEdadPorIdUsuario(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario);
    void ordenarCuentas(ListaDobleCircular<Cuenta*>& cuentas, std::function<bool(const Cuenta*, const Cuenta*)> comparador);
};

#endif
