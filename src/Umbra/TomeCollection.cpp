// Functions of Umbra/TomeCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <emmintrin.h>
#include "shared/Vector3.h"

// @f4 0x1428a3030
namespace ns_Umbra_TomeCollection_ctor {
extern const void* const Umbra_Allocator_vftable[];
extern const void* const Umbra_UserCallbackAllocator_vftable[];
extern const void* const Umbra_SingleBlockAllocator_vftable[];

namespace Umbra
{
class Allocator;
Allocator* getAllocator();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(Umbra_UserCallbackAllocator_vftable), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(Umbra_SingleBlockAllocator_vftable), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            Umbra_RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void Umbra_RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_ownsResult(false)
    {
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    TomeCollection(Allocator* allocator);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a3030 (Umbra::TomeCollection::TomeCollection(Allocator*))
TomeCollection::TomeCollection(Allocator* allocator)
{
    if (!allocator)
        allocator = getAllocator();
    void* mem = !this ? 0 : (void*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    new (mem) ImpTomeCollection(allocator);
}
}
}   // namespace ns_Umbra_TomeCollection_ctor

// @f4 0x1428a31c0
namespace ns_Umbra_TomeCollection_dtor {
extern const void* const Umbra_Allocator_vftable[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            Umbra_RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void Umbra_RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

inline ImpTomeCollection::~ImpTomeCollection()
{
    RuntimeTomeGenerator::Result::Umbra_RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
    m_ownsResult = false;
}

class TomeCollection
{
public:
    ~TomeCollection();

private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a31c0 (Umbra::TomeCollection::~TomeCollection)
TomeCollection::~TomeCollection()
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    imp->~ImpTomeCollection();
}
}
}   // namespace ns_Umbra_TomeCollection_dtor

// @f4 0x1428a3520
int Umbra_ImpTomeCollection_build(uint64_t a, void* b, void* c, float* values, void* d, uint64_t e);

// Compares two boxes and forwards the segment test with the aligned sizes.  src: reasoned name
int Umbra_TomeCollection_build_Vector3(uint64_t size, void* arg2, void* arg3, const Vector3* upper, const Vector3* lower,
                  void* arg6, uint64_t otherSize)
{
    if (size == 0)
        size = 0;
    else
        size = (size + 7) & ~(uint64_t)7;

    if (otherSize == 0)
        otherSize = 0;
    else
        otherSize = (otherSize + 7) & ~(uint64_t)7;

    float values[6];
    values[0] = upper->x;
    values[1] = upper->y;
    values[2] = upper->z;
    values[3] = lower->x;
    values[4] = lower->y;
    values[5] = lower->z;

    if (!(lower->x >= upper->x) || !(lower->y >= upper->y) || !(lower->z >= upper->z))
        return 2;

    return Umbra_ImpTomeCollection_build(size, arg2, arg3, values, arg6, otherSize);
}

// @f4 0x1428a35e0
namespace ns_Umbra_TomeCollection_build {
struct Bounds {
    float minX, minY, minZ;
    float maxX, maxY, maxZ;
};

void Umbra_ImpTomeCollection_build(void* a, void* b, void* c, Bounds* bounds, void* d, void* e);

static void* Al(void* p) { if (!p) return 0; return (void*)(((uintptr_t)p + 7) & ~(uintptr_t)7); }
void Umbra_TomeCollection_build(void* a, void* b, void* c, void* d, void* e)
{
    void* pa = Al(a);
    void* pe = Al(e);
    Bounds bounds;
    bounds.minX = 3.402823466e+38f;
    bounds.minY = 3.402823466e+38f;
    bounds.minZ = 3.402823466e+38f;
    bounds.maxX = -3.402823466e+38f;
    bounds.maxY = -3.402823466e+38f;
    bounds.maxZ = -3.402823466e+38f;
    Umbra_ImpTomeCollection_build(pa, b, c, &bounds, d, pe);
}
}   // namespace ns_Umbra_TomeCollection_build

// @f4 0x1428a37e0
extern "C" {
    extern void Umbra_ImpTomeCollection_deserialize(void* rcx);
}

extern "C" void Umbra_TomeCollection_deserialize(void* rcx)
{
    if (rcx == nullptr)
    {
        Umbra_ImpTomeCollection_deserialize(rcx);
        return;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(rcx) + 7;
    addr &= ~0x7ULL;
    Umbra_ImpTomeCollection_deserialize(reinterpret_cast<void*>(addr));
}

// @f4 0x1428a3800
namespace ns_Umbra_TomeCollection_findClusterIndex {
// src: reasoned names for the collection's packed index ranges.
namespace Umbra
{
    struct TomeIndexData
    {
        // Unmodeled fields before the range table descriptor.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        int tomeCount;
        struct RangeStartTable
        {
            uint32_t offset;

            int operator()(const TomeIndexData* owner, int index) const
            {
                const char* data = reinterpret_cast<const char*>(owner);
                return reinterpret_cast<const int*>(data + offset)[index];
            }
        };

        RangeStartTable rangeStarts;
    };

    struct AlignedTomeCollection
    {
        // Unmodeled fields before the index data pointer.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        const TomeIndexData* indexData;
    };
}

// src: reasoned as a lookup from a collection-wide index to a tome and local index.
void Umbra_TomeCollection_findClusterIndex(const void* collectionStorage, int globalIndex, int* tomeIndex, int* localIndex)
{
    const uintptr_t alignmentMask = __alignof(void*) - 1;
    const Umbra::AlignedTomeCollection* collection = !collectionStorage
        ? nullptr
        : reinterpret_cast<const Umbra::AlignedTomeCollection*>(
              (reinterpret_cast<uintptr_t>(collectionStorage) + alignmentMask) & ~alignmentMask);
    const Umbra::TomeIndexData* data = collection->indexData;
    if (!data)
    {
        *tomeIndex = -1;
        *localIndex = -1;
        return;
    }

    const Umbra::TomeIndexData::RangeStartTable rangeStarts = data->rangeStarts;
    if (!rangeStarts.offset)
    {
        *tomeIndex = 0;
        *localIndex = globalIndex;
        return;
    }

    int first = 0;
    int last = data->tomeCount - 1;
    while (last - first > 0)
    {
        const int middle = (first + 1 + last) / 2;
        if (globalIndex >= rangeStarts(data, middle))
            first = middle;
        else
            last = middle - 1;
    }

    *tomeIndex = first;
    const int start = rangeStarts(data, first);
    const int end = rangeStarts(data, first + 1);
    *localIndex = globalIndex - start;
    if (*localIndex < 0 || *localIndex >= end - start)
    {
        *localIndex = -1;
        *tomeIndex = -1;
    }
}
}   // namespace ns_Umbra_TomeCollection_findClusterIndex

// @f4 0x1428a3a90
namespace ns_Umbra_TomeCollection_findPortalIndex {
// src: reasoned names for the collection's packed index ranges.
namespace Umbra
{
    struct TomeIndexData
    {
        // Unmodeled fields before the range table descriptor.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        int tomeCount;
        struct RangeStartTable
        {
            uint32_t offset;

            int operator()(const TomeIndexData* owner, int index) const
            {
                const char* data = reinterpret_cast<const char*>(owner);
                return reinterpret_cast<const int*>(data + offset)[index];
            }
        };

        RangeStartTable clusterRangeStarts;
        RangeStartTable portalRangeStarts;
    };

    struct AlignedTomeCollection
    {
        // Unmodeled fields before the index data pointer.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        const TomeIndexData* indexData;
    };
}

// src: reasoned as a lookup from a collection-wide portal index to a tome and local index.
void Umbra_TomeCollection_findPortalIndex(const void* collectionStorage, int portalIndex, int* tomeIndex, int* localIndex)
{
    const uintptr_t alignmentMask = __alignof(void*) - 1;
    const Umbra::AlignedTomeCollection* collection = !collectionStorage
        ? nullptr
        : reinterpret_cast<const Umbra::AlignedTomeCollection*>(
              (reinterpret_cast<uintptr_t>(collectionStorage) + alignmentMask) & ~alignmentMask);
    const Umbra::TomeIndexData* data = collection->indexData;
    if (!data)
    {
        *tomeIndex = -1;
        *localIndex = -1;
        return;
    }

    const Umbra::TomeIndexData::RangeStartTable rangeStarts = data->portalRangeStarts;
    if (!rangeStarts.offset)
    {
        *tomeIndex = 0;
        *localIndex = portalIndex;
        return;
    }

    int first = 0;
    int last = data->tomeCount - 1;
    while (last - first > 0)
    {
        const int middle = (first + 1 + last) / 2;
        if (portalIndex >= rangeStarts(data, middle))
            first = middle;
        else
            last = middle - 1;
    }

    *tomeIndex = first;
    const int start = rangeStarts(data, first);
    const int end = rangeStarts(data, first + 1);
    *localIndex = portalIndex - start;
    if (*localIndex < 0 || *localIndex >= end - start)
    {
        *localIndex = -1;
        *tomeIndex = -1;
    }
}
}   // namespace ns_Umbra_TomeCollection_findPortalIndex

// @f4 0x1428a3d10
namespace ns_Umbra_TomeCollection_getBounds {
namespace Umbra
{
class Vector3
{
 public:
    float x;
    float y;
    float z;
};

class ImpTome
{
 public:
    const Vector3& getTreeMin() const
    {
        return m_treeMin;
    }

    const Vector3& getTreeMax() const
    {
        return m_treeMax;
    }

 private:
    unsigned char m_header[0x14];
    Vector3 m_treeMin;
    Vector3 m_treeMax;
};

class ImpTomeCollection
{
 public:
    const ImpTome* getTome() const
    {
        return m_tome;
    }

 private:
    unsigned char m_header[0x40];
    const ImpTome* m_tome;
};

class TomeCollection
{
 public:
    void getBounds(Vector3& mn, Vector3& mx) const;

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a3d10 (Umbra::TomeCollection::getBounds)
void TomeCollection::getBounds(Vector3& mn, Vector3& mx) const
{
    const ImpTomeCollection* imp = this ? (const ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7) : 0;
    if (imp->getTome())
    {
        mn = imp->getTome()->getTreeMin();
        mx = imp->getTome()->getTreeMax();
    }
}
}
}   // namespace ns_Umbra_TomeCollection_getBounds

// @f4 0x1428a40b0
struct Umbra_TomeCollection_getGateCount_Data
{
    uint8_t  unk00[0x68];
    uint32_t value; // 0x68
};

struct Umbra_TomeCollection_getGateCount_Block
{
    uint8_t        unk00[0x40];
    Umbra_TomeCollection_getGateCount_Data*   data; // 0x40
};

// Reasoned: the value of the data of the block kept in 8-byte aligned storage, 0 without data.
uint32_t Umbra_TomeCollection_getGateCount(void* storage)
{
    Umbra_TomeCollection_getGateCount_Block* block = storage == NULL ? NULL : (Umbra_TomeCollection_getGateCount_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
    Umbra_TomeCollection_getGateCount_Data* data = block->data;
    if (!data)
        return 0;
    return data->value;
}

// @f4 0x1428a4100
namespace ns_Umbra_TomeCollection_getGateStateSize {
struct Data {
    char pad00[0x68];
    int32_t bits;  // 68
};
struct Object {
    char pad00[0x40];
    Data* data;  // 40
};

// The data's bit count rounded up to whole 32-bit words, in bytes (0 without data).
size_t Umbra_TomeCollection_getGateStateSize(char* buffer)
{
    Object* object;
    if (!buffer) {
        object = 0;
    } else {
        object = reinterpret_cast<Object*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Data* data = object->data;
    if (!data) {
        return 0;
    }
    return static_cast<size_t>((data->bits + 0x1F) >> 5) << 2;
}
}   // namespace ns_Umbra_TomeCollection_getGateStateSize

// @f4 0x1428a4150
namespace ns_Umbra_TomeCollection_getGateUserID {
struct Data {
    char pad00[0x6c];
    uint32_t tableOffset;  // 6C
};
struct Object {
    char pad00[0x40];
    Data* data;  // 40
};

// Entry index of the data's table (offset at +0x6c); 0 without data.
int32_t Umbra_TomeCollection_getGateUserID(char* buffer, int index)
{
    Object* object;
    if (!buffer) {
        object = 0;
    } else {
        object = reinterpret_cast<Object*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Data* data = object->data;
    if (!data) {
        return 0;
    }
    uint32_t offset = data->tableOffset;
    int32_t* table = offset ? reinterpret_cast<int32_t*>(reinterpret_cast<char*>(data) + offset) : 0;
    return table[index];
}
}   // namespace ns_Umbra_TomeCollection_getGateUserID

// @f4 0x1428a43f0
namespace ns_Umbra_TomeCollection_getNumTomes {
struct Object {
    char pad00[0x30];
    uint8_t busy;     // 30
    char pad31[0xf];
    void* data;       // 40
    char pad48[8];
    uint32_t error;   // 50
};

// The error of the object stored (8-aligned) in the buffer; else 1 when it has data and is not busy, else 0.
uint32_t Umbra_TomeCollection_getNumTomes(char* buffer)
{
    if (buffer) {
        Object* object = reinterpret_cast<Object*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
        if (object) {
            uint32_t error = object->error;
            if (error) {
                return error;
            }
            if (object->data && object->busy == 0) {
                return 1;
            }
        }
    }
    return 0;
}
}   // namespace ns_Umbra_TomeCollection_getNumTomes

// @f4 0x1428a44a0
namespace ns_Umbra_TomeCollection_getObjectBounds {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float x;
    float y;
    float z;
};

class AABB
{
 public:
    Vector3 getMin() const
    {
        return Vector3(m_min[0], m_min[1], m_min[2]);
    }

    Vector3 getMax() const
    {
        return Vector3(m_max[0], m_max[1], m_max[2]);
    }

 private:
    float m_min[3];
    float m_max[3];
};

class DataPtr
{
 public:
    template <class T> const T* getAddr(const void* base) const
    {
        return (const T*)((const char*)base + m_offset);
    }

    unsigned int m_offset;
};

class ImpTome
{
 public:
    AABB getObjectBounds(int index) const
    {
        const AABB* bounds = m_objectBounds.getAddr<AABB>(this);
        return bounds[index];
    }

 private:
    unsigned char m_header[0x44];
    DataPtr m_objectBounds;
};

class ImpTomeCollection
{
 public:
    const ImpTome* getTome() const
    {
        return m_tome;
    }

 private:
    unsigned char m_header[0x40];
    const ImpTome* m_tome;
};

class TomeCollection
{
 public:
    void getObjectBounds(int index, Vector3& mn, Vector3& mx) const;

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a44a0 (Umbra::TomeCollection::getObjectBounds)
void TomeCollection::getObjectBounds(int index, Vector3& mn, Vector3& mx) const
{
    const ImpTomeCollection* imp = !this ? 0 : (const ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    if (imp->getTome())
    {
        AABB bounds = imp->getTome()->getObjectBounds(index);
        mn = bounds.getMin();
        mx = bounds.getMax();
    }
}
}
}   // namespace ns_Umbra_TomeCollection_getObjectBounds

// @f4 0x1428a4520
struct Umbra_TomeCollection_getObjectCount_Data
{
    uint8_t  unk00[0x40];
    uint32_t value; // 0x40
};

struct Umbra_TomeCollection_getObjectCount_Block
{
    uint8_t        unk00[0x40];
    Umbra_TomeCollection_getObjectCount_Data*   data; // 0x40
};

// Reasoned: the value of the data of the block kept in 8-byte aligned storage, 0 without data.
uint32_t Umbra_TomeCollection_getObjectCount(void* storage)
{
    Umbra_TomeCollection_getObjectCount_Block* block = storage == NULL ? NULL : (Umbra_TomeCollection_getObjectCount_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
    Umbra_TomeCollection_getObjectCount_Data* data = block->data;
    if (!data)
        return 0;
    return data->value;
}

// @f4 0x1428a4620
extern "C" int32_t Umbra_TomeCollection_getObjectUserID(void* self, int32_t index)
{
    uint64_t base = 0;
    if (self == nullptr) {
        base = 0;
    } else {
        base = (reinterpret_cast<uint64_t>(self) + 7) & 0xFFFFFFFFFFFFFFF8ULL;
    }
    uint8_t* ptr = *reinterpret_cast<uint8_t**>(base + 0x40);
    if (ptr == nullptr) {
        return 0;
    }
    uint32_t offset = *reinterpret_cast<uint32_t*>(ptr + 0x4C);
    if (offset != 0 && ptr + offset != nullptr) {
        return -1;
    }
    uint8_t* table = nullptr;
    uint32_t offset2 = *reinterpret_cast<uint32_t*>(ptr + 0x50);
    if (offset2 != 0) {
        table = ptr + offset2;
    }
    return *reinterpret_cast<int32_t*>(table + static_cast<int64_t>(index) * 4);
}

// @f4 0x1428a4800
namespace ns_Umbra_TomeCollection_getSize {
struct Data {
    uint32_t magic;  // 00
    char pad04[4];
    uint32_t value;  // 08
};
struct Object {
    char pad00[0x30];
    bool ready;            // 30
    char pad31[0xf];
    Data* data;  // 40
};

// The data's value when the object is ready and the data is live (not 0xbaadc0de); else 0.
uint32_t Umbra_TomeCollection_getSize(char* buffer)
{
    Object* object;
    if (!buffer) {
        object = 0;
    } else {
        object = reinterpret_cast<Object*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Data* data = object->data;
    if (data && object->ready) {
        uint32_t value = 0;
        if (data->magic != 0xBAADC0DE) {
            value = data->value;
        }
        return value;
    }
    return 0;
}
}   // namespace ns_Umbra_TomeCollection_getSize

// @f4 0x1428a4d30
struct BlockHeader {
    uint8_t unk00[0x30];
    uint8_t unk30;
    uint8_t unk31[0xF];
    uint8_t* data;
    uint32_t unk48;
    uint32_t entryOffset;
    uint32_t entryCount;
};

// Returns the pointer stored for entry index of the 8-byte aligned header behind handle.
void* Umbra_TomeCollection_getTome(void* handle, uint32_t index)
{
    BlockHeader* header = handle == 0 ? 0 : reinterpret_cast<BlockHeader*>((reinterpret_cast<uintptr_t>(handle) + 7) & ~static_cast<uintptr_t>(7));
    if (header->entryCount != 0)
        return *reinterpret_cast<void**>(header->data + (header->entryOffset + (index << 5)));
    if (index == 0 && header->data && header->unk30 == 0)
        return header->data;
    return 0;
}

// @f4 0x1428a4f50
namespace ns_Umbra_TomeCollection_init_Allocator {
extern const void* const Umbra_Allocator_vftable[];
extern const void* const Umbra_UserCallbackAllocator_vftable[];
extern const void* const Umbra_SingleBlockAllocator_vftable[];

namespace Umbra
{
class Allocator;
Allocator* getAllocator();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(Umbra_UserCallbackAllocator_vftable), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(Umbra_SingleBlockAllocator_vftable), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            clear(this, false);
        }

        static void clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_ownsResult(false)
    {
    }

    ImpTomeCollection(void* buffer, size_t size)
        : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
    {
    }

    ~ImpTomeCollection()
    {
        RuntimeTomeGenerator::Result::clear(&m_result, m_ownsResult);
        m_ownsResult = false;
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    void init(Allocator* allocator);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a4f50 (Umbra::TomeCollection::init(Allocator*))
void TomeCollection::init(Allocator* allocator)
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    if (!allocator)
        allocator = getAllocator();
    imp->~ImpTomeCollection();
    new (m_mem) ImpTomeCollection(allocator);
}
}
}   // namespace ns_Umbra_TomeCollection_init_Allocator

// @f4 0x1428a5010
namespace ns_Umbra_TomeCollection_init_uint64 {
extern const void* const Umbra_Allocator_vftable[];
extern const void* const Umbra_UserCallbackAllocator_vftable[];
extern const void* const Umbra_SingleBlockAllocator_vftable[];

namespace Umbra
{
class Allocator;
Allocator* Umbra_getAllocator();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(Umbra_UserCallbackAllocator_vftable), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(Umbra_SingleBlockAllocator_vftable), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            clear(this, false);
        }

        static void clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_ownsResult(false)
    {
    }

    ImpTomeCollection(void* buffer, size_t size)
        : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
    {
    }

    ~ImpTomeCollection()
    {
        RuntimeTomeGenerator::Result::clear(&m_result, m_ownsResult);
        m_ownsResult = false;
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    void init(void* buffer, size_t size);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a5010 (Umbra::TomeCollection::init(void*, size_t))
void TomeCollection::init(void* buffer, size_t size)
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    imp->~ImpTomeCollection();
    new (m_mem) ImpTomeCollection(buffer, size);
}
}
}   // namespace ns_Umbra_TomeCollection_init_uint64
