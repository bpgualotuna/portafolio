#include "InterfazUsuario.h"
#include <iostream>
#include <conio.h>
#include <windows.h>

InterfazUsuario::InterfazUsuario() {}

void InterfazUsuario::mostrarMenuBusqueda() {
    std::cout << "\n=== MENU DE BUSQUEDA ===\n";
    std::cout << "1. Buscar por rango de fechas\n";
    std::cout << "2. Busqueda personalizada\n";
    std::cout << "3. Buscar por rango de saldo\n";
    std::cout << "4. Busqueda por hash\n";
    std::cout << "0. Volver al menu principal\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuCopiaSeguridad() {
    std::cout << "\n=== MENU DE COPIA DE SEGURIDAD ===\n";
    std::cout << "1. Hacer copia de seguridad manual\n";
    std::cout << "2. Hacer copia de seguridad automatica\n";
    std::cout << "0. Volver al menu principal\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuCifrado() {
    std::cout << "\n=== MENU DE CIFRADO ===\n";
    std::cout << "1. Cifrar archivo\n";
    std::cout << "2. Descifrar archivo\n";
    std::cout << "0. Volver al menu principal\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuRestauracion() {
    std::cout << "\n=== MENU DE RESTAURACION ===\n";
    std::cout << "Ingrese el nombre del archivo de copia de seguridad: ";
}

void InterfazUsuario::mostrarMenuVerificacionIntegridad() {
    std::cout << "\n=== VERIFICACION DE INTEGRIDAD ===\n";
    std::cout << "Verificando integridad del archivo...\n";
}

void InterfazUsuario::mostrarMenuOperacionesAvanzadas() {
    std::cout << "\n=== OPERACIONES AVANZADAS ===\n";
    std::cout << "1. Busqueda\n";
    std::cout << "2. Copia de seguridad\n";
    std::cout << "3. Cifrado/Descifrado\n";
    std::cout << "4. Restauracion\n";
    std::cout << "5. Verificacion de integridad\n";
    std::cout << "0. Volver al menu principal\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuOperacionesCitas() {
    std::cout << "\n=== OPERACIONES DE CITAS ===\n";
    std::cout << "1. Agendar cita con asignacion automatica\n";
    std::cout << "2. Mostrar citas de todas las sucursales\n";
    std::cout << "0. Volver al menu principal\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuOperacionesCuentas() {
    std::cout << "\n=== OPERACIONES DE CUENTAS ===\n";
    std::cout << "1. Agregar cuenta de ahorro\n";
    std::cout << "2. Agregar cuenta corriente\n";
    std::cout << "0. Volver al menu principal\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuOperacionesBancarias() {
    std::cout << "\n=== OPERACIONES BANCARIAS ===\n";
    std::cout << "1. Depositar\n";
    std::cout << "2. Retirar\n";
    std::cout << "3. Consultar saldo\n";
    std::cout << "0. Volver al menu principal\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuPrincipal() {
    std::cout << "\n=== MENU PRINCIPAL ===\n";
    std::cout << "1. Operaciones bancarias\n";
    std::cout << "2. Operaciones de cuentas\n";
    std::cout << "3. Operaciones de citas\n";
    std::cout << "4. Operaciones avanzadas\n";
    std::cout << "0. Salir\n";
    std::cout << "Seleccione una opcion: ";
}

void InterfazUsuario::mostrarMenuSeleccionSucursal() {
    std::cout << "\n=== SELECCION DE SUCURSAL ===\n";
    std::cout << "1. Sucursal Norte\n";
    std::cout << "2. Sucursal Centro\n";
    std::cout << "3. Sucursal Sur\n";
    std::cout << "0. Volver\n";
    std::cout << "Seleccione una sucursal: ";
}

void InterfazUsuario::mostrarMenuConfirmacion() {
    std::cout << "\n=== CONFIRMACION ===\n";
    std::cout << "¿Desea confirmar la seleccion? (S/N): ";
}

void InterfazUsuario::mostrarMenuSeleccionCuentas() {
    std::cout << "\n=== SELECCION DE CUENTA ===\n";
    std::cout << "Seleccione la cuenta:\n";
}

void InterfazUsuario::mostrarTitulo() {
    std::cout << "==========================================\n";
    std::cout << "           SISTEMA BANCARIO\n";
    std::cout << "==========================================\n";
}

void InterfazUsuario::mostrarOpciones() {
    // Implementación básica para mostrar opciones
    std::cout << "Opciones disponibles:\n";
}

void InterfazUsuario::mostrarInstruccionesNavegacion() {
    std::cout << "\nUse las flechas para navegar y Enter para seleccionar.\n";
}

void InterfazUsuario::procesarTeclaNavegacion() {
    // Implementación básica para procesar teclas de navegación
    int tecla = _getch();
    if (tecla == 224) { // Tecla especial
        tecla = _getch();
        switch (tecla) {
            case 72: // Flecha arriba
                break;
            case 80: // Flecha abajo
                break;
        }
    }
}

void InterfazUsuario::obtenerSeleccionUsuario() {
    // Implementación básica para obtener selección del usuario
    std::cout << "Ingrese su seleccion: ";
}

void InterfazUsuario::limpiarPantalla() {
    system("cls");
}

void InterfazUsuario::pausarContinuar() {
    std::cout << "\nPresione cualquier tecla para continuar...";
    _getch();
}

void InterfazUsuario::mostrarError() {
    std::cout << "Error: ";
}

void InterfazUsuario::mostrarMensaje() {
    std::cout << "Mensaje: ";
}

void InterfazUsuario::mostrarCuentas(const ListaDobleCircular<Cuenta*>& cuentas) const {
    cuentas.recorrer([](const Cuenta* cta) {
        char* id = cta->obtenerIdCuenta();
        char* idUsuario = cta->obtenerIdUsuario();
        char* nombre = cta->obtenerNombrePropietario();
        char* apellido = cta->obtenerApellidoPropietario();
        char* tipo = cta->obtenerTipo();
        std::cout << "ID Cuenta: " << id
                  << ", ID Usuario: " << idUsuario
                  << ", Nombre: " << nombre << " " << apellido
                  << ", Tipo: " << tipo
                  << ", Saldo: $" << cta->obtenerSaldo()
                  << ", Edad: " << cta->obtenerEdad() << std::endl;
        delete[] id;
        delete[] idUsuario;
        delete[] nombre;
        delete[] apellido;
        delete[] tipo;
    });
}
