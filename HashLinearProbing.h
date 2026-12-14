#ifndef HASHLINEARPROBING_H
#define HASHLINEARPROBING_H

#include <string>

struct Entry {
    std::string key;
    std::string value;
    bool isDeleted;

    Entry(const std::string& k, const std::string& v);
};

class HashTableLinearProbing {
private:
    Entry** bins;
    int size;
    int num_keys;
    static const int DEFAULT_SIZE = 10;

    int hashFunction(const std::string& key) const;
    void rehash();

public:
    HashTableLinearProbing(int s = DEFAULT_SIZE);
    ~HashTableLinearProbing();

    void swapWith(HashTableLinearProbing& other);
    bool insert(const std::string& key, const std::string& value);
    const std::string* lookup(const std::string& key) const;
    bool remove(const std::string& key);

    int getNumKeys() const;
    int getSize() const;
    double loadFactor() const;

    void mostrarResumen() const;
    void listarIDs() const;
};

#endif
