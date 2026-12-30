// Functions of Havok/common/scenedata/mesh/hkxIndexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ab9a50  Havok/common/scenedata/mesh/hkxIndexBuffer.cpp:14
namespace ns_hkxIndexBuffer_getNumTriangles {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkxIndexBuffer
{
public:
    int getNumTriangles() const;

    uint8_t unknown000[0x10];
    int8_t m_indexType;
    uint8_t unknown011[0xf];
    int m_numIndices16;
    uint8_t unknown024[0xc];
    int m_numIndices32;
    uint8_t unknown034[0xc];
};

int hkxIndexBuffer::getNumTriangles() const
{
    int count = m_numIndices16;
    if (count == 0)
        count = m_numIndices32;

    switch (m_indexType)
    {
    case 1:
        return count / 3;
    case 2:
        if (count > 2)
            return count - 2;
        return 0;
    default:
        return 0;
    }
}
}   // namespace ns_hkxIndexBuffer_getNumTriangles

// @f4 0x141ab9a90  Havok/common/scenedata/mesh/hkxIndexBuffer.cpp:41
// src: PC_PDB_2019 0x141ab9a90
// bool hkxIndexBuffer::getTriangleIndices(unsigned int, unsigned int&, unsigned int&, unsigned int&)
// (Havok/Common/SceneData/Mesh/hkxIndexBuffer.cpp): the three vertex indices of a triangle of a list or strip buffer,
// from the 16-bit indices when there are any, else from the 32-bit ones; -1 (and false) for anything else.



// src: Havok (hkArray<T, hkContainerHeapAllocator>, reduced)

// src: PC_PDB_2019 (hkxIndexBuffer)
class hkxIndexBuffer : public hkReferencedObject
{
public:
    enum IndexType
    {
        INDEX_TYPE_INVALID = 0,
        INDEX_TYPE_TRI_LIST = 1,
        INDEX_TYPE_TRI_STRIP = 2,
        INDEX_TYPE_TRI_FAN = 3,
        INDEX_TYPE_MAX_ID = 4
    };

    bool getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut,
                            unsigned int& indexCOut);

    hkEnum<IndexType, signed char> m_indexType;   // 10
    hkArray<unsigned short> m_indices16;          // 18
    hkArray<unsigned int> m_indices32;            // 28
    unsigned int m_vertexBaseOffset;              // 38
    unsigned int m_length;                        // 3c
};

bool hkxIndexBuffer::getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut,
                                        unsigned int& indexCOut)
{
    if (m_indices16.getSize())
    {
        switch (m_indexType)
        {
        case INDEX_TYPE_TRI_LIST:
            {
                unsigned int base = triIndex * 3;
                indexAOut = m_indices16[base];
                indexBOut = m_indices16[base + 1];
                indexCOut = m_indices16[base + 2];
                return true;
            }
        case INDEX_TYPE_TRI_STRIP:
            {
                unsigned int base = triIndex;
                indexAOut = m_indices16[base];
                indexBOut = m_indices16[base + 1];
                indexCOut = m_indices16[base + 2];
                return true;
            }
        default:
            break;
        }
    }
    else if (m_indices32.getSize())
    {
        switch (m_indexType)
        {
        case INDEX_TYPE_TRI_LIST:
            {
                unsigned int base = triIndex * 3;
                indexAOut = m_indices32[base];
                indexBOut = m_indices32[base + 1];
                indexCOut = m_indices32[base + 2];
                return true;
            }
        case INDEX_TYPE_TRI_STRIP:
            {
                unsigned int base = triIndex;
                indexAOut = m_indices32[base];
                indexBOut = m_indices32[base + 1];
                indexCOut = m_indices32[base + 2];
                return true;
            }
        default:
            break;
        }
    }

    indexAOut = (unsigned int)-1;
    indexBOut = (unsigned int)-1;
    indexCOut = (unsigned int)-1;
    return false;
}
