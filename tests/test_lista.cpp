#include "../include/tda/Lista.h"
#include <iostream>

int main() {
  std::cout << "--- INICIANDO PRUEBAS DE LISTA ---" << std::endl;

  Lista<int> miLista;
  std::cout << "Insertando elementos: 10, 20, 30..." << std::endl;
  miLista.insertar(10);
  miLista.insertar(20);
  miLista.insertar(30);

  std::cout << "Tamanio esperado: 3 | Obtenido: " << miLista.tamanio()
            << std::endl;

  std::cout << "Recorriendo la lista (esperado: 10, 20, 30):" << std::endl;
  Nodo<int> *actual = miLista.getCabeza();
  while (actual != nullptr) {
    std::cout << "- " << actual->dato << std::endl;
    actual = actual->siguiente;
  }

  std::cout << "--- FIN PRUEBAS DE LISTA ---" << std::endl;
  return 0;
}
