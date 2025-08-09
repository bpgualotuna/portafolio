#include "Cita.h"
#include "FechaHora.h"

Cita::Cita(const std::string& cedula, const std::string& nombre, const std::string& apellido, 
           const FechaHora& fecha, int hora, int numeroTurno)
    : cedula(cedula), nombre(nombre), apellido(apellido), fecha(fecha), hora(hora), 
      duracion(1), numeroTurno(numeroTurno) {}

std::string Cita::getCedula() const {
    return cedula;
}

std::string Cita::getNombre() const {
    return nombre;
}

std::string Cita::getApellido() const {
    return apellido;
}

FechaHora Cita::getFecha() const {
    return fecha;
}

int Cita::getHora() const {
    return hora;
}

int Cita::getDuracion() const {
    return duracion;
}

int Cita::getNumeroTurno() const {
    return numeroTurno;
}

bool Cita::seSolapa(const Cita& otra) const {
    if (fecha.obtenerDia() != otra.fecha.obtenerDia() ||
        fecha.obtenerMes() != otra.fecha.obtenerMes() ||
        fecha.obtenerAnio() != otra.fecha.obtenerAnio()) {
        return false; // Diferente día, no se solapan
    }
    return (hora == otra.hora); // Solapan si tienen la misma hora
}

bool Cita::esHoraPasada() const {
    FechaHora ahora;
    ahora.actualizarHoraActual();
    
    // Si la fecha es anterior a hoy, es hora pasada
    if (fecha < ahora.normalizarDia()) {
        return true;
    }
    
    // Si es hoy, verificar si la hora ya pasó
    if (fecha.obtenerDia() == ahora.obtenerDia() &&
        fecha.obtenerMes() == ahora.obtenerMes() &&
        fecha.obtenerAnio() == ahora.obtenerAnio()) {
        return hora < ahora.obtenerHora();
    }
    
    return false;
}