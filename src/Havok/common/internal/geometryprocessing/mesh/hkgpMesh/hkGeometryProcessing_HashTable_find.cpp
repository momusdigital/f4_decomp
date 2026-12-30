#include "hkPlanarPrelude.h"
class hkgpTriangulatorBase {
public:
 template<class Allocator> struct DefaultEdgeData;
 template<class Data,class Allocator> struct SparseEdgeDataPolicy {
     struct EdgeDataBox {
         void* m_vertices[2];
         unsigned __int64 m_hash;
         Data* m_data;
         unsigned int getHash() const { return static_cast<unsigned int>(m_hash); }
         bool operator==(const EdgeDataBox& other) const {
             return m_vertices[0]==other.m_vertices[0] && m_vertices[1]==other.m_vertices[1];
         }
     };
 };
};
namespace hkGeometryProcessing {
template<class T,class Allocator> class HashTable {
public:
 hkArray<hkArray<T,Allocator>,Allocator> m_buckets;
 int m_numItems;
 T* find(const T& value);
};
// src: PC_PDB_2019 0x14196b0b0
template<>
hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox*
HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>::find(const hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox& value) {
 int bucketIndex = value.getHash() % m_buckets.getSize();
 hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>& bucket=m_buckets[bucketIndex];
 int index=bucket.indexOf(value);
 return index==-1 ? 0 : &bucket[index];
}
}

