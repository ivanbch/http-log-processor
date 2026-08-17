#include "../../include/ProcesadorLogs.h"
#include <fstream>
// fstream nos da ifstream para leer archivos

bool ProcesadorLogs::cargarDesdeArchivo(const std::string& ruta) {
    std::ifstream archivo(ruta);
    // abre el archivo en modo lectura

    if (!archivo.is_open()) {
        return false;
        // el archivo no existe o no es accesible
    }

    std::string linea;
    while (std::getline(archivo, linea)) {
        // getline lee una línea completa hasta el salto de línea
        // devuelve false cuando llega al final del archivo

        EntradaLog entrada(linea);
        // construimos un EntradaLog — el constructor parsea la línea internamente

        if (entrada.esValida()) {
            entradas.insertar(entrada);
            // línea válida: la agregamos al almacén principal
        } else {
            lineasInvalidas++;
            // línea malformada: la contamos pero la descartamos
        }
    }

    archivo.close();
    return true;
}

int ProcesadorLogs::obtenerTotalPeticiones() const {
    return entradas.tamanio();
    // O(1) — tamanio() solo lee el atributo cantidad de Lista
}

int ProcesadorLogs::obtenerLineasInvalidas() const {
    return lineasInvalidas;
    // O(1) — solo devuelve el contador
}

int ProcesadorLogs::obtenerCantPorCategoria(int categoria) const {
    int count = 0;
    Nodo<EntradaLog>* actual = entradas.getCabeza();

    while (actual != nullptr) {
        // recorremos toda la lista siguiendo punteros
        if (categoria == 2 && actual->dato.esExitosa())      count++;
        if (categoria == 3 && actual->dato.esRedirigida())   count++;
        if (categoria == 4 && actual->dato.esErrorCliente()) count++;
        if (categoria == 5 && actual->dato.esErrorServidor())count++;
        actual = actual->siguiente;
    }
    return count;
    // O(n) — recorre toda la lista una vez
}

HashTable<std::string, DatosIP> ProcesadorLogs::agruparPorIP() const {
    HashTable<std::string, DatosIP> tabla;

    Nodo<EntradaLog>* actual = entradas.getCabeza();
    while (actual != nullptr) {
        std::string ip = actual->dato.getIp();

        if (!tabla.contiene(ip)) {
            // primera vez que vemos esta IP: insertamos un DatosIP vacío
            DatosIP datos;
            datos.totalAccesos   = 0;
            datos.exitosos       = 0;
            datos.redirigidos    = 0;
            datos.erroresCliente = 0;
            datos.erroresServidor= 0;
            datos.primerAcceso   = actual->dato.getFechaHora();
            // el primer acceso se registra al crear el DatosIP
            datos.ultimoAcceso   = actual->dato.getFechaHora();
            tabla.insertar(ip, datos);
        }

        // obtenemos referencia al DatosIP y actualizamos
        DatosIP& datos = tabla.buscar(ip);
        datos.totalAccesos++;
        datos.ultimoAcceso = actual->dato.getFechaHora();
        // actualizamos siempre el último acceso

        if (actual->dato.esExitosa())       datos.exitosos++;
        else if (actual->dato.esRedirigida())    datos.redirigidos++;
        else if (actual->dato.esErrorCliente())  datos.erroresCliente++;
        else if (actual->dato.esErrorServidor()) datos.erroresServidor++;

        // contamos el recurso dentro del DatosIP
        std::string recurso = actual->dato.getRecurso();
        if (!datos.recursos.contiene(recurso)) {
            datos.recursos.insertar(recurso, 0);
            // primera vez que esta IP pide este recurso
        }
        datos.recursos.buscar(recurso)++;
        // incrementamos el conteo de ese recurso para esta IP

        actual = actual->siguiente;
    }
    return tabla;
    // O(n) promedio — una pasada sobre la lista, O(1) promedio por operación de hash
}

MinHeap<RecursoConteo> ProcesadorLogs::obtenerTopRecursos(int k) const {
    // primero contamos solicitudes globales por recurso
    HashTable<std::string, int> conteos;

    Nodo<EntradaLog>* actual = entradas.getCabeza();
    while (actual != nullptr) {
        std::string recurso = actual->dato.getRecurso();
        if (!conteos.contiene(recurso)) {
            conteos.insertar(recurso, 0);
        }
        conteos.buscar(recurso)++;
        actual = actual->siguiente;
    }
    // ahora conteos tiene todos los recursos con sus totales

    // construimos el min-heap de tamaño k
    MinHeap<RecursoConteo> heap(k);

    // recorremos la hashtable de conteos
    for (int i = 0; i < conteos.getCapacidad(); i++) {
        Nodo<Par<std::string, int>>* nodo = conteos.getTabla()[i].getCabeza();
        while (nodo != nullptr) {
            RecursoConteo rc;
            rc.recurso = nodo->dato.clave;
            rc.conteo  = nodo->dato.valor;

            if (!heap.estaLleno()) {
                heap.insertar(rc);
                // el heap no está lleno todavía: insertamos directamente
            } else if (rc.conteo > heap.verMin().conteo) {
                heap.extraerMin();
                // el nuevo recurso tiene más solicitudes que el mínimo actual
                // expulsamos el mínimo y lo reemplazamos
                heap.insertar(rc);
            }
            // si el heap está lleno y el nuevo es menor o igual al mínimo,
            // no entra al top-k: lo ignoramos

            nodo = nodo->siguiente;
        }
    }
    return heap;
    // O(n log k) — n entradas, log k por cada inserción/extracción del heap
}

Lista<EntradaLog> ProcesadorLogs::filtrarPorIP(const std::string& ip) const {
    Lista<EntradaLog> resultado;
    Nodo<EntradaLog>* actual = entradas.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getIp() == ip) {
            resultado.insertar(actual->dato);
        }
        actual = actual->siguiente;
    }
    return resultado;
    // O(n)
}

Lista<EntradaLog> ProcesadorLogs::filtrarPorRecurso(const std::string& rec) const {
    Lista<EntradaLog> resultado;
    Nodo<EntradaLog>* actual = entradas.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getRecurso() == rec) {
            resultado.insertar(actual->dato);
        }
        actual = actual->siguiente;
    }
    return resultado;
    // O(n)
}

Lista<EntradaLog> ProcesadorLogs::filtrarPorErrorCliente() const {
    Lista<EntradaLog> resultado;
    Nodo<EntradaLog>* actual = entradas.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.esErrorCliente()) {
            resultado.insertar(actual->dato);
        }
        actual = actual->siguiente;
    }
    return resultado;
    // O(n)
}

Lista<EntradaLog> ProcesadorLogs::filtrarPorErrorServidor() const {
    Lista<EntradaLog> resultado;
    Nodo<EntradaLog>* actual = entradas.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.esErrorServidor()) {
            resultado.insertar(actual->dato);
        }
        actual = actual->siguiente;
    }
    return resultado;
    // O(n)
}

Lista<EntradaLog> ProcesadorLogs::filtrarPorTodosLosErrores() const {
    Lista<EntradaLog> resultado;
    Nodo<EntradaLog>* actual = entradas.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.esErrorCliente() || actual->dato.esErrorServidor()) {
            resultado.insertar(actual->dato);
        }
        actual = actual->siguiente;
    }
    return resultado;
    // O(n)
}
