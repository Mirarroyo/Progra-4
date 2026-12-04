/**
 * Proyecto Gestion de Tiempos de Natacion
 * Miranda Arroyo Velazquez
 * A01710117
 */
#ifndef REGISTRO_CSV_H
#define REGISTRO_CSV_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

/**
 * Clase RegistroCSV
 * Permite serializar y deserializar registros desde y hacia archivos .csv externos.
 * Complejidad Espacial: O(1) por objeto.
 */
class RegistroCSV {
public:
    int id;
    std::string nadador;
    std::string estilo;
    int distancia;
    double tiempo;

    RegistroCSV() : id(0), nadador(""), estilo(""), distancia(0), tiempo(0.0) {}
    RegistroCSV(int _id, const std::string& _nad, const std::string& _est, int _dist, double _t)
        : id(_id), nadador(_nad), estilo(_est), distancia(_dist), tiempo(_t) {}

    /**
     * Convierte una linea CSV en un objeto RegistroCSV.
     * Complejidad Temporal: O(1)
     */
    static RegistroCSV fromCSV(const std::string& csv) {
        std::istringstream ss(csv);
        std::string idStr, nad, est, distStr, tiempoStr;

        std::getline(ss, idStr, ',');
        std::getline(ss, nad, ',');
        std::getline(ss, est, ',');
        std::getline(ss, distStr, ',');
        std::getline(ss, tiempoStr);

        return RegistroCSV(std::stoi(idStr), nad, est, std::stoi(distStr), std::stod(tiempoStr));
    }

    /**
     * Convierte el objeto a formato de linea CSV.
     * Complejidad Temporal: O(1)
     */
    std::string toCSV() const {
        return std::to_string(id) + "," + nadador + "," + estilo + "," +
               std::to_string(distancia) + "," + std::to_string(tiempo);
    }

    /**
     * Formatea el registro como cadena legible para imprimir desde List<T>.
     * Complejidad Temporal: O(1)
     */
    std::string toString() const {
        std::stringstream ss;
        ss << "[ID: " << id << " | " << nadador << " | " << estilo
           << " " << distancia << "m | " << tiempo << "s]";
        return ss.str();
    }
};

/**
 * Lee todos los registros validos de un archivo .csv.
 * Complejidad Temporal: O(n) donde n es el numero de lineas del archivo.
 * Complejidad Espacial: O(n) para almacenar el vector resultante.
 */
std::vector<RegistroCSV> readFromCSV(const std::string& csv) {
    std::vector<RegistroCSV> lista;
    std::ifstream file(csv);
    std::string line;

    if (file.is_open()) {
        std::getline(file, line); // Ignora la primera linea (encabezados del CSV) para no tenner advertencia 

        while (std::getline(file, line)) {
            if (!line.empty()) {
                try {
                    lista.push_back(RegistroCSV::fromCSV(line));
                } catch (...) {
                    std::cerr << "[Advertencia] Linea corrupta ignorada en CSV.\n";
                }
            }
        }
        file.close();
    } else {
        std::cerr << "[Aviso] No se pudo abrir el archivo " << csv << " para lectura.\n";
    }
    return lista;
}

/**
 * Escribe nuevos registros al final de un archivo .csv.
 * Complejidad Temporal: O(n) donde n es el numero de registros a escribir.
 * Complejidad Espacial: O(1).
 */
void writeToCSV(const std::string& csv, const std::vector<RegistroCSV>& registros) {
    std::ofstream file(csv, std::ios::app);
    if (file.is_open()) {
        for (const auto& reg : registros) {
            file << reg.toCSV() << "\n";
        }
        file.close();
    } else {
        std::cerr << "[Error] No se pudo abrir el archivo para escritura.\n";
    }
}

#endif
