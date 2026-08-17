#include <iostream>
#include <string>
#include "../include/tda/HashTable.h"

int main() {
    std::cout << "--- INICIANDO PRUEBAS DE HASHTABLE ---" << std::endl;
    
    HashTable<std::string, int> tabla;
    std::cout << "Tamanio inicial esperado: 0 | Obtenido: " << tabla.tamanio() << std::endl;
    
    std::cout << "Insertando datos..." << std::endl;
    tabla.insertar("192.168.1.1", 5);
    tabla.insertar("10.0.0.5", 2);
    tabla.insertar("172.16.0.10", 8);
    
    std::cout << "Tamanio esperado: 3 | Obtenido: " << tabla.tamanio() << std::endl;
    
    std::cout << "Prueba contiene('192.168.1.1') esperado: 1 (true) | Obtenido: " << tabla.contiene("192.168.1.1") << std::endl;
    std::cout << "Prueba contiene('8.8.8.8') esperado: 0 (false) | Obtenido: " << tabla.contiene("8.8.8.8") << std::endl;
    
    if (tabla.contiene("192.168.1.1")) {
        std::cout << "Busqueda '192.168.1.1' esperado: 5 | Obtenido: " << tabla.buscar("192.168.1.1") << std::endl;
    }
    
    std::cout << "--- FIN PRUEBAS DE HASHTABLE ---" << std::endl;
    return 0;
}
