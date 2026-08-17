#pragma once

template <typename T> struct Nodo {
  T dato;
  Nodo<T> *siguiente;
  Nodo(const T &d) : dato(d), siguiente(nullptr) {}
};

template <typename T> class Lista {
private:
  Nodo<T> *cabeza;
  Nodo<T> *cola;
  int cantidad;

public:
  Lista() : cabeza(nullptr), cola(nullptr), cantidad(0) {}

  ~Lista() {
    Nodo<T> *actual = cabeza;
    while (actual != nullptr) {
      Nodo<T> *siguiente = actual->siguiente;
      delete actual;
      actual = siguiente;
    }
  }

  // Constructor de copia
  Lista(const Lista& otra) : cabeza(nullptr), cola(nullptr), cantidad(0) {
      Nodo<T>* actual = otra.cabeza;
      while (actual != nullptr) {
          this->insertar(actual->dato);
          actual = actual->siguiente;
      }
  }

  // Operador de asignacion
  Lista& operator=(const Lista& otra) {
      if (this == &otra) return *this;

      // Liberar memoria actual
      Nodo<T>* actual = cabeza;
      while (actual != nullptr) {
          Nodo<T>* siguiente = actual->siguiente;
          delete actual;
          actual = siguiente;
      }
      cabeza = nullptr;
      cola = nullptr;
      cantidad = 0;

      // Copiar los elementos de la otra lista
      actual = otra.cabeza;
      while (actual != nullptr) {
          this->insertar(actual->dato);
          actual = actual->siguiente;
      }
      return *this;
  }

  void insertar(const T &elemento) {
    Nodo<T> *nuevo = new Nodo<T>(elemento);
    if (cola == nullptr) {
      cabeza = nuevo;
      cola = nuevo;
    } else {
      cola->siguiente = nuevo;
      cola = nuevo;
    }
    cantidad++;
  }

  int tamanio() const { return cantidad; }

  Nodo<T> *getCabeza() const { return cabeza; }
};