#include "ListaLados.h"

ListaLados::ListaLados() {
    x = 0;
    y = 0;
    peso = 0.0;
    next = nullptr;
}

ListaLados::ListaLados(int origen, int destino, double w) {
    x = origen;
    y = destino;
    peso = w;
    next = nullptr;
}
