#include "Menu.h"
#include "ArbolAVLSucursales.h"
#include "SucursalBancaria.h"
#include "Banco.h"
#include "GestorSucursales.h"
#include "Cita.h"
#include <iostream>

int main() {
    try {
        std::cout << "=== PRUEBA DE SISTEMA DE CITAS MEJORADO ===\n\n";
        
        // Crear banco compartido
        Banco* bancoCompartido = new Banco("01", "000");
        
        // Crear árbol de sucursales
        ArbolAVLSucursales arbol;
        
        // Insertar sucursales
        arbol.insertar(new SucursalBancaria("01", "001", "Sucursal Central", bancoCompartido));
        arbol.insertar(new SucursalBancaria("01", "002", "Sucursal Norte", bancoCompartido));
        arbol.insertar(new SucursalBancaria("01", "003", "Sucursal Sur", bancoCompartido));
        
        // Crear gestor de sucursales
        GestorSucursales gestor(&arbol);
        
        // Agregar algunas cuentas de prueba
        bancoCompartido->agregarCuentaAhorro("1726440538", "Juan", "Pérez", 1000.0, 15, 6, 1990);
        bancoCompartido->agregarCuentaCorriente("1234567890", "María", "García", 2000.0, 20, 3, 1985);
        
        std::cout << "Sistema inicializado correctamente.\n";
        std::cout << "Cuentas de prueba agregadas.\n\n";
        
        // Probar asignación automática de sucursales
        std::cout << "Probando asignación automática de sucursales...\n";
        FechaHora fechaPrueba(30, 7, 2025, 0, 0, 0);
        
        // Probar con diferentes cédulas
        std::string cedulas[] = {"1726440538", "1234567890", "9876543210"};
        
        for (const std::string& cedula : cedulas) {
            std::cout << "\nCédula: " << cedula << "\n";
            SucursalBancaria* sucursalAsignada = gestor.asignarSucursalAutomatica(cedula, fechaPrueba, 10);
            if (sucursalAsignada) {
                char* nombreSucursal = sucursalAsignada->obtenerNombre();
                std::cout << "Sucursal asignada: " << nombreSucursal << "\n";
                delete[] nombreSucursal;
            } else {
                std::cout << "No se pudo asignar sucursal.\n";
            }
        }
        
        // Probar creación de citas
        std::cout << "\n\nProbando creación de citas...\n";
        SucursalBancaria* sucursalCentral = arbol.buscar("001");
        if (sucursalCentral) {
            bool exito = sucursalCentral->agendarCita("1726440538", "Juan", "Pérez", fechaPrueba, 9);
            if (exito) {
                std::cout << "Cita creada exitosamente.\n";
                sucursalCentral->mostrarCitas();
            } else {
                std::cout << "Error al crear cita.\n";
            }
        }
        
        // Probar validación de hora pasada
        std::cout << "\n\nProbando validación de hora pasada...\n";
        FechaHora fechaPasada(25, 7, 2024, 0, 0, 0);
        if (sucursalCentral) {
            bool exito = sucursalCentral->agendarCita("1234567890", "María", "García", fechaPasada, 8);
            if (!exito) {
                std::cout << "Validación de fecha pasada funcionando correctamente.\n";
            }
        }
        
        std::cout << "\n=== PRUEBAS COMPLETADAS ===\n";
        
        delete bancoCompartido;
        
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error std::exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Error desconocido capturado" << std::endl;
        return 1;
    }
    
    return 0;
} 