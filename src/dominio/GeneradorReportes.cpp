#include "../../include/GeneradorReportes.h"
#include <iostream>
#include <fstream>

void GeneradorReportes::mostrarEstadisticasGenerales(const ProcesadorLogs& p) const {
    std::cout << "\n--- ESTADISTICAS GENERALES ---" << std::endl;
    std::cout << "Total de peticiones procesadas : " << p.obtenerTotalPeticiones() << std::endl;
    std::cout << "Registros invalidos            : " << p.obtenerLineasInvalidas() << std::endl;
    std::cout << "Peticiones exitosas    (2xx)   : " << p.obtenerCantPorCategoria(2) << std::endl;
    std::cout << "Peticiones redirigidas (3xx)   : " << p.obtenerCantPorCategoria(3) << std::endl;
    std::cout << "Errores del cliente    (4xx)   : " << p.obtenerCantPorCategoria(4) << std::endl;
    std::cout << "Errores del servidor   (5xx)   : " << p.obtenerCantPorCategoria(5) << std::endl;
}

void GeneradorReportes::mostrarAccesosPorIP(const ProcesadorLogs& p) const {
    std::cout << "\n--- ACCESOS POR IP ---" << std::endl;

    HashTable<std::string, DatosIP> tabla = p.agruparPorIP();

    for (int i = 0; i < tabla.getCapacidad(); i++) {
        Nodo<Par<std::string, DatosIP>>* nodo = tabla.getTabla()[i].getCabeza();
        while (nodo != nullptr) {
            const std::string& ip   = nodo->dato.clave;
            const DatosIP& datos    = nodo->dato.valor;

            std::cout << "\nIP: " << ip << std::endl;
            std::cout << "  Total de accesos       : " << datos.totalAccesos << std::endl;
            std::cout << "  Recursos unicos        : " << datos.recursos.tamanio() << std::endl;
            std::cout << "  Exitosos       (2xx)   : " << datos.exitosos << std::endl;
            std::cout << "  Redirigidos    (3xx)   : " << datos.redirigidos << std::endl;
            std::cout << "  Err. cliente   (4xx)   : " << datos.erroresCliente << std::endl;
            std::cout << "  Err. servidor  (5xx)   : " << datos.erroresServidor << std::endl;
            std::cout << "  Primer acceso          : " << datos.primerAcceso << std::endl;
            std::cout << "  Ultimo acceso          : " << datos.ultimoAcceso << std::endl;

            // top 5 recursos por IP
            MinHeap<RecursoConteo> heap(5);
            for (int j = 0; j < datos.recursos.getCapacidad(); j++) {
                Nodo<Par<std::string, int>>* r = datos.recursos.getTabla()[j].getCabeza();
                while (r != nullptr) {
                    RecursoConteo rc;
                    rc.recurso = r->dato.clave;
                    rc.conteo  = r->dato.valor;
                    if (!heap.estaLleno()) {
                        heap.insertar(rc);
                    } else if (rc.conteo > heap.verMin().conteo) {
                        heap.extraerMin();
                        heap.insertar(rc);
                    }
                    r = r->siguiente;
                }
            }

            // extraemos en orden ascendente y guardamos para mostrar descendente
            int tam = heap.tamanio();
            RecursoConteo top[5];
            for (int k = tam - 1; k >= 0; k--) {
                top[k] = heap.extraerMin();
            }
            std::cout << "  Top " << tam << " recursos:" << std::endl;
            for (int k = 0; k < tam; k++) {
                std::cout << "    " << top[k].recurso
                          << " (" << top[k].conteo << ")" << std::endl;
            }

            nodo = nodo->siguiente;
        }
    }
}

void GeneradorReportes::mostrarTopRecursos(const ProcesadorLogs& p) const {
    std::cout << "\n--- TOP 10 RECURSOS MAS SOLICITADOS ---" << std::endl;

    MinHeap<RecursoConteo> heap = p.obtenerTopRecursos(10);

    int tam = heap.tamanio();
    RecursoConteo top[10];
    for (int i = tam - 1; i >= 0; i--) {
        top[i] = heap.extraerMin();
    }

    for (int i = 0; i < tam; i++) {
        std::cout << "#" << (i + 1) << " "
                  << top[i].recurso
                  << " - " << top[i].conteo << " solicitudes" << std::endl;
    }
}

void GeneradorReportes::mostrarFiltro(const Lista<EntradaLog>& filtrados, int totalReal) const {
    int limite = 50;
    int mostrados = 0;

    Nodo<EntradaLog>* actual = filtrados.getCabeza();
    while (actual != nullptr && mostrados < limite) {
        std::cout << actual->dato.getFechaHora()
                  << "  " << actual->dato.getIp()
                  << "  " << actual->dato.getMetodo()
                  << "  " << actual->dato.getRecurso()
                  << "  " << actual->dato.getCodigoEstado()
                  << "  " << actual->dato.getTamanioBytes() << " bytes"
                  << std::endl;
        actual = actual->siguiente;
        mostrados++;
    }

    if (totalReal > limite) {
        std::cout << "\nMostrando " << limite << " de " << totalReal
                  << " registros totales." << std::endl;
        std::cout << "Para ver el detalle completo, genera un reporte (opcion 7)."
                  << std::endl;
    }
}

void GeneradorReportes::generarReporteCompleto(const ProcesadorLogs& p, bool guardarEnArchivo) const {
    std::ofstream archivo;
    std::streambuf* bufferOriginal = nullptr;

    if (guardarEnArchivo) {
        archivo.open("reporte.txt");
        bufferOriginal = std::cout.rdbuf(archivo.rdbuf());
        // redirigimos cout al archivo — todo lo que se imprima va ahí
    }

    std::cout << "=============================================" << std::endl;
    std::cout << "REPORTE DE LOGS DE ACCESO WEB" << std::endl;
    std::cout << "=============================================" << std::endl;

    mostrarEstadisticasGenerales(p);
    mostrarAccesosPorIP(p);
    mostrarTopRecursos(p);

    std::cout << "\n--- DETALLE COMPLETO DE REGISTROS ---" << std::endl;

    Nodo<EntradaLog>* actual = p.getCabezaEntradas();
    // usamos el getter que agregamos para acceder a la lista sin copiarla
    while (actual != nullptr) {
        std::cout << actual->dato.getFechaHora()
                  << "  " << actual->dato.getIp()
                  << "  " << actual->dato.getMetodo()
                  << "  " << actual->dato.getRecurso()
                  << "  " << actual->dato.getCodigoEstado()
                  << "  " << actual->dato.getTamanioBytes() << " bytes"
                  << std::endl;
        actual = actual->siguiente;
    }

    std::cout << "\n=============================================" << std::endl;
    std::cout << "FIN DEL REPORTE" << std::endl;
    std::cout << "=============================================" << std::endl;

    if (guardarEnArchivo) {
        std::cout.rdbuf(bufferOriginal);
        // restauramos cout a la salida estandar
        archivo.close();
        std::cout << "Reporte guardado como: reporte.txt" << std::endl;
    }
}