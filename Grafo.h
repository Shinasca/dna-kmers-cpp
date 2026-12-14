#ifndef GRAFO_H
#define GRAFO_H

#include "ListaLados.h"
#include <string>
#include <vector>

class Grafo {
protected:
    int numvertices;
    bool dirigido;
    ListaLados** adjlist;
    std::vector<std::string> etiquetas;

public:
    Grafo(int n = 16, bool esdirigido = true);
    ~Grafo();

    void agregarLado(int x, int y, double peso);
    void mostrar_lados(int x) const;
    void imprimirListaAdyacencia() const;
    void imprimirMatrizAdyacencia() const;
};

void ejecutarGrafoKhan(const std::string& secuencia, double beta);

#endif
