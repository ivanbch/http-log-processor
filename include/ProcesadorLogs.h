#pragma once

#include <string>
#include "../include/tda/Lista.h"
#include "../include/tda/HashTable.h"
#include "../include/tda/MinHeap.h"
#include "../include/EntradaLog.h"

// estructura auxiliar para el top de recursos
// se usa en MinHeap para comparar por conteo
struct RecursoConteo {
    std::string recurso;
    int conteo;

    bool operator<(const RecursoConteo& otro) const {
        return conteo < otro.conteo;
    }
    // el operador < es necesario para que MinHeap pueda comparar elementos
    // el heap mantiene en la raíz el recurso con MENOR conteo
};

// estructura auxiliar que agrupa toda la información de una IP
struct DatosIP {
    int totalAccesos;
    int exitosos;
    int redirigidos;
    int erroresCliente;
    int erroresServidor;
    std::string primerAcceso;
    std::string ultimoAcceso;
    HashTable<std::string, int> recursos;
    // cuenta cuántas veces esta IP pidió cada recurso
};

class ProcesadorLogs {
private:
    Lista<EntradaLog> entradas;
    // almacén principal de todos los registros válidos

    int lineasInvalidas;
    // contador de líneas que no pudieron parsearse

public:
    ProcesadorLogs() : lineasInvalidas(0) {}

    // carga
    bool cargarDesdeArchivo(const std::string& ruta);

    // estadísticas simples
    int obtenerTotalPeticiones() const;
    int obtenerLineasInvalidas() const;
    int obtenerCantPorCategoria(int categoria) const;
    // categoria: 2 = exitosas, 3 = redirigidas, 4 = errores cliente, 5 = errores servidor

    // agrupaciones
    HashTable<std::string, DatosIP> agruparPorIP() const;
    MinHeap<RecursoConteo> obtenerTopRecursos(int k) const;

    // filtros
    Lista<EntradaLog> filtrarPorIP(const std::string& ip) const;
    Lista<EntradaLog> filtrarPorRecurso(const std::string& rec) const;
    Lista<EntradaLog> filtrarPorErrorCliente() const;
    Lista<EntradaLog> filtrarPorErrorServidor() const;
    Lista<EntradaLog> filtrarPorTodosLosErrores() const;

    Nodo<EntradaLog>* getCabezaEntradas() const { 
    return entradas.getCabeza(); 
}
};

