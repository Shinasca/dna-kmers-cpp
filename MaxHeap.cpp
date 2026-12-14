#include "MaxHeap.h"
#include <stdexcept>
#include <utility>

using namespace std;

int MaxHeap::parent(int i) const { return (i - 1) / 2; }
int MaxHeap::left(int i) const { return 2 * i + 1; }
int MaxHeap::right(int i) const { return 2 * i + 2; }

// Prioriza mayor frecuencia; en empate, orden alfabetico ascendente
bool MaxHeap::esMayor(const KmerEntry& a, const KmerEntry& b) const {
    return a.freq > b.freq || (a.freq == b.freq && a.kmer < b.kmer);
}

void MaxHeap::heapifyUp(int i) {
    while (i != 0 && esMayor(heap[i], heap[parent(i)])) {
        swap(heap[i], heap[parent(i)]);
        i = parent(i);
    }
}

void MaxHeap::heapifyDown(int i) {
    int n = static_cast<int>(heap.size());
    int largest = i;
    int L = left(i);
    int R = right(i);

    if (L < n && esMayor(heap[L], heap[largest])) largest = L;
    if (R < n && esMayor(heap[R], heap[largest])) largest = R;

    if (largest != i) {
        swap(heap[i], heap[largest]);
        heapifyDown(largest);
    }
}

void MaxHeap::buildHeap(const vector<KmerEntry>& input) {
    heap = input;
    if (heap.empty()) return;
    for (int i = parent(static_cast<int>(heap.size()) - 1); i >= 0; --i) {
        heapifyDown(i);
    }
}

void MaxHeap::insert(const KmerEntry& item) {
    heap.push_back(item);
    heapifyUp(static_cast<int>(heap.size()) - 1);
}

bool MaxHeap::empty() const { return heap.empty(); }

KmerEntry MaxHeap::extractMax() {
    if (heap.empty()) throw runtime_error("El heap esta vacio.");
    KmerEntry maximo = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        heapifyDown(0);
    }
    return maximo;
}
