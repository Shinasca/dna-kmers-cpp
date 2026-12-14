#include "HashLinearProbing.h"
#include "Utilidades.h"
#include <iostream>
#include <iomanip>
#include <utility>

using namespace std;

Entry::Entry(const string& k, const string& v) {
    key = k;
    value = v;
    isDeleted = false;
}

HashTableLinearProbing::HashTableLinearProbing(int s) : size(s), num_keys(0) {
    bins = new Entry*[size];
    for (int i = 0; i < size; ++i) {
        bins[i] = nullptr;
    }
}

HashTableLinearProbing::~HashTableLinearProbing() {
    for (int i = 0; i < size; ++i) {
        delete bins[i];
    }
    delete[] bins;
}

int HashTableLinearProbing::hashFunction(const string& key) const {
    unsigned long long hash = 0;
    for (size_t i = 0; i < key.length(); ++i) {
        hash = (hash * 31 + static_cast<unsigned char>(key[i])) % size;
    }
    return static_cast<int>(hash);
}

// Redimensiona al siguiente numero primo para reducir el load factor a ~0.5
void HashTableLinearProbing::rehash() {
    int oldSize = size;
    Entry** oldBins = bins;

    int nuevoTamano = siguientePrimo((num_keys + 1) * 2);
    size = nuevoTamano;
    num_keys = 0;
    bins = new Entry*[size];
    for (int i = 0; i < size; ++i) {
        bins[i] = nullptr;
    }

    // Reinsertar solo los elementos activos y liberar memoria anterior
    for (int i = 0; i < oldSize; ++i) {
        if (oldBins[i] != nullptr) {
            if (!oldBins[i]->isDeleted) {
                insert(oldBins[i]->key, oldBins[i]->value);
            }
            delete oldBins[i];
        }
    }
    delete[] oldBins;
}

void HashTableLinearProbing::swapWith(HashTableLinearProbing& other) {
    swap(bins, other.bins);
    swap(size, other.size);
    swap(num_keys, other.num_keys);
}

bool HashTableLinearProbing::insert(const string& key, const string& value) {
    // Si insertar una clave nueva hace que load factor > 1.0, hacemos rehash
    if (lookup(key) == nullptr) {
        double futuroLoadFactor = static_cast<double>(num_keys + 1) / size;
        if (futuroLoadFactor > 1.0) {
            rehash();
        }
    }

    int index = hashFunction(key);
    int count = 0;

    // Linear probing: avanza de 1 en 1 en caso de colision
    while (bins[index] != nullptr && !bins[index]->isDeleted &&
           bins[index]->key != key && count < size) {
        index = (index + 1) % size;
        count++;
    }

    if (count == size) return false;

    if (bins[index] == nullptr || bins[index]->isDeleted) {
        delete bins[index];
        bins[index] = new Entry(key, value);
        num_keys++;
    } else {
        bins[index]->value = value;
    }
    return true;
}

const string* HashTableLinearProbing::lookup(const string& key) const {
    int index = hashFunction(key);
    int count = 0;
    while (bins[index] != nullptr && count < size) {
        if (!bins[index]->isDeleted && bins[index]->key == key) {
            return &(bins[index]->value);
        }
        index = (index + 1) % size;
        count++;
    }
    return nullptr;
}

bool HashTableLinearProbing::remove(const string& key) {
    int index = hashFunction(key);
    int count = 0;
    while (bins[index] != nullptr && count < size) {
        if (!bins[index]->isDeleted && bins[index]->key == key) {
            bins[index]->isDeleted = true;
            num_keys--;
            return true;
        }
        index = (index + 1) % size;
        count++;
    }
    return false;
}

int HashTableLinearProbing::getNumKeys() const { return num_keys; }
int HashTableLinearProbing::getSize() const { return size; }
double HashTableLinearProbing::loadFactor() const {
    return static_cast<double>(num_keys) / size;
}

void HashTableLinearProbing::mostrarResumen() const {
    cout << "\n--- Estado de Tabla Hash 1 (Linear Probing) ---\n";
    cout << "Tamano actual (bins): " << size << "\n";
    cout << "Secuencias almacenadas (num_keys): " << num_keys << "\n";
    cout << "Load Factor actual: " << fixed << setprecision(3) << loadFactor() << "\n";
}

void HashTableLinearProbing::listarIDs() const {
    cout << "\n--- Secuencias en la Tabla Hash 1 ---\n";
    for (int i = 0; i < size; ++i) {
        if (bins[i] != nullptr && !bins[i]->isDeleted) {
            cout << "Bin [" << i << "]: " << bins[i]->key
                 << " (longitud: " << bins[i]->value.length() << " nt)\n";
        }
    }
}
