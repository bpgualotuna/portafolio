#include "GestorArchivo.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>
#include "CifradoCRC32.h"
#include "FechaHora.h"
#include "CuentaAhorro.h"
#include "CuentaCorriente.h"

GestorArchivo::GestorArchivo(const std::string& archivoCuentas, const std::string& hashCuentasTexto, const std::string& prefijoHashCopiaSeguridad)
    : archivoCuentas(archivoCuentas), hashCuentasTexto(hashCuentasTexto), prefijoHashCopiaSeguridad(prefijoHashCopiaSeguridad), ultimaModificacion(0) {}

void GestorArchivo::guardarEnArchivo(const ListaDobleCircular<Cuenta*>& cuentas) {
    std::ofstream archivo(archivoCuentas);
    if (!archivo) {
        std::cerr << "Error al abrir archivo " << archivoCuentas << std::endl;
        return;
    }
    cuentas.recorrer([&archivo](const Cuenta* cta) {
        char* id = cta->obtenerIdCuenta();
        char* idUsuario = cta->obtenerIdUsuario();
        char* nombre = cta->obtenerNombrePropietario();
        char* apellido = cta->obtenerApellidoPropietario();
        char* tipo = cta->obtenerTipo();
        double saldo = cta->obtenerSaldo();
        FechaHora fecha = cta->obtenerFechaCreacion();
        int diaNacimiento = fecha.obtenerDiaNacimiento();
        int mesNacimiento = fecha.obtenerMesNacimiento();
        int anioNacimiento = fecha.obtenerAnioNacimiento();
        int dia = fecha.obtenerDia();
        int mes = fecha.obtenerMes();
        int anio = fecha.obtenerAnio();
        int hora = fecha.obtenerHora();
        int minuto = fecha.obtenerMinuto();
        int segundo = fecha.obtenerSegundo();
        archivo << id << "," << idUsuario << "," << nombre << "," << apellido << ","
                << tipo << "," << saldo << ","
                << diaNacimiento << "-" << mesNacimiento << "-" << anioNacimiento << ","
                << dia << "-" << mes << "-" << anio << "_"
                << hora << "-" << minuto << "-" << segundo << "\n";
        delete[] id;
        delete[] idUsuario;
        delete[] nombre;
        delete[] apellido;
        delete[] tipo;
    });
    archivo.close();
    struct stat fileInfo;
    if (stat(archivoCuentas.c_str(), &fileInfo) == 0) {
        ultimaModificacion = fileInfo.st_mtime;
    }
    uint32_t hash = CifradoCRC32::calcularCRC32Archivo(archivoCuentas);
    CifradoCRC32::guardarHash(hashCuentasTexto, hash);
    std::cout << "Cuentas guardadas en " << archivoCuentas << ".\n";
}

void GestorArchivo::cargarDesdeArchivo(ListaDobleCircular<Cuenta*>& cuentas, int& conteoAhorros, int& conteoCorrientes) {
    verificarIntegridadArchivo();
    std::ifstream archivo(archivoCuentas);
    if (!archivo) {
        std::cout << "No se encontro archivo " << archivoCuentas << ". Iniciando con lista vacia.\n";
        return;
    }
    std::cout << "Abriendo " << archivoCuentas << " para cargar cuentas.\n";
    cuentas.recorrer([](Cuenta* cta) { delete cta; });
    cuentas = ListaDobleCircular<Cuenta*>();
    int cuentasLeidas = 0;
    try {
        std::string linea;
        while (std::getline(archivo, linea)) {
            std::stringstream ss(linea);
            std::string id, idUsuario, nombre, apellido, tipo, fechaNacStr, fechaStr;
            double saldo;
            std::getline(ss, id, ',');
            std::getline(ss, idUsuario, ',');
            std::getline(ss, nombre, ',');
            std::getline(ss, apellido, ',');
            std::getline(ss, tipo, ',');
            ss >> saldo;
            ss.ignore(1);
            std::getline(ss, fechaNacStr, ',');
            std::getline(ss, fechaStr);
            int diaNacimiento, mesNacimiento, anioNacimiento;
            if (sscanf(fechaNacStr.c_str(), "%d-%d-%d", &diaNacimiento, &mesNacimiento, &anioNacimiento) != 3) {
                std::cerr << "Formato de fecha de nacimiento invalido en linea: " << linea << ". Archivo corrupto.\n";
                continue;
            }
            int dia, mes, anio, hora, minuto, segundo;
            if (sscanf(fechaStr.c_str(), "%d-%d-%d_%d-%d-%d", &dia, &mes, &anio, &hora, &minuto, &segundo) != 6) {
                std::cerr << "Formato de fecha invalido en linea: " << linea << ". Archivo corrupto.\n";
                continue;
            }
            FechaHora fecha(dia, mes, anio, hora, minuto, segundo);
            if (tipo == "Ahorro") {
                cuentas.insertar(new CuentaAhorro(id.c_str(), idUsuario.c_str(), nombre.c_str(), apellido.c_str(), saldo, diaNacimiento, mesNacimiento, anioNacimiento, fecha));
                conteoAhorros++;
            } else if (tipo == "Corriente") {
                cuentas.insertar(new CuentaCorriente(id.c_str(), idUsuario.c_str(), nombre.c_str(), apellido.c_str(), saldo, diaNacimiento, mesNacimiento, anioNacimiento, fecha));
                conteoCorrientes++;
            } else {
                std::cerr << "Tipo de cuenta invalido: " << tipo << ". Omitiendo cuenta.\n";
                continue;
            }
            cuentasLeidas++;
            std::cout << "Cuenta cargada: ID Cuenta=" << id << ", ID Usuario=" << idUsuario << ", Nombre=" << nombre << " " << apellido
                      << ", Tipo=" << tipo << ", Saldo=$" << saldo << ", Fecha Creacion=" << fecha.aCadena() << "\n";
        }
    } catch (const std::bad_alloc& e) {
        std::cerr << "Error de asignacion de memoria: " << e.what() << ". Archivo corrupto o memoria insuficiente.\n";
        cuentas.recorrer([](Cuenta* cta) { delete cta; });
        cuentas = ListaDobleCircular<Cuenta*>();
    } catch (const std::exception& e) {
        std::cerr << "Error inesperado al cargar archivo: " << e.what() << ". Archivo corrupto.\n";
        cuentas.recorrer([](Cuenta* cta) { delete cta; });
        cuentas = ListaDobleCircular<Cuenta*>();
    }
    archivo.close();
    if (cuentasLeidas > 0) {
        std::cout << "Carga completada. " << cuentasLeidas << " cuentas leidas.\n";
    } else {
        std::cout << "No se pudieron cargar cuentas. Archivo vacio o corrupto.\n";
    }
}

void GestorArchivo::hacerCopiaSeguridad(const char* nombreArchivo) {
    std::ifstream archivoOriginal(archivoCuentas);
    if (!archivoOriginal) {
        std::cerr << "Error al abrir " << archivoCuentas << " para copia.\n";
        return;
    }
    std::ofstream archivoCopia(nombreArchivo);
    if (!archivoCopia) {
        std::cerr << "Error al crear archivo de copia " << nombreArchivo << ".\n";
        archivoOriginal.close();
        return;
    }
    archivoCopia << archivoOriginal.rdbuf();
    archivoOriginal.close();
    archivoCopia.close();
    std::string nombreHash = prefijoHashCopiaSeguridad + std::string(nombreArchivo).substr(prefijoHashCopiaSeguridad.length());
    uint32_t hash = CifradoCRC32::calcularCRC32Archivo(nombreArchivo);
    CifradoCRC32::guardarHash(nombreHash, hash);
    std::cout << "Copia de seguridad creada en " << nombreArchivo << ".\n";
}

void GestorArchivo::hacerCopiaSeguridadAutomatica() {
    std::string nombreCopiaCuentas = generarNombreCopiaSeguridad();
    FechaHora ahora;
    ahora.actualizarHoraActual();
    std::stringstream ssHash;
    ssHash << prefijoHashCopiaSeguridad
           << ahora.obtenerAnio()
           << (ahora.obtenerMes() < 10 ? "0" : "") << ahora.obtenerMes()
           << (ahora.obtenerDia() < 10 ? "0" : "") << ahora.obtenerDia()
           << "_" << (ahora.obtenerHora() < 10 ? "0" : "") << ahora.obtenerHora()
           << (ahora.obtenerMinuto() < 10 ? "0" : "") << ahora.obtenerMinuto()
           << (ahora.obtenerSegundo() < 10 ? "0" : "") << ahora.obtenerSegundo()
           << ".txt";
    std::string nombreCopiaHash = ssHash.str();
    hacerCopiaSeguridad(nombreCopiaCuentas.c_str());
    std::ifstream hashOriginal(hashCuentasTexto);
    if (!hashOriginal) {
        std::cerr << "Error al abrir " << hashCuentasTexto << " para copia.\n";
        return;
    }
    std::ofstream hashCopia(nombreCopiaHash);
    if (!hashCopia) {
        std::cerr << "Error al crear archivo de copia " << nombreCopiaHash << ".\n";
        hashOriginal.close();
        return;
    }
    hashCopia << hashOriginal.rdbuf();
    hashOriginal.close();
    hashCopia.close();
    std::cout << "Copia de seguridad del hash creada en " << nombreCopiaHash << ".\n";
}

std::string GestorArchivo::generarNombreCopiaSeguridad() {
    FechaHora ahora;
    ahora.actualizarHoraActual();
    std::stringstream ss;
    ss << "copia_seguridad_"
       << ahora.obtenerAnio()
       << (ahora.obtenerMes() < 10 ? "0" : "") << ahora.obtenerMes()
       << (ahora.obtenerDia() < 10 ? "0" : "") << ahora.obtenerDia()
       << "_" << (ahora.obtenerHora() < 10 ? "0" : "") << ahora.obtenerHora()
       << (ahora.obtenerMinuto() < 10 ? "0" : "") << ahora.obtenerMinuto()
       << (ahora.obtenerSegundo() < 10 ? "0" : "") << ahora.obtenerSegundo()
       << ".txt";
    return ss.str();
}

void GestorArchivo::restaurar(const char* nombreArchivo, ListaDobleCircular<Cuenta*>& cuentas, int& conteoAhorros, int& conteoCorrientes) {
    std::string nombreHash = prefijoHashCopiaSeguridad + std::string(nombreArchivo).substr(prefijoHashCopiaSeguridad.length());
    uint32_t hashAlmacenado = CifradoCRC32::leerHash(nombreHash);
    uint32_t hashCalculado = CifradoCRC32::calcularCRC32Archivo(nombreArchivo);
    if (hashAlmacenado != 0 && hashCalculado != hashAlmacenado) {
        std::cout << "Advertencia: El archivo " << nombreArchivo << " ha sido modificado manualmente. Actualizando hash.\n";
        CifradoCRC32::guardarHash(nombreHash, hashCalculado);
    }
    std::ifstream archivoCopia(nombreArchivo);
    if (!archivoCopia) {
        std::cerr << "Error al abrir archivo de copia " << nombreArchivo << ".\n";
        return;
    }
    std::ofstream archivoOriginal(archivoCuentas);
    if (!archivoOriginal) {
        std::cerr << "Error al abrir " << archivoCuentas << " para restaurar.\n";
        archivoCopia.close();
        return;
    }
    archivoOriginal << archivoCopia.rdbuf();
    archivoCopia.close();
    archivoOriginal.close();
    cuentas.recorrer([](Cuenta* cta) { delete cta; });
    cuentas = ListaDobleCircular<Cuenta*>();
    conteoAhorros = 0;
    conteoCorrientes = 0;
    cargarDesdeArchivo(cuentas, conteoAhorros, conteoCorrientes);
    uint32_t hash = CifradoCRC32::calcularCRC32Archivo(archivoCuentas);
    CifradoCRC32::guardarHash(hashCuentasTexto, hash);
    std::cout << "Restauracion completada desde " << nombreArchivo << ".\n";
}

void GestorArchivo::cifrarArchivo(const char* archivo) {
    std::ifstream entrada(archivo, std::ios::binary | std::ios::ate);
    if (!entrada) {
        std::cerr << "Error al abrir archivo " << archivo << std::endl;
        return;
    }
    std::streamsize tamano = entrada.tellg();
    entrada.seekg(0, std::ios::beg);
    char* buffer = new char[tamano];
    entrada.read(buffer, tamano);
    entrada.close();
    for (std::streamsize i = 0; i < tamano; i++) {
        buffer[i] = buffer[i] ^ 0x5A;
    }
    std::ofstream salida(archivo, std::ios::binary);
    if (!salida) {
        std::cerr << "Error al abrir archivo " << archivo << std::endl;
        delete[] buffer;
        return;
    }
    salida.write(buffer, tamano);
    salida.close();
    delete[] buffer;
    std::cout << "Archivo " << archivo << " cifrado exitosamente.\n";
}

void GestorArchivo::descifrarArchivo(const char* archivo) {
    std::ifstream entrada(archivo, std::ios::binary | std::ios::ate);
    if (!entrada) {
        std::cerr << "Error al abrir archivo " << archivo << std::endl;
        return;
    }
    std::streamsize tamano = entrada.tellg();
    entrada.seekg(0, std::ios::beg);
    char* buffer = new char[tamano];
    entrada.read(buffer, tamano);
    entrada.close();
    for (std::streamsize i = 0; i < tamano; i++) {
        buffer[i] = buffer[i] ^ 0x5A;
    }
    std::ofstream salida(archivo, std::ios::binary);
    if (!salida) {
        std::cerr << "Error al abrir archivo " << archivo << std::endl;
        delete[] buffer;
        return;
    }
    salida.write(buffer, tamano);
    salida.close();
    delete[] buffer;
    std::cout << "Archivo " << archivo << " descifrado exitosamente.\n";
}

void GestorArchivo::verificarIntegridadArchivo() {
    std::ifstream archivo(archivoCuentas);
    if (!archivo) {
        std::cerr << "Error: El archivo " << archivoCuentas << " no existe o ha sido eliminado.\n";
        return;
    }
    archivo.close();
    struct stat fileInfo;
    std::time_t modificacionActual = 0;
    if (stat(archivoCuentas.c_str(), &fileInfo) == 0) {
        modificacionActual = fileInfo.st_mtime;
    } else {
        std::cerr << "Error: No se pudieron obtener los metadatos del archivo " << archivoCuentas << ".\n";
        return;
    }
    bool modificadoManualmente = (modificacionActual != ultimaModificacion);
    uint32_t hashAlmacenado = CifradoCRC32::leerHash(hashCuentasTexto);
    uint32_t hashCalculado = CifradoCRC32::calcularCRC32Archivo(archivoCuentas);
    std::cout << "Verificacion de integridad para " << archivoCuentas << ":\n";
    std::cout << "Hash almacenado: " << hashAlmacenado << "\n";
    std::cout << "Hash calculado: " << hashCalculado << "\n";
    if (hashAlmacenado == 0) {
        std::cout << "Advertencia: No se encontro un hash almacenado en " << hashCuentasTexto << ".\n";
    } else if (hashAlmacenado != hashCalculado) {
        std::cout << "Error: El archivo " << archivoCuentas << " ha sido modificado manualmente (hash no coincide).\n";
        CifradoCRC32::guardarHash(hashCuentasTexto, hashCalculado);
        std::cout << "Hash actualizado con el valor calculado.\n";
    } else {
        std::cout << "El hash coincide. El contenido del archivo no ha sido modificado.\n";
    }
    if (modificadoManualmente) {
        std::cout << "Advertencia: La fecha de ultima modificacion del archivo ha cambiado desde la ultima operacion.\n";
        std::cout << "Ultima modificacion conocida: " << (ultimaModificacion == 0 ? "No registrada" : std::ctime(&ultimaModificacion));
        std::cout << "Modificacion actual: " << std::ctime(&modificacionActual);
        std::cout << "El archivo pudo haber sido abierto o manipulado directamente.\n";
        ultimaModificacion = modificacionActual;
    } else {
        std::cout << "La fecha de ultima modificacion no ha cambiado desde la ultima operacion.\n";
    }
}

void GestorArchivo::verificarIntegridadTexto(const std::string& nombreArchivo, const std::string& nombreHash) {
    uint32_t hashAlmacenado = CifradoCRC32::leerHash(nombreHash);
    uint32_t hashCalculado = CifradoCRC32::calcularCRC32Archivo(nombreArchivo);
    if (hashAlmacenado != 0 && hashCalculado != hashAlmacenado) {
        std::cerr << "Error: Integridad de " << nombreArchivo << " comprometida. Actualizando hash.\n";
        CifradoCRC32::guardarHash(nombreHash, hashCalculado);
    }
}
