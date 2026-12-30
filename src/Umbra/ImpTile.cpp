// Functions of Umbra/ImpTile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <stdlib.h>
#include <emmintrin.h>
#include <string.h>
#include <float.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1428a42e0
// Umbra_ImpTile_getNumCells: word getter at offset 0x34.
// src: reasoned â€” movzx of a 16-bit field.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
    unsigned short p30, p32;
    unsigned short value34;
};

unsigned short Umbra_ImpTile_getNumCells(Self* self) {
    return self->value34;
}

// @f4 0x1428e3c10
namespace ns_Umbra_ImpTile_getAccurateFindDataSize {
struct Object {
    char pad00[0x44];
    uint32_t count;   // 44
    char pad48[4];
    uint32_t pairs;   // 4C
};

// Size in bytes of count + 2*pairs 8-byte entries.
size_t Umbra_ImpTile_getAccurateFindDataSize(Object* object)
{
    return (object->count + object->pairs * static_cast<size_t>(2)) * 8;
}
}   // namespace ns_Umbra_ImpTile_getAccurateFindDataSize

// @f4 0x1428e3c20
namespace ns_Umbra_ImpTile_getBSPTriangles {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1* Umbra_ImpTile_getBSPTriangles(Object* apThis, Arg1* apArg1)
{
	unsigned int u402 = apThis->u40;
	apArg1->p0 = apThis;
	apArg1->uc = 8;
	apArg1->u8 = u402;
	apArg1->u10 = 0xffffffff;
	return apArg1;
}
}   // namespace ns_Umbra_ImpTile_getBSPTriangles

// @f4 0x1428e3c50
void* Umbra_ImpTile_getBase(void* self) {
    return self;
}

// @f4 0x1428e3c60
namespace ns_Umbra_ImpTile_getCellIndex {
namespace Umbra
{
class Vector3
{
public:
    float x;
    float y;
    float z;
};

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;
};

// Packed 64-bit view-tree node stored in the tile payload:
// bits  0..29: splitting plane index
// bit      30: near child is a cell (otherwise a child node)
// bit      31: far child is a cell (otherwise a child node)
// bits 32..47: near child index (0xffff = invalid / no cell)
// bits 48..63: far child index (0xffff = invalid / no cell)
struct ViewTreeNode
{
    uint64_t data;

    int getPlaneIndex() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) & 0x3fffffffu);
    }

    // Q14: returning the low flags word while shifting the high child pair in place
    // keeps the node word in rax, flags in ecx, and the sign-extended node index in rcx.
    uint32_t popFlags()
    {
        uint32_t flags = static_cast<uint32_t>(data);
        data >>= 32;
        return flags;
    }

    int getNearChild() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) & 0xffffu);
    }

    int getFarChild() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) >> 16);
    }
};

static inline bool isNearCell(uint32_t flags)
{
    return (flags & (1u << 30)) != 0;
}

static inline bool isFarCell(uint32_t flags)
{
    return (flags & (1u << 31)) != 0;
}

// Q14: explicit accumulation order evaluates the x term first into xmm2.
static inline float dot3(const Vector3& a, const Vector4& b)
{
    float d = a.x * b.x;
    d += a.y * b.y;
    d += a.z * b.z;
    return d;
}

class ImpTile
{
public:
    uint8_t unk00[0x40];
    uint32_t m_viewTreeNodesOffset;  // +0x40: byte offset from tile base to ViewTreeNode array
    uint32_t m_viewTreeNodeCount;    // +0x44
    uint32_t m_viewTreePlanesOffset; // +0x48: byte offset from tile base to Vector4 plane array
    uint32_t m_viewTreePlaneCount;   // +0x4c

    uint32_t getNodeData(int lutIndex) const;
    int findCell(int lutIndex, const Vector3& pos) const; // src: reasoned
};

// Look up the cell for a cell-map LUT entry; when the entry's high bit is set,
// traverse the tile's view tree from that root node using the query position.
int ImpTile::findCell(int lutIndex, const Vector3& pos) const
{
    uint32_t cell = getNodeData(lutIndex);
    if (static_cast<int>(cell) >= 0)
        return static_cast<int>(cell);
    if (cell == 0xffffffffu)
        return -1;

    int node = static_cast<int>(cell & 0x7fffffffu);
    const uint8_t* bytes = reinterpret_cast<const uint8_t*>(this);
    const Vector4* planes = reinterpret_cast<const Vector4*>(bytes + m_viewTreePlanesOffset);

    for (;;)
    {
        // Q14: right-associated byte offset keeps the nodes offset in r9 and adds this on load.
        ViewTreeNode nd = *reinterpret_cast<const ViewTreeNode*>(
            bytes + (m_viewTreeNodesOffset + static_cast<int64_t>(node) * 8));
        int planeIdx = nd.getPlaneIndex();
        float dist = dot3(pos, planes[planeIdx]) + planes[planeIdx].w;
        uint32_t flags = nd.popFlags();

        if (dist < 0.0f)
        {
            if (isNearCell(flags))
                return nd.getNearChild() == 0xffff ? -1 : nd.getNearChild();
            node = nd.getNearChild();
        }
        else
        {
            if (isFarCell(flags))
                return nd.getFarChild() == 0xffff ? -1 : nd.getFarChild();
            node = nd.getFarChild();
        }
    }
}
}
}   // namespace ns_Umbra_ImpTile_getCellIndex

// @f4 0x1428e3d50
namespace ns_Umbra_ImpTile_getCellMap {
namespace Umbra
{
class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class BitDataArray : public DataArray
{
 public:
    BitDataArray(const DataArray& array, int bitOffset, int width) : DataArray(array), m_bitOffset(bitOffset), m_width(width)
    {
    }

    int m_bitOffset;
    int m_width;
};

class ImpTile
{
 private:
    BitDataArray getCellMap() const;

    unsigned char m_header[0x20];
    DataPtr m_cellMap;
};

// src: PDB 1.10.155 0x1428e3d50 (Umbra::ImpTile::getCellMap)
BitDataArray ImpTile::getCellMap() const
{
    return BitDataArray(DataArray(this, m_cellMap, 4, -1), 0, -1);
}
}
}   // namespace ns_Umbra_ImpTile_getCellMap

// @f4 0x1428e3e70
namespace ns_Umbra_ImpTile_getNodeData {
namespace Umbra
{

struct RelativeOffset
{
    uint32_t m_offset;

    inline bool isNull() const { return m_offset == 0; }
};

class ImpTile
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint32_t m_flags;
    uint32_t m_treeDataOffset;
    RelativeOffset m_cellMapOffset;

    uint32_t getNodeData(int index) const; // src: reasoned (Umbra::ImpTile cell-map entry lookup; sibling of ImpTile::getCellMap 0x1428e3d50, called by 0x1428e3c60 and 0x142903700)
};

// Shared Umbra bit-stream helper (kept out-of-line at 0x1428e4610, 116 bytes).
static inline uint32_t readBits(const uint32_t* words, int bitOffset, unsigned int width)
{
    unsigned int wordIndex = static_cast<unsigned int>(bitOffset >> 5);
    int shift = bitOffset & 31;
    uint32_t lo = words[wordIndex] >> shift;
    uint32_t hi = (words[wordIndex + 1] << (32 - shift)) & ~((1u << (31 - shift)) - 1);
    return (lo | hi) & ((1u << width) - 1);
}

uint32_t ImpTile::getNodeData(int index) const
{
    RelativeOffset cellMapOffset = m_cellMapOffset;
    if (cellMapOffset.isNull())
        return 0xffffffffu;

    unsigned int width = m_flags & 31;
    const uint32_t* words = reinterpret_cast<const uint32_t*>(
        reinterpret_cast<const uint8_t*>(this) + cellMapOffset.m_offset);
    int bitPosition = static_cast<int>(width) * index;
    uint64_t window = *reinterpret_cast<const uint64_t*>(words + (static_cast<int64_t>(bitPosition) >> 5));
    uint32_t value = readBits(reinterpret_cast<const uint32_t*>(&window), bitPosition & 31, width);

    uint32_t fieldMask = (1u << width) - 1;
    if (value & (1u << (width - 1)))
    {
        if (value == fieldMask)
            value = 0xffffffffu;
        else
            value = (value & (fieldMask >> 1)) | 0x80000000u;
    }
    return value;
}

}
}   // namespace ns_Umbra_ImpTile_getNodeData

// @f4 0x1428e4530
namespace ns_Umbra_ImpTile_getViewTreeDataSize {
namespace Umbra
{
int Umbra_KDTree_getLUTSize(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_data, 4, getTreeDataDwords());
    }

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (Umbra_KDTree_getLUTSize(numNodes) >> 2);
    }

    int getNumLeaves() const
    {
        return ((int)m_numNodes + 1) / 2;
    }

    int getMapDataDwords() const
    {
        return ((int)m_nodeWidth * getNumLeaves() + 31) >> 5;
    }

    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

class ImpTile
{
 public:
    static unsigned int getViewTreeDataSize(const ImpTile* tile);

 private:
    unsigned char m_header[0x18];
    SerializedTreeData m_viewTree;
};

// src: PDB 1.10.155 0x1428e4530 (Umbra::ImpTile::getViewTreeDataSize)
unsigned int ImpTile::getViewTreeDataSize(const ImpTile* tile)
{
    return (unsigned int)(tile->m_viewTree.getTreeDataDwords() * sizeof(unsigned int) + tile->m_viewTree.getMapDataDwords() * sizeof(unsigned int));
}
}
}   // namespace ns_Umbra_ImpTile_getViewTreeDataSize

// @f4 0x142904540
struct Record {
    int values[9];
};

struct Table {
    char pad34[0x34];
    uint32_t flags;
    uint32_t recordOffset;

    int Umbra_ImpTile_getClusterIndex(int index);
};

// src: PC_PDB_2019 0x142904540
int Table::Umbra_ImpTile_getClusterIndex(int index)
{
    if ((flags & 0xffff0000) == 0)
        return -1;

    Record* records = (Record*)((uint8_t*)this + recordOffset);
    Record record = records[index];
    return record.values[4];
}

// @f4 0x142904a40
namespace ns_Umbra_ImpTile_getTreeData {
namespace Umbra
{
int Umbra_KDTree_getLUTSize(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_data, 4, getTreeDataDwords());
    }

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (Umbra_KDTree_getLUTSize(numNodes) >> 2);
    }

    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

class ImpTile
{
 public:
    DataArray getTreeData() const;

 private:
    unsigned char m_header[0x18];
    SerializedTreeData m_viewTree;
};

// src: PDB 1.10.155 0x142904a40 (Umbra::ImpTile::getTreeData)
DataArray ImpTile::getTreeData() const
{
    return m_viewTree.getTreeData(this);
}
}
}   // namespace ns_Umbra_ImpTile_getTreeData

// @f4 0x142907ab0
namespace ns_Umbra_ImpTile_getCellBounds {
struct Object;

struct Object
{
    float m0;
    float m4;
    float m8;
    float m10;
    float mc;
    float m14;
    uint8_t pad18[0x20];
    int m38;
};

struct StackObj50
{
    int m0;
    int m4;
    int m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float m10;
    float mc;
    float m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
};

void Umbra_PackedAABB_unpack(void*, void*, void*, void*);

struct StackPair1
{
    StackObj20 tmp;
    StackObj50 tmp2;
};

void Umbra_ImpTile_getCellBounds(Object* __restrict apArg1, void* apArg2, void* apArg3, int apArg4)
{
    StackPair1 pair1;
    void* __restrict value = (uint8_t*)apArg1 + ((unsigned __int64)(unsigned int)apArg1->m38);
    float value2 = apArg1->m4;
    pair1.tmp.m0 = apArg1->m0;
    float value3 = apArg1->m8;
    pair1.tmp.m4 = value2;
    float value4 = apArg1->m10;
    int value5 = ((int*)value)[(__int64)apArg4 * 9];
    pair1.tmp.m18 = value5;
    pair1.tmp.m8 = value3;
    pair1.tmp.m1c = ((int*)value)[(__int64)apArg4 * 9 + 1];
    int value7 = ((unsigned int*)value)[(__int64)apArg4 * 9 + 2];
    float value6 = apArg1->mc;
    pair1.tmp.m10 = value4;
    pair1.tmp.m20 = value7;
    pair1.tmp.m14 = apArg1->m14;
    pair1.tmp.mc = value6;
    pair1.tmp.m24 = (((int*)value)[(__int64)apArg4 * 9 + 3]);
    pair1.tmp.m28 = ((int*)value)[(__int64)apArg4 * 9 + 4];
    pair1.tmp.m2c = ((int*)value)[(__int64)apArg4 * 9 + 5];
    pair1.tmp2.m0 = ((int*)value)[(__int64)apArg4 * 9 + 6];
    pair1.tmp2.m4 = ((int*)value)[(__int64)apArg4 * 9 + 7];
    pair1.tmp2.m8 = ((int*)value)[(__int64)apArg4 * 9 + 8];
    Umbra_PackedAABB_unpack(&pair1.tmp2, &pair1.tmp, apArg2, apArg3);
}
}   // namespace ns_Umbra_ImpTile_getCellBounds
