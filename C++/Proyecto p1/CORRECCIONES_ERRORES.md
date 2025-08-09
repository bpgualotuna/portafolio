# CORRECCIONES DE ERRORES - SISTEMA DE CITAS

## Problema Identificado

El programa se cerraba después de ingresar la cédula en la opción "Agendar Cita (Asignación Automática)".

## Causa del Error

El error se debía a que el método `obtenerDatosCliente()` intentaba usar `sucursalActual` que era `nullptr` cuando se llamaba desde `agendarCitaConAsignacionAutomatica()`, ya que no se había seleccionado una sucursal específica.

## Correcciones Implementadas

### 1. **Corrección del Método `obtenerDatosCliente()`**

**Antes:**
```cpp
void Menu::obtenerDatosCliente(const std::string& cedula, std::string& nombre, std::string& apellido) {
    char* nombreTemp = nullptr;
    char* apellidoTemp = nullptr;
    bool cedulaExistente = sucursalActual->obtenerBanco()->obtenerDatosPorIdUsuario(cedula.c_str(), nombreTemp, apellidoTemp);
    // ... resto del código
}
```

**Después:**
```cpp
void Menu::obtenerDatosCliente(const std::string& cedula, std::string& nombre, std::string& apellido) {
    char* nombreTemp = nullptr;
    char* apellidoTemp = nullptr;
    
    // Buscar una sucursal para acceder al banco (cualquiera sirve ya que es compartido)
    SucursalBancaria* sucursalTemp = arbolSucursales.buscar("001"); // Usar Central como referencia
    if (!sucursalTemp) {
        // Si no hay sucursal central, usar la primera disponible
        arbolSucursales.recorrerInOrden([&sucursalTemp](SucursalBancaria* suc) {
            if (!sucursalTemp) sucursalTemp = suc;
        });
    }
    
    if (!sucursalTemp) {
        std::cout << "Error: No hay sucursales disponibles.\n";
        nombre = "";
        apellido = "";
        return;
    }
    
    bool cedulaExistente = sucursalTemp->obtenerBanco()->obtenerDatosPorIdUsuario(cedula.c_str(), nombreTemp, apellidoTemp);
    // ... resto del código
}
```

### 2. **Agregado Manejo de Errores en `agendarCitaConAsignacionAutomatica()`**

**Nuevas características:**
- ✅ **Try-catch completo**: Captura todos los tipos de errores
- ✅ **Validación de datos**: Verifica que se obtuvieron nombre y apellido
- ✅ **Mensajes informativos**: Informa al usuario sobre errores
- ✅ **Prevención de cierre**: El programa no se cierra inesperadamente

```cpp
void Menu::agendarCitaConAsignacionAutomatica() {
    try {
        // ... código existente ...
        
        // Verificar que se obtuvieron los datos correctamente
        if (nombre.empty() || apellido.empty()) {
            std::cout << "Error: No se pudieron obtener los datos del cliente.\n";
            std::cout << "Presione cualquier tecla para continuar...";
            _getch();
            return;
        }
        
        // ... resto del código ...
        
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
    } catch (...) {
        std::cerr << "Error desconocido en agendarCitaConAsignacionAutomatica" << std::endl;
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
    }
}
```

### 3. **Mejoras en la Robustez del Sistema**

#### **Validaciones Agregadas:**
- ✅ **Verificación de sucursales disponibles**: Antes de intentar acceder al banco
- ✅ **Validación de datos del cliente**: Verifica que se obtuvieron nombre y apellido
- ✅ **Manejo de punteros nulos**: Previene acceso a memoria inválida
- ✅ **Mensajes de error descriptivos**: Ayuda al usuario a entender el problema

#### **Flujo Mejorado:**
1. **Ingreso de cédula** → Validación de formato
2. **Búsqueda de sucursal de referencia** → Para acceder al banco compartido
3. **Obtención de datos del cliente** → Con validación de existencia
4. **Validación de datos obtenidos** → Antes de continuar
5. **Selección de ubicación** → Con navegación por cursores
6. **Asignación de sucursal** → Con fallback automático
7. **Confirmación y creación** → Con manejo de errores

### 4. **Archivo de Prueba Creado**

Se creó `test_simple_citas.cpp` para verificar que el sistema funcione correctamente:

```cpp
// Prueba básica del sistema
- Creación de banco y sucursales
- Agregado de cuenta de prueba
- Creación de gestor de sucursales
- Prueba de búsqueda de sucursal
- Prueba de creación de cita
- Prueba de asignación automática
```

## Beneficios de las Correcciones

### **Estabilidad:**
- ✅ **No más cierres inesperados**: Manejo completo de errores
- ✅ **Recuperación de errores**: El programa continúa funcionando
- ✅ **Validaciones robustas**: Previene estados inconsistentes

### **Usabilidad:**
- ✅ **Mensajes claros**: El usuario entiende qué pasó
- ✅ **Flujo continuo**: No se interrumpe la experiencia
- ✅ **Feedback inmediato**: Confirmaciones y errores visibles

### **Mantenibilidad:**
- ✅ **Código más limpio**: Separación de responsabilidades
- ✅ **Debugging más fácil**: Mensajes de error específicos
- ✅ **Escalabilidad**: Fácil agregar nuevas validaciones

## Próximos Pasos

1. **Compilar y probar** el sistema corregido
2. **Verificar** que todas las funcionalidades funcionen
3. **Probar** diferentes escenarios de error
4. **Documentar** cualquier problema adicional encontrado

## Comando de Compilación

```bash
g++ -std=c++11 -Wall -Wextra -I"C:/SFML-2.6.1/include" Main.cpp Menu.cpp Banco.cpp SucursalBancaria.cpp ArbolAVLSucursales.cpp ArbolAVL.cpp Cuenta.cpp CuentaAhorro.cpp CuentaCorriente.cpp Validaciones.cpp OrdenadorCuentas.cpp BusquedaBinaria.cpp FechaHora.cpp GeneradorPDF.cpp GeneradorQR.cpp lodepng.cpp qrcodegen.cpp Cifrado.cpp CifradoCRC32.cpp GestorSucursales.cpp Cita.cpp Marquesina.cpp -L"C:/SFML-2.6.1/lib" -lsfml-graphics -lsfml-window -lsfml-system -lhpdf -pthread -o banco.exe
```

## Prueba Simple

```bash
g++ -std=c++11 test_simple_citas.cpp ArbolAVLSucursales.cpp SucursalBancaria.cpp Banco.cpp GestorSucursales.cpp Cita.cpp Cuenta.cpp CuentaAhorro.cpp CuentaCorriente.cpp FechaHora.cpp Validaciones.cpp ListaDobleCircular.cpp -o test_simple_citas.exe
``` 