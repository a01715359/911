/*
 * Proyecto
 * Rashell Aleck Jiménez Almánzar
 * A01715359
 * 20/09/2026
 */

/*
 * Programa principal (main.cpp)
 * Interfaz de consola para el Sistema de Despacho 911.
 * Carga los archivos iniciales, muestra el menú interactivo y
 * comunica las acciones del usuario con la clase CentroDespacho.
 */

#include <iostream>
#include <string>
#include "CentroDespacho.h"

/**
 * Pide por consola los datos de una nueva emergencia y la registra.
 *
 * Verifica primero que haya espacio disponible, valida que el ID no
 * esté repetido y envía los datos capturados a CentroDespacho.
 *
 * @param centro Referencia al centro de despacho activo.
 * @return
 */
void capturarEmergencia(CentroDespacho& centro) {
    // Revisa si el heap ya alcanzó su capacidad máxima
    if (centro.estaLleno()) {
        std::cout << "\nError: El sistema alcanzo su capacidad "
                  << "maxima de emergencias.\n";
        return;
    }

    std::string id, tipo;
    int prioridad, espera;
    float distancia;

    std::cout << "\n=== REGISTRAR NUEVA EMERGENCIA ===\n";
    std::cout << "Recuerda que al momento de registrar una "
              << "emergencia nueva, si en el sistema ya hay emergencias "
              << "de ese tipo debes escribir el tipo de emergencia tal "
              << "cual esta registrada para asignar el equipo correcto\n"
              << "(Si, asi es, tambien debes respetar "
              << "mayusculas y espacios) :D\n"
              << "De lo contrario se registrara como un nuevo tipo de "
              << "emergencia y se asignara como equipo el estandar medico\n";

    // Pide el ID y repite mientras ya exista en el sistema
    std::cout << "\nID de emergencia (ej. E026): ";
    std::getline(std::cin >> std::ws, id);

    while (centro.existeId(id)) {
        std::cout << "Error: El ID '" << id << "' ya esta registrado. "
                  << "Ingresa otro ID: ";
        std::getline(std::cin >> std::ws, id);
    }

    // Captura el resto de los datos de la emergencia
    std::cout << "Tipo de emergencia: ";
    std::getline(std::cin >> std::ws, tipo);

    std::cout << "Prioridad (1-5): ";
    std::cin >> prioridad;

    std::cout << "Tiempo de espera inicial (min): ";
    std::cin >> espera;

    std::cout << "Distancia (km): ";
    std::cin >> distancia;

    // Registra la emergencia y muestra el mensaje de resultado
    std::cout << centro.registrarEmergencia(id, tipo, prioridad,
        espera, distancia);
}

/**
 * Punto de entrada del programa.
 *
 * Inicializa el centro de despacho, carga el catálogo de equipos y el
 * archivo CSV de emergencias, y ejecuta el menú principal hasta que
 * el usuario elija salir.
 *
 * @param
 * @return 0 cuando el programa termina correctamente.
 */
int main() {
    CentroDespacho centro;
    int opcion = 0;

    // Carga los datos iniciales desde los archivos
    std::cout << centro.loadEquipment("equipos911.txt");
    std::cout << centro.loadCSV("Emergencia.csv");

    // Ciclo principal del menú interactivo
    while (opcion != 5) {
        std::cout << "\n====================================\n";
        std::cout << "       SISTEMA DE DESPACHO 911\n";
        std::cout << "====================================\n";
        std::cout << "1. Despachar emergencia mas urgente\n";
        std::cout << "2. Registrar nueva emergencia\n";
        std::cout << "3. Consultar equipo por tipo\n";
        std::cout << "4. Mostrar reporte ordenado\n";
        std::cout << "5. Salir\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;

        // Limpia cin si el usuario ingresó texto en lugar de número
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada invalida. Ingresa un numero del 1 al 5.\n";
            continue;
        }

        switch (opcion) {
            case 1:
                // Atiende y elimina la emergencia más urgente del heap
                std::cout << centro.despacharEmergencia();
                break;

            case 2:
                // Captura y guarda una nueva emergencia
                capturarEmergencia(centro);
                break;

            case 3: {
                // Busca el equipo asignado a un tipo de emergencia
                std::string tipo;
                std::cout << "Ingresa el tipo de emergencia: ";
                std::getline(std::cin >> std::ws, tipo);
                std::cout << centro.consultarEquipo(tipo);
                break;
            }

            case 4: {
                // Pide el criterio y muestra el reporte con MergeSort
                int criterio;
                std::cout << "\nOrdenar reporte por:\n";
                std::cout << "1. Tiempo de espera (mayor a menor)\n";
                std::cout << "2. Distancia (mas cercana primero)\n";
                std::cout << "Elige un criterio: ";
                std::cin >> criterio;

                if (std::cin.fail() || (criterio != 1 && criterio != 2)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "Criterio invalido. Elige 1 o 2.\n";
                } else {
                    std::cout << centro.mostrarReporteOrdenado(criterio);
                }
                break;
            }

            case 5:
                std::cout << "Saliendo del sistema y liberando memoria...\n";
                break;

            default:
                std::cout << "Opcion invalida. Intente de nuevo.\n";
        }
    }

    return 0;
}
