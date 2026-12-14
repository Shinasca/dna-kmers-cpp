#ifndef HASHDOUBLEHASHING_H
#define HASHDOUBLEHASHING_H

#include <string>
#include <vector>

struct KmerEntry {
    std::string kmer;
    int freq;

    KmerEntry(const std::string& k = "", int f = 0);
};

class HashTableDoubleHashing {
private:
    KmerEntry** bins;
    int size;       // Tamano = 4^k
    int num_keys;
    int k_len;
    int ventanasValidas;
    int ventanasOmitidas;

    int hash1(const std::string& key) const;
    int hash2(const std::string& key) const;

public:
    HashTableDoubleHashing(int k = 3);
    ~HashTableDoubleHashing();

    bool insert(const std::string& kmer);
    void contarSecuencia(const std::string& dna);
    int* lookup(const std::string& kmer) const;
    std::vector<KmerEntry> obtenerTodos() const;
    void display() const;

    int getK() const;
    int getSize() const;
    int getNumKeys() const;
};

#endif
