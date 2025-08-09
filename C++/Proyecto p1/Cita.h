#ifndef CITA_H
#define CITA_H

#include <string>
#include "FechaHora.h"

class Cita {
private:
    std::string cedula;
    std::string nombre;
    std::string apellido;
    FechaHora fecha; // Usar FechaHora en lugar de string
    int hora; // Hora de inicio (8 a 16, formato 24 horas)
    int duracion; // Fija en 1 hora
    int numeroTurno; // Número único de turno independiente de la hora

public:
    Cita(const std::string& cedula, const std::string& nombre, const std::string& apellido, 
         const FechaHora& fecha, int hora, int numeroTurno);
    std::string getCedula() const;
    std::string getNombre() const;
    std::string getApellido() const;
    FechaHora getFecha() const;
    int getHora() const;
    int getDuracion() const;
    int getNumeroTurno() const;
    bool seSolapa(const Cita& otra) const;
    bool esHoraPasada() const; // Validar si la hora ya pasó
};

#endif