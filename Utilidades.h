#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <string>

struct DNASequence {
    std::string id;       // Ej: MAC.US.x.239.M33262
    std::string sequence; // Ej: ATGGGATGTCTTGGGAA...
};

// Elimina espacios y saltos de linea en los extremos
inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    return s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

// Convierte A=0, C=1, G=2, T=3; devuelve -1 para caracteres ambiguos
inline int codigoBase(char c) {
    switch (c) {
        case 'A': return 0;
        case 'C': return 1;
        case 'G': return 2;
        case 'T': return 3;
        default:  return -1;
    }
}

// Verifica si un numero es primo (para el rehashing de la Tabla Hash 1)
inline bool esPrimo(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Devuelve el siguiente numero primo >= n
inline int siguientePrimo(int n) {
    if (n <= 2) return 2;
    int candidato = (n % 2 == 0) ? n + 1 : n;
    while (!esPrimo(candidato)) {
        candidato += 2;
    }
    return candidato;
}

#endif
