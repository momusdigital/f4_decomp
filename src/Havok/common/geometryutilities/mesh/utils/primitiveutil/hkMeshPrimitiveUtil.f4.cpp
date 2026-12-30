// Functions of Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkMeshVertexBuffer.h"
#include "types/hkMeshMaterial.h"
#include "types/hkMeshBoneIndexMapping.h"

// @f4 0x141ffee70  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:232
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshSection_ushort {
// src: PC_PDB_2019 0x141ffee70
// Havok/Common/GeometryUtilities/Mesh/Utils/PrimitiveUtil/hkMeshPrimitiveUtil.cpp


struct hkMeshSection
{
    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    hkEnum<PrimitiveType, hkUint8> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, hkUint8> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    const hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshPrimitiveUtil
{
public:
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& alloc);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType type, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType type, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint16>& indicesOut);
};

void hkMeshPrimitiveUtil::appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint16>& indicesOut)
{
    switch (section.m_indexType)
    {
        case hkMeshSection::INDEX_TYPE_NONE:
        {
            appendTriangleIndices(section.m_primitiveType, section.m_numIndices, section.m_vertexStartIndex, indicesOut, hkContainerHeapAllocator::s_alloc);
            break;
        }
        case hkMeshSection::INDEX_TYPE_UINT16:
        {
            const hkMeshSection::PrimitiveType primType = section.m_primitiveType;
            if (primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST || primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP)
            {
                appendTriangleIndices16(section.m_primitiveType, (const hkUint16*)section.m_indices, section.m_numIndices, 0, indicesOut);
            }
            break;
        }
        case hkMeshSection::INDEX_TYPE_UINT32:
        {
            const hkMeshSection::PrimitiveType primType = section.m_primitiveType;
            if (primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST || primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP)
            {
                hkLocalArray<hkUint32> indices32(section.m_numIndices);
                appendTriangleIndices32(section.m_primitiveType, (const hkUint32*)section.m_indices, section.m_numIndices, 0, indices32);
                for (int i = 0; i < section.m_numIndices; i++)
                {
                    indicesOut.pushBack(hkUint16(indices32[i]));
                }
            }
            break;
        }
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshSection_ushort

// @f4 0x141fff0c0  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:292
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshSection_uint {
// src: PC_PDB_2019 0x141fff0c0
// Havok/Common/GeometryUtilities/Mesh/Utils/PrimitiveUtil/hkMeshPrimitiveUtil.cpp


struct hkMeshSection
{
    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    hkEnum<PrimitiveType, hkUint8> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, hkUint8> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    const hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshPrimitiveUtil
{
public:
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& alloc);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType type, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType type, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint32>& indicesOut);
};

void hkMeshPrimitiveUtil::appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint32>& indicesOut)
{
    switch (section.m_indexType)
    {
        case hkMeshSection::INDEX_TYPE_NONE:
        {
            appendTriangleIndices(section.m_primitiveType, section.m_numIndices, section.m_vertexStartIndex, indicesOut);
            break;
        }
        case hkMeshSection::INDEX_TYPE_UINT16:
        {
            const hkMeshSection::PrimitiveType primType = section.m_primitiveType;
            if (primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST || primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP)
            {
                hkLocalArray<hkUint16> indices16(section.m_numIndices);
                appendTriangleIndices16(section.m_primitiveType, (const hkUint16*)section.m_indices, section.m_numIndices, 0, indices16);
                for (int i = 0; i < section.m_numIndices; i++)
                {
                    indicesOut.pushBack(indices16[i]);
                }
            }
            break;
        }
        case hkMeshSection::INDEX_TYPE_UINT32:
        {
            const hkMeshSection::PrimitiveType primType = section.m_primitiveType;
            if (primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST || primType == hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP)
            {
                appendTriangleIndices32(section.m_primitiveType, (const hkUint32*)section.m_indices, section.m_numIndices, 0, indicesOut);
            }
            break;
        }
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshSection_uint
