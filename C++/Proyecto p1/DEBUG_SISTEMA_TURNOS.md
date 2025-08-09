# DEBUGGING DEL SISTEMA DE TURNOS

## Problema Identificado

Los turnos no se están asignando correctamente con respecto a las horas. Ejemplo del problema:

```
Turno: 1 | Cliente: David Rodriguez | Cédula: 1726440538 | Hora: 8:00
Turno: 2 | Cliente: David Rodriguez | Cédula: 1726440538 | Hora: 9:00
Turno: 2 | Cliente: David Rodriguez | Cédula: 1726440538 | Hora: 10:00 ❌
```

**Problema**: La cita de las 10:00 tiene turno 2 cuando debería tener turno 3.

## Análisis del Problema

### **Causa Posible:**
El algoritmo `calcularTurnoPorHora()` podría no estar funcionando correctamente cuando hay citas existentes con turnos incorrectos.

### **Escenario del Problema:**
1. Se agenda cita a las 8:00 → Turno 1 ✅
2. Se agenda cita a las 9:00 → Turno 2 ✅
3. Se agenda cita a las 10:00 → Turno 2 ❌ (debería ser 3)

## Solución Implementada

### **1. Mensajes de Depuración Mejorados:**
```cpp
// Mensajes de depuración
std::cout << "\n=== DEBUG: CALCULO DE TURNO ===\n";
std::cout << "Fecha: " << fecha.obtenerDia() << "/" << fecha.obtenerMes() << "/" << fecha.obtenerAnio() << "\n";
std::cout << "Hora solicitada: " << hora << ":00\n";
std::cout << "Horas ocupadas para esta fecha: ";
// ... mostrar horas ocupadas
std::cout << "Citas existentes para esta fecha:\n";
// ... mostrar todas las citas existentes
std::cout << "Turno calculado: " << numeroTurno << "\n";
std::cout << "================================\n\n";
```

### **2. Método de Prueba Agregado:**
```cpp
void SucursalBancaria::probarCalculoTurnos() const {
    std::cout << "\n=== PRUEBA DE CALCULO DE TURNOS ===\n";
    std::cout << "Sucursal: " << nombre << "\n";
    std::cout << "Total de citas: " << citas.size() << "\n\n";
    
    // Agrupar citas por fecha
    std::map<std::string, std::vector<Cita>> citasPorFecha;
    for (const Cita& cita : citas) {
        std::string fechaStr = std::to_string(cita.getFecha().obtenerDia()) + "/" + 
                              std::to_string(cita.getFecha().obtenerMes()) + "/" + 
                              std::to_string(cita.getFecha().obtenerAnio());
        citasPorFecha[fechaStr].push_back(cita);
    }
    
    for (const auto& par : citasPorFecha) {
        std::cout << "Fecha: " << par.first << "\n";
        std::vector<int> horas;
        for (const Cita& cita : par.second) {
            horas.push_back(cita.getHora());
            std::cout << "  - Hora: " << cita.getHora() << ":00, Turno actual: " << cita.getNumeroTurno() << "\n";
        }
        
        std::sort(horas.begin(), horas.end());
        std::cout << "  Horas ordenadas: ";
        for (size_t i = 0; i < horas.size(); i++) {
            std::cout << horas[i] << ":00";
            if (i < horas.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
        
        // Probar cálculo de turnos
        for (int hora = 8; hora <= 16; hora++) {
            int turnoCalculado = calcularTurnoPorHora(hora, horas);
            std::cout << "  Si se agenda a las " << hora << ":00 → Turno: " << turnoCalculado << "\n";
        }
        std::cout << "\n";
    }
    std::cout << "=====================================\n\n";
}
```

### **3. Opción de Prueba en Menú:**
```cpp
case 6: { // Prueba de cálculo de turnos (TEMPORAL)
    std::cout << "Probando cálculo de turnos...\n";
    arbolSucursales.recorrerInOrden([](SucursalBancaria* suc) {
        suc->probarCalculoTurnos();
    });
    std::cout << "Presione cualquier tecla para continuar...";
    _getch();
    break;
}
```

## Cómo Usar el Debugging

### **1. Compilar y Ejecutar:**
```bash
g++ -std=c++11 -Wall -Wextra -I"C:/SFML-2.6.1/include" Main.cpp Menu.cpp Banco.cpp SucursalBancaria.cpp ArbolAVLSucursales.cpp ArbolAVL.cpp Cuenta.cpp CuentaAhorro.cpp CuentaCorriente.cpp Validaciones.cpp OrdenadorCuentas.cpp BusquedaBinaria.cpp FechaHora.cpp GeneradorPDF.cpp GeneradorQR.cpp lodepng.cpp qrcodegen.cpp Cifrado.cpp CifradoCRC32.cpp GestorSucursales.cpp Cita.cpp Marquesina.cpp -L"C:/SFML-2.6.1/lib" -lsfml-graphics -lsfml-window -lsfml-system -lhpdf -pthread -o banco.exe
```

### **2. Probar el Sistema:**
1. Ejecutar `banco.exe`
2. Seleccionar "PRUEBA: Calcular Turnos (TEMPORAL)"
3. Revisar la salida para identificar problemas

### **3. Agendar Citas de Prueba:**
1. Seleccionar "Agendar Cita (Asignación Automática)"
2. Agendar citas en diferentes horas
3. Revisar los mensajes de debug durante el proceso

## Información que Proporciona el Debugging

### **Durante el Agendamiento:**
- ✅ **Fecha y hora** de la cita
- ✅ **Horas ocupadas** para esa fecha
- ✅ **Citas existentes** con sus turnos actuales
- ✅ **Turno calculado** para la nueva cita

### **Durante la Prueba:**
- ✅ **Todas las citas** agrupadas por fecha
- ✅ **Turnos actuales** vs **turnos calculados**
- ✅ **Simulación** de agendar citas en todas las horas

## Posibles Causas del Problema

### **1. Citas Existentes con Turnos Incorrectos:**
- Las citas ya guardadas podrían tener turnos incorrectos
- El sistema calcula basándose en las citas existentes

### **2. Problema en el Algoritmo:**
- El algoritmo podría no estar considerando todas las citas
- Podría haber un problema en la comparación de fechas

### **3. Problema en la Persistencia:**
- Los archivos podrían tener datos corruptos
- Los turnos se podrían estar guardando incorrectamente

## Próximos Pasos

### **1. Ejecutar el Debugging:**
- Usar la opción de prueba para identificar el problema
- Revisar los mensajes de debug durante el agendamiento

### **2. Identificar la Causa:**
- Verificar si las citas existentes tienen turnos correctos
- Comprobar si el algoritmo funciona correctamente

### **3. Corregir el Problema:**
- Si son citas existentes incorrectas: limpiar archivos
- Si es el algoritmo: corregir la lógica
- Si es persistencia: corregir el guardado

### **4. Remover Debugging:**
- Una vez corregido, remover mensajes de debug
- Remover opción de prueba del menú

## Resultado Esperado

### **Después de la Corrección:**
```
Turno: 1 | Cliente: David Rodriguez | Cédula: 1726440538 | Hora: 8:00
Turno: 2 | Cliente: David Rodriguez | Cédula: 1726440538 | Hora: 9:00
Turno: 3 | Cliente: David Rodriguez | Cédula: 1726440538 | Hora: 10:00 ✅
```

### **Lógica Correcta:**
- **8:00** → Primera hora del día → **Turno 1**
- **9:00** → Segunda hora del día → **Turno 2**
- **10:00** → Tercera hora del día → **Turno 3** 