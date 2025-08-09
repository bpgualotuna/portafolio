#include "MenuUI.h"
#include <iostream>
#include <conio.h>
#include <windows.h>

MenuUI::MenuUI() {
}

MenuUI::~MenuUI() {
}

void MenuUI::limpiarPantalla() {
    system("cls");
}

void MenuUI::mostrarTitulo(const std::string& titulo) {
    std::cout << "\n=== " << titulo << " ===\n";
}

void MenuUI::mostrarOpciones(const std::vector<std::string>& opciones, int cursor) {
    for (int i = 0; i < static_cast<int>(opciones.size()); i++) {
        std::cout << (i == cursor ? "> " : "  ");
        std::cout << opciones[i] << std::endl;
    }
}

void MenuUI::mostrarInstruccionesNavegacion() {
    std::cout << "\nPresione Enter para seleccionar o use las flechas para navegar...\n";
    std::cout.flush();
}

bool MenuUI::procesarTeclaNavegacion(int tecla, int& cursor, int maxOpciones) {
    if (tecla == 224) {
        tecla = _getch();
        if (tecla == 72 && cursor > 0) cursor--;
        if (tecla == 80 && cursor < maxOpciones - 1) cursor++;
        return false;
    } else if (tecla == 13) {
        return true;
    }
    return false;
}

int MenuUI::obtenerSeleccionUsuario(const std::vector<std::string>& opciones, const std::string& titulo) {
    int cursor = 0;
    
    while (true) {
        limpiarPantalla();
        mostrarTitulo(titulo);
        mostrarOpciones(opciones, cursor);
        mostrarInstruccionesNavegacion();

        int tecla = _getch();
        if (procesarTeclaNavegacion(tecla, cursor, opciones.size())) {
            return cursor;
        }
    }
}

int MenuUI::mostrarMenuSeleccionSucursal() {
    std::vector<std::string> opciones = {
        "Sucursal Central (001)",
        "Sucursal Norte (002)", 
        "Sucursal Sur (003)",
        "Agendar Cita (Asignacion Automatica)",
        "Mostrar Citas (Todas las Sucursales)",
        "Salir"
    };
    
    return obtenerSeleccionUsuario(opciones, "SELECCION DE SUCURSAL Y CITAS");
}

int MenuUI::mostrarMenuSeleccionUbicacion() {
    std::vector<std::string> opciones = {
        "Norte (Sucursal Norte)",
        "Centro (Sucursal Central)", 
        "Sur (Sucursal Sur)",
        "Asignacion Automatica (Recomendado)"
    };
    
    return obtenerSeleccionUsuario(opciones, "SELECCION DE UBICACION");
}

int MenuUI::mostrarMenuConfirmacion(const std::string& titulo, const std::vector<std::string>& opciones) {
    return obtenerSeleccionUsuario(opciones, titulo);
}

int MenuUI::mostrarMenuSeleccionCuentas(const std::vector<std::string>& cuentas, const std::string& idUsuario) {
    std::vector<std::string> opciones = cuentas;
    return obtenerSeleccionUsuario(opciones, "SELECCION DE CUENTA PARA " + idUsuario);
}

int MenuUI::mostrarMenuPrincipal(const std::string& sucursal, const std::string& hora) {
    std::vector<std::string> opciones = {
        "Agregar Cuenta de Ahorro",
        "Agregar Cuenta Corriente",
        "Depositar",
        "Retirar",
        "Consultar Saldo",
        "Buscar por Rango de Fechas",
        "Busqueda Personalizada",
        "Buscar por Rango de Saldo",
        "Ordenar Cuentas",
        "Busqueda Binaria",
        "Hacer Copia de Seguridad",
        "Restaurar Copia de Seguridad",
        "Cifrar Archivo Binario",
        "Descifrar Archivo Binario",
        "Verificar Integridad del Archivo",
        "Busqueda Hash",
        "Visualizacion de arbol AVL",
        "Convertir archivo a PDF",
        "Generar codigo QR de cuenta",
        "Cambiar Fecha del Sistema",
        "Agendar Cita (Sucursal Actual)",
        "Mostrar Citas",
        "Salir"
    };
    
    int cursor = 0;
    while (true) {
        limpiarPantalla();
        std::cout << "\033[2;1H";
        std::cout << "Sucursal: " << sucursal << " | Hora Actual: " << hora << "\n\n";
        
        mostrarOpciones(opciones, cursor);
        
        int tecla = _getch();
        if (procesarTeclaNavegacion(tecla, cursor, opciones.size())) {
            return cursor;
        } else if (tecla == 0) {
            tecla = _getch();
            if (tecla == 60) { // F2
                system("start cmd /k \"cd /d Creardocumentacionhtml && http-server -p 8080\"");
                Sleep(2000);
                system("start http://localhost:8080/AyudaBanco.html");
            }
        }
    }
}

void MenuUI::pausarContinuar() {
    std::cout << "Presione cualquier tecla para continuar...";
    _getch();
}

void MenuUI::mostrarError(const std::string& mensaje) {
    std::cerr << "Error: " << mensaje << std::endl;
    pausarContinuar();
}

void MenuUI::mostrarMensaje(const std::string& mensaje) {
    std::cout << mensaje << std::endl;
    pausarContinuar();
}
