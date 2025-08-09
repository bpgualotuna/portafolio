# SISTEMA DE TURNOS MEJORADO - POR DÍA Y ORDEN DE HORA

## Problema Identificado

El sistema anterior tenía dos problemas principales:

1. **Turnos acumulativos**: Los turnos se incrementaban globalmente, no por día
2. **Sin correlación con horas**: Los turnos no tenían relación con el orden de las horas

### **Ejemplo del Problema:**
```
29/07/2025 - 12:00 → Turno 1
29/07/2025 - 10:00 → Turno 2 (debería ser Turno 1)
30/07/2025 - 08:00 → Turno 3 (debería ser Turno 1)
```

## Solución Implementada

### **Nuevo Sistema de Turnos:**

#### **1. Turnos por Día:**
- ✅ **Cada día empieza en turno 1**
- ✅ **No hay acumulación entre días**
- ✅ **Turnos independientes por fecha**

#### **2. Turnos por Orden de Hora:**
- ✅ **Turno 1 = Primera hora del día**
- ✅ **Turno 2 = Segunda hora del día**
- ✅ **Y así sucesivamente...**

### **Ejemplo del Nuevo Sistema:**
```
29/07/2025:
- 08:00 → Turno 1 (primera hora)
- 10:00 → Turno 2 (segunda hora)
- 12:00 → Turno 3 (tercera hora)

30/07/2025:
- 09:00 → Turno 1 (primera hora del nuevo día)
- 14:00 → Turno 2 (segunda hora del nuevo día)
```

## Implementación Técnica

### **1. Nuevos Métodos Privados:**

#### **`calcularTurnoParaFecha()`:**
```cpp
int SucursalBancaria::calcularTurnoParaFecha(const FechaHora& fecha) const {
    return obtenerCantidadCitasParaFecha(fecha) + 1;
}
```

#### **`obtenerCantidadCitasParaFecha()`:**
```cpp
int SucursalBancaria::obtenerCantidadCitasParaFecha(const FechaHora& fecha) const {
    int contador = 0;
    for (const Cita& cita : citas) {
        if (cita.getFecha().obtenerDia() == fecha.obtenerDia() &&
            cita.getFecha().obtenerMes() == fecha.obtenerMes() &&
            cita.getFecha().obtenerAnio() == fecha.obtenerAnio()) {
            contador++;
        }
    }
    return contador;
}
```

#### **`obtenerHorasOcupadasParaFecha()`:**
```cpp
std::vector<int> SucursalBancaria::obtenerHorasOcupadasParaFecha(const FechaHora& fecha) const {
    std::vector<int> horasOcupadas;
    for (const Cita& cita : citas) {
        if (cita.getFecha().obtenerDia() == fecha.obtenerDia() &&
            cita.getFecha().obtenerMes() == fecha.obtenerMes() &&
            cita.getFecha().obtenerAnio() == fecha.obtenerAnio()) {
            horasOcupadas.push_back(cita.getHora());
        }
    }
    // Ordenar las horas para facilitar el cálculo del turno
    std::sort(horasOcupadas.begin(), horasOcupadas.end());
    return horasOcupadas;
}
```

#### **`calcularTurnoPorHora()`:**
```cpp
int SucursalBancaria::calcularTurnoPorHora(int hora, const std::vector<int>& horasOcupadas) const {
    // Si no hay citas para esta fecha, es el turno 1
    if (horasOcupadas.empty()) {
        return 1;
    }
    
    // Buscar la posición de la hora en el vector ordenado
    auto it = std::find(horasOcupadas.begin(), horasOcupadas.end(), hora);
    if (it != horasOcupadas.end()) {
        // Si la hora ya existe, retornar su posición + 1
        return std::distance(horasOcupadas.begin(), it) + 1;
    }
    
    // Si la hora no existe, insertarla en la posición correcta
    std::vector<int> horasConNueva = horasOcupadas;
    horasConNueva.push_back(hora);
    std::sort(horasConNueva.begin(), horasConNueva.end());
    
    // Buscar la posición de la nueva hora
    it = std::find(horasConNueva.begin(), horasConNueva.end(), hora);
    return std::distance(horasConNueva.begin(), it) + 1;
}
```

### **2. Modificación del Método `agendarCita()`:**

#### **Cálculo del Turno:**
```cpp
// Calcular el turno basado en la fecha y hora
std::vector<int> horasOcupadas = obtenerHorasOcupadasParaFecha(fecha);
int numeroTurno = calcularTurnoPorHora(hora, horasOcupadas);

// Crear cita con el turno calculado
Cita nuevaCita(cedula, nombre, apellido, fecha, hora, numeroTurno);
```

#### **Eliminación del Contador Global:**
- ❌ **Antes**: `incrementarContadorTurnos()`
- ✅ **Ahora**: Turno calculado dinámicamente

### **3. Mejora en `mostrarCitas()`:**

#### **Ordenamiento por Fecha y Hora:**
```cpp
// Ordenar por fecha y hora
std::sort(citasOrdenadas.begin(), citasOrdenadas.end(), 
    [](const Cita& a, const Cita& b) {
        // Primero por fecha
        if (a.getFecha().obtenerAnio() != b.getFecha().obtenerAnio()) {
            return a.getFecha().obtenerAnio() < b.getFecha().obtenerAnio();
        }
        if (a.getFecha().obtenerMes() != b.getFecha().obtenerMes()) {
            return a.getFecha().obtenerMes() < b.getFecha().obtenerMes();
        }
        if (a.getFecha().obtenerDia() != b.getFecha().obtenerDia()) {
            return a.getFecha().obtenerDia() < b.getFecha().obtenerDia();
        }
        // Si es la misma fecha, ordenar por hora
        return a.getHora() < b.getHora();
    });
```

#### **Visualización Mejorada:**
```cpp
// Mostrar separador de fecha si cambia
if (cita.getFecha().obtenerDia() != fechaActual.obtenerDia() ||
    cita.getFecha().obtenerMes() != fechaActual.obtenerMes() ||
    cita.getFecha().obtenerAnio() != fechaActual.obtenerAnio()) {
    std::cout << "\n--- " << cita.getFecha().obtenerDia() << "/" 
              << cita.getFecha().obtenerMes() << "/" 
              << cita.getFecha().obtenerAnio() << " ---\n";
    fechaActual = cita.getFecha();
}
```

## Algoritmo de Asignación de Turnos

### **Paso a Paso:**

1. **Obtener todas las horas ocupadas para la fecha**
2. **Ordenar las horas de menor a mayor**
3. **Insertar la nueva hora en la posición correcta**
4. **Calcular la posición (índice + 1) = número de turno**

### **Ejemplo Detallado:**

#### **Estado Actual (29/07/2025):**
```
Horas ocupadas: [8, 12]
```

#### **Nueva Cita (29/07/2025 - 10:00):**
```
1. Horas actuales: [8, 12]
2. Insertar 10: [8, 10, 12]
3. Posición de 10: índice 1
4. Turno asignado: 1 + 1 = 2
```

#### **Resultado:**
```
29/07/2025:
- 08:00 → Turno 1
- 10:00 → Turno 2
- 12:00 → Turno 3
```

## Beneficios del Nuevo Sistema

### **1. Lógica Intuitiva:**
- ✅ **Turno 1 = Primera cita del día**
- ✅ **Turno 2 = Segunda cita del día**
- ✅ **Correlación directa con orden temporal**

### **2. Independencia por Día:**
- ✅ **Cada día empieza en turno 1**
- ✅ **No hay confusión entre días**
- ✅ **Fácil de entender para usuarios**

### **3. Ordenamiento Visual:**
- ✅ **Citas ordenadas por fecha y hora**
- ✅ **Separadores de fecha para claridad**
- ✅ **Información más legible**

### **4. Escalabilidad:**
- ✅ **Funciona para cualquier número de citas**
- ✅ **Mantiene consistencia**
- ✅ **Fácil de mantener**

## Ejemplos de Uso

### **Escenario 1: Citas en Orden Cronológico**
```
Usuario agenda:
- 29/07/2025 - 08:00 → Turno 1
- 29/07/2025 - 10:00 → Turno 2
- 29/07/2025 - 14:00 → Turno 3
- 30/07/2025 - 09:00 → Turno 1 (nuevo día)
```

### **Escenario 2: Citas en Orden Aleatorio**
```
Usuario agenda:
- 29/07/2025 - 12:00 → Turno 1
- 29/07/2025 - 08:00 → Turno 2 (se reordena)
- 29/07/2025 - 10:00 → Turno 3
```

### **Escenario 3: Múltiples Días**
```
Usuario agenda:
- 29/07/2025 - 08:00 → Turno 1
- 29/07/2025 - 10:00 → Turno 2
- 30/07/2025 - 09:00 → Turno 1 (nuevo día)
- 31/07/2025 - 08:00 → Turno 1 (nuevo día)
```

## Archivos Modificados

### **1. SucursalBancaria.h:**
- ✅ Agregados métodos privados para cálculo de turnos
- ✅ Declaraciones de nuevos métodos

### **2. SucursalBancaria.cpp:**
- ✅ Implementación de métodos de cálculo de turnos
- ✅ Modificación de `agendarCita()` para usar nuevo sistema
- ✅ Mejora de `mostrarCitas()` con ordenamiento
- ✅ Agregado include `<algorithm>` para `std::sort` y `std::find`

## Resultado Esperado

### **Antes:**
```
Turno: 1 | Cliente: Juan Pérez | Cédula: 1234567890 | Fecha: 29/7/2025 | Hora: 12:00
Turno: 2 | Cliente: María García | Cédula: 0987654321 | Fecha: 29/7/2025 | Hora: 8:00
Turno: 3 | Cliente: Carlos López | Cédula: 1122334455 | Fecha: 30/7/2025 | Hora: 9:00
```

### **Después:**
```
Citas en Sucursal Central:
==========================================

--- 29/7/2025 ---
Turno: 1 | Cliente: María García | Cédula: 0987654321 | Hora: 8:00
Turno: 2 | Cliente: Juan Pérez | Cédula: 1234567890 | Hora: 12:00

--- 30/7/2025 ---
Turno: 1 | Cliente: Carlos López | Cédula: 1122334455 | Hora: 9:00
==========================================
```

## Próximos Pasos

1. **Compilar y probar** el nuevo sistema
2. **Verificar** que los turnos se asignen correctamente
3. **Comprobar** que cada día empiece en turno 1
4. **Validar** que el ordenamiento visual funcione

## Comando de Compilación

```bash
g++ -std=c++11 -Wall -Wextra -I"C:/SFML-2.6.1/include" Main.cpp Menu.cpp Banco.cpp SucursalBancaria.cpp ArbolAVLSucursales.cpp ArbolAVL.cpp Cuenta.cpp CuentaAhorro.cpp CuentaCorriente.cpp Validaciones.cpp OrdenadorCuentas.cpp BusquedaBinaria.cpp FechaHora.cpp GeneradorPDF.cpp GeneradorQR.cpp lodepng.cpp qrcodegen.cpp Cifrado.cpp CifradoCRC32.cpp GestorSucursales.cpp Cita.cpp Marquesina.cpp -L"C:/SFML-2.6.1/lib" -lsfml-graphics -lsfml-window -lsfml-system -lhpdf -pthread -o banco.exe
``` 