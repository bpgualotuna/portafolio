#include "Menu.h"
#include "ArbolAVLSucursales.h"
#include "SucursalBancaria.h"
#include "Validaciones.h"
#include "OrdenadorCuentas.h"
#include "BusquedaBinaria.h"
#include "Banco.h"
#include "FechaHora.h"
#include "GestorSucursales.h"
#include "GestorArchivo.h"
#include "GestorBusqueda.h"
#include "GestorNegocio.h"
#include <iostream>
#include <conio.h>
#include <string>
#include "ArbolAVL.h"
#include <SFML/Graphics.hpp>
// #include "GeneradorPDF.h"  // Comentado temporalmente por falta de libhpdf
#include "GeneradorQR.h"
#include <windows.h>
#include "MarquesinaBanner.h"
#include <vector>
#include <functional>
#include <cstdio>
#include <ctime>
#include <cstring>
#include <algorithm>

// Forward declarations
void menuAVLPorEdades();

/**
 * @brief Constructor que inicializa el menú con el árbol de sucursales
 * @param arbol Referencia al árbol de sucursales
 */
Menu::Menu(ArbolAVLSucursales& arbol) 
    : arbolSucursales(arbol), sucursalActual(nullptr) {
    horaActual.actualizarHoraActual();
    
    // Initialize specialized managers
    menuUI = new MenuUI();
    gestorCitas = new GestorCitas(arbolSucursales);
    
    seleccionarSucursal();
}

/**
 * @brief Destructor que libera recursos
 */
Menu::~Menu() {
    delete menuUI;
    delete gestorCitas;
    delete operacionesBancarias;
    delete gestorCuentas;
}

void Menu::seleccionarSucursal() {
    int opcion = menuUI->mostrarMenuSeleccionSucursal();
    procesarSeleccionSucursal(opcion);
}

void Menu::procesarSeleccionSucursal(int opcion) {
    switch (opcion) {
        case 0: // Sucursal Central
            confirmarSeleccionSucursal("001", "Sucursal Central");
            break;
        case 1: // Sucursal Norte
            confirmarSeleccionSucursal("002", "Sucursal Norte");
            break;
        case 2: // Sucursal Sur
            confirmarSeleccionSucursal("003", "Sucursal Sur");
            break;
        case 3: // Agendar Cita (Asignacion Automatica)
            gestorCitas->agendarCitaConAsignacionAutomatica();
            break;
        case 4: // Mostrar Citas (Todas las Sucursales)
            gestorCitas->mostrarCitasTodasSucursales();
            break;
        case 5: // Salir
            salirDelSistema();
            break;
    }
}

void Menu::confirmarSeleccionSucursal(const std::string& codigoSucursal, const std::string& nombreSucursal) {
    sucursalActual = arbolSucursales.buscar(codigoSucursal.c_str());
    if (sucursalActual) {
        sucursalActual->obtenerBanco()->establecerSucursalActual(codigoSucursal.c_str());
        
        // Initialize specialized managers for this branch
        operacionesBancarias = new OperacionesBancarias(sucursalActual->obtenerBanco());
        gestorCuentas = new GestorCuentas(sucursalActual->obtenerBanco());
        
        std::cout << "Sucursal seleccionada: " << nombreSucursal << "\n";
        std::cout << "Presione cualquier tecla para continuar...";
        _getch();
        mostrar(); // Llamar al menú principal después de seleccionar sucursal
        return;
    }
}

void Menu::salirDelSistema() {
    std::cout << "Saliendo del sistema...\n";
    exit(0);
}



void Menu::mostrar() {
    if (!sucursalActual) {
        std::cerr << "No se ha seleccionado ninguna sucursal. Saliendo...\n";
        return;
    }

    while (true) {
        char* horaStr = horaActual.aCadena();
        char* nombreSucursal = sucursalActual->obtenerNombre();
        std::string sucursal = nombreSucursal;
        std::string hora = horaStr;
        delete[] horaStr;
        delete[] nombreSucursal;

        int opcion = menuUI->mostrarMenuPrincipal(sucursal, hora);
        procesarOpcionMenuPrincipal(opcion);
    }
}

void Menu::procesarOpcionMenuPrincipal(int opcion) {
    if (opcion >= 0 && opcion <= 4) {
        procesarOperacionesBancarias(opcion);
    } else if (opcion >= 5 && opcion <= 18) {
        procesarOperacionesAvanzadas(opcion);
    } else if (opcion >= 19 && opcion <= 21) {
        procesarOperacionesCitas(opcion);
    } else if (opcion == 22) {
        return; // Salir
    }
    
    std::cout << "Presione cualquier tecla para continuar...";
    _getch();
}

void Menu::procesarOperacionesBancarias(int opcion) {
    switch (opcion) {
        case 0: // Agregar Cuenta de Ahorro
            gestorCuentas->agregarCuentaAhorro();
            break;
        case 1: // Agregar Cuenta Corriente
            gestorCuentas->agregarCuentaCorriente();
                break;
        case 2: // Depositar
            {
                std::string id = ingresar_cedula("Ingrese ID: ");
                double monto = ingresar_float("Ingrese monto a depositar: ");
                operacionesBancarias->depositar(id.c_str(), monto);
            }
            break;
        case 3: // Retirar
            {
                std::string id = ingresar_cedula("Ingrese ID: ");
                double monto = ingresar_float("Ingrese monto a retirar: ");
                operacionesBancarias->retirar(id.c_str(), monto);
            }
                break;
        case 4: // Consultar Saldo
            {
                std::string id = ingresar_cedula("Ingrese ID: ");
                operacionesBancarias->consultarSaldo(id.c_str());
            }
                break;
            }
}

void Menu::procesarOperacionesAvanzadas(int opcion) {
    Banco* banco = sucursalActual->obtenerBanco();
    GestorBusqueda* gestorBusqueda = banco->obtenerGestorBusqueda();
    GestorArchivo* gestorArchivo = banco->obtenerGestorArchivo();
    
    switch (opcion) {
        case 5: // Buscar por Rango de Fechas
            {
                FechaHora inicio = ingresar_fecha_validada("Ingrese Fecha de Inicio (DD MM AAAA HH MM SS):\n");
                FechaHora fin = ingresar_fecha_validada("Ingrese Fecha de Fin (DD MM AAAA HH MM SS):\n");
                gestorBusqueda->buscarPorRangoFechas(banco->obtenerCuentas(), inicio, fin);
            }
            break;
        case 6: // Busqueda Personalizada
            {
                std::string consulta;
                std::cout << "Ingrese Consulta: ";
                std::cin.ignore();
                std::getline(std::cin, consulta);
                gestorBusqueda->buscarPersonalizado(banco->obtenerCuentas(), consulta.c_str());
            }
            break;
        case 7: // Buscar por Rango de Saldo
            {
                double monto = ingresar_float("Ingrese Saldo Minimo: ");
                double max = ingresar_float("Ingrese Saldo Maximo: ");
                gestorBusqueda->buscarPorRangoSaldo(banco->obtenerCuentas(), monto, max);
            }
            break;
        case 8: // Ordenar Cuentas
            {
                OrdenadorCuentas ordenador(*banco);
                ordenador.mostrarMenuOrdenamiento();
            }
            break;
        case 9: // Busqueda Binaria
            {
                BusquedaBinaria busqueda(*banco);
                busqueda.mostrarMenu();
            }
            break;
        case 10: // Hacer Copia de Seguridad
                gestorArchivo->hacerCopiaSeguridadAutomatica();
                break;
        case 11: // Restaurar Copia de Seguridad
            {
                std::string archivoCopia = ingresar_nombre_archivo("Ingrese Nombre de Archivo de Copia (.txt): ");
                int conteoAhorros = banco->obtenerConteoAhorros();
                int conteoCorrientes = banco->obtenerConteoCorrientes();
                gestorArchivo->restaurar(archivoCopia.c_str(), banco->obtenerCuentas(), conteoAhorros, conteoCorrientes);
            }
            break;
        case 12: // Cifrar Archivo Binario
            {
                std::string archivoCopia = ingresar_nombre_archivo("Ingrese Nombre de Archivo a Cifrar (.txt): ");
                gestorArchivo->cifrarArchivo(archivoCopia.c_str());
            }
            break;
        case 13: // Descifrar Archivo Binario
            {
                std::string archivoCopia = ingresar_nombre_archivo("Ingrese Nombre de Archivo a Descifrar (.txt): ");
                gestorArchivo->descifrarArchivo(archivoCopia.c_str());
            }
            break;
        case 14: // Verificar Integridad del Archivo
                gestorArchivo->verificarIntegridadArchivo();
                break;
        case 15: // Busqueda Hash
                gestorBusqueda->busquedaHash(banco->obtenerCuentas());
                break;
        case 16: // Visualizacion de arbol AVL
                menuAVLPorEdades();
                break;
        case 17: // Convertir archivo a PDF
                std::cout << "Funcionalidad de PDF temporalmente deshabilitada por falta de librería libhpdf." << std::endl;
                std::cout << "Para habilitar esta funcionalidad, instale libhpdf y recompile." << std::endl;
                break;
        case 18: // Generar codigo QR
            {
                std::string idCuenta = ingresar_cedula("Ingrese ID de la cuenta para generar QR: ");
                ListaDobleCircular<Cuenta*> cuentasEncontradas = gestorBusqueda->buscarCuentasPorId(banco->obtenerCuentas(), idCuenta.c_str());
                if (cuentasEncontradas.obtenerTamano() == 0) {
                    std::cout << "No se encontraron cuentas con ese ID.\n";
                    break;
                }
                if (cuentasEncontradas.obtenerTamano() == 1) {
                    Cuenta* cuentaSeleccionada = nullptr;
                    cuentasEncontradas.recorrer([&cuentaSeleccionada](const Cuenta* cta) {
                        cuentaSeleccionada = const_cast<Cuenta*>(cta);
                    });
                    char* idCuentaStr = cuentaSeleccionada->obtenerIdCuenta();
                    std::string nombreArchivo = std::string("qr_") + idCuentaStr + ".png";
                    delete[] idCuentaStr;
                    bool exito = GeneradorQR::generarQR(idCuenta, nombreArchivo);
                    if (exito) {
                        std::cout << "Codigo QR generado exitosamente: " << nombreArchivo << std::endl;
                    } else {
                        std::cout << "Error al generar el codigo QR." << std::endl;
                    }
                } else {
                    // Multiples cuentas encontradas, mostrar menu de seleccion
                    int cursorCuenta = 0;
                    int totalCuentas = cuentasEncontradas.obtenerTamano();
                while (true) {
                    system("cls");
                        std::cout << "Seleccione la cuenta para generar QR:\n\n";
                        int indice = 0;
                        cuentasEncontradas.recorrer([&indice, &cursorCuenta](const Cuenta* cta) {
                        char* idCuenta = cta->obtenerIdCuenta();
                        char* tipo = cta->obtenerTipo();
                            std::cout << (indice == cursorCuenta ? "> " : "  ");
                            std::cout << "Cuenta: " << idCuenta << " (" << tipo << ")\n";
                        delete[] idCuenta;
                        delete[] tipo;
                            indice++;
                        });
                        std::cout << "\nUse flechas para navegar, Enter para seleccionar.\n";
                        int teclaCuenta = _getch();
                        if (teclaCuenta == 224) {
                            teclaCuenta = _getch();
                            if (teclaCuenta == 72 && cursorCuenta > 0) cursorCuenta--;
                            if (teclaCuenta == 80 && cursorCuenta < totalCuentas - 1) cursorCuenta++;
                        } else if (teclaCuenta == 13) {
                            Cuenta* cuentaSeleccionada = nullptr;
                            int indiceActual = 0;
                            cuentasEncontradas.recorrer([&cuentaSeleccionada, &indiceActual, &cursorCuenta](const Cuenta* cta) {
                                if (indiceActual == cursorCuenta) {
                                    cuentaSeleccionada = const_cast<Cuenta*>(cta);
                                }
                                indiceActual++;
                            });
                            if (cuentaSeleccionada) {
                                char* idCuentaStr = cuentaSeleccionada->obtenerIdCuenta();
                                std::string nombreArchivo = std::string("qr_") + idCuentaStr + ".png";
                                delete[] idCuentaStr;
                                bool exito = GeneradorQR::generarQR(idCuenta, nombreArchivo);
                                if (exito) {
                                    std::cout << "Codigo QR generado exitosamente: " << nombreArchivo << std::endl;
                                } else {
                                    std::cout << "Error al generar el codigo QR." << std::endl;
                                }
                            }
                        break;
                        }
                    }
                }
            }
            break;
    }
}

void Menu::procesarOperacionesCitas(int opcion) {
    switch (opcion) {
        case 19: // Cambiar Fecha del Sistema
            {
                FechaHora nuevaFecha = ingresar_fecha_validada("Ingrese Nueva Fecha y Hora (DD MM AAAA HH MM SS):\n");
                horaActual = nuevaFecha.obtenerCopia();
                std::cout << "Hora actual del programa actualizada a: ";
                char* horaStr = nuevaFecha.aCadena();
                std::cout << horaStr << "\n";
                delete[] horaStr;
            }
            break;
        case 20: // Agendar Cita (Sucursal Actual)
            gestorCitas->agendarCita(sucursalActual);
                break;
        case 21: // Mostrar Citas
            gestorCitas->mostrarCitas(sucursalActual);
                break;
    }
}

// Visualizacion grafica del arbol AVL de edades usando SFML
void dibujarNodo(sf::RenderWindow& window, int /*edad*/, float x, float y, float offsetX, int nivel, ArbolAVL* arbol, NodoAVLEdad* nodo) {
    if (!nodo) return;
    // Dibuja conexiones en blanco
    if (nodo->izquierda) {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, y), sf::Color::White),
            sf::Vertex(sf::Vector2f(x - offsetX, y + 80), sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);
    }
    if (nodo->derecha) {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, y), sf::Color::White),
            sf::Vertex(sf::Vector2f(x + offsetX, y + 80), sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);
    }
    // Dibuja el nodo (circulo)
    sf::CircleShape circle(25);
    circle.setFillColor(sf::Color(200, 200, 255));
    circle.setOutlineColor(sf::Color::Black);
    circle.setOutlineThickness(2);
    circle.setPosition(x - 25, y - 25);
    window.draw(circle);
    // Dibuja la edad
    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    sf::Text text;
    text.setFont(font);
    text.setString(std::to_string((int)nodo->dato));
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::Black);
    text.setPosition(x - 10, y - 18);
    window.draw(text);
    // Recursivo para hijos
    if (nodo->izquierda)
        dibujarNodo(window, nodo->izquierda->dato, x - offsetX, y + 80, offsetX / 1.7f, nivel + 1, arbol, nodo->izquierda);
    if (nodo->derecha)
        dibujarNodo(window, nodo->derecha->dato, x + offsetX, y + 80, offsetX / 1.7f, nivel + 1, arbol, nodo->derecha);
}

void mostrarArbolAVLPorEdadesGrafico(ArbolAVL& arbol) {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Arbol AVL de Edades");
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        window.clear(sf::Color::Black); // Fondo negro
        NodoAVLEdad* raiz = arbol.obtenerRaiz();
        if (raiz)
            dibujarNodo(window, raiz->dato, 450, 60, 200, 0, &arbol, raiz);
        window.display();
    }
}

void menuAVLPorEdades() {
    ArbolAVL arbolEdades;
    arbolEdades.poblarDesdeArchivoEdades("cuentas_01_000.txt");
    const char* opciones[] = {"Ver arbol por consola", "Ver arbol en ventana grafica (SFML)", "Regresar"};
    int conteoOpciones = 3;
    int cursor = 0;
    while (true) {
        system("cls");
        printf("\n=== MENU AVL POR EDADES ===\n");
        for (int i = 0; i < conteoOpciones; i++) {
            printf("%s %s\n", (i == cursor ? ">" : " "), opciones[i]);
        }
        printf("\nUse flechas para navegar, Enter para seleccionar.\n");
        int tecla = _getch();
        if (tecla == 224) {
            tecla = _getch();
            if (tecla == 72 && cursor > 0) cursor--;
            if (tecla == 80 && cursor < conteoOpciones - 1) cursor++;
        } else if (tecla == 13) {
            if (cursor == 0) {
                system("cls");
                arbolEdades.mostrarArbol();
                printf("Presione cualquier tecla para continuar...");
                _getch();
            } else if (cursor == 1) {
                mostrarArbolAVLPorEdadesGrafico(arbolEdades);
            } else if (cursor == 2) {
                break;
            }
        }
    }
}