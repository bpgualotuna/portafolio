#include "OperacionesBancarias.h"
#include "GestorBusqueda.h"
#include "Validaciones.h"
#include <iostream>
#include <conio.h>
#include <cmath>

OperacionesBancarias::OperacionesBancarias(Banco* banco) : banco(banco) {
}

OperacionesBancarias::~OperacionesBancarias() {
}

double OperacionesBancarias::normalizarMonto(double monto) {
    return round(monto * 100) / 100;
}

void OperacionesBancarias::validarMontoDeposito(double monto) {
    if (monto <= 0) {
        throw "El monto a depositar debe ser mayor a 0";
    }
}

void OperacionesBancarias::procesarDepositoCuentaUnica(const ListaDobleCircular<Cuenta*>& cuentas, double monto) {
    Cuenta* cuenta = obtenerPrimeraCuenta(cuentas);
    if (cuenta) {
        realizarDeposito(cuenta, monto);
    }
}

void OperacionesBancarias::realizarDeposito(Cuenta* cuenta, double monto) {
    cuenta->depositar(monto);
    mostrarConfirmacionDeposito(cuenta, monto);
}

void OperacionesBancarias::mostrarConfirmacionDeposito(Cuenta* cuenta, double monto) {
    char* idCuenta = cuenta->obtenerIdCuenta();
    char* tipo = cuenta->obtenerTipo();
    std::cout << "Deposito de $" << monto << " realizado exitosamente en cuenta " << idCuenta << " (" << tipo << ")\n";
    delete[] idCuenta;
    delete[] tipo;
}

void OperacionesBancarias::procesarDepositoMultiplesCuentas(const ListaDobleCircular<Cuenta*>& cuentas, double monto, const char* idUsuario) {
    int cursor = 0;
    int totalCuentas = cuentas.obtenerTamano();
    
    while (true) {
        system("cls");
        mostrarMenuSeleccionCuentas(cuentas, idUsuario, cursor);
        
        int tecla = _getch();
        if (procesarTeclaNavegacion(tecla, cursor, totalCuentas)) {
            Cuenta* cuentaSeleccionada = seleccionarCuentaPorIndice(cuentas, cursor);
            if (cuentaSeleccionada) {
                realizarDeposito(cuentaSeleccionada, monto);
            }
            break;
        }
    }
}

void OperacionesBancarias::validarMontoRetiro(double monto) {
    if (monto <= 0) {
        throw "El monto a retirar debe ser mayor a 0";
    }
}

void OperacionesBancarias::procesarRetiroCuentaUnica(const ListaDobleCircular<Cuenta*>& cuentas, double monto) {
    Cuenta* cuenta = obtenerPrimeraCuenta(cuentas);
    if (cuenta) {
        realizarRetiro(cuenta, monto);
    }
}

void OperacionesBancarias::realizarRetiro(Cuenta* cuenta, double monto) {
    cuenta->retirar(monto);
    mostrarConfirmacionRetiro(cuenta, monto);
}

void OperacionesBancarias::mostrarConfirmacionRetiro(Cuenta* cuenta, double monto) {
    char* idCuenta = cuenta->obtenerIdCuenta();
    char* tipo = cuenta->obtenerTipo();
    std::cout << "Retiro de $" << monto << " realizado exitosamente de cuenta " << idCuenta << " (" << tipo << ")\n";
    delete[] idCuenta;
    delete[] tipo;
}

void OperacionesBancarias::procesarRetiroMultiplesCuentas(const ListaDobleCircular<Cuenta*>& cuentas, double monto, const char* idUsuario) {
    int cursor = 0;
    int totalCuentas = cuentas.obtenerTamano();
    
    while (true) {
        system("cls");
        mostrarMenuSeleccionCuentas(cuentas, idUsuario, cursor);
        
        int tecla = _getch();
        if (procesarTeclaNavegacion(tecla, cursor, totalCuentas)) {
            Cuenta* cuentaSeleccionada = seleccionarCuentaPorIndice(cuentas, cursor);
            if (cuentaSeleccionada) {
                realizarRetiro(cuentaSeleccionada, monto);
            }
            break;
        }
    }
}

void OperacionesBancarias::validarCuentaEncontrada(const ListaDobleCircular<Cuenta*>& cuentas) {
    if (cuentas.obtenerTamano() == 0) {
        throw "No se encontraron cuentas con ese ID";
    }
}

ListaDobleCircular<Cuenta*> OperacionesBancarias::copiarCuentas(const ListaDobleCircular<Cuenta*>& cuentas) {
    ListaDobleCircular<Cuenta*> copia;
    cuentas.recorrer([&copia](const Cuenta* cta) {
        copia.insertar(const_cast<Cuenta*>(cta));
    });
    return copia;
}

void OperacionesBancarias::mostrarMenuSeleccionCuentas(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario, int cursor) {
    std::cout << "Seleccione la cuenta para " << idUsuario << ":\n\n";
    int indice = 0;
    cuentas.recorrer([this, &indice, &cursor](const Cuenta* cta) {
        this->mostrarInformacionCuenta(cta, indice, cursor);
        indice++;
    });
    std::cout << "\nUse flechas para navegar, Enter para seleccionar.\n";
}

void OperacionesBancarias::mostrarInformacionCuenta(const Cuenta* cuenta, int indice, int cursor) {
    char* idCuenta = cuenta->obtenerIdCuenta();
    char* tipo = cuenta->obtenerTipo();
    std::cout << (indice == cursor ? "> " : "  ");
    std::cout << "Cuenta: " << idCuenta << " (" << tipo << ") - Saldo: $" << cuenta->obtenerSaldo() << "\n";
    delete[] idCuenta;
    delete[] tipo;
}

bool OperacionesBancarias::procesarTeclaNavegacion(int tecla, int& cursor, int totalCuentas) {
    if (tecla == 224) {
        tecla = _getch();
        if (tecla == 72 && cursor > 0) cursor--;
        if (tecla == 80 && cursor < totalCuentas - 1) cursor++;
        return false;
    } else if (tecla == 13) {
        return true;
    }
    return false;
}

Cuenta* OperacionesBancarias::seleccionarCuentaPorIndice(const ListaDobleCircular<Cuenta*>& cuentas, int indice) {
    Cuenta* cuentaSeleccionada = nullptr;
    int indiceActual = 0;
    cuentas.recorrer([&cuentaSeleccionada, &indiceActual, &indice](const Cuenta* cta) {
        if (indiceActual == indice) {
            cuentaSeleccionada = const_cast<Cuenta*>(cta);
        }
        indiceActual++;
    });
    return cuentaSeleccionada;
}

Cuenta* OperacionesBancarias::obtenerPrimeraCuenta(const ListaDobleCircular<Cuenta*>& cuentas) {
    Cuenta* primeraCuenta = nullptr;
    cuentas.recorrer([&primeraCuenta](const Cuenta* cta) {
        if (!primeraCuenta) {
            primeraCuenta = const_cast<Cuenta*>(cta);
        }
    });
    return primeraCuenta;
}

void OperacionesBancarias::depositar(const char* idUsuario, double monto) {
    try {
        validarMontoDeposito(monto);
        monto = normalizarMonto(monto);
        
        ListaDobleCircular<Cuenta*> cuentasEncontradas = banco->obtenerGestorBusqueda()->buscarCuentasPorId(banco->obtenerCuentas(), idUsuario);
        validarCuentaEncontrada(cuentasEncontradas);
        
        if (cuentasEncontradas.obtenerTamano() == 1) {
            procesarDepositoCuentaUnica(cuentasEncontradas, monto);
        } else {
            procesarDepositoMultiplesCuentas(cuentasEncontradas, monto, idUsuario);
        }
        
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
    }
}

void OperacionesBancarias::retirar(const char* idUsuario, double monto) {
    try {
        validarMontoRetiro(monto);
        monto = normalizarMonto(monto);
        
        ListaDobleCircular<Cuenta*> cuentasEncontradas = banco->obtenerGestorBusqueda()->buscarCuentasPorId(banco->obtenerCuentas(), idUsuario);
        validarCuentaEncontrada(cuentasEncontradas);
        
        if (cuentasEncontradas.obtenerTamano() == 1) {
            procesarRetiroCuentaUnica(cuentasEncontradas, monto);
        } else {
            procesarRetiroMultiplesCuentas(cuentasEncontradas, monto, idUsuario);
        }
        
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
    }
}

void OperacionesBancarias::consultarSaldo(const char* idUsuario) {
    try {
        ListaDobleCircular<Cuenta*> cuentasEncontradas = banco->obtenerGestorBusqueda()->buscarCuentasPorId(banco->obtenerCuentas(), idUsuario);
        validarCuentaEncontrada(cuentasEncontradas);
        
        std::cout << "Saldo(s) para ID " << idUsuario << ":\n";
        cuentasEncontradas.recorrer([](const Cuenta* cta) {
            char* idCuenta = cta->obtenerIdCuenta();
            char* tipo = cta->obtenerTipo();
            std::cout << "Cuenta " << idCuenta << " (" << tipo << "): $" << cta->obtenerSaldo() << "\n";
            delete[] idCuenta;
            delete[] tipo;
        });
        
    } catch (const char* e) {
        std::cerr << "Error: " << e << std::endl;
    }
}
