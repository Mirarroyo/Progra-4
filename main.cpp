/**
 * Proyecto: Sistema de Control de Marcas de Natacion
 * Miranda Arroyo Velazquez - A01710117
 */
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "nadador.h"
#include "equipo.h"
#include "sorts.h"
#include "stack.h"
#include "list.h"
#include "registro_csv.h"

// Valida enteros en un rango evitando bucles infinitos si se ingresa texto
// Complejidad Temporal: O(1) por intento, complejidad espacial: O(1)
int pedirOpcionRango(const std::string& texto, int min, int max) {
    int valor;
    while (true) {
        std::cout << texto;
        if (std::cin >> valor && std::cin.peek() == '\n' && valor >= min && valor <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valor;
        }
        std::cout << "opcion invalida, vuelve a intentar\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Valida tiempos positivos con decimales
// Complejidad temporal: O(1) por intento, complejidad espacial: O(1)
double pedirTiempoSegundos(const std::string& texto) {
    double segundos;
    while (true) {
        std::cout << texto;
        if (std::cin >> segundos && std::cin.peek() == '\n' && segundos > 0.0 && segundos < 3600.0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return segundos;
        }
        std::cout << "opcion invalida, vuelve a intentar\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Valida distancias oficiales de competencia (50m, 100m, 200m)
// Complejidad temporal: O(1) por intento, complejidad espacial: O(1)
int pedirDistanciaOficial() {
    while (true) {
        int metros = pedirOpcionRango("Distancia de la prueba (50, 100 o 200 m): ", 50, 200);
        if (metros == 50 || metros == 100 || metros == 200) return metros;
        std::cout << "opcion invalida, vuelve a intentar\n";
    }
}

// Valida nombres sin comas para proteger la estructura del CSV
// Complejidad temporal: O(k) donde k es la longitud del texto, espacial: O(k)
std::string pedirNombreValido(const std::string& texto) {
    std::string cadena;
    while (true) {
        std::cout << texto;
        std::getline(std::cin, cadena);
        if (!cadena.empty() && cadena.find(',') == std::string::npos) return cadena;
        std::cout << "opcion invalida, vuelve a intentar\n";
    }
}

// Complejidad temporal: O(1) , complejidad espacial: O(1)
void desplegarMenu() {
    std::cout << "    REGISTRO DE TIEMPOS DE NATACION     \n";
    std::cout << "1. Consultar todos los registros\n";
    std::cout << "2. Agregar nueva marca de nadador\n";
    std::cout << "3. Ordenar ranking (Merge Sort)\n";
    std::cout << "4. Deshacer ultimas inserciones (Pila)\n";
    std::cout << "5. Borrar un registro de la lista CSV\n";
    std::cout << "6. Salir\n";
}

// Complejidad temporal global: O(n^2) por emparejamiento de impresion tras ordenamiento O(n log n)
// Complejidad espacial global: O(n) para almacenar las n marcas en memoria
int main() {
    Equipo equipoNatacion;
    Sorts<double> ordenadorTiempos;
    Sorts<int> ordenadorDistancias;
    List<RegistroCSV> listaArchivo;
    StackVector<Nadador*> pilaHistorial(200);

    // Carga inicial desde tiempos_natacion.csv: O(n)
    std::vector<RegistroCSV> registrosIniciales = readFromCSV("tiempos_natacion.csv");
    for (const auto& r : registrosIniciales) {
        if (!equipoNatacion.existeId(r.id)) {
            listaArchivo.insertion(r);
            Nadador* ptr = nullptr;
            if (r.estilo == "Libre") ptr = new Libre(r.id, r.nadador, r.distancia, r.tiempo);
            else if (r.estilo == "Dorso") ptr = new Dorso(r.id, r.nadador, r.distancia, r.tiempo);
            else if (r.estilo == "Pecho") ptr = new Pecho(r.id, r.nadador, r.distancia, r.tiempo);
            else if (r.estilo == "Mariposa") ptr = new Mariposa(r.id, r.nadador, r.distancia, r.tiempo);

            if (ptr != nullptr) {
                equipoNatacion.agrega(ptr);
                pilaHistorial.push(ptr);
            }
        }
    }

    bool activo = true;
    while (activo) {
        desplegarMenu();
        int opcion = 0;
        std::cout << "Elige una opcion (1-6): ";
        if (!(std::cin >> opcion) || std::cin.peek() != '\n' || opcion < 1 || opcion > 6) {
            std::cout << "opcion invalida, vuelve a intentar\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (opcion) {
            case 1: {
                std::cout << "\n--- MARCAS EN EQUIPO (POLIMORFISMO) ---\n";
                equipoNatacion.imprime();
                std::cout << "\n--- LISTA LIGADA DEL ARCHIVO CSV ---\n";
                std::cout << listaArchivo.toString();
                break;
            }
            case 2: {
                std::cout << "\nEstilos: 1) Libre  2) Dorso  3) Pecho  4) Mariposa\n";
                int estiloOp = pedirOpcionRango("Elige estilo (1-4): ", 1, 4);

                int nuevoId;
                while (true) {
                    nuevoId = pedirOpcionRango("ID unico del registro (1 - 9999): ", 1, 9999);
                    if (!equipoNatacion.existeId(nuevoId)) break;
                    std::cout << "[Aviso] El ID " << nuevoId << " ya esta registrado. Ingresa otro.\n";
                }

                std::string atleta = pedirNombreValido("Nombre del nadador: ");
                int distancia = pedirDistanciaOficial();
                double marca = pedirTiempoSegundos("Tiempo en segundos (ej. 32.15): ");

                Nadador* nuevoNadador = nullptr;
                std::string nombreEstilo;

                if (estiloOp == 1) {
                    int bpm = pedirOpcionRango("Brazadas por minuto (15 - 80): ", 15, 80);
                    nuevoNadador = new Libre(nuevoId, atleta, distancia, marca, bpm);
                    nombreEstilo = "Libre";
                } else if (estiloOp == 2) {
                    int patadas = pedirOpcionRango("Patadas subacuaticas (1 - 15): ", 1, 15);
                    nuevoNadador = new Dorso(nuevoId, atleta, distancia, marca, patadas);
                    nombreEstilo = "Dorso";
                } else if (estiloOp == 3) {
                    double desliz = pedirTiempoSegundos("Tiempo de deslizamiento (seg): ");
                    nuevoNadador = new Pecho(nuevoId, atleta, distancia, marca, desliz);
                    nombreEstilo = "Pecho";
                } else {
                    int ciclos = pedirOpcionRango("Respiracion cada cuantos ciclos (1 - 4): ", 1, 4);
                    nuevoNadador = new Mariposa(nuevoId, atleta, distancia, marca, ciclos);
                    nombreEstilo = "Mariposa";
                }

                equipoNatacion.agrega(nuevoNadador);
                pilaHistorial.push(nuevoNadador);
                RegistroCSV filaCSV(nuevoId, atleta, nombreEstilo, distancia, marca);
                listaArchivo.insertion(filaCSV);
                writeToCSV("tiempos_natacion.csv", {filaCSV});
                std::cout << "-> Registro guardado exitosamente.\n";
                break;
            }
            case 3: {
                std::cout << "\nCriterio: 1) Por Tiempo (menor a mayor)  2) Por Distancia\n";
                int criterio = pedirOpcionRango("Selecciona criterio (1-2): ", 1, 2);

                if (criterio == 1) {
                    // Merge Sort: O(n log n)
                    std::vector<double> tiemposOrd = ordenadorTiempos.ordenaMerge(equipoNatacion.tiempos);
                    std::cout << "\n--- RANKING DE TIEMPOS ---\n";
                    for (size_t i = 0; i < tiemposOrd.size(); i++) {
                        if (i > 0 && tiemposOrd[i] == tiemposOrd[i - 1]) continue;
                        for (int j = 0; j < equipoNatacion.cont; j++) {
                            if (equipoNatacion.registros[j] != nullptr && tiemposOrd[i] == equipoNatacion.registros[j]->get_tiempo()) {
                                equipoNatacion.registros[j]->imprime_atributos();
                            }
                        }
                    }
                } else {
                    // Merge Sort: O(n log n)
                    std::vector<int> distOrd = ordenadorDistancias.ordenaMerge(equipoNatacion.distancias);
                    std::cout << "\n--- AGRUPADO POR DISTANCIA ---\n";
                    for (size_t i = 0; i < distOrd.size(); i++) {
                        if (i > 0 && distOrd[i] == distOrd[i - 1]) continue;
                        for (int j = 0; j < equipoNatacion.cont; j++) {
                            if (equipoNatacion.registros[j] != nullptr && distOrd[i] == equipoNatacion.registros[j]->get_distancia()) {
                                equipoNatacion.registros[j]->imprime_atributos();
                            }
                        }
                    }
                }
                break;
            }
            case 4: {
                int disponibles = pilaHistorial.getCount();
                if (disponibles == 0) {
                    std::cout << "No hay registros en la pila para deshacer.\n";
                    break;
                }
                int cantidadBorrar = pedirOpcionRango("Cuantos registros recientes quitar (1 - " + std::to_string(disponibles) + "): ", 1, disponibles);
                for (int i = 0; i < cantidadBorrar; i++) {
                    Nadador* tope = pilaHistorial.top();
                    pilaHistorial.pop();
                    for (int j = 0; j < equipoNatacion.cont; j++) {
                        if (equipoNatacion.registros[j] == tope) {
                            equipoNatacion.registros[j] = nullptr;
                            break;
                        }
                    }
                    delete tope;
                }
                std::cout << "-> Ultimos registros eliminados de la pila.\n";
                break;
            }
            case 5: {
                if (listaArchivo.empty()) {
                    std::cout << "La lista ligada esta vacia.\n";
                    break;
                }
                std::cout << listaArchivo.toString();
                int pos = pedirOpcionRango("Indice a eliminar (0 - " + std::to_string(listaArchivo.getSize() - 1) + "): ", 0, listaArchivo.getSize() - 1);
                if (listaArchivo.deleteAt(pos)) {
                    std::cout << "-> Elemento eliminado de la lista.\n";
                }
                break;
            }
            case 6: {
                for (int i = 0; i < equipoNatacion.cont; i++) {
                    if (equipoNatacion.registros[i] != nullptr) {
                        delete equipoNatacion.registros[i];
                        equipoNatacion.registros[i] = nullptr;
                    }
                }
                std::cout << "Saliendo del sistema...\n";
                activo = false;
                break;
            }
        }
    }
    return 0;
}
