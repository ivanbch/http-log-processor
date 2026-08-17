#pragma once

#include <string>

class EntradaLog {
private:
    std::string ip;
    std::string usuario;
    std::string fechaHora;
    std::string metodo;
    std::string recurso;
    std::string protocolo;
    int codigoEstado;
    int tamanioBytes;
    bool valido;

public:
    // constructor: recibe la línea cruda y la parsea internamente
    // si el parseo falla, marca valido = false
    EntradaLog(const std::string& linea);

    // validación del objeto
    bool esValida() const;

    // categorización por código HTTP
    bool esExitosa() const;      // 2xx
    bool esRedirigida() const;   // 3xx
    bool esErrorCliente() const; // 4xx
    bool esErrorServidor() const;// 5xx

    // getters
    std::string getIp() const;
    std::string getUsuario() const;
    std::string getFechaHora() const;
    std::string getMetodo() const;
    std::string getRecurso() const;
    int getCodigoEstado() const;
    int getTamanioBytes() const;
};

