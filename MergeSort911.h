/*
 * Proyecto
 * Rashell Aleck Jiménez Almánzar
 * A01715359
 * 20/09/2026
 */

/*
 * Clase MergeSort911
 * Se encarga de ordenar una lista de emergencias usando el método
 * Merge Sort, permitiendo acomodarlas por tiempo de espera o por distancia.
 */

#ifndef MERGESORT911_H
#define MERGESORT911_H

#include <vector>
#include "Emergencia.h"


class MergeSort911 {
    private:
        /**
         * Copia los datos ordenados de vuelta a la lista original.
         *
         * Toma los elementos que ya fueron acomodados en la lista temporal
         * y los guarda en las mismas posiciones de la lista original.
         *
         * @param original Lista original de emergencias.
         * @param result Lista temporal con los elementos ya ordenados.
         * @param low Posición inicial donde empieza la copia.
         * @param high Posición final donde termina la copia.
         * @return
         */
        void copyArray(std::vector<Emergencia>& original, 
            std::vector<Emergencia>& result, int low, int high);

        /**
         * Une dos mitades ordenadas en una sola parte ordenada.
         *
         * Compara los elementos de la mitad izquierda y la mitad derecha
         * según el criterio elegido y los guarda en orden en la 
         * lista temporal.
         *
         * @param original Lista original de emergencias.
         * @param result Lista temporal donde se guardan los datos unidos.
         * @param low Inicio de la primera mitad.
         * @param mid Fin de la primera mitad.
         * @param high Fin de la segunda mitad.
         * @param choice Criterio para ordenar (1 = espera, 2 = distancia).
         * @return
         */
        void mergeArray(std::vector<Emergencia>& original, 
            std::vector<Emergencia>& result, int low, int mid, 
            int high, int choice);

        /**
         * Divide la lista en mitades cada vez más pequeñas para ordenarla.
         *
         * Se llama a sí misma hasta que cada parte tiene un solo elemento,
         * luego las une en orden y copia el resultado a la lista original.
         *
         * @param original Lista original de emergencias.
         * @param result Lista temporal de apoyo.
         * @param low Posición inicial de la parte actual.
         * @param high Posición final de la parte actual.
         * @param choice Criterio para ordenar (1 = espera, 2 = distancia).
         * @return
         */
        void mergeSplit(std::vector<Emergencia>& original, 
            std::vector<Emergencia>& result, int low, int high, 
            int choice);

    public:     
        /**
         * Ordena toda la lista de emergencias según el criterio elegido.
         *
         * Revisa que la lista tenga datos y que la opción sea válida,
         * crea una lista temporal y arranca el ordenamiento.
         *
         * @param listaEmergencias Lista de emergencias a ordenar.
         * @param choice Criterio elegido 
         * (1 = mayor espera, 2 = menor distancia).
         * @return
         */
         void ordenarReporte(std::vector<Emergencia>& listaEmergencias, 
            int choice);

};

// Implementaciones de los métodos

void MergeSort911::copyArray(std::vector<Emergencia> &original, 
        std::vector<Emergencia> &result, int low, int high) {
    // Pasa cada elemento ordenado desde result hacia original
    for (int i = low; i <= high; i++) {
        original[i] = result[i];
    }
}

void MergeSort911::mergeArray(std::vector<Emergencia> &original, 
    std::vector<Emergencia> &result, int low, int mid, 
    int high, int choice) {
	int i, j, k;
    i = low;      // Índice para recorrer la mitad izquierda
    j = mid + 1;  // Índice para recorrer la mitad derecha
    k = low;      // Índice para guardar en la lista temporal

    // Compara elementos mientras queden datos en ambas mitades
    while (i <= mid && j <= high) {
        bool takeLeft = false;
        if (choice == 1) {
            // Criterio 1: primero las que llevan más tiempo esperando
            takeLeft = original[i].getWaitTime() >= original[j].getWaitTime();
        } else if (choice == 2) {
            // Criterio 2: primero las que están más cerca
            takeLeft = original[i].getDistance() <= original[j].getDistance();
        }

        // Guarda el elemento que ganó la comparación y avanza su índice
        if (takeLeft) {
            result[k] = original[i];
            i++;
        } else {
            result[k] = original[j];
            j++;
        }
        k++;
    }

    // Copia los elementos que hayan sobrado en la mitad que no se terminó
    if (i > mid) {
        for (; j <= high; j++) {
            result[k++] = original[j];
        }
    } else {
        for (; i <= mid; i++) {
            result[k++] = original[i];
        }
    }
}

void MergeSort911::mergeSplit(std::vector<Emergencia> &original, 
    std::vector<Emergencia> &result, int low, int high, int choice) {
    // Si solo hay un elemento en esta parte, ya está ordenado
	if ((high - low) < 1) {
		return;
    }

    // Encuentra la mitad y ordena cada lado por separado
	int mid = (high + low) / 2;
	mergeSplit(original, result, low, mid, choice);
	mergeSplit(original, result, mid + 1, high, choice);

    // Une las dos mitades ya ordenadas y actualiza la lista original
	mergeArray(original, result, low, mid, high, choice);
	copyArray(original, result, low, high);
}

void MergeSort911::ordenarReporte(std::vector<Emergencia>& listaEmergencias,
    int choice) {
    // Si la lista está vacía o el criterio no es 1 ni 2, no hace nada
    if (listaEmergencias.empty() || (choice != 1 && choice != 2)) {
        return;
    }

    // Crea un vector temporal del mismo tamaño y comienza el ordenamiento
    std::vector<Emergencia> tmp(listaEmergencias.size());
    mergeSplit(listaEmergencias, tmp, 0, 
        listaEmergencias.size() - 1, choice);
}

#endif /* MERGESORT911_H */
