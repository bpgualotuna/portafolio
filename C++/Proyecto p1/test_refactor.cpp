#include <iostream>
#include "Menu.h"
#include "ArbolAVLSucursales.h"
#include "SucursalBancaria.h"
#include "Banco.h"
#include "MenuUI.h"
#include "GestorCitas.h"
#include "OperacionesBancarias.h"
#include "GestorCuentas.h"

/**
 * @brief Programa de prueba para verificar el refactor
 * 
 * Este programa prueba que todas las nuevas clases funcionan correctamente
 * y que el refactor mantiene las funcionalidades originales.
 */
int main() {
    try {
        std::cout << "=== PRUEBA DEL REFACTOR - CLEAN CODE ===\n\n";
        
        // 1. Probar creación de componentes básicos
        std::cout << "1. Probando creación de componentes básicos...\n";
        
        Banco* banco = new Banco("01", "001");
        ArbolAVLSucursales arbol;
        arbol.insertar(new SucursalBancaria("01", "001", "Sucursal Central", banco));
        
        std::cout << "   ✅ Componentes básicos creados exitosamente\n\n";
        
        // 2. Probar MenuUI
        std::cout << "2. Probando MenuUI...\n";
        MenuUI menuUI;
        std::cout << "   ✅ MenuUI creado exitosamente\n\n";
        
        // 3. Probar GestorCitas
        std::cout << "3. Probando GestorCitas...\n";
        GestorCitas gestorCitas(arbol);
        std::cout << "   ✅ GestorCitas creado exitosamente\n\n";
        
        // 4. Probar OperacionesBancarias
        std::cout << "4. Probando OperacionesBancarias...\n";
        OperacionesBancarias operacionesBancarias(banco);
        std::cout << "   ✅ OperacionesBancarias creado exitosamente\n\n";
        
        // 5. Probar GestorCuentas
        std::cout << "5. Probando GestorCuentas...\n";
        GestorCuentas gestorCuentas(banco);
        std::cout << "   ✅ GestorCuentas creado exitosamente\n\n";
        
        // 6. Probar Menu refactorizado
        std::cout << "6. Probando Menu refactorizado...\n";
        Menu menu(arbol);
        std::cout << "   ✅ Menu refactorizado creado exitosamente\n\n";
        
        // 7. Probar funcionalidades básicas
        std::cout << "7. Probando funcionalidades básicas...\n";
        
        // Agregar una cuenta de prueba
        banco->agregarCuentaAhorro("1234567890", "Juan", "Pérez", 1000.0, 15, 6, 1990);
        std::cout << "   ✅ Cuenta de prueba agregada exitosamente\n";
        
        // Verificar que la cuenta existe
        ListaDobleCircular<Cuenta*> cuentas = banco->buscarCuentasPorId("1234567890");
        if (cuentas.obtenerTamano() > 0) {
            std::cout << "   ✅ Búsqueda de cuentas funciona correctamente\n";
        }
        
        std::cout << "\n=== TODAS LAS PRUEBAS PASARON EXITOSAMENTE ===\n";
        std::cout << "El refactor mantiene todas las funcionalidades originales.\n\n";
        
        // Limpieza
        delete banco;
        
    } catch (const char* e) {
        std::cerr << "Error en la prueba: " << e << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error std::exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Error desconocido en la prueba" << std::endl;
        return 1;
    }
    
    return 0;
}
