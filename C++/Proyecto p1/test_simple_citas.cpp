#include <iostream>
#include "ArbolAVLSucursales.h"
#include "SucursalBancaria.h"
#include "Banco.h"
#include "GestorSucursales.h"
#include "Cita.h"
#include "FechaHora.h"

int main() {
    try {
        std::cout << "=== PRUEBA SIMPLE DEL SISTEMA DE CITAS ===\n\n";
        
        // Crear banco compartido
        Banco* bancoCompartido = new Banco("01", "000");
        
        // Crear árbol de sucursales
        ArbolAVLSucursales arbol;
        
        // Insertar sucursales
        arbol.insertar(new SucursalBancaria("01", "001", "Sucursal Central", bancoCompartido));
        arbol.insertar(new SucursalBancaria("01", "002", "Sucursal Norte", bancoCompartido));
        arbol.insertar(new SucursalBancaria("01", "003", "Sucursal Sur", bancoCompartido));
        
        std::cout << "Sucursales creadas exitosamente.\n";
        
        // Agregar cuenta de prueba
        bancoCompartido->agregarCuentaAhorro("1726440538", "Juan", "Pérez", 1000.0, 15, 6, 1990);
        std::cout << "Cuenta de prueba agregada.\n";
        
        // Crear gestor de sucursales
        GestorSucursales gestor(&arbol);
        std::cout << "Gestor de sucursales creado.\n";
        
        // Probar búsqueda de sucursal
        SucursalBancaria* sucursalCentral = arbol.buscar("001");
        if (sucursalCentral) {
            std::cout << "Sucursal Central encontrada.\n";
            
            // Probar creación de cita
            FechaHora fechaPrueba(30, 7, 2025, 0, 0, 0);
            bool exito = sucursalCentral->agendarCita("1726440538", "Juan", "Pérez", fechaPrueba, 9);
            
            if (exito) {
                std::cout << "Cita creada exitosamente.\n";
                sucursalCentral->mostrarCitas();
            } else {
                std::cout << "Error al crear cita.\n";
            }
        } else {
            std::cout << "Error: No se encontró Sucursal Central.\n";
        }
        
        // Probar asignación automática
        std::cout << "\nProbando asignación automática...\n";
        SucursalBancaria* sucursalAsignada = gestor.asignarSucursalAutomatica("1726440538", fechaPrueba, 10);
        if (sucursalAsignada) {
            char* nombreSucursal = sucursalAsignada->obtenerNombre();
            std::cout << "Sucursal asignada automáticamente: " << nombreSucursal << "\n";
            delete[] nombreSucursal;
        } else {
            std::cout << "No se pudo asignar sucursal automáticamente.\n";
        }
        
        std::cout << "\n=== PRUEBA COMPLETADA EXITOSAMENTE ===\n";
        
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