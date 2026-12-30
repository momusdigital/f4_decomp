#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// src: PC_PDB_2019 0x1415e0ad0

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

template <typename T>
struct MeshArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void reserve(int n)
    {
        int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = capacity * 2;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(T));
        }
    }
};

struct hkGeometry
{
    struct Triangle
    {
        unsigned int m_indices[3];
        unsigned int m_material;
    };

    char m_base[16];                                           // 0x00
    MeshArray<hkVector4f> m_vertices;                          // 0x10
    MeshArray<Triangle> m_triangles;                           // 0x20

    void clear();
};

struct hkGeometryUtils
{
    static void weldVertices(hkGeometry& geometry, float tolerance);
};

struct hknpCompressedMeshShapeTreeDataRun
{
    char m_reserved[0x10];
};

template <typename VertexType, typename SharedVertexType, int VertexBits, int SharedVertexBits>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hkcdStaticMeshTreeBase
{
    struct Section
    {
        char m_reserved[0x60];
    };

    char m_nodes[0x10];                                        // 0x00
    hkVector4f m_domainMin;                                    // 0x10
    hkVector4f m_domainMax;                                    // 0x20
    int m_numPrimitiveKeys;                                    // 0x30
    int m_bitsPerKey;                                          // 0x34
    unsigned int m_maxKeyValue;                                // 0x38
    int m_reserved;                                            // 0x3c
    MeshArray<Section> m_sections;                             // 0x40
    MeshArray<unsigned int> m_primitives;                      // 0x50
};

template <typename Config, typename DataRun>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct CustomGeometryConverter
    {
        char m_reserved[1];
    };

    enum TriangleMaterial
    {
        TRIANGLE_MATERIAL_DEFAULT = 0
    };

    void convertToGeometry(hkGeometry& geometry, CustomGeometryConverter const& gc,
                           bool append, bool weld, TriangleMaterial tm) const;
    void convertToGeometry(int i, hkGeometry& geometry, CustomGeometryConverter const& gc,
                           bool append, bool weld, TriangleMaterial tm) const;

    MeshArray<unsigned int> m_packedVertices;                  // 0x70
    MeshArray<unsigned __int64> m_sharedVertices;              // 0x80
    MeshArray<DataRun> m_primitiveDataRuns;                    // 0x90
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                          hknpCompressedMeshShapeTreeDataRun> MeshTree;

void MeshTree::convertToGeometry(hkGeometry& geometry, CustomGeometryConverter const& gc,
                                 bool append, bool weld, TriangleMaterial tm) const
{
    if (!append)
    {
        geometry.clear();
    }

    geometry.m_triangles.reserve(geometry.m_triangles.getSize() + m_numPrimitiveKeys);
    geometry.m_vertices.reserve(geometry.m_vertices.getSize() + 3 * m_numPrimitiveKeys);

    for (int i = 0; i < m_sections.getSize(); ++i)
    {
        convertToGeometry(i, geometry, gc, true, false, tm);
    }

    if (weld)
    {
        hkGeometryUtils::weldVertices(geometry, 0.0f);
    }
}
