#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cmath>
#include <cctype>
#include <stdexcept>

#include "Utilidades.h"
#include "HashLinearProbing.h"
#include "HashDoubleHashing.h"
#include "MaxHeap.h"
#include "Grafo.h"

using namespace std;

// ============================================================================
// PARTE A: PARSER FASTA
// ============================================================================
void guardarRegistro(const DNASequence& r, HashTableLinearProbing& tabla) {
    if (r.sequence.empty()) throw runtime_error("Registro sin ADN: " + r.id);
    if (tabla.lookup(r.id) != nullptr) throw runtime_error("Identificador repetido: " + r.id);
    tabla.insert(r.id, r.sequence);
}

void cargarFASTA(istream& archivo, HashTableLinearProbing& destino) {
    HashTableLinearProbing temporal;
    DNASequence registro;
    string linea;
    size_t numero = 0;

    while (getline(archivo, linea)) {
        numero++;
        if (numero == 1 && linea.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            linea.erase(0, 3);
        }
        linea = trim(linea);
        if (linea.empty()) continue;

        if (linea[0] == '>') {
            if (!registro.id.empty()) {
                guardarRegistro(registro, temporal);
            }
            istringstream encabezado(linea.substr(1));
            if (!(encabezado >> registro.id)) {
                throw runtime_error("Encabezado sin identificador, linea " + to_string(numero));
            }
            registro.sequence.clear();
        } else {
            if (registro.id.empty()) {
                throw runtime_error("ADN antes del primer encabezado, linea " + to_string(numero));
            }
            for (unsigned char c : linea) {
                if (isspace(c)) continue;
                char base = static_cast<char>(toupper(c));
                if (string("ACGTRYSWKMBDHVN-.?").find(base) == string::npos) {
                    throw runtime_error("Caracter no valido en linea " + to_string(numero));
                }
                registro.sequence += base;
            }
        }
    }

    if (archivo.bad() || !archivo.eof()) throw runtime_error("Error de lectura del FASTA.");
    if (registro.id.empty()) throw runtime_error("El archivo no contiene registros FASTA.");

    guardarRegistro(registro, temporal);
    destino.swapWith(temporal);
}

void cargarRuta(const string& ruta, HashTableLinearProbing& tabla) {
    ifstream archivo(ruta.c_str());
    if (!archivo) throw runtime_error("No se pudo abrir el archivo: " + ruta);
    cargarFASTA(archivo, tabla);
    cout << "[OK] FASTA cargado correctamente.\n";
    tabla.mostrarResumen();
}

// ============================================================================
// UTILIDADES DE ENTRADA DEL MENU
// ============================================================================
struct FinEntrada {};

string leerTexto(const string& pregunta) {
    cout << pregunta;
    string value;
    if (!getline(cin, value)) throw FinEntrada();
    return trim(value);
}

int leerEntero(const string& pregunta, int minimo, int maximo) {
    while (true) {
        istringstream input(leerTexto(pregunta));
        long long n;
        if ((input >> n) && (input >> ws).eof() && n >= minimo && n <= maximo) {
            return static_cast<int>(n);
        }
        cout << "[ERROR] Ingrese un entero entre " << minimo << " y " << maximo << ".\n";
    }
}

double leerBeta() {
    while (true) {
        istringstream input(leerTexto("Ingrese el valor de beta positivo (ej. 1): "));
        double beta;
        if ((input >> beta) && (input >> ws).eof() && isfinite(beta) && beta > 0) {
            return beta;
        }
        cout << "[ERROR] Ingrese un numero positivo y finito.\n";
    }
}

// ============================================================================
// PARTE E: MENU TEXTUAL INTEGRADO
// ============================================================================
int main() {
    HashTableLinearProbing tablaSecuencias;
    HashTableDoubleHashing* tablaKmers = nullptr;
    string idSeleccionado = "";
    const string archivoPorDefecto = "HIV2_ALL_2021_env_DNA.2000 (2).fasta";

    try {
        cout << "==========================================================\n";
        cout << "     MINI SISTEMA DE ANALISIS GENOMICO (HIV / K-MERS)     \n";
        cout << "==========================================================\n";
        cout << "Use la opcion 1 para cargar un archivo FASTA.\n";

        while (true) {
            cout << "\n----------------------------------------------------------\n";
            cout << "Secuencia activa: " << (idSeleccionado.empty() ? "ninguna" : idSeleccionado);
            if (tablaKmers != nullptr) cout << " | k = " << tablaKmers->getK();
            cout << "\n----------------------------------------------------------\n";
            cout << "1. Cargar archivo FASTA \n";
            cout << "2. Ver estado de Tabla Hash 1 y listar todos los IDs\n";
            cout << "3. Buscar y seleccionar secuencia por ID\n";
            cout << "4. Analizar k-mers con Double Hashing \n";
            cout << "5. Consultar frecuencia de un k-mer especifico\n";
            cout << "6. Obtener los N k-mers mas frecuentes con Max-Heap \n";
            cout << "7. Grafo de 2-mers y Matriz de Adyacencia - Khan et al. \n";
            cout << "0. Salir\n";

            int opcion = leerEntero("Seleccione una opcion: ", 0, 7);
            if (opcion == 0) break;

            try {
                if (opcion == 1) {
                    string ruta = leerTexto("Ruta del FASTA (Enter para usar '" + archivoPorDefecto + "'): ");
                    if (ruta.empty()) ruta = archivoPorDefecto;
                    if (ruta.size() >= 2 && ruta.front() == '"' && ruta.back() == '"') {
                        ruta = ruta.substr(1, ruta.size() - 2);
                    }
                    cargarRuta(ruta, tablaSecuencias);
                    idSeleccionado.clear();
                    delete tablaKmers;
                    tablaKmers = nullptr;
                }
                else if (opcion == 2) {
                    if (tablaSecuencias.getNumKeys() == 0) {
                        cout << "[AVISO] No hay secuencias cargadas.\n";
                        continue;
                    }
                    tablaSecuencias.mostrarResumen();
                    tablaSecuencias.listarIDs();
                }
                else if (opcion == 3) {
                    if (tablaSecuencias.getNumKeys() == 0) {
                        cout << "[AVISO] Primero cargue un archivo FASTA (opcion 1).\n";
                        continue;
                    }
                    string id = leerTexto("Ingrese el ID exacto (sin '>'): ");
                    const string* seq = tablaSecuencias.lookup(id);
                    if (seq == nullptr) {
                        cout << "[NO ENCONTRADO] No existe el ID '" << id << "'.\n";
                        continue;
                    }
                    idSeleccionado = id;
                    delete tablaKmers;
                    tablaKmers = nullptr;
                    cout << "[OK] Secuencia seleccionada. Longitud: " << seq->size() << " nt\n";
                    cout << "Inicio del ADN: " << seq->substr(0, 60)
                         << (seq->size() > 60 ? "..." : "") << "\n";
                }
                else if (opcion == 4) {
                    const string* seq = tablaSecuencias.lookup(idSeleccionado);
                    if (seq == nullptr) {
                        cout << "[AVISO] Primero seleccione una secuencia (opcion 3).\n";
                        continue;
                    }
                    int k = leerEntero("Ingrese el valor de k (1 a 8): ", 1, 8);
                    delete tablaKmers;
                    tablaKmers = new HashTableDoubleHashing(k);
                    tablaKmers->contarSecuencia(*seq);
                    tablaKmers->display();
                }
                else if (opcion == 5) {
                    if (tablaKmers == nullptr) {
                        cout << "[AVISO] Primero analice los k-mers (opcion 4).\n";
                        continue;
                    }
                    string patron = leerTexto("Ingrese el k-mer a buscar: ");
                    for (char& c : patron) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
                    int* freq = tablaKmers->lookup(patron);
                    if (freq != nullptr) {
                        cout << "-> Frecuencia de '" << patron << "': " << *freq << "\n";
                    } else {
                        cout << "-> El k-mer '" << patron << "' tiene frecuencia 0 (posible nulomero).\n";
                    }
                }
                else if (opcion == 6) {
                    if (tablaKmers == nullptr || tablaKmers->getNumKeys() == 0) {
                        cout << "[AVISO] Primero analice los k-mers (opcion 4).\n";
                        continue;
                    }
                    int topN = leerEntero("Cuantos patrones mas frecuentes desea mostrar (N)?: ",
                                          1, tablaKmers->getNumKeys());
                    vector<KmerEntry> todos = tablaKmers->obtenerTodos();
                    MaxHeap heap;
                    heap.buildHeap(todos);

                    cout << "\n--- Top " << topN << " (" << tablaKmers->getK()
                         << "-mers) mas frecuentes en " << idSeleccionado << " ---\n";
                    for (int i = 1; i <= topN && !heap.empty(); ++i) {
                        KmerEntry top = heap.extractMax();
                        cout << setw(2) << i << ". " << top.kmer
                             << " -> " << top.freq << " ocurrencias\n";
                    }
                }
                else if (opcion == 7) {
                    const string* seq = tablaSecuencias.lookup(idSeleccionado);
                    if (seq == nullptr) {
                        cout << "[AVISO] Primero seleccione una secuencia (opcion 3).\n";
                        continue;
                    }
                    double beta = leerBeta();
                    ejecutarGrafoKhan(*seq, beta);
                }
            } catch (const exception& e) {
                cout << "[ERROR] " << e.what() << "\n";
            }
        }
    } catch (const FinEntrada&) {
        cout << "\nFin de la entrada.\n";
    }

    delete tablaKmers;
    cout << "Saliendo del sistema...\n";
    return 0;
}

/*
 * ============================================================================
 * REGISTRO DE USO DE HERRAMIENTAS DE IA (PROMPTS DE APOYO)
 * ============================================================================
 *
 * 1. Parser y carga segura del archivo FASTA (modulo permitido con apoyo de IA):
 *    Prompt: "Ayudame a implementar en C++ una funcion cargarFASTA que lea
 *    registros multilinea desde un archivo FASTA, normalice las bases a
 *    mayusculas, ignore espacios o saltos de linea de Windows (\r) y valide
 *    identificadores repetidos o registros vacios sin sobreescribir la tabla
 *    actual si ocurre un error de lectura."
 *
 * 2. Menu textual interactivo y lectura segura de entradas:
 *    Prompt: "Como puedo estructurar un menu textual en C++ usando getline e
 *    istringstream para validar numeros enteros y decimales sin que cin se
 *    bloquee si el usuario ingresa texto invalido o rutas de archivo con
 *    espacios en blanco?"
 *
 * 3. Depuracion de lectura de rutas con espacios:
 *    Prompt: "Al ingresar el nombre de mi archivo FASTA 'HIV2_ALL_2021_env_DNA.2000 (2).fasta'
 *    con cin >>, el programa corta el nombre en el espacio y falla el menu.
 *    Explicame por que ocurre esto con el bufer de entrada y como corregirlo."
 *
 * 4. Comprension de rehashing y memoria dinamica (Tabla Hash 1):
 *    Prompt: "Estoy adaptando la clase de Linear Probing vista en clase con
 *    Entry bins e isDeleted. Explicame como liberar correctamente la memoria
 *    del arreglo antiguo al hacer rehash al siguiente numero primo y evitar
 *    fugas de memoria o copias superficiales."
 *
 * 5. Verificacion matematica del salto en Double Hashing (Tabla Hash 2):
 *    Prompt: "En una tabla hash de tamano 4^k para conteo de k-mers, por que
 *    hacer que la segunda funcion hash devuelva siempre un numero impar
 *    garantiza que se puedan visitar todas las posiciones sin quedar en ciclo?"
 *
 * 6. Comprension de indices en Max-Heap y manejo de empates:
 *    Prompt: "Al adaptar el MaxHeap de clase para trabajar con indices desde 0
 *    y structs (kmer, freq), como debo ajustar la formula de parent(i) y la
 *    comparacion en heapifyDown para desempatar frecuencias iguales por orden
 *    alfabetico?"
 *
 * 7. Depuracion de formato de salida en el Grafo (Khan et al.):
 *    Prompt: "Tengo mi clase Grafo con ListaLados adjlist basada en clase
 *    como puedo formatear la impresion de la matriz de adyacencia 16x16 con
 *    setw y setprecision en C++ para que las columnas queden alineadas en consola?"
 */
