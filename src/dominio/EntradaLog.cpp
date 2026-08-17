#include "../../include/EntradaLog.h"

EntradaLog::EntradaLog(const std::string& linea) {
    // inicializamos valido en false — si algo falla, queda así
    valido = false;
    codigoEstado = 0;
    tamanioBytes = 0;

    // --- extraemos la IP: todo lo que está antes del primer espacio ---
    size_t pos1 = linea.find(' ');
    if (pos1 == std::string::npos) return;
    ip = linea.substr(0, pos1);

    // --- extraemos el usuario: está en la tercera columna (después de "- -") ---
    // formato: IP - usuario [fecha]
    size_t pos2 = linea.find(' ', pos1 + 1); // saltamos el primer '-'
    if (pos2 == std::string::npos) return;
    size_t pos3 = linea.find(' ', pos2 + 1); // saltamos el usuario
    if (pos3 == std::string::npos) return;
    usuario = linea.substr(pos2 + 1, pos3 - pos2 - 1);

    // --- extraemos la fecha/hora: está entre corchetes ---
    size_t posCorcheteAbre = linea.find('[');
    size_t posCorcheteCierra = linea.find(']');
    if (posCorcheteAbre == std::string::npos ||
        posCorcheteCierra == std::string::npos) return;
    fechaHora = linea.substr(posCorcheteAbre + 1,
                             posCorcheteCierra - posCorcheteAbre - 1);

    // --- extraemos método, recurso y protocolo: están entre las primeras comillas ---
    size_t posComilla1 = linea.find('"');
    size_t posComilla2 = linea.find('"', posComilla1 + 1);
    if (posComilla1 == std::string::npos ||
        posComilla2 == std::string::npos) return;

    std::string peticion = linea.substr(posComilla1 + 1,
                                        posComilla2 - posComilla1 - 1);
    // peticion tiene la forma: "GET /index.html HTTP/1.1"

    size_t espacio1 = peticion.find(' ');
    size_t espacio2 = peticion.rfind(' ');
    if (espacio1 == std::string::npos ||
        espacio2 == std::string::npos ||
        espacio1 == espacio2) return;
    // si no hay dos espacios distintos, no podemos separar los tres campos

    metodo = peticion.substr(0, espacio1);
    recurso = peticion.substr(espacio1 + 1, espacio2 - espacio1 - 1);
    protocolo = peticion.substr(espacio2 + 1);

    // --- extraemos código de estado y tamaño: están después de la segunda comilla ---
    std::string resto = linea.substr(posComilla2 + 2);
    // +2 para saltear la comilla y el espacio que la sigue

    size_t espacio = resto.find(' ');
    if (espacio == std::string::npos) return;

    std::string strCodigo = resto.substr(0, espacio);
    std::string strTamanio = resto.substr(espacio + 1);

    // convertimos a número sin usar stoi — recorremos carácter por carácter
    for (char c : strCodigo) {
        if (c >= '0' && c <= '9') {
            codigoEstado = codigoEstado * 10 + (c - '0');
        }
    }

    // si el tamaño es '-' (ausente), el loop no suma nada y queda en 0
    for (char c : strTamanio) {
        if (c >= '0' && c <= '9') {
            tamanioBytes = tamanioBytes * 10 + (c - '0');
        }
    }

    // validamos que el código tenga sentido
    if (codigoEstado < 100 || codigoEstado > 599) return;

    // si llegamos hasta acá, el parseo fue exitoso
    valido = true;
}

bool EntradaLog::esValida() const { return valido; }

bool EntradaLog::esExitosa() const {
    return codigoEstado >= 200 && codigoEstado < 300;
}

bool EntradaLog::esRedirigida() const {
    return codigoEstado >= 300 && codigoEstado < 400;
}

bool EntradaLog::esErrorCliente() const {
    return codigoEstado >= 400 && codigoEstado < 500;
}

bool EntradaLog::esErrorServidor() const {
    return codigoEstado >= 500 && codigoEstado < 600;
}

std::string EntradaLog::getIp() const { return ip; }
std::string EntradaLog::getUsuario() const { return usuario; }
std::string EntradaLog::getFechaHora() const { return fechaHora; }
std::string EntradaLog::getMetodo() const { return metodo; }
std::string EntradaLog::getRecurso() const { return recurso; }
int EntradaLog::getCodigoEstado() const { return codigoEstado; }
int EntradaLog::getTamanioBytes() const { return tamanioBytes; }
