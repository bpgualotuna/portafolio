#ifndef GESTOR_ARCHIVO_H
#define GESTOR_ARCHIVO_H
#include <string>
#include "Cuenta.h"
#include "ListaDobleCircular.h"
#include "FechaHora.h"

class GestorArchivo {
private:
    std::string archivoCuentas;
    std::string hashCuentasTexto;
    std::string prefijoHashCopiaSeguridad;
    std::time_t ultimaModificacion;
public:
    GestorArchivo(const std::string& archivoCuentas, const std::string& hashCuentasTexto, const std::string& prefijoHashCopiaSeguridad);
    void guardarEnArchivo(const ListaDobleCircular<Cuenta*>& cuentas);
    void cargarDesdeArchivo(ListaDobleCircular<Cuenta*>& cuentas, int& conteoAhorros, int& conteoCorrientes);
    void hacerCopiaSeguridad(const char* nombreArchivo);
    void hacerCopiaSeguridadAutomatica();
    void restaurar(const char* nombreArchivo, ListaDobleCircular<Cuenta*>& cuentas, int& conteoAhorros, int& conteoCorrientes);
    void cifrarArchivo(const char* archivo);
    void descifrarArchivo(const char* archivo);
    void verificarIntegridadArchivo();
    void verificarIntegridadTexto(const std::string& nombreArchivo, const std::string& nombreHash);
    std::string generarNombreCopiaSeguridad();
};

#endif
