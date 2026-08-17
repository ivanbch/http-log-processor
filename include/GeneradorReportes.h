#pragma once

#include <string>
#include "../include/ProcesadorLogs.h"

class GeneradorReportes {
public:
    void mostrarEstadisticasGenerales(const ProcesadorLogs& p) const;
    // muestra total de peticiones, líneas inválidas y conteo por categoría HTTP

    void mostrarAccesosPorIP(const ProcesadorLogs& p) const;
    // muestra todas las IPs ordenadas por total de accesos, con sus estadísticas

    void mostrarTopRecursos(const ProcesadorLogs& p) const;
    // muestra el top 10 de recursos más solicitados

    void mostrarFiltro(const Lista<EntradaLog>& filtrados, int totalReal) const;
    // muestra hasta 50 registros de una lista filtrada
    // totalReal es el total antes de aplicar el límite de 50

    void generarReporteCompleto(const ProcesadorLogs& p, bool guardarEnArchivo) const;
    // genera el reporte completo en pantalla
    // si guardarEnArchivo es true, también lo guarda en un archivo .txt
};
