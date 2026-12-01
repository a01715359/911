#ifndef MERGESORT911_H
#define MERGESORT911_H

#include <vector>
#include "Emergencia.h"


class MergeSort911 {
    private:
        void copyArray(std::vector<Emergencia>& original, 
            std::vector<Emergencia>& result, int low, int high);
        void mergeArray(std::vector<Emergencia>& original, 
            std::vector<Emergencia>& result, int low, int mid, 
            int high, int choice);
        void mergeSplit(std::vector<Emergencia>& original, 
            std::vector<Emergencia>& result, int low, int high, 
            int choice);

    public:     
         void ordenarReporte(std::vector<Emergencia>& listaEmergencias, 
            int choice);

};

void MergeSort911::copyArray(std::vector<Emergencia> &original, 
        std::vector<Emergencia> &result, int low, int high) {
    for (int i = low; i <= high; i++) {
        original[i] = result[i];
    }
}

void MergeSort911::mergeArray(std::vector<Emergencia> &original, 
        std::vector<Emergencia> &result, int low, int mid, int high, int choice) {
	int i, j, k;
    i = low;
    j = mid + 1;
    k = low;

    while (i <= mid && j <= high) {
        bool takeLeft = false;
        if (choice == 1) {
            takeLeft = original[i].getWaitTime() >= original[j].getWaitTime();
        } else if (choice == 2) {
            takeLeft = original[i].getDistance() <= original[j].getDistance();
        }

        if (takeLeft) {
            result[k] = original[i];
            i++;
        } else {
            result[k] = original[j];
            j++;
        }
        k++;
    }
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
	if ((high - low) < 1) {
		return;
    }
	int mid = (high + low) / 2;
	mergeSplit(original, result, low, mid, choice);
	mergeSplit(original, result, mid + 1, high, choice);
	mergeArray(original, result, low, mid, high, choice);
	copyArray(original, result, low, high);
}

void MergeSort911::ordenarReporte(std::vector<Emergencia>& listaEmergencias, int choice) {
    if (listaEmergencias.empty() || (choice != 1 && choice != 2)) {
        return;
    }
    std::vector<Emergencia> tmp(listaEmergencias.size());
    mergeSplit(listaEmergencias, tmp, 0, listaEmergencias.size() - 1, choice);
}

#endif /* MERGESORT911_H */
