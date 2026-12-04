/**
 * Proyecto Gestion de Tiempos de Natacion
 * Miranda Arroyo Velazquez
 * A01710117
 */
#ifndef NADADOR_H
#define NADADOR_H

#include <iostream>
#include <iomanip>
#include <string>

/**
 * Clase abstracta Nadador
 * Define los atributos base de una marca cronometrica y el metodo virtual imprime_atributos().
 * Complejidad Espacial: O(1) por instancia.
 */
class Nadador {
protected:
    int id;
    std::string nombre;
    int distancia;

public:
    double tiempo;

    Nadador() : id(0), nombre(""), distancia(0), tiempo(0.0) {}
    Nadador(int _id, std::string _nom, int _dist, double _t)
        : id(_id), nombre(_nom), distancia(_dist), tiempo(_t) {}
    virtual ~Nadador() {}

    int get_id() const { return id; }
    std::string get_nombre() const { return nombre; }
    int get_distancia() const { return distancia; }
    double get_tiempo() const { return tiempo; }

    virtual std::string get_estilo() const = 0;
    virtual void imprime_atributos() const = 0;
};

class Libre : public Nadador {
private:
    std::string estilo = "Libre";
    int brazadasPorMin;

public:
    Libre(int _id, std::string _nom, int _dist, double _t, int _bpm = 38)
        : Nadador(_id, _nom, _dist, _t), brazadasPorMin(_bpm) {}

    std::string get_estilo() const override { return estilo; }

    void imprime_atributos() const override {
        std::cout << "ID: " << id << " | " << nombre << " | " << estilo << " " << distancia << "m"
                  << " | Tiempo: " << std::fixed << std::setprecision(2) << tiempo << "s"
                  << " | Ritmo: " << brazadasPorMin << " bpm\n";
    }
};

class Dorso : public Nadador {
private:
    std::string estilo = "Dorso";
    int patadasSubacuaticas;

public:
    Dorso(int _id, std::string _nom, int _dist, double _t, int _pat = 6)
        : Nadador(_id, _nom, _dist, _t), patadasSubacuaticas(_pat) {}

    std::string get_estilo() const override { return estilo; }

    void imprime_atributos() const override {
        std::cout << "ID: " << id << " | " << nombre << " | " << estilo << " " << distancia << "m"
                  << " | Tiempo: " << std::fixed << std::setprecision(2) << tiempo << "s"
                  << " | Subacuaticas: " << patadasSubacuaticas << "\n";
    }
};

class Pecho : public Nadador {
private:
    std::string estilo = "Pecho";
    double deslizamientoSeg;

public:
    Pecho(int _id, std::string _nom, int _dist, double _t, double _des = 1.2)
        : Nadador(_id, _nom, _dist, _t), deslizamientoSeg(_des) {}

    std::string get_estilo() const override { return estilo; }

    void imprime_atributos() const override {
        std::cout << "ID: " << id << " | " << nombre << " | " << estilo << " " << distancia << "m"
                  << " | Tiempo: " << std::fixed << std::setprecision(2) << tiempo << "s"
                  << " | Deslizamiento: " << deslizamientoSeg << "s\n";
    }
};

class Mariposa : public Nadador {
private:
    std::string estilo = "Mariposa";
    int respiracionesCadaCiclos;

public:
    Mariposa(int _id, std::string _nom, int _dist, double _t, int _resp = 2)
        : Nadador(_id, _nom, _dist, _t), respiracionesCadaCiclos(_resp) {}

    std::string get_estilo() const override { return estilo; }

    void imprime_atributos() const override {
        std::cout << "ID: " << id << " | " << nombre << " | " << estilo << " " << distancia << "m"
                  << " | Tiempo: " << std::fixed << std::setprecision(2) << tiempo << "s"
                  << " | Resp cada: " << respiracionesCadaCiclos << " ciclos\n";
    }
};

#endif
