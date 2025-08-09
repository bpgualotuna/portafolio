#include "SucursalBancaria.h"
#include "Banco.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm> // Para std::sort y std::find
#include <map> // Para std::map

SucursalBancaria::SucursalBancaria(const char* codBanco, const char* codSucursal, const char* nombreSucursal, Banco* bancoCompartido) {
    if (!codBanco || strlen(codBanco) != 2) throw "Codigo de banco invalido";
    if (!codSucursal || strlen(codSucursal) != 3) throw "Codigo de sucursal invalido";
    if (!nombreSucursal || strlen(nombreSucursal) == 0) throw "Nombre de sucursal invalido";
    if (!bancoCompartido) throw "Instancia de Banco invalida";

    codigoBanco = new char[3];
    strcpy(codigoBanco, codBanco);
    codigoSucursal = new char[4];
    strcpy(codigoSucursal, codSucursal);
    nombre = new char[strlen(nombreSucursal) + 1];
    strcpy(nombre, nombreSucursal);
    banco = bancoCompartido; // Usar la instancia compartida de Banco
    contadorTurnos = 0;
    cargarCitasDesdeArchivo();
    
    // Limpiar citas inválidas al cargar
    limpiarCitasInvalidas();
}

SucursalBancaria::~SucursalBancaria() {
    delete[] codigoBanco;
    delete[] codigoSucursal;
    delete[] nombre;
    // No eliminamos banco, ya que es compartido y se gestiona externamente
}

char* SucursalBancaria::obtenerCodigoBanco() const {
    char* copia = new char[3];
    strcpy(copia, codigoBanco);
    return copia;
}

char* SucursalBancaria::obtenerCodigoSucursal() const {
    char* copia = new char[4];
    strcpy(copia, codigoSucursal);
    return copia;
}

char* SucursalBancaria::obtenerNombre() const {
    char* copia = new char[strlen(nombre) + 1];
    strcpy(copia, nombre);
    return copia;
}

Banco* SucursalBancaria::obtenerBanco() const {
    return banco;
}

int SucursalBancaria::obtenerContadorTurnos() const {
    return contadorTurnos;
}

void SucursalBancaria::incrementarContadorTurnos() {
    contadorTurnos++;
}

bool SucursalBancaria::tieneDisponibilidad(const FechaHora& fecha, int hora) const {
    // Verificar si hay disponibilidad en la fecha y hora especificadas
    for (const Cita& cita : citas) {
        if (cita.getFecha().obtenerDia() == fecha.obtenerDia() &&
            cita.getFecha().obtenerMes() == fecha.obtenerMes() &&
            cita.getFecha().obtenerAnio() == fecha.obtenerAnio() &&
            cita.getHora() == hora) {
            return false; // Ya hay una cita en ese horario
        }
    }
    return true;
}

int SucursalBancaria::obtenerCantidadCitas() const {
    return citas.size();
}

bool SucursalBancaria::agendarCita(const std::string& cedula, const std::string& nombre, const std::string& apellido, 
                                   const FechaHora& fecha, int hora) {
    // Validar que los datos del cliente no estén vacíos
    if (cedula.empty() || nombre.empty() || apellido.empty()) {
        std::cout << "Error: Los datos del cliente no pueden estar vacíos.\n";
        return false;
    }

    // Validar que nombre y apellido no sean "N/A"
    if (nombre == "N/A" || apellido == "N/A") {
        std::cout << "Error: Los datos del cliente no son válidos.\n";
        return false;
    }

    // Validar hora (8:00 a 16:00)
    if (hora < 8 || hora > 16) {
        std::cout << "Error: La hora debe estar entre 8:00 y 16:00.\n";
        return false;
    }

    // Verificar si la hora ya pasó
    FechaHora ahora;
    ahora.actualizarHoraActual();
    if (fecha < ahora.normalizarDia()) {
        std::cout << "Error: No se pueden agendar citas en fechas pasadas.\n";
        return false;
    }
    if (fecha.obtenerDia() == ahora.obtenerDia() &&
        fecha.obtenerMes() == ahora.obtenerMes() &&
        fecha.obtenerAnio() == ahora.obtenerAnio() &&
        hora < ahora.obtenerHora()) {
        std::cout << "Error: No se pueden agendar citas en horas pasadas.\n";
        return false;
    }

    // Verificar solapamiento
    for (const Cita& cita : citas) {
        if (cita.getFecha().obtenerDia() == fecha.obtenerDia() &&
            cita.getFecha().obtenerMes() == fecha.obtenerMes() &&
            cita.getFecha().obtenerAnio() == fecha.obtenerAnio() &&
            cita.getHora() == hora) {
            std::cout << "Error: Ya existe una cita en ese horario.\n";
            return false;
        }
    }

    // Calcular el turno basado en la fecha y hora
    std::vector<int> horasOcupadas = obtenerHorasOcupadasParaFecha(fecha);
    int numeroTurno = calcularTurnoPorHora(hora, horasOcupadas);

    // Crear cita con el turno calculado
    Cita nuevaCita(cedula, nombre, apellido, fecha, hora, numeroTurno);

    // Si todas las validaciones pasan, entonces proceder con el registro
    try {
        // Agregar cita al vector
        citas.push_back(nuevaCita);
        
        // Recalcular turnos para todas las citas de esta fecha
        recalcularTurnosParaFecha(fecha);
        
        // Guardar en archivo
        guardarCitasEnArchivo();
        
        // Mostrar confirmación
        std::cout << "Cita agendada exitosamente para el " << fecha.obtenerDia() << "/"
                  << fecha.obtenerMes() << "/" << fecha.obtenerAnio() << " a las " << hora << ":00.\n";
        std::cout << "Turno asignado: " << numeroTurno << " (por orden de hora)\n";
        std::cout << "Cliente: " << nombre << " " << apellido << " (Cédula: " << cedula << ")\n";
        
        return true;
        
    } catch (const std::exception& e) {
        // Si hay error al guardar, revertir los cambios
        std::cerr << "Error al guardar la cita: " << e.what() << std::endl;
        
        // Remover la cita del vector si se agregó
        if (!citas.empty() && citas.back().getNumeroTurno() == numeroTurno) {
            citas.pop_back();
        }
        
        std::cout << "Error: No se pudo completar el registro de la cita.\n";
        return false;
    }
}

void SucursalBancaria::mostrarCitas() const {
    if (citas.empty()) {
        std::cout << "No hay citas agendadas en " << nombre << ".\n";
        return;
    }
    
    // Crear una copia de las citas para ordenarlas
    std::vector<Cita> citasOrdenadas = citas;
    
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
    
    std::cout << "Citas en " << nombre << ":\n";
    std::cout << "==========================================\n";
    
    FechaHora fechaActual(0, 0, 0, 0, 0, 0);
    for (const Cita& cita : citasOrdenadas) {
        // Mostrar separador de fecha si cambia
        if (cita.getFecha().obtenerDia() != fechaActual.obtenerDia() ||
            cita.getFecha().obtenerMes() != fechaActual.obtenerMes() ||
            cita.getFecha().obtenerAnio() != fechaActual.obtenerAnio()) {
            std::cout << "\n--- " << cita.getFecha().obtenerDia() << "/" 
                      << cita.getFecha().obtenerMes() << "/" 
                      << cita.getFecha().obtenerAnio() << " ---\n";
            fechaActual = cita.getFecha();
        }
        
        std::cout << "Turno: " << cita.getNumeroTurno() << " | ";
        std::cout << "Cliente: " << cita.getNombre() << " " << cita.getApellido() << " | ";
        std::cout << "Cédula: " << cita.getCedula() << " | ";
        std::cout << "Hora: " << cita.getHora() << ":00\n";
    }
    std::cout << "==========================================\n";
}

void SucursalBancaria::guardarCitasEnArchivo() const {
    std::string nombreArchivo = std::string("citas_") + codigoBanco + "_" + codigoSucursal + ".txt";
    std::ofstream archivo(nombreArchivo);
    if (!archivo) {
        std::cerr << "Error al abrir archivo de citas: " << nombreArchivo << std::endl;
        return;
    }
    
    // Guardar contador de turnos en la primera línea
    archivo << "CONTADOR_TURNOS:" << contadorTurnos << "\n";
    
    for (const Cita& cita : citas) {
        archivo << cita.getCedula() << ","
                << cita.getNombre() << ","
                << cita.getApellido() << ","
                << cita.getFecha().obtenerDia() << "-" << cita.getFecha().obtenerMes() << "-" << cita.getFecha().obtenerAnio() << ","
                << cita.getHora() << ","
                << cita.getNumeroTurno() << "\n";
    }
    archivo.close();
}

void SucursalBancaria::cargarCitasDesdeArchivo() {
    std::string nombreArchivo = std::string("citas_") + codigoBanco + "_" + codigoSucursal + ".txt";
    std::ifstream archivo(nombreArchivo);
    if (!archivo) return;
    
    citas.clear();
    std::string linea;
    
    // Leer contador de turnos de la primera línea
    if (std::getline(archivo, linea)) {
        if (linea.find("CONTADOR_TURNOS:") == 0) {
            std::string contadorStr = linea.substr(16); // "CONTADOR_TURNOS:" tiene 16 caracteres
            contadorTurnos = std::stoi(contadorStr);
        } else {
            // Si no hay contador, usar la línea como cita (formato antiguo)
            std::stringstream ss(linea);
            std::string cedula, fechaStr, horaStr;
            if (std::getline(ss, cedula, ',') && 
                std::getline(ss, fechaStr, ',') && 
                std::getline(ss, horaStr)) {
                int dia, mes, anio, hora;
                if (sscanf(fechaStr.c_str(), "%d-%d-%d", &dia, &mes, &anio) == 3) {
                    hora = std::stoi(horaStr);
                    FechaHora fecha(dia, mes, anio, 0, 0, 0);
                    // Solo cargar si los datos son válidos
                    if (!cedula.empty() && cedula != "N/A") {
                        citas.emplace_back(cedula, "Cliente", "Sistema", fecha, hora, ++contadorTurnos);
                    }
                }
            }
        }
    }
    
    // Leer el resto de las citas
    while (std::getline(archivo, linea)) {
        std::stringstream ss(linea);
        std::string cedula, nombre, apellido, fechaStr, horaStr, turnoStr;
        
        if (std::getline(ss, cedula, ',') && 
            std::getline(ss, nombre, ',') && 
            std::getline(ss, apellido, ',') &&
            std::getline(ss, fechaStr, ',') && 
            std::getline(ss, horaStr, ',') &&
            std::getline(ss, turnoStr)) {
            
            // Validar que los datos no sean "N/A" o vacíos
            if (cedula.empty() || nombre.empty() || apellido.empty() || 
                nombre == "N/A" || apellido == "N/A" || cedula == "N/A") {
                std::cout << "Advertencia: Se encontró una cita con datos inválidos, se omitirá.\n";
                continue; // Saltar esta cita
            }
            
            int dia, mes, anio, hora, turno;
            if (sscanf(fechaStr.c_str(), "%d-%d-%d", &dia, &mes, &anio) == 3) {
                hora = std::stoi(horaStr);
                turno = std::stoi(turnoStr);
                FechaHora fecha(dia, mes, anio, 0, 0, 0);
                citas.emplace_back(cedula, nombre, apellido, fecha, hora, turno);
            }
        }
    }
    archivo.close();
}

void SucursalBancaria::limpiarCitasInvalidas() {
    std::vector<Cita> citasValidas;
    int citasEliminadas = 0;
    
    for (const Cita& cita : citas) {
        // Verificar si la cita tiene datos válidos
        if (cita.getCedula().empty() || 
            cita.getNombre().empty() || 
            cita.getApellido().empty() ||
            cita.getNombre() == "N/A" || 
            cita.getApellido() == "N/A" ||
            cita.getCedula() == "N/A") {
            citasEliminadas++;
            continue; // Saltar esta cita inválida
        }
        
        // Si la cita es válida, agregarla al vector temporal
        citasValidas.push_back(cita);
    }
    
    // Reemplazar el vector original con las citas válidas
    citas = citasValidas;
    
    if (citasEliminadas > 0) {
        std::cout << "Se eliminaron " << citasEliminadas << " citas con datos inválidos.\n";
        // Guardar las citas limpias en el archivo
        guardarCitasEnArchivo();
    }
}

// Nuevos métodos privados para manejo de turnos
int SucursalBancaria::calcularTurnoParaFecha(const FechaHora& fecha) const {
    return obtenerCantidadCitasParaFecha(fecha) + 1;
}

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

int SucursalBancaria::calcularTurnoPorHora(int hora, const std::vector<int>& horasOcupadas) const {
    // Si no hay citas para esta fecha, es el turno 1
    if (horasOcupadas.empty()) {
        return 1;
    }
    
    // Crear una lista de todas las horas (ocupadas + nueva)
    std::vector<int> todasLasHoras = horasOcupadas;
    todasLasHoras.push_back(hora);
    
    // Ordenar todas las horas de menor a mayor
    std::sort(todasLasHoras.begin(), todasLasHoras.end());
    
    // Buscar la posición de la nueva hora en la lista ordenada
    auto it = std::find(todasLasHoras.begin(), todasLasHoras.end(), hora);
    if (it != todasLasHoras.end()) {
        // La posición (índice + 1) es el número de turno
        int posicion = std::distance(todasLasHoras.begin(), it);
        return posicion + 1;
    }
    
    // En caso de error, retornar 1
    return 1;
}

void SucursalBancaria::recalcularTurnosParaFecha(const FechaHora& fecha) {
    // Obtener todas las citas para esta fecha
    std::vector<Cita*> citasFecha;
    
    for (Cita& cita : citas) {
        if (cita.getFecha().obtenerDia() == fecha.obtenerDia() &&
            cita.getFecha().obtenerMes() == fecha.obtenerMes() &&
            cita.getFecha().obtenerAnio() == fecha.obtenerAnio()) {
            citasFecha.push_back(&cita);
        }
    }
    
    // Si no hay citas para esta fecha, no hacer nada
    if (citasFecha.empty()) {
        return;
    }
    
    // Ordenar citas por hora
    std::sort(citasFecha.begin(), citasFecha.end(), 
        [](const Cita* a, const Cita* b) {
            return a->getHora() < b->getHora();
        });
    
    // Asignar turnos en orden cronológico
    for (size_t i = 0; i < citasFecha.size(); i++) {
        Cita* cita = citasFecha[i];
        int nuevoTurno = i + 1;
        
        // Crear nueva cita con turno correcto
        Cita nuevaCita(cita->getCedula(), cita->getNombre(), cita->getApellido(), 
                      cita->getFecha(), cita->getHora(), nuevoTurno);
        
        // Reemplazar la cita existente
        *cita = nuevaCita;
    }
}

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

void SucursalBancaria::recalcularTurnosExistentes() {
    // Agrupar citas por fecha
    std::map<std::string, std::vector<Cita*>> citasPorFecha;
    
    for (Cita& cita : citas) {
        std::string fechaStr = std::to_string(cita.getFecha().obtenerDia()) + "/" + 
                              std::to_string(cita.getFecha().obtenerMes()) + "/" + 
                              std::to_string(cita.getFecha().obtenerAnio());
        citasPorFecha[fechaStr].push_back(&cita);
    }
    
    // Para cada fecha, recalcular turnos
    for (auto& par : citasPorFecha) {
        std::vector<Cita*>& citasFecha = par.second;
        
        // Ordenar citas por hora
        std::sort(citasFecha.begin(), citasFecha.end(), 
            [](const Cita* a, const Cita* b) {
                return a->getHora() < b->getHora();
            });
        
        // Asignar turnos en orden
        for (size_t i = 0; i < citasFecha.size(); i++) {
            // Usar setter para actualizar el turno (necesitamos agregar este método a Cita)
            // Por ahora, vamos a recrear las citas con los turnos correctos
            Cita* cita = citasFecha[i];
            int nuevoTurno = i + 1;
            
            // Crear nueva cita con turno correcto
            Cita nuevaCita(cita->getCedula(), cita->getNombre(), cita->getApellido(), 
                          cita->getFecha(), cita->getHora(), nuevoTurno);
            
            // Reemplazar la cita existente
            *cita = nuevaCita;
        }
    }
    
    // Guardar los cambios
    guardarCitasEnArchivo();
    
    std::cout << "Turnos recalculados exitosamente.\n";
}