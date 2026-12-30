#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141975370
struct hkgpTriangulatorBase
{
    template <typename Allocator> struct DefaultEdgeData;

    template <typename Data, typename Allocator>
    struct SparseEdgeDataPolicy
    {
        struct EdgeDataBox
        {
            void* m_vertices[2];
            hkUint64 m_hash;
            Data* m_data;

            bool operator==(const EdgeDataBox& other) const
            {
                return m_vertices[0] == other.m_vertices[0] &&
                       m_vertices[1] == other.m_vertices[1];
            }
        };
    };
};

// src: Havok 2014.1.0 SDK
struct hkGeometryProcessing
{
    template <typename Value, typename Allocator>
    class HashTable
    {
    public:
        void remove(int hash, const Value& value);

    private:
        hkArray<Value, Allocator>& lookupBucket(int hash)
        {
            return m_buckets[static_cast<unsigned>(hash) % m_buckets.getSize()];
        }

        hkArray<hkArray<Value, Allocator>, Allocator> m_buckets;
        int m_numItems;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData, hkContainerHeapAllocator>::EdgeDataBox EdgeDataBox;

// src: Havok 2014.1.0 SDK
// src: PC_PDB_2019 0x141975370
template <>
void hkGeometryProcessing::HashTable<EdgeDataBox, hkContainerHeapAllocator>::remove(int hash, const EdgeDataBox& value)
{
    --m_numItems;
    hkArray<EdgeDataBox, hkContainerHeapAllocator>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index >= 0)
        values.removeAt(values.indexOf(value));
}
