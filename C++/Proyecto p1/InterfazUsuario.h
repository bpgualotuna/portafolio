#ifndef INTERFAZ_USUARIO_H
#define INTERFAZ_USUARIO_H
#include <string>
#include "Cuenta.h"
#include "ListaDobleCircular.h"
#include "FechaHora.h"

class InterfazUsuario {
public:
    InterfazUsuario();
    // Menús
    void mostrarMenuBusqueda();
    void mostrarMenuCopiaSeguridad();
    void mostrarMenuCifrado();
    void mostrarMenuRestauracion();
    void mostrarMenuVerificacionIntegridad();
    void mostrarMenuOperacionesAvanzadas();
    void mostrarMenuOperacionesCitas();
    void mostrarMenuOperacionesCuentas();
    void mostrarMenuOperacionesBancarias();
    void mostrarMenuPrincipal();
    void mostrarMenuSeleccionSucursal();
    void mostrarMenuConfirmacion();
    void mostrarMenuSeleccionCuentas();
    
    // Utilitarios de UI
    void mostrarTitulo();
    void mostrarOpciones();
    void mostrarInstruccionesNavegacion();
    void procesarTeclaNavegacion();
    void obtenerSeleccionUsuario();
    void limpiarPantalla();
    void pausarContinuar();
    void mostrarError();
    void mostrarMensaje();

    // Presentación de datos
    void mostrarCuentas(const ListaDobleCircular<Cuenta*>& cuentas) const;
};

#endif
