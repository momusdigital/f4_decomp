#include "f4_common.h"
#include "hkPlanarPrelude.h"
class hkgpTriangulatorBase {
public:
    template<class Allocator> struct DefaultEdgeData;
    template<class Data, class Allocator> struct SparseEdgeDataPolicy {
        struct EdgeDataBox {
            void* m_vertices[2];
            hkUint64 m_hash;
            Data* m_data;
        };
    };
};
class hkGeometryProcessing {
public:
    template<class T, class Allocator> class HashTable {
    public:
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numItems;
        void setBucketsCount(int size);
    };
};
// src: PC_PDB_2019 0x141976580
template<> void hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, hkContainerHeapAllocator>::setBucketsCount(int size) {
    m_buckets.clear();
    m_numItems = 0;
    m_buckets.setSize(size);
    for (int i = 0; i < size; ++i) m_buckets[i].clear();
}
