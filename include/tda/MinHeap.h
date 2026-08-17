#pragma once

template <typename T> class MinHeap {
private:
  T *datos;
  int capacidad;
  int cantidad;

  void flotar(int i) {
    // sube el elemento en índice i hasta su posición correcta
    while (i > 0) {
      int padre = (i - 1) / 2;
      if (datos[i] < datos[padre]) {
        // el hijo es menor que el padre: intercambiamos
        T temp = datos[i];
        datos[i] = datos[padre];
        datos[padre] = temp;
        i = padre;
      } else {
        // el hijo es mayor o igual: el heap ya es válido
        break;
      }
    }
  }

  void hundir(int i) {
    // baja el elemento en índice i hasta su posición correcta
    while (true) {
      int menor = i;
      int izq = 2 * i + 1;
      int der = 2 * i + 2;

      if (izq < cantidad && datos[izq] < datos[menor]) {
        menor = izq;
      }
      if (der < cantidad && datos[der] < datos[menor]) {
        menor = der;
      }

      if (menor != i) {
        // hay un hijo menor que el padre: intercambiamos
        T temp = datos[i];
        datos[i] = datos[menor];
        datos[menor] = temp;
        i = menor;
      } else {
        // el padre es menor que ambos hijos: el heap es válido
        break;
      }
    }
  }

public:
  MinHeap(int cap) : capacidad(cap), cantidad(0) { datos = new T[capacidad]; }

  ~MinHeap() { delete[] datos; }

  // Constructor de copia
  MinHeap(const MinHeap& otro) : capacidad(otro.capacidad), cantidad(otro.cantidad) {
      datos = new T[capacidad];
      for (int i = 0; i < cantidad; i++) {
          datos[i] = otro.datos[i];
      }
  }

  // Operador de asignacion
  MinHeap& operator=(const MinHeap& otro) {
      if (this == &otro) return *this;

      delete[] datos;
      capacidad = otro.capacidad;
      cantidad = otro.cantidad;
      datos = new T[capacidad];
      for (int i = 0; i < cantidad; i++) {
          datos[i] = otro.datos[i];
      }
      return *this;
  }

  void insertar(const T &elemento) {
    // agrega el elemento al final y lo sube a su posición correcta
    datos[cantidad] = elemento;
    cantidad++;
    flotar(cantidad - 1);
  }

  T extraerMin() {
    // guarda la raíz, pone el último elemento en la raíz y lo hunde
    T minimo = datos[0];
    datos[0] = datos[cantidad - 1];
    cantidad--;
    hundir(0);
    return minimo;
  }

  T verMin() const { return datos[0]; }

  int tamanio() const { return cantidad; }

  bool estaLleno() const { return cantidad == capacidad; }
};