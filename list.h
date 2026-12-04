/**
 * Proyecto Gestion de Tiempos de Natacion
 * Miranda Arroyo Velazquez
 * A01710117
 */
#ifndef LIST_H
#define LIST_H

#include <string>
#include <sstream>

/**
 * Estructura de Datos: Lista Simplemente Ligada (List<T>)
 * Complejidad Espacial: O(n)
 * Complejidad Temporal:
 *   - Acceso / Recorrido (toString): O(n)
 *   - Busqueda (search): O(n)
 *   - Insercion al final (insertion): O(n)
 *   - Eliminacion por indice (deleteAt): O(n)
 */
template <class T> class List;

template <class T>
class Node {
private:
    Node(T val) : value(val), next(nullptr) {}
    Node(T val, Node* nxt) : value(val), next(nxt) {}
    T value;
    Node<T>* next;

    friend class List<T>;
};

template <class T>
class List {
private:
    Node<T>* head;
    int size;

public:
    List() : head(nullptr), size(0) {}
    ~List() { clear(); }

    bool empty() const { return head == nullptr; }
    int getSize() const { return size; }

    // Complejidad Temporal: O(n) | Espacial: O(1)
    void clear() {
        Node<T>* p = head;
        while (p != nullptr) {
            Node<T>* q = p->next;
            delete p;
            p = q;
        }
        head = nullptr;
        size = 0;
    }

    // Complejidad Temporal: O(n) | Espacial: O(n)
    std::string toString() const {
        std::stringstream aux;
        Node<T>* p = head;
        int idx = 0;
        while (p != nullptr) {
            aux << idx << ") " << p->value.toString() << "\n";
            p = p->next;
            idx++;
        }
        return aux.str();
    }

    // Complejidad Temporal: O(n) | Espacial: O(1)
    void insertion(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node<T>* p = head;
            while (p->next != nullptr) {
                p = p->next;
            }
            p->next = newNode;
        }
        size++;
    }

    // Complejidad Temporal: O(n) | Espacial: O(1)
    bool deleteAt(int index) {
        if (index < 0 || index >= size || head == nullptr) {
            return false;
        }
        Node<T>* p = head;
        if (index == 0) {
            head = head->next;
            delete p;
        } else {
            for (int cont = 0; cont < index - 1; cont++) {
                p = p->next;
            }
            Node<T>* aux = p->next;
            p->next = aux->next;
            delete aux;
        }
        size--;
        return true;
    }
};

#endif