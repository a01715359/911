/*
 * Proyecto
 * Rashell Aleck Jiménez Almánzar
 * A01715359
 * 20/09/2026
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
        MaxHeap911<Emergencia> emergenciesHeap; // Cola de prioridad de 
                                                // emergencias activas
        HashTable911<std::string, 
            std::string> equipmentTable; // Tabla hash de equipo necesario
                                         // para cada emergencia
        std::string archiveCSV;  // Ruta del archivo CSV

        /**
         * Guarda el estado actual de las emergencias pendientes en el CSV.
         *
         * Sobrescribe el archivo registrado en archiveCSV con todas las
         * emergencias que permanecen activas dentro del heap.
         *
         * @param
         * @return true si se guardó (o si no hay archivo registrado),
         * false si no se pudo abrir el archivo para escribir.
         */
        bool saveCSV() const;

    public:
        /**
         * Constructor por default.
         *
         * Inicializa el heap con capacidad para 100 emergencias y la
         * tabla hash con tamaño primo 59 y cadena vacía.
         *
         * @param
         * @return Objeto CentroDespacho listo para operar.
         */
        CentroDespacho() : emergenciesHeap(100), equipmentTable(59, "") {}

        /**
         * Verifica si un ID de emergencia ya existe en el sistema.
         *
         * Recorre las emergencias activas en el heap para evitar
         * duplicados al registrar nuevas llamadas.
         *
         * @param id Identificador único a buscar.
         * @return true si el ID ya está registrado, false si no.
         */
        bool existeId(const std::string& id) const;

        /**
         * Verifica si el heap alcanzó su capacidad máxima.
         *
         * @param
         * @return true si ya no caben más emergencias, false si sí.
         */
        bool estaLleno() const;

        /**
         * Carga el catálogo de equipos desde un archivo de texto.
         *
         * Lee pares separados por punto y coma (tipo;equipo) y los
         * inserta en la tabla hash.
         *
         * @param archiveName Nombre o ruta del archivo de equipos.
         * @return Mensaje con el resultado de la carga (éxito o error).
         */
        std::string loadEquipment(const std::string& archiveName);

        /**
         * Carga las emergencias iniciales desde un archivo CSV.
         *
         * Ignora el encabezado, instancia cada emergencia en memoria
         * dinámica y la inserta en el heap según su urgencia.
         *
         * @param archiveName Nombre o ruta del archivo CSV.
         * @return Mensaje con el resultado de la carga (éxito o error).
         */
        std::string loadCSV(const std::string& archiveName);

        /**
         * Registra una nueva emergencia con los datos ya capturados.
         *
         * Valida capacidad y unicidad del ID, crea el objeto en memoria
         * dinámica, lo agrega al heap, sugiere el equipo correspondiente
         * y actualiza el archivo CSV.
         *
         * @param id Identificador único de la emergencia.
         * @param type Tipo de emergencia.
         * @param priority Prioridad de 1 a 5.
         * @param waitTime Tiempo de espera inicial en minutos.
         * @param distance Distancia en kilómetros.
         * @return Mensaje con el resultado del registro (éxito o error).
         */
        std::string registrarEmergencia(const std::string& id,
            const std::string& type, int priority, int waitTime,
            float distance);

        /**
         * Atiende y despacha la emergencia con mayor urgencia.
         *
         * Extrae la raíz del heap, consulta el equipo asignado en la tabla
         * hash, arma los detalles, libera la memoria del objeto atendido
         * y actualiza el CSV.
         *
         * @param
         * @return Texto con los detalles de la emergencia despachada, o
         * un aviso si no hay emergencias pendientes.
         */
        std::string despacharEmergencia();

        /**
         * Consulta el equipo asignado a un tipo de emergencia específico.
         *
         * Busca la llave exacta dentro de la tabla hash.
         *
         * @param tipo Nombre exacto del tipo de emergencia.
         * @return Texto con el equipo asignado, o un aviso si el tipo
         * no existe en la tabla.
         */
        std::string consultarEquipo(const std::string& tipo);

        /**
         * Arma un reporte ordenado de las emergencias activas.
         *
         * Extrae una copia temporal de las emergencias del heap, las ordena
         * mediante MergeSort911 según el criterio elegido y las acomoda
         * en formato tabular.
         *
         * @param criterio Criterio de ordenamiento para MergeSort911.
         * @return Texto con la tabla del reporte, o un aviso si no hay
         * emergencias pendientes.
         */
        std::string mostrarReporteOrdenado(int criterio) const;
};

// Implementaciones de los métodos

bool CentroDespacho::existeId(const std::string& id) const {
    // Búsqueda lineal sobre los elementos activos del heap
    for (unsigned int i = 0; i < emergenciesHeap.getCount(); i++) {
        if (emergenciesHeap.getAt(i)->getId() == id) {
            return true;
        }
    }
    return false;
}

bool CentroDespacho::estaLleno() const {
    return emergenciesHeap.full();
}

std::string CentroDespacho::loadEquipment(const std::string& archiveName) {
    std::stringstream result;
    std::ifstream archive(archiveName);
    if (!archive.is_open()) {
        result << "Error: No se pudo abrir el archivo " 
            << archiveName << "\n";
        return result.str();
    }

    std::string line;

    // Lee cada línea del archivo con formato tipo;equipo
    while (std::getline(archive, line)) {
        if (!line.empty()) {

            std::stringstream ss(line);
            std::string type, equipment;

            std::getline(ss, type, ';');
            std::getline(ss, equipment);

            equipmentTable.put(type, equipment);
        }
    }
    archive.close();

    result << "-> Catalogo de equipos cargados exitosamente.\n";
    return result.str();
}

std::string CentroDespacho::loadCSV(const std::string& archiveName) {
    std::stringstream result;
    archiveCSV = archiveName;
    std::ifstream archive(archiveName);
    if (!archive.is_open()) {
        result << "Error: No se pudo abrir el archivo " 
            << archiveName << "\n";
        return result.str();
    }

    std::string line;
    // Descarta la primera línea correspondiente a los encabezados del CSV
    std::getline(archive, line);

    while (std::getline(archive, line)) {
        if (!line.empty()) {

            std::stringstream ss(line);
            std::string id, type, priorityStr, waitTimeStr, distanceStr;

            // Extrae los campos separados por comas
            std::getline(ss, id, ',');
            std::getline(ss, type, ',');
            std::getline(ss, priorityStr, ',');
            std::getline(ss, waitTimeStr, ',');
            std::getline(ss, distanceStr, ',');

            int priority = std::stoi(priorityStr);
            int waitTime = std::stoi(waitTimeStr);
            float distance = std::stof(distanceStr);

            // Crea la emergencia en memoria dinámica y la inserta en el heap
            Emergencia* nueva = new Emergencia(id, type, priority, 
                waitTime, distance);
            if (!emergenciesHeap.full()) {
                emergenciesHeap.add(nueva->calculateUrgency(), nueva);
            } else {
                // Libera la memoria si el heap alcanzó su capacidad máxima
                delete nueva;
            }

        } 
    }

    archive.close();

    result << "-> Emergencias cargadas exitosamente.\n";
    return result.str();
}

std::string CentroDespacho::registrarEmergencia(const std::string& id,
    const std::string& type, int priority, int waitTime, float distance) {
    std::stringstream result;

    // Valida capacidad y unicidad antes de reservar memoria
    if (emergenciesHeap.full()) {
        result << "\nError: El sistema alcanzo su capacidad "
               << "maxima de emergencias.\n";
        return result.str();
    }
    if (existeId(id)) {
        result << "\nError: El ID '" << id << "' ya esta registrado.\n";
        return result.str();
    }

    // Instancia e inserta la nueva emergencia según su urgencia calculada
    Emergencia* nueva = new Emergencia(id, type, priority, 
        waitTime, distance);
    emergenciesHeap.add(nueva->calculateUrgency(), nueva);

    // Consulta en la tabla hash si existe un equipo específico para ese tipo
    std::string equipment = equipmentTable.contains(type)
                             ? equipmentTable.get(type)
                             : "Unidad medica estandar";

    result << "-> Emergencia " << id << " registrada (Urgencia: "
           << nueva->calculateUrgency() << " | Equipo sugerido: " 
           << equipment << ").\n";

    // Persiste el nuevo estado en el archivo CSV
    if (!saveCSV()) {
        result << "Error: No se pudo actualizar el archivo " 
               << archiveCSV << "\n";
    }
    return result.str();
}

std::string CentroDespacho::despacharEmergencia() {
    std::stringstream result;

    if (emergenciesHeap.empty()) {
        result << "\nNo hay emergencias pendientes por despachar.\n";
        return result.str();
    }

    // Extrae la emergencia más urgente de la cima del heap
    Emergencia* atendida = emergenciesHeap.remove();
    std::string equipment = equipmentTable.contains(atendida->getType())
                             ? equipmentTable.get(atendida->getType())
                             : "Unidad medica estandar";

    result << "\n=== DESPACHANDO EMERGENCIA MAS URGENTE ===\n";
    result << "ID:        " << atendida->getId() << "\n";
    result << "Tipo:      " << atendida->getType() << "\n";
    result << "Urgencia:  " << atendida->calculateUrgency()
           << " (Prioridad " << atendida->getPriority()
           << ", Espera " << atendida->getWaitTime() << " min)\n";
    result << "Distancia: " << std::fixed << std::setprecision(1)
           << atendida->getDistance() << " km\n";
    result << "Equipo:    " << equipment << "\n";

    // Libera la memoria de la emergencia atendida y actualiza el CSV
    delete atendida;
    if (!saveCSV()) {
        result << "Error: No se pudo actualizar el archivo " 
               << archiveCSV << "\n";
    }
    return result.str();
}

std::string CentroDespacho::consultarEquipo(const std::string& tipo) {
    std::stringstream result;

    if (equipmentTable.contains(tipo)) {
        result << "Equipo asignado para [" << tipo << "]: "
               << equipmentTable.get(tipo) << "\n";
    } else {
        result << "No se encontro un equipo especifico para: " 
               << tipo << "\n";
        result << "Recuerda escribir la emergencia tal cual esta "
               << "registrada\n";
        result << "Si, asi es, tambien respeta las mayusculas "
               << "y espacios :D\n";
    }
    return result.str();
}

std::string CentroDespacho::mostrarReporteOrdenado(int criterio) const {
    std::stringstream result;

    if (emergenciesHeap.empty()) {
        result << "\nNo hay emergencias pendientes para mostrar.\n";
        return result.str();
    }

    // Copia los objetos actuales a un vector temporal para no alterar el heap
    std::vector<Emergencia> listaTemporal;
    for (unsigned int i = 0; i < emergenciesHeap.getCount(); i++) {
        listaTemporal.push_back(*emergenciesHeap.getAt(i));
    }

    /* Ordena el vector temporal usando MergeSort según 
    el criterio seleccionado */
    MergeSort911 sorter;
    sorter.ordenarReporte(listaTemporal, criterio);

    result << "\n=== REPORTE DE EMERGENCIAS ACTIVAS ===\n";
    result << std::left
           << std::setw(8)  << "ID"
           << std::setw(24) << "Tipo"
           << std::setw(11) << "Urgencia"
           << std::setw(11) << "Prioridad"
           << std::setw(12) << "Espera"
           << std::setw(10) << "Distancia" << "\n";
    result << std::string(76, '-') << "\n";

    for (size_t i = 0; i < listaTemporal.size(); i++) {
        result << std::left
            << std::setw(8)  << listaTemporal[i].getId()
            << std::setw(24) << listaTemporal[i].getType()
            << std::setw(11) << listaTemporal[i].calculateUrgency()
            << std::setw(11) << listaTemporal[i].getPriority()
            << std::setw(12) 
                << (std::to_string(listaTemporal[i].getWaitTime()) + " min")
            << std::fixed << std::setprecision(1)
            << listaTemporal[i].getDistance() << " km\n";
    }
    return result.str();
}

bool CentroDespacho::saveCSV() const {
    if (archiveCSV.empty()) {
        return true;
    }

    std::ofstream archive(archiveCSV);
    if (!archive.is_open()) {
        return false;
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
    return true;
}

#endif /* CENTRODESPACHO_H */
