#include <iostream>
#include <string>
#include "CentroDespacho.h"

int main() {
    CentroDespacho centro;
    int opcion = 0;

    centro.loadEquipment("equipos911.txt");
    centro.loadCSV("Emergencia.csv");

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

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada invalida. Ingresa un numero del 1 al 5.\n";
            continue;
        }

        switch (opcion) {
            case 1:
                centro.despacharEmergencia();
                break;

            case 2:
                centro.registrarEmergencia();
                break;

            case 3: {
                std::string tipo;
                std::cout << "Ingresa el tipo de emergencia: ";
                std::getline(std::cin >> std::ws, tipo);
                centro.consultarEquipo(tipo);
                break;
            }

            case 4: {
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
                    centro.mostrarReporteOrdenado(criterio);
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
