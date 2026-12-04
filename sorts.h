/**
 * Proyecto Gestion de Tiempos de Natacion
 * Miranda Arroyo Velazquez
 * A01710117
 */
#ifndef SORTS_H
#define SORTS_H

#include <vector>

/**
 * Clase Sorts<T>
 * Implementa el algoritmo Merge Sort para ordenar vectores en orden ascendente.
 * Complejidad Temporal:
 *   - Mejor caso: O(n log n)
 *   - Caso promedio: O(n log n)
 *   - Peor caso: O(n log n)
 * Complejidad Espacial: O(n) debido a los subarreglos auxiliares en merge.
 */
template <class T>
class Sorts {
private:
    void merge(std::vector<T>& v, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        std::vector<T> L(n1), R(n2);

        for (int i = 0; i < n1; i++) L[i] = v[left + i];
        for (int j = 0; j < n2; j++) R[j] = v[mid + 1 + j];

        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (L[i] <= R[j]) v[k++] = L[i++];
            else v[k++] = R[j++];
        }
        while (i < n1) v[k++] = L[i++];
        while (j < n2) v[k++] = R[j++];
    }

    void mergeSortRec(std::vector<T>& v, int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            mergeSortRec(v, left, mid);
            mergeSortRec(v, mid + 1, right);
            merge(v, left, mid, right);
        }
    }

public:
    std::vector<T> ordenaMerge(const std::vector<T>& source) {
        std::vector<T> v = source;
        if (!v.empty()) {
            mergeSortRec(v, 0, v.size() - 1);
        }
        return v;
    }
};

#endif