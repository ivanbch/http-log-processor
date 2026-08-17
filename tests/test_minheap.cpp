#include <iostream>
#include "../include/tda/MinHeap.h"

int main() {
    std::cout << "--- INICIANDO PRUEBAS DE MINHEAP ---" << std::endl;
    
    MinHeap<int> heap(10);
    std::cout << "Tamanio inicial esperado: 0 | Obtenido: " << heap.tamanio() << std::endl;
    
    std::cout << "Insertando elementos desordenados: 50, 10, 30, 5..." << std::endl;
    heap.insertar(50);
    heap.insertar(10);
    heap.insertar(30);
    heap.insertar(5);
    
    std::cout << "Tamanio esperado: 4 | Obtenido: " << heap.tamanio() << std::endl;
    std::cout << "Minimo (verMin) esperado: 5 | Obtenido: " << heap.verMin() << std::endl;
    
    std::cout << "Extrayendo todos los elementos (esperado: 5, 10, 30, 50):" << std::endl;
    while (heap.tamanio() > 0) {
        std::cout << "- " << heap.extraerMin() << std::endl;
    }
    
    std::cout << "--- FIN PRUEBAS DE MINHEAP ---" << std::endl;
    return 0;
}
