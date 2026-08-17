cmake_minimum_required(VERSION 3.10)
project(ProcesadorLogs VERSION 1.0 DESCRIPTION "Procesador de Logs de Acceso Web")

# Usar el estándar C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Generar compile_commands.json para Clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Habilitar warnings adicionales
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Agregar la carpeta de headers al path de búsqueda (así los #include <tda/...> funcionan perfecto)
include_directories(include)

# ==============================================================================
# EJECUTABLE PRINCIPAL
# ==============================================================================
add_executable(procesador
    src/main.cpp
    src/dominio/EntradaLog.cpp
    src/dominio/ProcesadorLogs.cpp
    src/dominio/GeneradorReportes.cpp
    src/dominio/MenuConsola.cpp
)

# ==============================================================================
# TESTS
# ==============================================================================
enable_testing()

# Test de Lista
add_executable(run_lista tests/test_lista.cpp)

# Test de HashTable
add_executable(run_hash tests/test_hashtable.cpp)

# Test de MinHeap
add_executable(run_heap tests/test_minheap.cpp)

# Test de Procesador
add_executable(run_procesador 
    tests/test_procesador.cpp 
    src/dominio/ProcesadorLogs.cpp 
    src/dominio/EntradaLog.cpp
)
