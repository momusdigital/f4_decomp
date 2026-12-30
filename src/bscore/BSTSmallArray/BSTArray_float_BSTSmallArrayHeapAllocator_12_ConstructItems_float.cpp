#include "BSTArray.h"
#include <new>

template<unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() {
        if (capacity & 0x80000000u)
            return storage.local;
        return storage.heap;
    }
};
template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x141b123b0
void BSTArray<float, BSTSmallArrayHeapAllocator<12> >::ConstructItems<const float&>(
    unsigned aiStartIndex, unsigned aiCount, const float& aP0) {
    float* next = static_cast<float*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) float(aP0);
}
