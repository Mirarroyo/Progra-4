/**
 * Proyecto Gestion de Tiempos de Natacion
 * Miranda Arroyo Velazquez
 * A01710117
 */
#ifndef EQUIPO_H
#define EQUIPO_H

#include "nadador.h"
#include <iostream>
#include <vector>

/**
 * Clase Equipo
 * Administra apuntadores polimorficos a Nadador en memoria dinamica.
 * Complejidad Espacial: O(n) hasta un maximo fijo de 200 registros.
 */
class Equipo {
public:
    Nadador* registros[200];
    std::vector<double> tiempos;
    std::vector<int> distancias;
    int cont;

    Equipo() : cont(0) {}

    /**
     * Agrega un objeto polimorfico Nadador al arreglo.
     * Complejidad Temporal: O(1)
     * Complejidad Espacial: O(1)
     */
    void agrega(Nadador* objeto) {
        if (cont < 200) {
            registros[cont] = objeto;
            tiempos.push_back(objeto->get_tiempo());
            distancias.push_back(objeto->get_distancia());
            cont++;
        }
    }

    /**
     * Verifica si un ID ya esta registrado en el equipo.
     * Complejidad Temporal: O(n)
     * Complejidad Espacial: O(1)
     */
    bool existeId(int idBuscado) const {
        for (int i = 0; i < cont; i++) {
            if (registros[i] != nullptr && registros[i]->get_id() == idBuscado) {
                return true;
            }
        }
        return false;
    }

    /**
     * Imprime todos los registros activos usando polimorfismo.
     * Complejidad Temporal: O(n)
     * Complejidad Espacial: O(1)
     */
    void imprime() const {
        for (int i = 0; i < cont; i++) {
            if (registros[i] != nullptr) {
                registros[i]->imprime_atributos();
            }
        }
    }
};

#endif