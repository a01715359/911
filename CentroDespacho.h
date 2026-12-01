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
 * ordenados con persistencia en archivo CSV.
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
        MaxHeap911<Emergencia> emergenciesHeap; // Cola de prioridad de emergencias 
                                                // activas
        HashTable911<std::string, std::string> equipmentTable; // Tabla hash 
                                                               // para el equipo
        std::string archiveCSV;             // Ruta del archivo 
                                            // CSV para persistencia

        /**
         * Guarda el estado actual de las emergencias pendientes en el CSV.
         *
         * Sobrescribe el archivo registrado en archiveCSV con todas las
         * emergencias que permanecen activas dentro del heap.
         *
         * @param
         * @return
         */
        void saveCSV() const;

        /**
         * Verifica si un ID de emergencia ya existe en el sistema.
         *
         * Recorre las emergencias activas en el heap para evitar
         * duplicados al registrar nuevas llamadas.
         *
         * @param id Identificador único a buscar.
         * @return true si el ID ya está registrado, false en caso contrario.
         */
        bool existeId(const std::string& id) const;

    public:
        /**
         * Constructor por default.
         *
         * Inicializa el heap con capacidad para 100 emergencias y la
         * tabla hash con tamaño primo 59 y cadena vacía como centinela.
         *
         * @param
         * @return Objeto CentroDespacho listo para operar.
         */
        CentroDespacho() : emergenciesHeap(100), equipmentTable(59, "") {}

        /**
         * Carga el catálogo de equipos desde un archivo de texto.
         *
         * Lee pares separados por punto y coma (tipo;equipo) y los
         * inserta en la tabla hash.
         *
         * @param archiveName Nombre o ruta del archivo de equipos.
         * @return
         */
        void loadEquipment(const std::string& archiveName);

        /**
         * Carga las emergencias iniciales desde un archivo CSV.
         *
         * Ignora el encabezado, instancia cada emergencia en memoria
         * dinámica y la inserta en el heap según su urgencia.
         *
         * @param archiveName Nombre o ruta del archivo CSV.
         * @return
         */
        void loadCSV(const std::string& archiveName);

        /**
         * Registra una nueva emergencia capturada por consola.
         *
         * Valida capacidad y unicidad del ID, crea el objeto en memoria
         * dinámica, lo agrega al heap, sugiere el equipo correspondiente
         * y actualiza el archivo CSV.
         *
         * @param
         * @return
         */
        void registrarEmergencia();

        /**
         * Atiende y despacha la emergencia con mayor urgencia.
         *
         * Extrae la raíz del heap, consulta el equipo asignado en la tabla
         * hash, muestra los detalles, libera la memoria del objeto atendido
         * y actualiza el CSV.
         *
         * @param
         * @return
         */
        void despacharEmergencia();

        /**
         * Consulta el equipo asignado a un tipo de emergencia específico.
         *
         * Busca la llave exacta dentro de la tabla hash e imprime el
         * resultado en consola.
         *
         * @param tipo Nombre exacto del tipo de emergencia.
         * @return
         */
        void consultarEquipo(const std::string& tipo);

        /**
         * Muestra en consola un reporte ordenado de las emergencias activas.
         *
         * Extrae una copia temporal de las emergencias del heap, las ordena
         * mediante MergeSort911 según el criterio elegido y las despliega
         * en formato tabular.
         *
         * @param criterio Criterio de ordenamiento para MergeSort911.
         * @return
         */
        void mostrarReporteOrdenado(int criterio) const;
};

// Implementaciones de los métodos

void CentroDespacho::loadEquipment(const std::string& archiveName) {
    std::ifstream archive(archiveName);
    if (!archive.is_open()) {
        std::cout << "Error: No se pudo abrir el archivo " << archiveName << "\n";
        return;
    }

    std::string line;

    // Lee cada línea del archivo con formato tipo;equipo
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

void CentroDespacho::loadCSV(const std::string& archiveName) {
    archiveCSV = archiveName;
    std::ifstream archive(archiveName);
    if (!archive.is_open()) {
        std::cout << "Error: No se pudo abrir el archivo " << archiveName << "\n";
        return;
    }

    std::string line;
    // Descarta la primera línea correspondiente a los encabezados del CSV
    getline(archive, line);

    while (getline(archive, line)) {
        if (!line.empty()) {

            std::stringstream ss(line);
            std::string id, type, priorityStr, waitTimeStr, distanceStr;

            // Extrae los campos separados por comas
            getline(ss, id, ',');
            getline(ss, type, ',');
            getline(ss, priorityStr, ',');
            getline(ss, waitTimeStr, ',');
            getline(ss, distanceStr, ',');

            int priority = std::stoi(priorityStr);
            int waitTime = std::stoi(waitTimeStr);
            float distance = std::stof(distanceStr);

            // Crea la emergencia en memoria dinámica y la inserta en el heap
            Emergencia* nueva = new Emergencia(id, type, priority, waitTime, distance);
            if (!emergenciesHeap.full()) {
                emergenciesHeap.add(nueva->calculateUrgency(), nueva);
            } else {
                // Libera la memoria si el heap alcanzó su capacidad máxima
                delete nueva;
            }

        } 
    }

    archive.close();
        std::cout << "-> Emergencias cargadas exitosamente.\n";
}

bool CentroDespacho::existeId(const std::string& id) const {
    // Búsqueda lineal sobre los elementos activos del heap
    for (unsigned int i = 0; i < emergenciesHeap.getCount(); i++) {
        if (emergenciesHeap.getAt(i)->getId() == id) {
            return true;
        }
    }
    return false;
}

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

    // Impide registrar dos emergencias activas con el mismo identificador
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

    // Instancia e inserta la nueva emergencia según su urgencia calculada
    Emergencia* nueva = new Emergencia(id, type, priority, waitTime, distance);
    emergenciesHeap.add(nueva->calculateUrgency(), nueva);

    // Consulta en la tabla hash si existe un equipo específico para ese tipo
    std::string equipment = equipmentTable.contains(type)
                             ? equipmentTable.get(type)
                             : "Unidad medica estandar";

    std::cout << "-> Emergencia " << id << " registrada (Urgencia: "
              << nueva->calculateUrgency() << " | Equipo sugerido: " << equipment << ").\n";

    // Persiste el nuevo estado en el archivo CSV
    saveCSV();
}

void CentroDespacho::despacharEmergencia() {
    if (emergenciesHeap.empty()) {
        std::cout << "\nNo hay emergencias pendientes por despachar.\n";
        return;
    }

    // Extrae la emergencia más urgente de la cima del heap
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

    // Libera la memoria de la emergencia atendida y actualiza el CSV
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

    // Copia los objetos actuales a un vector temporal para no alterar el heap
    std::vector<Emergencia> listaTemporal;
    for (unsigned int i = 0; i < emergenciesHeap.getCount(); i++) {
        listaTemporal.push_back(*emergenciesHeap.getAt(i));
    }

    // Ordena el vector temporal usando MergeSort según el criterio seleccionado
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

    // Escribe el encabezado y recorre el heap sin extraer elementos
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
