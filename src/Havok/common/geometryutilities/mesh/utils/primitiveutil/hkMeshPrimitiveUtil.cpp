// Functions of Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkMeshVertexBuffer.h"
#include "types/hkMeshMaterial.h"
#include "types/hkMeshBoneIndexMapping.h"

// @f4 0x141ffe7c0  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:32
int hkMeshPrimitiveUtil_calculateNumIndices(int kind, int value)
{
    switch (kind)
    {
    case 1:
        return value;
    case 2:
        return value + value;
    case 3:
        return value + value * 2;
    case 4:
        return value + 2;
    default:
        return 0;
    }
}

// @f4 0x141ffe7f0  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:47
int32_t hkMeshPrimitiveUtil_calculateNumPrimitives(uint32_t op, int32_t value)
{
    switch (op)
    {
    case 1:
        return value;
    case 2:
        return value / 2;
    case 3:
        return value / 3;
    case 4:
        return value - 2;
    default:
        return 0;
    }
}

// @f4 0x141ffe830  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:61
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkArrayBase {
// src: PC_PDB_2019 0x141ffe830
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

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection::PrimitiveType primType, int numVertices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& a)
{
    switch (primType)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint16* dst = indicesOut._expandBy(a, numVertices);
            for (int i = 0; i < numVertices; i++)
            {
                *dst++ = hkUint16(i + indexBase);
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            const int numTriangles = numVertices - 2;
            hkUint16* dst = indicesOut._expandBy(a, numTriangles * 3);
            for (int i = 2; i < numVertices; i++)
            {
                *dst++ = hkUint16(indexBase + i - 2);
                if ((i & 1) == 0)
                {
                    *dst++ = hkUint16(indexBase + i - 1);
                    *dst++ = hkUint16(indexBase + i);
                }
                else
                {
                    *dst++ = hkUint16(indexBase + i);
                    *dst++ = hkUint16(indexBase + i - 1);
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkArrayBase

// @f4 0x141ffe970  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:99
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_PrimitiveType_uint {
// src: PC_PDB_2019 0x141ffe970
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

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection::PrimitiveType primType, int numVertices, int indexBase, hkArray<hkUint32>& indicesOut)
{
    switch (primType)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint32* dst = indicesOut.expandBy(numVertices);
            for (int i = 0; i < numVertices; i++)
            {
                *dst++ = hkUint16(i + indexBase);
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            const int numTriangles = numVertices - 2;
            hkUint32* dst = indicesOut.expandBy(numTriangles * 3);
            for (int i = 2; i < numVertices; i++)
            {
                *dst++ = hkUint32(indexBase + i - 2);
                if ((i & 1) == 0)
                {
                    *dst++ = hkUint32(indexBase + i - 1);
                    *dst++ = hkUint32(indexBase + i);
                }
                else
                {
                    *dst++ = hkUint32(indexBase + i);
                    *dst++ = hkUint32(indexBase + i - 1);
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_PrimitiveType_uint

// @f4 0x141ffeac0  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:139
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices16 {
// src: PC_PDB_2019 0x141ffeac0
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

// hkString::memCpy; the symbol map files this address under hkString::memSet (identical code was folded).
void hkString_memCpy(void* dst, const void* src, int numBytes);

void hkMeshPrimitiveUtil::appendTriangleIndices16(hkMeshSection::PrimitiveType primType, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut)
{
    switch (primType)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint16* dst = indicesOut.expandBy(numIndices);
            if (indexBase == 0)
            {
                hkString_memCpy(dst, srcIndices, numIndices * int(sizeof(hkUint16)));
            }
            else
            {
                for (int i = 0; i < numIndices; i++)
                {
                    dst[i] = hkUint16(srcIndices[i] + indexBase);
                }
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            // Each strip triangle becomes a list triangle; odd triangles swap two indices to keep the winding.
            const int numTriangles = numIndices - 2;
            hkUint16* dst = indicesOut.expandBy(numTriangles * 3);
            for (int i = 2; i < numIndices; i++)
            {
                *dst++ = hkUint16(srcIndices[i - 2] + indexBase);
                if ((i & 1) == 0)
                {
                    *dst++ = hkUint16(srcIndices[i - 1] + indexBase);
                    *dst++ = hkUint16(srcIndices[i] + indexBase);
                }
                else
                {
                    *dst++ = hkUint16(srcIndices[i] + indexBase);
                    *dst++ = hkUint16(srcIndices[i - 1] + indexBase);
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices16

// @f4 0x141ffec70  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:185
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices32 {
// src: PC_PDB_2019 0x141ffec70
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

void hkMeshPrimitiveUtil::appendTriangleIndices32(hkMeshSection::PrimitiveType primType, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut)
{
    switch (primType)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint32* dst = indicesOut.expandBy(numIndices);
            if (indexBase == 0)
            {
                hkString::memCpy4(dst, srcIndices, numIndices);
            }
            else
            {
                for (int i = 0; i < numIndices; i++)
                {
                    dst[i] = srcIndices[i] + indexBase;
                }
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            // Each strip triangle becomes a list triangle; odd triangles swap two indices to keep the winding.
            const int numTriangles = numIndices - 2;
            hkUint32* dst = indicesOut.expandBy(numTriangles * 3);
            for (int i = 2; i < numIndices; i++)
            {
                *dst++ = srcIndices[i - 2] + indexBase;
                if ((i & 1) == 0)
                {
                    *dst++ = srcIndices[i - 1] + indexBase;
                    *dst++ = srcIndices[i] + indexBase;
                }
                else
                {
                    *dst++ = srcIndices[i] + indexBase;
                    *dst++ = srcIndices[i - 1] + indexBase;
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices32

// @f4 0x141fff300  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:355
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, unsigned char, void*);
    virtual void vf6(void*);
};

void hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshSection(void*, void*);

void hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshShape(Object* apArg1, void* apArg2, void* apArg3)
{
    unsigned char tmp[64];
    apArg1->vf5(apArg2, 1, tmp);
    hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshSection(tmp, apArg3);
    apArg1->vf6(tmp);
}

// @f4 0x141fff390  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:432
namespace ns_hkMeshPrimitiveUtil_copyPrimitives {
struct hkMeshSection {
    enum PrimitiveType { INVALID, POINTS, LINES, TRIANGLES, STRIP };
    enum MeshSectionIndexType { NONE, INDEX16, INDEX32 };
};

struct Triangle {
    int a, b, c;
    bool contains(int value) const { return value == a || value == b || value == c; }
};

struct IndexReader {
    const void* data;
    hkMeshSection::MeshSectionIndexType format;
    hkMeshSection::PrimitiveType srcPrimitiveType;
    Triangle src;
    int cursor;
    int readPrimitives;
    int next() {
        if (!data) return cursor++;
        if (format == hkMeshSection::INDEX16) return static_cast<const unsigned short*>(data)[cursor++];
        return static_cast<const int*>(data)[cursor++];
    }
};

struct IndexWriter {
    void* data;
    hkMeshSection::MeshSectionIndexType format;
    hkMeshSection::PrimitiveType dstPrimitiveType;
    Triangle previous;
    int cursor;
    int writtenPrimitives;
    void append(int value) {
        if (data) {
            if (format == hkMeshSection::INDEX16)
                static_cast<unsigned short*>(data)[cursor++] = static_cast<unsigned short>(value);
            else
                static_cast<int*>(data)[cursor++] = value;
        }
    }
};

struct hkMeshPrimitiveUtil {
    static void copyPrimitives(const void*, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int, void*, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int);
};

// src: PC_PDB_2019 0x141fff390
void hkMeshPrimitiveUtil::copyPrimitives(const void* srcIndexPtr, hkMeshSection::PrimitiveType srcPrimitiveType,
    hkMeshSection::MeshSectionIndexType srcIndexType, int numPrimitives, void* dstIndexPtr,
    hkMeshSection::PrimitiveType dstPrimitiveType, hkMeshSection::MeshSectionIndexType dstIndexType, int baseIndexOffset)
{
    IndexReader reader = {srcIndexPtr, srcIndexType, srcPrimitiveType, {-1,-1,-1}, 0, 0};
    IndexWriter writer = {dstIndexPtr, dstIndexType, dstPrimitiveType, {-1,-1,-1}, 0, 0};
    for (int i = 0; i < numPrimitives; ++i) {
        switch (reader.srcPrimitiveType) {
        case hkMeshSection::TRIANGLES:
            reader.src.a = reader.next();
            reader.src.b = reader.next();
            reader.src.c = reader.next();
            break;
        case hkMeshSection::STRIP:
            if (reader.src.a < 0) {
                reader.src.a = reader.next();
                reader.src.b = reader.next();
                reader.src.c = reader.next();
            } else {
                reader.src.a = reader.src.b;
                reader.src.b = reader.src.c;
                reader.src.c = reader.next();
                if (reader.readPrimitives & 1) {
                    int swap = reader.src.b;
                    reader.src.b = reader.src.c;
                    reader.src.c = swap;
                }
            }
            break;
        case hkMeshSection::LINES:
            reader.src.a = reader.next();
            reader.src.b = reader.next();
            reader.src.c = reader.src.b;
            break;
        case hkMeshSection::POINTS:
            reader.src.a = reader.next();
            reader.src.b = reader.src.a;
            reader.src.c = reader.src.a;
            break;
        }
        ++reader.readPrimitives;
        const int third = reader.src.c + baseIndexOffset;
        const int second = reader.src.b + baseIndexOffset;
        const int first = reader.src.a + baseIndexOffset;
        switch (writer.dstPrimitiveType) {
        case hkMeshSection::STRIP:
            if (writer.previous.a < 0) {
                writer.append(first);
                writer.append(second);
                writer.append(third);
            } else {
                if (!writer.previous.contains(first)) writer.append(first);
                else if (!writer.previous.contains(second)) writer.append(second);
                else writer.append(third);
            }
            break;
        case hkMeshSection::TRIANGLES:
            writer.append(first);
            writer.append(second);
            writer.append(third);
            break;
        case hkMeshSection::LINES:
            writer.append(first);
            writer.append(second);
            break;
        case hkMeshSection::POINTS:
            writer.append(first);
            break;
        }
        writer.previous.a = first;
        writer.previous.b = second;
        writer.previous.c = third;
        ++writer.writtenPrimitives;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_copyPrimitives

// @f4 0x141fff6e0  Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil.cpp:448
namespace ns_hkMeshPrimitiveUtil_copyAndRemapPrimitives {
struct hkMeshSection {
  enum PrimitiveType {
    Unknown,
    PointList,
    LineList,
    TriangleList,
    TriangleStrip
  };
  enum MeshSectionIndexType { Unindexed, Index16, Index32 };
};
class hkMeshPrimitiveUtil {
public:
  static void copyAndRemapPrimitives(const void *, hkMeshSection::PrimitiveType,
                                     hkMeshSection::MeshSectionIndexType, int,
                                     void *, hkMeshSection::PrimitiveType,
                                     hkMeshSection::MeshSectionIndexType,
                                     const int *);
  struct PrimitiveProvider {
    int m_a, m_b, m_c;
    const hkMeshSection::PrimitiveType m_primitiveType;
    const hkMeshSection::MeshSectionIndexType m_indexType;
    int m_bufferIdx, m_primitiveIdx;
    unsigned char *m_ptr;
    PrimitiveProvider(const void *indices, hkMeshSection::PrimitiveType type,
                      hkMeshSection::MeshSectionIndexType width)
        : m_a(-1), m_b(-1), m_c(-1), m_primitiveType(type), m_indexType(width),
          m_bufferIdx(0), m_primitiveIdx(0), m_ptr((unsigned char *)indices) {}

    __forceinline int readIndex() {
      if (!m_ptr)
        return m_bufferIdx++;
      if (m_indexType == hkMeshSection::Index16)
        return reinterpret_cast<unsigned short *>(m_ptr)[m_bufferIdx++];
      return reinterpret_cast<int *>(m_ptr)[m_bufferIdx++];
    }
    __forceinline void writeIndex(int value) {
      if (!m_ptr)
        return;
      if (m_indexType == hkMeshSection::Index16)
        reinterpret_cast<unsigned short *>(m_ptr)[m_bufferIdx++] =
            static_cast<unsigned short>(value);
      else
        reinterpret_cast<int *>(m_ptr)[m_bufferIdx++] = value;
    }
    __forceinline void readPrimitive() {
      switch (m_primitiveType) {
      case hkMeshSection::PointList:
        m_a = readIndex();
        m_b = m_a;
        m_c = m_a;
        break;
      case hkMeshSection::LineList:
        m_a = readIndex();
        m_b = readIndex();
        m_c = m_b;
        break;
      case hkMeshSection::TriangleStrip:
        if (m_a < 0) {
          m_a = readIndex();
          m_b = readIndex();
          m_c = readIndex();
        } else {
          m_a = m_b;
          m_b = m_c;
          m_c = readIndex();
          if (m_primitiveIdx & 1) {
            int swap = m_b;
            m_b = m_c;
            m_c = swap;
          }
        }
        break;
      case hkMeshSection::TriangleList:
        m_a = readIndex();
        m_b = readIndex();
        m_c = readIndex();
        break;
      }
      ++m_primitiveIdx;
    }
    __forceinline void writePrimitive(int x, int y, int z) {
      switch (m_primitiveType) {
      case hkMeshSection::PointList:
        writeIndex(x);
        break;
      case hkMeshSection::LineList:
        writeIndex(x);
        writeIndex(y);
        break;
      case hkMeshSection::TriangleStrip:
        if (m_a < 0) {
          writeIndex(x);
          writeIndex(y);
          writeIndex(z);
        } else {
          if (x != m_a && x != m_b && x != m_c)
            writeIndex(x);
          else if (y != m_a && y != m_b && y != m_c)
            writeIndex(y);
          else
            writeIndex(z);
        }
        break;
      case hkMeshSection::TriangleList:
        writeIndex(x);
        writeIndex(y);
        writeIndex(z);
        break;
      }
      m_a = x;
      m_b = y;
      m_c = z;
      ++m_primitiveIdx;
    }
  };
};

// src: PC_PDB_2019 0x141fff6e0
void hkMeshPrimitiveUtil::copyAndRemapPrimitives(
    const void *srcIndexPtr, hkMeshSection::PrimitiveType srcPrimitiveType,
    hkMeshSection::MeshSectionIndexType srcIndexType, int numPrimitives,
    void *dstIndexPtr, hkMeshSection::PrimitiveType dstPrimitiveType,
    hkMeshSection::MeshSectionIndexType dstIndexType,
    const int *dstFromSrcIndexRemapTable) {
  PrimitiveProvider src(srcIndexPtr, srcPrimitiveType, srcIndexType);
  PrimitiveProvider dst(dstIndexPtr, dstPrimitiveType, dstIndexType);
  for (int pi = 0; pi < numPrimitives; ++pi) {
    src.readPrimitive();
    int vidxA = dstFromSrcIndexRemapTable[src.m_a];
    int vidxB = dstFromSrcIndexRemapTable[src.m_b];
    int vidxC = dstFromSrcIndexRemapTable[src.m_c];
    dst.writePrimitive(vidxA, vidxB, vidxC);
  }
}
}   // namespace ns_hkMeshPrimitiveUtil_copyAndRemapPrimitives
