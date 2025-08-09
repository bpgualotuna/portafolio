#ifndef MENU_UI_H
#define MENU_UI_H

#include <string>
#include <vector>

/**
 * @brief Clase para manejar la interfaz de usuario y navegación
 * 
 * Esta clase se encarga de mostrar menús, procesar navegación
 * y manejar la interacción con el usuario.
 */
class MenuUI {
private:
    // Navigation utilities
    void mostrarTitulo(const std::string& titulo);
    void mostrarOpciones(const std::vector<std::string>& opciones, int cursor);
    void mostrarInstruccionesNavegacion();
    bool procesarTeclaNavegacion(int tecla, int& cursor, int maxOpciones);
    int obtenerSeleccionUsuario(const std::vector<std::string>& opciones, const std::string& titulo);

public:
    MenuUI();
    ~MenuUI();
    
    // Main menu navigation
    int mostrarMenuPrincipal(const std::string& sucursal, const std::string& hora);
    int mostrarMenuSeleccionSucursal();
    int mostrarMenuConfirmacion(const std::string& titulo, const std::vector<std::string>& opciones);
    
    // Appointment menu navigation
    int mostrarMenuSeleccionUbicacion();
    int mostrarMenuSeleccionCuentas(const std::vector<std::string>& cuentas, const std::string& idUsuario);
    
    // Utility methods
    void limpiarPantalla();
    void pausarContinuar();
    void mostrarError(const std::string& mensaje);
    void mostrarMensaje(const std::string& mensaje);
};

#endif
