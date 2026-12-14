#include "HashDoubleHashing.h"
#include "Utilidades.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

KmerEntry::KmerEntry(const string& k, int f) : kmer(k), freq(f) {}

HashTableDoubleHashing::HashTableDoubleHashing(int k)
    : num_keys(0), k_len(k), ventanasValidas(0), ventanasOmitidas(0) {
    if (k < 1 || k > 8) throw invalid_argument("k debe estar entre 1 y 8.");
    size = 1;
    for (int i = 0; i < k; ++i) size *= 4; // Formula 4^k

    bins = new KmerEntry*[size];
    for (int i = 0; i < size; ++i) {
        bins[i] = nullptr;
    }
}

HashTableDoubleHashing::~HashTableDoubleHashing() {
    for (int i = 0; i < size; ++i) {
        delete bins[i];
    }
    delete[] bins;
}

int HashTableDoubleHashing::hash1(const string& key) const {
    unsigned long long hash = 0;
    for (char c : key) {
        hash = (hash * 31 + static_cast<unsigned char>(c)) % size;
    }
    return static_cast<int>(hash);
}

// Devuelve siempre un numero impar: al ser size = 4^k (potencia de 2),
// gcd(h2, size) = 1 y se recorren todas las casillas sin ciclos infinitos
int HashTableDoubleHashing::hash2(const string& key) const {
    unsigned long long hash = 0;
    for (char c : key) {
        hash = (hash * 37 + static_cast<unsigned char>(c));
    }
    int mitad = size / 2;
    if (mitad == 0) return 1;
    return static_cast<int>((hash % mitad) * 2 + 1);
}

bool HashTableDoubleHashing::insert(const string& kmer) {
    int h1 = hash1(kmer);
    int h2 = hash2(kmer);

    for (int i = 0; i < size; ++i) {
        int index = (h1 + i * h2) % size;
        if (bins[index] == nullptr) {
            bins[index] = new KmerEntry(kmer, 1);
            num_keys++;
            return true;
        }
        if (bins[index]->kmer == kmer) {
            bins[index]->freq++;
            return true;
        }
    }
    return false;
}

// Ventana deslizante de tamano k con desplazamiento de 1 caracter
void HashTableDoubleHashing::contarSecuencia(const string& dna) {
    ventanasValidas = 0;
    ventanasOmitidas = 0;
    size_t run = 0;

    for (size_t i = 0; i < dna.size(); ++i) {
        run = (codigoBase(dna[i]) >= 0) ? run + 1 : 0;
        if (i + 1 < static_cast<size_t>(k_len)) continue;

        if (run >= static_cast<size_t>(k_len)) {
            insert(dna.substr(i + 1 - k_len, k_len));
            ventanasValidas++;
        } else {
            ventanasOmitidas++;
        }
    }
}

int* HashTableDoubleHashing::lookup(const string& kmer) const {
    int h1 = hash1(kmer);
    int h2 = hash2(kmer);

    for (int i = 0; i < size; ++i) {
        int index = (h1 + i * h2) % size;
        if (bins[index] == nullptr) return nullptr;
        if (bins[index]->kmer == kmer) return &(bins[index]->freq);
    }
    return nullptr;
}

vector<KmerEntry> HashTableDoubleHashing::obtenerTodos() const {
    vector<KmerEntry> lista;
    lista.reserve(num_keys);
    for (int i = 0; i < size; ++i) {
        if (bins[i] != nullptr) {
            lista.push_back(*bins[i]);
        }
    }
    return lista;
}

void HashTableDoubleHashing::display() const {
    cout << "\n--- Tabla Hash 2 (Double Hashing, k=" << k_len
         << ", bins=" << size << ", unicos=" << num_keys << ") ---\n";
    cout << "Ventanas validas: " << ventanasValidas
         << " | Omitidas (ambiguedades/huecos): " << ventanasOmitidas << "\n";
    for (int i = 0; i < size; ++i) {
        if (bins[i] != nullptr) {
            cout << "Bin [" << setw(4) << i << "]: " << bins[i]->kmer
                 << " -> " << bins[i]->freq << "\n";
        }
    }
}

int HashTableDoubleHashing::getK() const { return k_len; }
int HashTableDoubleHashing::getSize() const { return size; }
int HashTableDoubleHashing::getNumKeys() const { return num_keys; }
