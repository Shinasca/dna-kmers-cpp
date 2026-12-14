#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "HashDoubleHashing.h"
#include <vector>

class MaxHeap {
private:
    std::vector<KmerEntry> heap;

    int parent(int i) const;
    int left(int i) const;
    int right(int i) const;
    bool esMayor(const KmerEntry& a, const KmerEntry& b) const;
    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    MaxHeap() = default;

    void buildHeap(const std::vector<KmerEntry>& input);
    void insert(const KmerEntry& item);
    bool empty() const;
    KmerEntry extractMax();
};

#endif
