#pragma once

#include "../include/ProcesadorLogs.h"
#include "../include/GeneradorReportes.h"

class MenuConsola {
private:
    ProcesadorLogs procesador;
    GeneradorReportes reportes;

    void mostrarMenu() const;
    // imprime las opciones disponibles en pantalla

    void procesarOpcion(int op);
    // ejecuta la acción correspondiente a la opción elegida

public:
    void iniciar(const std::string& archivoLog);
    // carga el archivo, muestra el menú y mantiene el bucle activo
    // hasta que el usuario elija salir
};