#include <iostream>
#include "../include/MenuConsola.h"

int main(int argc, char* argv[]) {
    // argc es la cantidad de argumentos (incluyendo el nombre del programa)
    // argv[0] es el nombre del ejecutable, argv[1] es el primer argumento

    if (argc != 2) {
        std::cout << "Error: debe indicar un archivo de log." << std::endl;
        std::cout << "Uso: ./procesador <archivo.log>" << std::endl;
        return 1;
        // retornamos 1 para indicar que el programa terminó con error
    }

    MenuConsola menu;
    menu.iniciar(argv[1]);
    // argv[1] es la ruta al archivo de log pasada por línea de comandos

    return 0;
    // retornamos 0 para indicar que el programa terminó correctamente
}
