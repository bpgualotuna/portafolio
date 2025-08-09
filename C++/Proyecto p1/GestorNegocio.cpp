#include "GestorNegocio.h"
#include <iostream>
#include <cstring>
#include <sstream>
#include "CuentaAhorro.h"
#include "CuentaCorriente.h"
#include "CifradoCRC32.h"

GestorNegocio::GestorNegocio() {}

void GestorNegocio::agregarCuentaAhorro(ListaDobleCircular<Cuenta*>& cuentas, int& conteoAhorros, const char* idUsuario, const char* nombre, const char* apellido, double saldoInicial, int diaNacimiento, int mesNacimiento, int anioNacimiento) {
    try {
        if (conteoAhorros >= 50) throw "Maximo de cuentas de ahorro alcanzado";
        std::string idUnico = generarIdUnico("AH", conteoAhorros + 1, "01", "001"); // Ajustar codigos según contexto
        cuentas.insertar(new CuentaAhorro(idUnico.c_str(), idUsuario, nombre, apellido, saldoInicial, diaNacimiento, mesNacimiento, anioNacimiento));
        conteoAhorros++;
        std::cout << "Cuenta de ahorro agregada exitosamente. ID Cuenta: " << idUnico << "\n";
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
    }
}

void GestorNegocio::agregarCuentaCorriente(ListaDobleCircular<Cuenta*>& cuentas, int& conteoCorrientes, const char* idUsuario, const char* nombre, const char* apellido, double saldoInicial, int diaNacimiento, int mesNacimiento, int anioNacimiento) {
    try {
        if (conteoCorrientes >= 1 && saldoInicial < 500) throw "Se requiere minimo $500 para cuenta corriente adicional";
        std::string idUnico = generarIdUnico("CO", conteoCorrientes + 1, "01", "001"); // Ajustar codigos según contexto
        cuentas.insertar(new CuentaCorriente(idUnico.c_str(), idUsuario, nombre, apellido, saldoInicial, diaNacimiento, mesNacimiento, anioNacimiento));
        conteoCorrientes++;
        std::cout << "Cuenta corriente agregada exitosamente. ID Cuenta: " << idUnico << "\n";
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
    }
}

bool GestorNegocio::cuentaExiste(const ListaDobleCircular<Cuenta*>& cuentas, const char* idCuenta) {
    bool existe = false;
    cuentas.recorrer([idCuenta, &existe](const Cuenta* cuenta) {
        char* id = cuenta->obtenerIdCuenta();
        if (strcmp(id, idCuenta) == 0) {
            existe = true;
        }
        delete[] id;
    });
    return existe;
}

int GestorNegocio::calcularDigitoVerificador(const std::string& numeroCuenta) {
    int suma = 0;
    int peso = 2;
    for (int i = numeroCuenta.length() - 1; i >= 0; i--) {
        if (numeroCuenta[i] >= '0' && numeroCuenta[i] <= '9') {
            int digito = numeroCuenta[i] - '0';
            int producto = digito * peso;
            if (producto > 9) producto -= 9;
            suma += producto;
            peso = (peso == 2) ? 1 : 2;
        }
    }
    int digitoVerificador = (10 - (suma % 10)) % 10;
    return digitoVerificador;
}

std::string GestorNegocio::generarIdUnico(const char* tipo, int conteo, const char* codigoBanco, const char* sucursalActual) {
    if (!tipo || (strcmp(tipo, "AH") != 0 && strcmp(tipo, "CO") != 0)) {
        throw "Tipo de cuenta invalido. Debe ser 'AH' (Ahorro) o 'CO' (Corriente)";
    }
    if (conteo < 1 || conteo > 999999) {
        throw "Numero secuencial fuera de rango (1-999999)";
    }
    if (!codigoBanco || !sucursalActual) {
        throw "Codigos de banco o sucursal no inicializados";
    }
    std::stringstream ss;
    ss << codigoBanco << "-" << sucursalActual;
    char tipoDigito = (strcmp(tipo, "AH") == 0) ? '1' : '2';
    ss << "-" << tipoDigito;
    ss << "-";
    if (conteo < 10) ss << "00000";
    else if (conteo < 100) ss << "0000";
    else if (conteo < 1000) ss << "000";
    else if (conteo < 10000) ss << "00";
    else if (conteo < 100000) ss << "0";
    ss << conteo;
    std::string numeroParcial = ss.str();
    std::string numeroParaDigito = "";
    for (char c : numeroParcial) {
        if (c >= '0' && c <= '9') {
            numeroParaDigito += c;
        }
    }
    int digitoVerificador = calcularDigitoVerificador(numeroParaDigito);
    ss << "-" << digitoVerificador;
    return ss.str();
}

bool GestorNegocio::obtenerDatosPorIdUsuario(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario, char*& nombre, char*& apellido) {
    bool encontrado = false;
    cuentas.recorrer([&idUsuario, &nombre, &apellido, &encontrado](const Cuenta* cta) {
        if (strcmp(cta->obtenerIdUsuario(), idUsuario) == 0) {
            nombre = cta->obtenerNombrePropietario();
            apellido = cta->obtenerApellidoPropietario();
            encontrado = true;
        }
    });
    return encontrado;
}

bool GestorNegocio::obtenerFechaNacimientoPorIdUsuario(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario, int& dia, int& mes, int& anio) {
    bool encontrado = false;
    cuentas.recorrer([&idUsuario, &dia, &mes, &anio, &encontrado](const Cuenta* cta) {
        if (strcmp(cta->obtenerIdUsuario(), idUsuario) == 0) {
            FechaHora fechaNacimiento = cta->obtenerFechaCreacion();
            dia = fechaNacimiento.obtenerDiaNacimiento();
            mes = fechaNacimiento.obtenerMesNacimiento();
            anio = fechaNacimiento.obtenerAnioNacimiento();
            encontrado = true;
        }
    });
    return encontrado;
}

int GestorNegocio::obtenerEdadPorIdUsuario(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario) {
    int edad = -1;
    cuentas.recorrer([&idUsuario, &edad](const Cuenta* cta) {
        if (strcmp(cta->obtenerIdUsuario(), idUsuario) == 0) {
            edad = cta->obtenerEdad();
        }
    });
    return edad;
}

void GestorNegocio::ordenarCuentas(ListaDobleCircular<Cuenta*>& cuentas, std::function<bool(const Cuenta*, const Cuenta*)> comparador) {
    // Implementación de ordenamiento (puedes migrar el merge sort de Banco.cpp aquí)
}
