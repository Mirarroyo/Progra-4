/**
 * Proyecto Gestion de Tiempos de Natacion
 * Miranda Arroyo Velazquez
 * A01710117
 */
#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
#include <sstream>

/**
 * Estructura de Datos: Pila basada en Arreglo (StackVector<T>)
 * Complejidad Espacial: O(n)
 * Complejidad Temporal:
 *   - push(): O(1)
 *   - pop(): O(1)
 *   - top(): O(1)
 *   - toString(): O(n)
 */
template <class T>
class Stack {
public:
    virtual void push(T) = 0;
    virtual T top() const = 0;
    virtual void pop() = 0;
    virtual bool empty() const = 0;
    virtual void clear() = 0;
    virtual std::string toString() const = 0;
    virtual ~Stack() {}
};

template <class T>
class StackVector : public Stack<T> {
private:
    unsigned int next;
    unsigned int size;
    T* data;

public:
    StackVector(unsigned int sze) : next(0), size(sze) {
        data = new T[size];
    }

    ~StackVector() {
        delete[] data;
    }

    void push(T val) override {
        if (next < size) {
            data[next++] = val;
        }
    }

    T top() const override {
        return data[next - 1];
    }

    void pop() override {
        if (!empty()) {
            next--;
        }
    }

    bool empty() const override { return next == 0; }
    unsigned int getCount() const { return next; }
    void clear() override { next = 0; }

    std::string toString() const override {
        std::stringstream aux;
        aux << "[";
        for (unsigned int i = 0; i < next; i++) {
            aux << data[i]->get_nombre() << " (" << data[i]->get_tiempo() << "s)";
            if (i + 1 < next) aux << ", ";
        }
        aux << "]";
        return aux.str();
    }
};

#endif