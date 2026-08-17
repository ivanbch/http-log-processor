#pragma once

#include "Lista.h"

template <typename K, typename V> struct Par {
  K clave;
  V valor;
  Par(const K &c, const V &v) : clave(c), valor(v) {}
};

template <typename K, typename V> class HashTable {
private:
  Lista<Par<K, V>> *tabla;
  // arreglo de listas, cada posición puede tener varios pares (encadenamiento)

  int capacidad;
  // tamaño fijo del arreglo

  int cantidad;
  // cantidad total de pares almacenados

  int funcionHash(const K &clave) const {
    int hash = 0;
    int len = (int)clave.size();
    for (int i = 0; i < len; i++) {
      hash = (hash * 31 + clave[i]) % capacidad;
    }
    return hash;
  }
  // convierte una clave string en un índice válido del arreglo
  // el 31 es un multiplicador primo clásico para distribuir bien los valores

public:
  HashTable(int cap = 1009) : capacidad(cap), cantidad(0) {
    tabla = new Lista<Par<K, V>>[capacidad];
  }
  // constructor: crea el arreglo de listas
  // 1009 es primo, lo que mejora la distribución de la función de hash

  ~HashTable() { delete[] tabla; }
  // destructor: libera el arreglo
  // cada Lista se destruye sola con su propio destructor

  // Constructor de copia
  HashTable(const HashTable& otra) : capacidad(otra.capacidad), cantidad(otra.cantidad) {
      tabla = new Lista<Par<K,V>>[capacidad];
      for (int i = 0; i < capacidad; i++) {
          tabla[i] = otra.tabla[i]; // Utiliza el operador= de Lista
      }
  }

  // Operador de asignacion
  HashTable& operator=(const HashTable& otra) {
      if (this == &otra) return *this;

      delete[] tabla;
      capacidad = otra.capacidad;
      cantidad = otra.cantidad;
      tabla = new Lista<Par<K,V>>[capacidad];
      for (int i = 0; i < capacidad; i++) {
          tabla[i] = otra.tabla[i]; // Utiliza el operador= de Lista
      }
      return *this;
  }

  void insertar(const K &clave, const V &valor) {
    int indice = funcionHash(clave);
    // calculamos en qué posición del arreglo va este par

    Nodo<Par<K, V>> *actual = tabla[indice].getCabeza();
    while (actual != nullptr) {
      if (actual->dato.clave == clave) {
        actual->dato.valor = valor;
        return;
      }
      actual = actual->siguiente;
    }
    // recorremos la lista de esa posición
    // si la clave ya existe, actualizamos el valor y salimos
    // si no existe, caemos afuera del while y la insertamos

    tabla[indice].insertar(Par<K, V>(clave, valor));
    cantidad++;
  }

  V &buscar(const K &clave) {
    int indice = funcionHash(clave);
    Nodo<Par<K, V>> *actual = tabla[indice].getCabeza();
    while (actual != nullptr) {
      if (actual->dato.clave == clave) {
        return actual->dato.valor;
      }
      actual = actual->siguiente;
    }
    // si no se encuentra, el comportamiento es indefinido
    // en el sistema siempre se llama buscar después de verificar con contiene()
    // referencia estática de emergencia — nunca debería llegarse acá
    // buscar() siempre se llama después de verificar con contiene()
    static V valorVacio = V();
    return valorVacio;
  }

  bool contiene(const K &clave) const {
    int indice = funcionHash(clave);
    Nodo<Par<K, V>> *actual = tabla[indice].getCabeza();
    while (actual != nullptr) {
      if (actual->dato.clave == clave) {
        return true;
      }
      actual = actual->siguiente;
    }
    return false;
  }

  int tamanio() const { return cantidad; }

  Lista<Par<K, V>> *getTabla() const { return tabla; }
  // devuelve el arreglo completo para poder iterar sobre todos los pares
  // se usa en GeneradorReportes para recorrer todas las IPs

  int getCapacidad() const { return capacidad; }
  // necesario para iterar: hay que saber hasta qué índice recorrer
};