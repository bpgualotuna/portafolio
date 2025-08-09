#ifndef OPERACIONES_BANCARIAS_H
#define OPERACIONES_BANCARIAS_H

#include "Banco.h"
#include "Cuenta.h"
#include "ListaDobleCircular.h"
#include <string>

/**
 * @brief Clase para manejar operaciones bancarias específicas
 * 
 * Esta clase se encarga de las operaciones financieras como
 * depósitos, retiros y consultas de saldo.
 */
class OperacionesBancarias {
private:
    Banco* banco;

    // Account selection utilities
    void validarCuentaEncontrada(const ListaDobleCircular<Cuenta*>& cuentas);
    ListaDobleCircular<Cuenta*> copiarCuentas(const ListaDobleCircular<Cuenta*>& cuentas);
    void mostrarMenuSeleccionCuentas(const ListaDobleCircular<Cuenta*>& cuentas, const char* idUsuario, int cursor);
    void mostrarInformacionCuenta(const Cuenta* cuenta, int indice, int cursor);
    bool procesarTeclaNavegacion(int tecla, int& cursor, int totalCuentas);
    Cuenta* seleccionarCuentaPorIndice(const ListaDobleCircular<Cuenta*>& cuentas, int indice);
    Cuenta* obtenerPrimeraCuenta(const ListaDobleCircular<Cuenta*>& cuentas);
    
    // Deposit operations
    void validarMontoDeposito(double monto);
    void procesarDepositoCuentaUnica(const ListaDobleCircular<Cuenta*>& cuentas, double monto);
    void realizarDeposito(Cuenta* cuenta, double monto);
    void mostrarConfirmacionDeposito(Cuenta* cuenta, double monto);
    void procesarDepositoMultiplesCuentas(const ListaDobleCircular<Cuenta*>& cuentas, double monto, const char* idUsuario);
    
    // Withdrawal operations
    void validarMontoRetiro(double monto);
    void procesarRetiroCuentaUnica(const ListaDobleCircular<Cuenta*>& cuentas, double monto);
    void realizarRetiro(Cuenta* cuenta, double monto);
    void mostrarConfirmacionRetiro(Cuenta* cuenta, double monto);
    void procesarRetiroMultiplesCuentas(const ListaDobleCircular<Cuenta*>& cuentas, double monto, const char* idUsuario);

public:
    OperacionesBancarias(Banco* banco);
    ~OperacionesBancarias();
    
    // Main operations
    void depositar(const char* idUsuario, double monto);
    void retirar(const char* idUsuario, double monto);
    void consultarSaldo(const char* idUsuario);
    
    // Utility operations
    double normalizarMonto(double monto);
};

#endif
