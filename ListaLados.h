#ifndef LISTALADOS_H
#define LISTALADOS_H

class ListaLados {
public:
    int x;
    int y;
    double peso;
    ListaLados* next;

    ListaLados();
    ListaLados(int origen, int destino, double w);
};

#endif
