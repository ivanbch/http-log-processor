#include "../../include/MenuConsola.h"
#include <iostream>

void MenuConsola::mostrarMenu() const {
  std::cout << "\n=============================================" << std::endl;
  std::cout << "   PROCESADOR DE LOGS DE ACCESO WEB" << std::endl;
  std::cout << "=============================================" << std::endl;
  std::cout << "1. Ver estadisticas generales" << std::endl;
  std::cout << "2. Listar accesos por IP" << std::endl;
  std::cout << "3. Ver top 10 recursos mas solicitados" << std::endl;
  std::cout << "4. Filtrar por IP" << std::endl;
  std::cout << "5. Filtrar por recurso" << std::endl;
  std::cout << "6. Filtrar por errores" << std::endl;
  std::cout << "7. Generar reporte" << std::endl;
  std::cout << "0. Salir" << std::endl;
  std::cout << "---------------------------------------------" << std::endl;
  std::cout << "Ingrese una opcion: ";
}

void MenuConsola::procesarOpcion(int op) {
  if (op == 1) {
    reportes.mostrarEstadisticasGenerales(procesador);

  } else if (op == 2) {
    reportes.mostrarAccesosPorIP(procesador);

  } else if (op == 3) {
    reportes.mostrarTopRecursos(procesador);

  } else if (op == 4) {
    std::string ip;
    std::cout << "Ingrese la IP a filtrar: ";
    std::cin >> ip;
    Lista<EntradaLog> resultado = procesador.filtrarPorIP(ip);
    if (resultado.tamanio() == 0) {
      std::cout << "No se encontraron registros para la IP '" << ip << "'."
                << std::endl;
    } else {
      reportes.mostrarFiltro(resultado, resultado.tamanio());
    }

  } else if (op == 5) {
    std::string recurso;
    std::cout << "Ingrese el recurso a filtrar: ";
    std::cin >> recurso;
    Lista<EntradaLog> resultado = procesador.filtrarPorRecurso(recurso);
    if (resultado.tamanio() == 0) {
      std::cout << "No se encontraron registros para el recurso '" << recurso
                << "'." << std::endl;
    } else {
      reportes.mostrarFiltro(resultado, resultado.tamanio());
    }

  } else if (op == 6) {
    std::cout << "Filtrar por:" << std::endl;
    std::cout << "  1. Errores del cliente (4xx)" << std::endl;
    std::cout << "  2. Errores del servidor (5xx)" << std::endl;
    std::cout << "  3. Todos los errores" << std::endl;
    std::cout << "Ingrese una opcion: ";
    int subop;
    std::cin >> subop;

    Lista<EntradaLog> resultado;
    if (subop == 1) {
      resultado = procesador.filtrarPorErrorCliente();
    } else if (subop == 2) {
      resultado = procesador.filtrarPorErrorServidor();
    } else if (subop == 3) {
      resultado = procesador.filtrarPorTodosLosErrores();
    } else {
      std::cout << "Opcion invalida." << std::endl;
      return;
    }

    if (resultado.tamanio() == 0) {
      std::cout << "No se encontraron registros." << std::endl;
    } else {
      reportes.mostrarFiltro(resultado, resultado.tamanio());
    }

  } else if (op == 7) {
    char guardar;
    std::cout << "Desea guardar el reporte en un archivo? (s/n): ";
    std::cin >> guardar;
    reportes.generarReporteCompleto(procesador, guardar == 's');

  } else {
    std::cout << "Opcion invalida. Ingrese un numero entre 0 y 7." << std::endl;
  }
}

void MenuConsola::iniciar(const std::string &archivoLog) {
  std::cout << "Cargando archivo: " << archivoLog << std::endl;

  if (!procesador.cargarDesdeArchivo(archivoLog)) {
    std::cout << "Error: no se puede abrir el archivo '" << archivoLog << "'."
              << std::endl;
    return;
    // si el archivo no existe, no tiene sentido mostrar el menú
  }

  std::cout << "Registros validos  : " << procesador.obtenerTotalPeticiones()
            << std::endl;
  std::cout << "Registros invalidos: " << procesador.obtenerLineasInvalidas()
            << std::endl;

  int opcion = -1;
  while (opcion != 0) {
    mostrarMenu();
    std::cin >> opcion;
    if (opcion != 0) {
      procesarOpcion(opcion);
    }
  }

  std::cout << "Saliendo..." << std::endl;
}
