#include "Grafo.h"
#include "Utilidades.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

Grafo::Grafo(int n, bool esdirigido) {
    numvertices = n;
    dirigido = esdirigido;
    adjlist = new ListaLados*[n];
    for (int i = 0; i < n; i++) {
        adjlist[i] = nullptr;
    }

    if (n == 16) {
        const string bases = "ACGT";
        for (int i = 0; i < 16; ++i) {
            string e;
            e += bases[i / 4];
            e += bases[i % 4];
            etiquetas.push_back(e);
        }
    }
}

Grafo::~Grafo() {
    if (adjlist != nullptr) {
        for (int i = 0; i < numvertices; i++) {
            ListaLados* curr = adjlist[i];
            while (curr != nullptr) {
                ListaLados* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] adjlist;
    }
}

// Inserta el lado dirigido (x -> y) o acumula su peso si ya existe
void Grafo::agregarLado(int x, int y, double peso) {
    ListaLados* curr = adjlist[x];
    while (curr != nullptr) {
        if (curr->y == y) {
            curr->peso += peso;
            return;
        }
        curr = curr->next;
    }
    ListaLados* nuevo = new ListaLados(x, y, peso);
    nuevo->next = adjlist[x];
    adjlist[x] = nuevo;
}

void Grafo::mostrar_lados(int x) const {
    cout << etiquetas[x] << " (" << x << "): ";
    ListaLados* curr = adjlist[x];
    while (curr != nullptr) {
        cout << "(" << etiquetas[curr->x] << "->" << etiquetas[curr->y]
             << ", w=" << fixed << setprecision(4) << curr->peso << ") --> ";
        curr = curr->next;
    }
    cout << "null\n";
}

void Grafo::imprimirListaAdyacencia() const {
    cout << "\n--- Lista de Adyacencia del Grafo ---\n";
    cout << "Num vertices: " << numvertices
         << " | Es dirigido?: " << (dirigido ? "Si" : "No") << "\n";
    for (int i = 0; i < numvertices; i++) {
        mostrar_lados(i);
    }
}

void Grafo::imprimirMatrizAdyacencia() const {
    vector<vector<double>> matriz(numvertices, vector<double>(numvertices, 0.0));
    for (int i = 0; i < numvertices; i++) {
        ListaLados* curr = adjlist[i];
        while (curr != nullptr) {
            matriz[curr->x][curr->y] = curr->peso;
            curr = curr->next;
        }
    }

    cout << "\n--- Matriz de Adyacencia Ponderada (" << numvertices
         << "x" << numvertices << ") ---\n";
    cout << setw(6) << " ";
    for (int j = 0; j < numvertices; j++) {
        cout << setw(10) << etiquetas[j];
    }
    cout << "\n";

    for (int i = 0; i < numvertices; i++) {
        cout << setw(5) << etiquetas[i] << " ";
        for (int j = 0; j < numvertices; j++) {
            cout << setw(10) << fixed << setprecision(4) << matriz[i][j];
        }
        cout << "\n";
    }
}

// Algoritmo de Khan et al. (2024): 2-mers no solapados y pesos d = 1 / (j - i)^beta
void ejecutarGrafoKhan(const string& secuencia, double beta) {
    vector<int> vertices;
    size_t paresTotales = secuencia.size() / 2;
    size_t paresOmitidos = 0;

    for (size_t i = 0; i + 1 < secuencia.size(); i += 2) {
        int a = codigoBase(secuencia[i]);
        int b = codigoBase(secuencia[i + 1]);
        if (a < 0 || b < 0) {
            vertices.push_back(-1);
            paresOmitidos++;
        } else {
            vertices.push_back(4 * a + b);
        }
    }

    Grafo g(16, true);
    for (size_t i = 0; i < vertices.size(); ++i) {
        if (vertices[i] < 0) continue;
        for (size_t j = i + 1; j < vertices.size(); ++j) {
            if (vertices[j] < 0) continue;
            double peso = 1.0 / pow(static_cast<double>(j - i), beta);
            g.agregarLado(vertices[i], vertices[j], peso);
        }
    }

    cout << "\nPares no solapados: " << paresTotales
         << " | Omitidos por ambiguedad: " << paresOmitidos
         << " | Beta: " << beta << "\n";
    if (secuencia.size() % 2 != 0) {
        cout << "Nota: La ultima base no forma un par y fue omitida.\n";
    }

    g.imprimirMatrizAdyacencia();

    cout << "\nDesea ver tambien la lista de adyacencia? (s/n): ";
    string resp;
    if (getline(cin, resp)) {
        resp = trim(resp);
        if (!resp.empty() && (resp[0] == 's' || resp[0] == 'S')) {
            g.imprimirListaAdyacencia();
        }
    }
}
