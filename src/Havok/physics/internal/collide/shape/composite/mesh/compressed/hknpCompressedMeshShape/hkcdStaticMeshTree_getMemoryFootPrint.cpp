#include "f4_common.h"
#include "havok_base.h"


template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {};

struct hkcdCompressedAabbCodecs_Aabb5BytesCodec { unsigned char m_data[5]; };
struct hkcdCompressedAabbCodecs_Aabb4BytesCodec { unsigned char m_data[4]; };

struct hkcdStaticMeshTreeBaseSection {
    hkArray<hkcdCompressedAabbCodecs_Aabb4BytesCodec> m_nodes;  // +0x00
    char pad10[0x60 - 0x10];
};

struct hkcdStaticMeshTreeBasePrimitive { unsigned char m_indices[4]; };

class hkcdStaticMeshTreeBase {
public:
    struct MemoryStatistics {
        int m_collisionSize;
        int m_geometrySize;
        int m_dataSize;
        int m_totalSize;
    };

    hkArray<hkcdCompressedAabbCodecs_Aabb5BytesCodec> m_nodes;  // +0x00
    char pad10[0x40 - 0x10];
    hkArray<hkcdStaticMeshTreeBaseSection> m_sections;     // +0x40
    hkArray<hkcdStaticMeshTreeBasePrimitive> m_primitives;  // +0x50
    hkArray<unsigned short> m_sharedVerticesIndex;         // +0x60
};

template <class T0, class T1, int B0, int B1>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun { unsigned int m_value; };

template <class CONFIG, class DATA>
class hkcdStaticMeshTree : public hkcdStaticMeshTreeBase {
public:
    int getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics& stats) const;

    hkArray<unsigned int> m_packedVertices;           // +0x70
    hkArray<unsigned __int64> m_sharedVertices;       // +0x80
    hkArray<DATA> m_primitiveDataRuns;                // +0x90
};

// src: PC_PDB_2019 0x1415e6240
template <class CONFIG, class DATA>
int hkcdStaticMeshTree<CONFIG, DATA>::getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics& stats) const {
    stats.m_collisionSize = m_nodes.getSize() * sizeof(hkcdCompressedAabbCodecs_Aabb5BytesCodec);
    for (int i = 0; i < m_sections.getSize(); ++i)
        stats.m_collisionSize += m_sections[i].m_nodes.getSize() * sizeof(hkcdCompressedAabbCodecs_Aabb4BytesCodec);

    stats.m_geometrySize = sizeof(*this);
    stats.m_geometrySize += m_sections.getSize() * sizeof(hkcdStaticMeshTreeBaseSection);
    stats.m_geometrySize += m_primitives.getSize() * sizeof(hkcdStaticMeshTreeBasePrimitive);
    stats.m_geometrySize += m_packedVertices.getSize() * sizeof(unsigned int);
    stats.m_geometrySize += m_sharedVertices.getSize() * sizeof(unsigned __int64);
    stats.m_geometrySize += m_sharedVerticesIndex.getSize() * sizeof(unsigned short);

    stats.m_dataSize = m_primitiveDataRuns.getSize() * sizeof(DATA);
    stats.m_totalSize = stats.m_collisionSize + stats.m_geometrySize + stats.m_dataSize;
    return stats.m_totalSize;
}

template int hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                                hknpCompressedMeshShapeTreeDataRun>::getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics&) const;
