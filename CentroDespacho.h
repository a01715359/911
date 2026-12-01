
/*
 * Proyecto
 * Rashell Aleck Jiménez Almánzar
 * A01715359
 * 28/11/2026
 */

/*
 * Clase CentroDespacho
 * Coordina la gestión integral de emergencias del sistema 911,
 * integrando un MaxHeap para atender por urgencia, una HashTable
 * para asignar equipos médicos y MergeSort para generar reportes
 * ordenados.
 */

#ifndef CENTRODESPACHO_H
#define CENTRODESPACHO_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>

#include "Emergencia.h"
#include "MergeSort911.h"
#include "MaxHeap911.h"
#include "HashTable911.h"

class CentroDespacho {
    private:
        MaxHeap911<Emergencia> emergenciesHeap;
        HashTable911<std::string, std::string> equipmentTable;
        std::string archiveCSV;

        void saveCSV() const;
        bool existeId(const std::string& id) const;

    public:
        CentroDespacho() : emergenciesHeap(100), equipmentTable(59, "") {}

        void loadEquipment(const std::string& archiveName);
        void loadCSV(const std::string& archiveName);
        void registrarEmergencia();
        void despacharEmergencia();
        void consultarEquipo(const std::string& tipo);
        void mostrarReporteOrdenado(int criterio) const;
};

// carga el archivo .txt que contiene los equipos por tipo de emergencia
void CentroDespacho::loadEquipment(const std::string& archiveName) {
    std::ifstream archive(archiveName);
    if (!archive.is_open()) {
        std::cout << "Error: No se pudo abrir el archivo " << archiveName << "\n";
        return;
    }

    std::string line;

    while (getline(archive, line)) {
            if (!line.empty()) {

            std::stringstream ss(line);
            std::string type, equipment;

            getline(ss, type, ';');
            getline(ss, equipment);

            equipmentTable.put(type, equipment);
            }
    }
    archive.close();
        std::cout << "-> Catalogo de equipos cargados exitosamente.\n";
}

// carga el archivo .csv que contiene las emergencias
void CentroDespacho::loadCSV(const std::string& archiveName) {
    archiveCSV = archiveName;
    std::ifstream archive(archiveName);
    if (!archive.is_open()) {
        std::cout << "Error: No se pudo abrir el archivo " << archiveName << "\n";
        return;
    }

    std::string line;
    getline(archive, line);

    while (getline(archive, line)) {
        if (!line.empty()) {

            std::stringstream ss(line);
            std::string id, type, priorityStr, waitTimeStr, distanceStr;

            getline(ss, id, ',');
            getline(ss, type, ',');
            getline(ss, priorityStr, ',');
            getline(ss, waitTimeStr, ',');
            getline(ss, distanceStr, ',');

            int priority = std::stoi(priorityStr);
            int waitTime = std::stoi(waitTimeStr);
            float distance = std::stof(distanceStr);

            Emergencia* nueva = new Emergencia(id, type, priority, waitTime, distance);
            if (!emergenciesHeap.full()) {
                emergenciesHeap.add(nueva->calculateUrgency(), nueva);
            } else {
                delete nueva;
            }

        } 
    }

    archive.close();
        std::cout << "-> Emergencias cargadas exitosamente.\n";
}

/* 
Complejidad: O(n)
revisa si ya hay una emergencia con ID asignado al 
al momento de crear otra emergencia */ 
bool CentroDespacho::existeId(const std::string& id) const {
    for (unsigned int i = 0; i < emergenciesHeap.getCount(); i++) {
        if (emergenciesHeap.getAt(i)->getId() == id) {
            return true;
        }
    }
    return false;
}

/* 
Complejidad: 
sirve para registrar una nueva emergencia
*/
void CentroDespacho::registrarEmergencia() {
    if (emergenciesHeap.full()) {
        std::cout << "\nError: El sistema alcanzo su capacidad maxima de emergencias.\n";
        return;
    }

    std::string id, type;
    int priority, waitTime;
    float distance;

    std::cout << "\n=== REGISTRAR NUEVA EMERGENCIA ===\n";
    std::cout << "Recuerda que al momento de registrar una emergencia nueva,";
    std::cout << " si en el sistema ya hay emergencias de ese tipo debes ";
    std::cout << "escribir el tipo de emergencia tal cual esta registrada ";
    std::cout << "para asignar el equipo correcto\n";
    std::cout << "(Si, asi es, tambien debes respetar mayusculas y espacios) :D\n";
    std::cout << "De lo contrario se registrara como un nuevo tipo de emergencia ";
    std::cout << "y se asignara como equipo el estandar medico\n";

    std::cout << "\nID de emergencia (ej. E026): ";
    std::getline(std::cin >> std::ws, id);

    while (existeId(id)) {
        std::cout << "Error: El ID '" << id << "' ya esta registrado. Ingresa otro ID: ";
        std::getline(std::cin >> std::ws, id);
    }

    std::cout << "Tipo de emergencia: ";
    std::getline(std::cin >> std::ws, type);
    std::cout << "Prioridad (1-5): ";
    std::cin >> priority;
    std::cout << "Tiempo de espera inicial (min): ";
    std::cin >> waitTime;
    std::cout << "Distancia (km): ";
    std::cin >> distance;

    Emergencia* nueva = new Emergencia(id, type, priority, waitTime, distance);
    emergenciesHeap.add(nueva->calculateUrgency(), nueva);

    std::string equipment = equipmentTable.contains(type)
                             ? equipmentTable.get(type)
                             : "Unidad medica estandar";

    std::cout << "-> Emergencia " << id << " registrada (Urgencia: "
              << nueva->calculateUrgency() << " | Equipo sugerido: " << equipment << ").\n";

    saveCSV();
}

/* despacha la emergencia (eliminandola del heap e imprimiendo la
la informacion de la emergencia que sera atendida) */
void CentroDespacho::despacharEmergencia() {
    if (emergenciesHeap.empty()) {
        std::cout << "\nNo hay emergencias pendientes por despachar.\n";
        return;
    }

    Emergencia* atendida = emergenciesHeap.remove();
    std::string equipment = equipmentTable.contains(atendida->getType())
                             ? equipmentTable.get(atendida->getType())
                             : "Unidad medica estandar";

    std::cout << "\n=== DESPACHANDO EMERGENCIA MAS URGENTE ===\n";
    std::cout << "ID:        " << atendida->getId() << "\n";
    std::cout << "Tipo:      " << atendida->getType() << "\n";
    std::cout << "Urgencia:  " << atendida->calculateUrgency()
              << " (Prioridad " << atendida->getPriority()
              << ", Espera " << atendida->getWaitTime() << " min)\n";
    std::cout << "Distancia: " << std::fixed << std::setprecision(1)
              << atendida->getDistance() << " km\n";
    std::cout << "Equipo:    " << equipment << "\n";

    delete atendida;
    saveCSV();
}

void CentroDespacho::consultarEquipo(const std::string& tipo) {
    if (equipmentTable.contains(tipo)) {
        std::cout << "Equipo asignado para [" << tipo << "]: "
                  << equipmentTable.get(tipo) << "\n";
    } else {
        std::cout << "No se encontro un equipo especifico para: " << tipo << "\n";
        std::cout << "Recuerda escribir la emergencia tal cual esta registrada\n";
        std::cout << "Si, asi es, tambien respeta las mayusculas y espacios :D\n";
    }
}

void CentroDespacho::mostrarReporteOrdenado(int criterio) const {
    if (emergenciesHeap.empty()) {
        std::cout << "\nNo hay emergencias pendientes para mostrar.\n";
        return;
    }

    std::vector<Emergencia> listaTemporal;
    for (unsigned int i = 0; i < emergenciesHeap.getCount(); i++) {
        listaTemporal.push_back(*emergenciesHeap.getAt(i));
    }

    MergeSort911 sorter;
    sorter.ordenarReporte(listaTemporal, criterio);

    std::cout << "\n=== REPORTE DE EMERGENCIAS ACTIVAS ===\n";
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Tipo"
              << std::setw(11) << "Urgencia"
              << std::setw(11) << "Prioridad"
              << std::setw(12) << "Espera"
              << std::setw(10) << "Distancia" << "\n";
    std::cout << std::string(76, '-') << "\n";

    for (size_t i = 0; i < listaTemporal.size(); i++) {
        std::cout << std::left
                  << std::setw(8)  << listaTemporal[i].getId()
                  << std::setw(24) << listaTemporal[i].getType()
                  << std::setw(11) << listaTemporal[i].calculateUrgency()
                  << std::setw(11) << listaTemporal[i].getPriority()
                  << std::setw(12) << (std::to_string(listaTemporal[i].getWaitTime()) + " min")
                  << std::fixed << std::setprecision(1)
                  << listaTemporal[i].getDistance() << " km\n";
    }
}

void CentroDespacho::saveCSV() const {
    if (archiveCSV.empty()) {
        return;
    }

    std::ofstream archive(archiveCSV);
    if (!archive.is_open()) {
        std::cout << "Error: No se pudo actualizar el archivo " << archiveCSV << "\n";
        return;
    }

    archive << "id,type,priority,waitTime,distance\n";
    for (unsigned int i = 0; i < emergenciesHeap.getCount(); i++) {
        Emergencia* e = emergenciesHeap.getAt(i);
        archive << e->getId() << ","
                << e->getType() << ","
                << e->getPriority() << ","
                << e->getWaitTime() << ","
                << e->getDistance() << "\n";
    }

    archive.close();
}

#endif /* CENTRODESPACHO_H */
