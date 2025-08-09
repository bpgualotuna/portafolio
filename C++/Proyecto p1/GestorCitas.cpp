#include "GestorCitas.h"
#include "ArbolAVLSucursales.h"
#include "GestorNegocio.h"
#include "Validaciones.h"
#include <iostream>
#include <conio.h>

GestorCitas::GestorCitas(ArbolAVLSucursales& arbol) 
    : arbolSucursales(arbol) {
    gestorSucursales = new GestorSucursales(&arbolSucursales);
}

GestorCitas::~GestorCitas() {
    delete gestorSucursales;
}

void GestorCitas::agendarCitaConAsignacionAutomatica() {
    try {
        DatosCita datosCita = obtenerDatosCita();
        if (!validarDatosCita(datosCita)) {
            return;
        }

        SucursalBancaria* sucursalAsignada = asignarSucursalSegunPreferencia(datosCita);
        
        if (sucursalAsignada) {
            confirmarAsignacionCita(sucursalAsignada, datosCita);
        } else {
            mostrarErrorNoSucursalesDisponibles();
        }
        
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
        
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

DatosCita GestorCitas::obtenerDatosCita() {
    DatosCita datos;
    
    datos.cedula = ingresar_cedula("Ingrese numero de cedula: ");
    obtenerDatosCliente(datos.cedula, datos.nombre, datos.apellido);
    
    datos.ubicacionSeleccionada = obtenerSeleccionUbicacion();
    datos.fecha = obtenerFechaCita();
    datos.hora = ingresar_entero_limitado("Ingrese hora (8-16): ", 8, 16);
    
    return datos;
}

bool GestorCitas::validarDatosCita(const DatosCita& datos) {
    if (datos.nombre.empty() || datos.apellido.empty()) {
        std::cout << "Error: No se pudieron obtener los datos del cliente.\n";
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
        return false;
    }
    return true;
}

int GestorCitas::obtenerSeleccionUbicacion() {
    const char* ubicaciones[] = {
        "Norte (Sucursal Norte)",
        "Centro (Sucursal Central)", 
        "Sur (Sucursal Sur)",
        "Asignacion Automatica (Recomendado)"
    };
    const int conteoUbicaciones = 4;
    int cursorUbicacion = 0;
    
    while (true) {
        system("cls");
        std::cout << "=== SELECCION DE UBICACION ===\n";
        
        for (int i = 0; i < conteoUbicaciones; i++) {
            std::cout << (i == cursorUbicacion ? "> " : "  ");
            std::cout << ubicaciones[i] << std::endl;
        }
        
        std::cout << "\nPresione Enter para seleccionar o use las flechas para navegar...\n";
        std::cout.flush();

        int tecla = _getch();
        if (tecla == 224) {
            tecla = _getch();
            if (tecla == 72 && cursorUbicacion > 0) cursorUbicacion--;
            if (tecla == 80 && cursorUbicacion < conteoUbicaciones - 1) cursorUbicacion++;
        } else if (tecla == 13) {
            break;
        }
    }
    
    return cursorUbicacion;
}

FechaHora GestorCitas::obtenerFechaCita() {
    FechaHora fecha = ingresar_fecha_solo_dia_validada("Ingrese fecha de la cita:\n");
    FechaHora ahora;
    ahora.actualizarHoraActual();
    
    while (!validarFechaCita(fecha)) {
        std::cout << "No se pueden agendar citas en fechas pasadas. Ingrese una fecha valida.\n";
        fecha = ingresar_fecha_solo_dia_validada("Ingrese fecha de la cita:\n");
    }
    
    return fecha;
}

bool GestorCitas::validarFechaCita(const FechaHora& fecha) {
    FechaHora ahora;
    ahora.actualizarHoraActual();
    return fecha >= ahora.normalizarDia();
}

void GestorCitas::obtenerDatosCliente(const std::string& cedula, std::string& nombre, std::string& apellido) {
    SucursalBancaria* sucursalTemp = obtenerSucursalReferencia();
    
    if (!sucursalTemp) {
        mostrarErrorSucursalesNoDisponibles();
        nombre = "";
        apellido = "";
        return;
    }
    
    if (buscarClienteExistente(sucursalTemp, cedula, nombre, apellido)) {
        mostrarDatosClienteExistente(nombre, apellido);
    } else {
        solicitarDatosClienteNuevo(nombre, apellido);
    }
}

SucursalBancaria* GestorCitas::obtenerSucursalReferencia() {
    SucursalBancaria* sucursalTemp = arbolSucursales.buscar("001");
    
    if (!sucursalTemp) {
        arbolSucursales.recorrerInOrden([&sucursalTemp](SucursalBancaria* suc) {
            if (!sucursalTemp) sucursalTemp = suc;
        });
    }
    
    return sucursalTemp;
}

bool GestorCitas::buscarClienteExistente(SucursalBancaria* sucursal, const std::string& cedula, std::string& nombre, std::string& apellido) {
    char* nombreTemp = nullptr;
    char* apellidoTemp = nullptr;
    
    bool cedulaExistente = sucursal->obtenerBanco()->obtenerGestorNegocio()->obtenerDatosPorIdUsuario(sucursal->obtenerBanco()->obtenerCuentas(), cedula.c_str(), nombreTemp, apellidoTemp);

    if (cedulaExistente) {
        nombre = std::string(nombreTemp);
        apellido = std::string(apellidoTemp);
        delete[] nombreTemp;
        delete[] apellidoTemp;
    }
    
    return cedulaExistente;
}

void GestorCitas::mostrarDatosClienteExistente(const std::string& nombre, const std::string& apellido) {
    std::cout << "Cedula existente encontrada en el sistema. Usando datos existentes:\n";
    std::cout << "Nombre: " << nombre << ", Apellido: " << apellido << "\n";
}

void GestorCitas::solicitarDatosClienteNuevo(std::string& nombre, std::string& apellido) {
    std::cout << "Cedula no encontrada en el sistema. Ingrese los datos del cliente:\n";
    nombre = ingresar_string("Ingrese Nombre: ");
    apellido = ingresar_apellido("Ingrese Apellido: ");
}

SucursalBancaria* GestorCitas::asignarSucursalSegunPreferencia(const DatosCita& datos) {
    switch (datos.ubicacionSeleccionada) {
        case 0: return asignarSucursalNorte(datos);
        case 1: return asignarSucursalCentro(datos);
        case 2: return asignarSucursalSur(datos);
        case 3: return asignarSucursalAutomatica(datos);
        default: return nullptr;
    }
}

SucursalBancaria* GestorCitas::asignarSucursalNorte(const DatosCita& datos) {
    SucursalBancaria* sucursal = arbolSucursales.buscar("002");
    if (sucursal && sucursal->tieneDisponibilidad(datos.fecha, datos.hora)) {
        std::cout << "Sucursal asignada: Sucursal Norte\n";
        return sucursal;
    } else if (sucursal) {
        std::cout << "Sucursal Norte no disponible en ese horario.\n";
        std::cout << "Buscando alternativas...\n";
        return gestorSucursales->asignarSucursalAutomatica(datos.cedula, datos.fecha, datos.hora);
    }
    return nullptr;
}

SucursalBancaria* GestorCitas::asignarSucursalCentro(const DatosCita& datos) {
    SucursalBancaria* sucursal = arbolSucursales.buscar("001");
    if (sucursal && sucursal->tieneDisponibilidad(datos.fecha, datos.hora)) {
        std::cout << "Sucursal asignada: Sucursal Central\n";
        return sucursal;
    } else if (sucursal) {
        std::cout << "Sucursal Central no disponible en ese horario.\n";
        std::cout << "Buscando alternativas...\n";
        return gestorSucursales->asignarSucursalAutomatica(datos.cedula, datos.fecha, datos.hora);
    }
    return nullptr;
}

SucursalBancaria* GestorCitas::asignarSucursalSur(const DatosCita& datos) {
    SucursalBancaria* sucursal = arbolSucursales.buscar("003");
    if (sucursal && sucursal->tieneDisponibilidad(datos.fecha, datos.hora)) {
        std::cout << "Sucursal asignada: Sucursal Sur\n";
        return sucursal;
    } else if (sucursal) {
        std::cout << "Sucursal Sur no disponible en ese horario.\n";
        std::cout << "Buscando alternativas...\n";
        return gestorSucursales->asignarSucursalAutomatica(datos.cedula, datos.fecha, datos.hora);
    }
    return nullptr;
}

SucursalBancaria* GestorCitas::asignarSucursalAutomatica(const DatosCita& datos) {
    gestorSucursales->mostrarSucursalesDisponibles(datos.fecha, datos.hora);
    return gestorSucursales->asignarSucursalAutomatica(datos.cedula, datos.fecha, datos.hora);
}

void GestorCitas::confirmarAsignacionCita(SucursalBancaria* sucursal, const DatosCita& datos) {
    mostrarDetallesAsignacion(sucursal, datos);
    
    if (solicitarConfirmacionAsignacion()) {
        ejecutarAsignacionCita(sucursal, datos);
    } else {
        std::cout << "\nAsignacion cancelada.\n";
    }
}

void GestorCitas::mostrarDetallesAsignacion(SucursalBancaria* sucursal, const DatosCita& datos) {
    system("cls");
    std::cout << "=== CONFIRMACION DE ASIGNACION ===\n\n";
    std::cout << "Sucursal asignada: ";
    char* nombreSucursal = sucursal->obtenerNombre();
    std::cout << nombreSucursal << "\n";
    delete[] nombreSucursal;
    std::cout << "Cliente: " << datos.nombre << " " << datos.apellido << "\n";
    std::cout << "Cedula: " << datos.cedula << "\n";
    std::cout << "Fecha: " << datos.fecha.obtenerDia() << "/" << datos.fecha.obtenerMes() << "/" << datos.fecha.obtenerAnio() << "\n";
    std::cout << "Hora: " << datos.hora << ":00\n\n";
}

bool GestorCitas::solicitarConfirmacionAsignacion() {
    const char* opcionesConfirmacion[] = {
        "Confirmar Asignacion",
        "Cancelar Asignacion"
    };
    const int conteoConfirmacion = 2;
    int cursorConfirmacion = 0;
    
    while (true) {
        system("cls");
        std::cout << "=== CONFIRMACION DE ASIGNACION ===\n\n";
        std::cout << "Seleccione una opcion:\n\n";
        
        for (int i = 0; i < conteoConfirmacion; i++) {
            std::cout << (i == cursorConfirmacion ? "> " : "  ");
            std::cout << opcionesConfirmacion[i] << std::endl;
        }
        
        std::cout << "\nUse las flechas para navegar, Enter para seleccionar...\n";
        std::cout.flush();

        int tecla = _getch();
        if (tecla == 224) {
            tecla = _getch();
            if (tecla == 72 && cursorConfirmacion > 0) cursorConfirmacion--;
            if (tecla == 80 && cursorConfirmacion < conteoConfirmacion - 1) cursorConfirmacion++;
        } else if (tecla == 13) {
            break;
        }
    }
    
    return cursorConfirmacion == 0;
}

void GestorCitas::ejecutarAsignacionCita(SucursalBancaria* sucursal, const DatosCita& datos) {
    if (sucursal->agendarCita(datos.cedula, datos.nombre, datos.apellido, datos.fecha, datos.hora)) {
        char* nombreSucursal = sucursal->obtenerNombre();
        std::cout << "\nCita agendada exitosamente en " << nombreSucursal << ".\n";
        delete[] nombreSucursal;
    }
}

void GestorCitas::mostrarErrorSucursalesNoDisponibles() {
    std::cout << "Error: No hay sucursales disponibles.\n";
}

void GestorCitas::mostrarErrorNoSucursalesDisponibles() {
    std::cout << "No se pudo asignar ninguna sucursal. Todas estan ocupadas.\n";
}

void GestorCitas::agendarCita(SucursalBancaria* sucursalActual) {
    if (!sucursalActual) {
        std::cout << "No se ha seleccionado ninguna sucursal.\n";
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
        return;
    }

    std::string cedula = ingresar_cedula("Ingrese numero de cedula: ");
    
    std::string nombre, apellido;
    obtenerDatosCliente(cedula, nombre, apellido);

    FechaHora fecha = ingresar_fecha_solo_dia_validada("Ingrese fecha de la cita:\n");
    FechaHora ahora;
    ahora.actualizarHoraActual();
    while (fecha < ahora.normalizarDia()) {
        std::cout << "No se pueden agendar citas en fechas pasadas. Ingrese una fecha valida.\n";
        fecha = ingresar_fecha_solo_dia_validada("Ingrese fecha de la cita:\n");
    }

    int hora = ingresar_entero_limitado("Ingrese hora (8-16): ", 8, 16);

    if (sucursalActual->agendarCita(cedula, nombre, apellido, fecha, hora)) {
        char* nombreSucursal = sucursalActual->obtenerNombre();
        std::cout << "Cita agendada exitosamente en " << nombreSucursal << ".\n";
        delete[] nombreSucursal;
    }
    std::cout << "Presione cualquier tecla para continuar...";
    _getch();
}

void GestorCitas::mostrarCitas(SucursalBancaria* sucursalActual) {
    if (!sucursalActual) {
        std::cout << "No se ha seleccionado ninguna sucursal.\n";
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
        return;
    }
    char* nombreSucursal = sucursalActual->obtenerNombre();
    std::cout << "Mostrando citas para " << nombreSucursal << ":\n";
    delete[] nombreSucursal;
    sucursalActual->mostrarCitas();
    std::cout << "Presione cualquier tecla para continuar...";
    _getch();
}

void GestorCitas::mostrarCitasTodasSucursales() {
    std::cout << "Mostrando citas para todas las sucursales:\n";
    arbolSucursales.recorrerInOrden([this](SucursalBancaria* suc) {
        if (suc) {
            char* nombreSucursal = suc->obtenerNombre();
            std::cout << "Sucursal: " << nombreSucursal << "\n";
            suc->mostrarCitas();
            delete[] nombreSucursal;
        }
    });
    std::cout << "Presione cualquier tecla para continuar...";
    _getch();
}
