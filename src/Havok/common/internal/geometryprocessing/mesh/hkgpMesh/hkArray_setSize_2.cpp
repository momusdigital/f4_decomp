#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkgpTriangulatorBase {
public:
    template <class Allocator>
    struct DefaultEdgeData {};

    template <class Data, class Allocator>
    struct SparseEdgeDataPolicy {
        struct EdgeDataBox {
            hkUint8 storage[32];
        };
    };
};

typedef hkContainerHeapAllocator HeapAllocator;
typedef hkgpTriangulatorBase::DefaultEdgeData<HeapAllocator> DefaultData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<DefaultData, HeapAllocator>::EdgeDataBox EdgeDataBox;
typedef hkArray<EdgeDataBox, HeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x141977900
template void hkArray<EdgeArray, HeapAllocator>::setSize(int size);

