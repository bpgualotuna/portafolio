#ifndef GESTOR_BUSQUEDA_H
#define GESTOR_BUSQUEDA_H
#include <string>
#include "Cuenta.h"
#include "ListaDobleCircular.h"
#include "FechaHora.h"

class GestorBusqueda {
public:
    GestorBusqueda();
    void buscarPorRangoFechas(const ListaDobleCircular<Cuenta*>& cuentas, const FechaHora& inicio, const FechaHora& fin);
    void buscarPersonalizado(const ListaDobleCircular<Cuenta*>& cuentas, const char* consulta);
    void buscarPorRangoSaldo(const ListaDobleCircular<Cuenta*>& cuentas, double min, double max);
    ListaDobleCircular<Cuenta*> buscarCuentasPorId(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario);
    void busquedaHash(const ListaDobleCircular<Cuenta*>& cuentas);
};

#endif
