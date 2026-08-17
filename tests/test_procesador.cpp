#include <iostream>
#include "../include/ProcesadorLogs.h"

int main() {
    std::cout << "--- INICIANDO PRUEBAS DEL PROCESADOR DE LOGS ---" << std::endl;
    
    ProcesadorLogs procValido;
    std::cout << "Cargando archivo datos/test_valido.log..." << std::endl;
    if (!procValido.cargarDesdeArchivo("datos/test_valido.log")) std::cout << "ERROR: No se pudo abrir el archivo" << std::endl;
    std::cout << "Total peticiones esperadas: 20 | Obtenidas: " << procValido.obtenerTotalPeticiones() << std::endl;
    std::cout << "Lineas invalidas esperadas: 0 | Obtenidas: " << procValido.obtenerLineasInvalidas() << std::endl;
    
    std::cout << "\nCargando archivo datos/test_vacio.log..." << std::endl;
    ProcesadorLogs procVacio;
    if (!procVacio.cargarDesdeArchivo("datos/test_vacio.log")) std::cout << "ERROR: No se pudo abrir el archivo" << std::endl;
    std::cout << "Total peticiones esperadas: 0 | Obtenidas: " << procVacio.obtenerTotalPeticiones() << std::endl;
    
    std::cout << "\nCargando archivo datos/test_malformado.log..." << std::endl;
    ProcesadorLogs procMal;
    if (!procMal.cargarDesdeArchivo("datos/test_malformado.log")) std::cout << "ERROR: No se pudo abrir el archivo" << std::endl;
    std::cout << "Peticiones válidas parseadas: " << procMal.obtenerTotalPeticiones() << std::endl;
    std::cout << "Líneas descartadas (inválidas): " << procMal.obtenerLineasInvalidas() << std::endl;
    
    std::cout << "--- FIN PRUEBAS DEL PROCESADOR ---" << std::endl;
    return 0;
}
