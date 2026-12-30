// Functions of Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/hkBitFieldStorage.h"
#include "havok_base.h"
#include "fields/hclTransformSetUsageTracker.h"

// @f4 0x141fb1540  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:66
namespace ns_hclTransformSetUsageTracker_flagAllTransformsRead {
class hkBitField
{
public:
    hkArray<hkUint32> m_words;
    int m_numBits;
    void set(int bit) { m_words[bit >> 5] |= _rotl(1u, bit); }
    bool get(int bit) const { return ((m_words[bit >> 5] >> (bit & 31)) & 1) != 0; }
};
class hclTransformSetUsage
{
public:
    enum Component { TRANSFORM, INVERSE_TRANSPOSE };
    struct TransformTracker
    {
        hkBitField m_read, m_readBeforeWrite, m_written;
    };
};
class hclClothData;
class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_componentTrackers[2];
    };
    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers> m_transformSetTransformUsage;
    void flagAllTransformsRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component);
};
// src: PC_PDB_2019 0x141fb1540
void hclTransformSetUsageTracker::flagAllTransformsRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component)
{
    hclTransformSetUsage::TransformTracker& tracker = m_transformSetTransformUsage[transformSetIndex].m_componentTrackers[component];
    const int count = tracker.m_readBeforeWrite.m_numBits;
    int i = 0;
    unsigned int mask = 1;
    for (; i < count; ++i, mask = _rotl(mask, 1))
    {
        tracker.m_read.m_words[i >> 5] |= mask;
        if (!tracker.m_written.get(i))
            tracker.m_readBeforeWrite.m_words[i >> 5] |= mask;
    }
}


}   // namespace ns_hclTransformSetUsageTracker_flagAllTransformsRead

// @f4 0x141fb15e0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:82
namespace ns_hclTransformSetUsageTracker_flagAllTransformsWritten {
struct ComponentTransformTrackers
{
    char pad00[0x30];
    uint32_t* data;     // 0x30
    int count;          // 0x38
    char pad3c[0x48 - 0x3c];
};

struct hclTransformSetUsageTracker
{
    void hclTransformSetUsageTracker_flagAllTransformsWritten(int a, int b);

    char pad00[8];
    ComponentTransformTrackers* cells;  // 0x08
};

void hclTransformSetUsageTracker::hclTransformSetUsageTracker_flagAllTransformsWritten(int transformSetIndex, int component)
{
    ComponentTransformTrackers* cell = &cells[(int64_t)component + (int64_t)transformSetIndex * 2];
    uint32_t* p = cell->data;
    int n = cell->count;
    while (--n >= 0)
        *p++ = 0xFFFFFFFF;
}
}   // namespace ns_hclTransformSetUsageTracker_flagAllTransformsWritten

// @f4 0x141fb1620  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:89
// Stand-in layout for the owning table: entries follow a pointer at +0x08.
struct BitTableEntry {
    uint32_t* bitsA;     // +0x00
    uint8_t   unk08[0x10];
    uint32_t* bitsB;     // +0x18
    uint8_t   unk20[0x10];
    uint32_t* bitsC;     // +0x30
    uint8_t   unk38[0x10];
};

class BitTableHolder {
public:
    uint8_t        unk00[8];
    BitTableEntry* entries;   // +0x08

    void hclTransformSetUsageTracker_flagTransformRead(int x, int bit, int y);
};

void BitTableHolder::hclTransformSetUsageTracker_flagTransformRead(int x, int bit, int y)
{
    long long idx = (long long)y + 2 * (long long)x;
    BitTableEntry* e = &entries[idx];
    long long word = (long long)bit >> 5;
    uint32_t mask = 1u << (bit & 31);
    e->bitsA[word] |= mask;
    if (!((e->bitsC[word] >> (bit & 31)) & 1)) {
        e->bitsB[word] |= mask;
    }
}

// @f4 0x141fb1680  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:100
void hclTransformSetUsageTracker_flagTransformWritten(int64_t self,int transformSetIndex,int transformIndex,int component)
{
  uint32_t *value1;

  value1 = (uint32_t *)(*(int64_t *)
                      (*(int64_t *)&((fields::hclTransformSetUsageTracker *)self)->m_transformSetTransformUsage_m_data + 0x30 +
                       ((int64_t)component + (int64_t)transformSetIndex * 2) * 0x48) +
                      ((int64_t)transformIndex >> 5) * 4);
  *value1 = *value1 | 1 << (transformIndex & 0x1f);
  return;
}

// @f4 0x141fb16c0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:61
__int64 hclTransformSetUsageTracker_getClothData(const __int64* value)
{
    return *value;
}

// @f4 0x141fb18d0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:163
// src: PC_PDB_2019 0x141fb18d0


typedef hkBitFieldStorage< hkArray<unsigned int, hkContainerHeapAllocator> > BitStorage;

struct hclTransformSetUsage
{
    enum Component
    {
        COMPONENT_0 = 0,
        COMPONENT_1 = 1
    };

    struct TransformTracker
    {
        BitStorage m_read;             // 0x00
        BitStorage m_readBeforeWrite;  // 0x18
        BitStorage m_written;          // 0x30
    }; // 0x48

    unsigned char m_perComponentFlags[2];                                                 // 0x00
    char m_pad02[6];                                                                      // 0x02
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;  // 0x08
};

class hclClothData;
class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2]; // 0x00..0x90
    }; // 0x90

protected:
    const hclClothData* m_clothData;                                                                    // 0x00
    hkArray<ComponentTransformTrackers, hkContainerHeapAllocator> m_transformSetTransformUsage;  // 0x08

    hkBool isRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    hkBool isWritten(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    hkBool isReadBeforeWrite(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;

    void getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& transformSetUsageOut) const;
};

namespace hclTransformSetUsageTracker_isFullyWritten
{
    struct Tracker
    {
        hkBool isWrittenBeforeRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    };
}

void hclTransformSetUsageTracker::getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& transformSetUsageOut) const
{
    for (int component = 0; component < 2; ++component)
    {
        hclTransformSetUsage::Component which = (hclTransformSetUsage::Component)component;

        unsigned char flags = 0;
        if (isRead(transformSetIndex, which))
            flags |= 1;
        if (isWritten(transformSetIndex, which))
            flags |= 2;
        if (isReadBeforeWrite(transformSetIndex, which))
            flags |= 8;
        if (((const hclTransformSetUsageTracker_isFullyWritten::Tracker*)this)->isWrittenBeforeRead(transformSetIndex, which))
            flags |= 4;

        transformSetUsageOut.m_perComponentFlags[component] = flags;

        const hclTransformSetUsage::TransformTracker& src =
            m_transformSetTransformUsage[transformSetIndex].m_trackers[component];
        hclTransformSetUsage::TransformTracker& dst = transformSetUsageOut.m_perComponentTransformTrackers[component];

        dst.m_read = src.m_read;
        dst.m_readBeforeWrite = src.m_readBeforeWrite;
        dst.m_written = src.m_written;
    }
}

// @f4 0x141fb1a00  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:107
// hclTransformSetUsageTracker_isRead: reports whether any bit is set in the bit set for (a_row, a_column) (two
// columns per row).

struct AnyResult
{
    bool any;
};

struct BitSetEntry
{
    unsigned int* bits;
    unsigned char pad08[0x8];
    int bitCount;
    unsigned char pad14[0x34];
};

struct BitSetGrid
{
    AnyResult hclTransformSetUsageTracker_isRead(int a_row, int a_column) const;

    void* unk00;
    BitSetEntry (*entries)[2];
};

AnyResult BitSetGrid::hclTransformSetUsageTracker_isRead(int a_row, int a_column) const
{
    AnyResult result;
    const BitSetEntry& entry = entries[a_row][a_column];
    for (int i = 0; i < entry.bitCount; ++i) {
        if ((entry.bits[i >> 5] >> (i & 0x1f)) & 1) {
            result.any = true;
            return result;
        }
    }
    result.any = false;
    return result;
}

// @f4 0x141fb1a70  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:121
namespace ns_hclTransformSetUsageTracker_isReadBeforeWrite {
struct ComponentTransformTrackers {
    uint8_t unk00[0x18];
    uint32_t* bits;
    uint8_t unk20[0x08];
    int32_t bitCount;
    uint8_t unk2C[0x1C];
};

struct hclTransformSetUsageTracker {
    uint8_t unk00[0x08];
    ComponentTransformTrackers* m_transformSetTransformUsage_m_data;

    bool* hclTransformSetUsageTracker_isReadBeforeWrite(bool* out, int row, int col);
};

// src: reasoned from disassembly
bool* hclTransformSetUsageTracker::hclTransformSetUsageTracker_isReadBeforeWrite(bool* out, int transformSetIndex, int component) {
    ComponentTransformTrackers* s = &m_transformSetTransformUsage_m_data[(int64_t)transformSetIndex * 2 + (int64_t)component];
    int32_t n = s->bitCount;
    for (int32_t i = 0; i < n; ++i) {
        if ((s->bits[i >> 5] >> (i & 0x1f)) & 1) {
            *out = true;
            return out;
        }
    }
    *out = false;
    return out;
}
}   // namespace ns_hclTransformSetUsageTracker_isReadBeforeWrite

// @f4 0x141fb1ae0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:135
namespace ns_hclTransformSetUsageTracker_isWritten {
struct ComponentTransformTrackers {
    uint8_t unk00[0x30];
    uint32_t* bits;
    uint8_t unk38[0x08];
    int32_t bitCount;
    uint8_t unk44[0x04];
};

struct hclTransformSetUsageTracker {
    uint8_t unk00[0x08];
    ComponentTransformTrackers* m_transformSetTransformUsage_m_data;

    bool* hclTransformSetUsageTracker_isWritten(bool* out, int row, int col);
};

// src: reasoned from disassembly
bool* hclTransformSetUsageTracker::hclTransformSetUsageTracker_isWritten(bool* out, int transformSetIndex, int component) {
    ComponentTransformTrackers* s = &m_transformSetTransformUsage_m_data[(int64_t)transformSetIndex * 2 + (int64_t)component];
    int32_t n = s->bitCount;
    for (int32_t i = 0; i < n; ++i) {
        if ((s->bits[i >> 5] >> (i & 0x1f)) & 1) {
            *out = true;
            return out;
        }
    }
    *out = false;
    return out;
}
}   // namespace ns_hclTransformSetUsageTracker_isWritten

// @f4 0x141fb1b50  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:149
namespace ns_hclTransformSetUsageTracker_isFullyWritten {
struct Result {
    bool value;
    Result(bool v) : value(v) {}
};

struct ComponentTransformTrackers {
    char pad[0x30];
    uint32_t* bits;
    char pad2[0x40 - 0x38];
    int count;
    char pad3[72 - 0x44];
};

struct hclTransformSetUsageTracker {
    char pad[8];
    ComponentTransformTrackers* m_transformSetTransformUsage_m_data;

    Result hclTransformSetUsageTracker_isFullyWritten(int a, int b);
};

Result hclTransformSetUsageTracker::hclTransformSetUsageTracker_isFullyWritten(int transformSetIndex, int component)
{
    ComponentTransformTrackers* cell = &m_transformSetTransformUsage_m_data[(int64_t)component + (int64_t)transformSetIndex * 2];
    for (int i = 0; i < cell->count; ++i) {
        if (!((cell->bits[i >> 5] >> (i & 31)) & 1))
            return Result(false);
    }
    return Result(true);
}
}   // namespace ns_hclTransformSetUsageTracker_isFullyWritten

// @f4 0x141fb1bb0  Havok/common/base/container/array/hkArrayUtil.inl:15
struct Element
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint64_t unk2c;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

void hkArrayUtil_construct_hclTransformSetUsageTracker(Element* elements, int count)
{
    if (count <= 0)
        return;

    uint64_t n = (uint32_t)count;
    do
    {
        if (elements != 0)
        {
            int inner = 1;
            uint8_t* p = (uint8_t*)elements + 0x24;
            do
            {
                --inner;
                *(uint64_t*)(p - 0x24) = 0;
                *(uint32_t*)(p - 0x1c) = 0;
                *(uint32_t*)(p - 0x18) = 0x80000000;
                *(uint32_t*)(p - 0x14) = 0;
                *(uint64_t*)(p - 0xc) = 0;
                *(uint32_t*)(p - 4) = 0;
                *(uint32_t*)(p) = 0x80000000;
                *(uint32_t*)(p + 4) = 0;
                *(uint64_t*)(p + 0xc) = 0;
                *(uint32_t*)(p + 0x14) = 0;
                *(uint32_t*)(p + 0x18) = 0x80000000;
                *(uint32_t*)(p + 0x1c) = 0;
                p += 0x48;
            } while (inner >= 0);
        }
        elements = (Element*)((uint8_t*)elements + 0x90);
    } while (--n != 0);
}

// @f4 0x141fb1d30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclTransformSetUsageTracker {
extern "C" void hclTransformSetUsage_TransformTracker_dtor(void* a) throw();

struct TransformTracker {
    uint8_t data[0x48];
};

struct ComponentTransformTrackers {
    TransformTracker arr[2];
    ~ComponentTransformTrackers() throw() {
        TransformTracker* p = &arr[2];
        for (int j = 1; j >= 0; --j) {
            --p;
            hclTransformSetUsage_TransformTracker_dtor(p);
        }
    }
};

struct hkMemoryAllocator {
    virtual void f0() {}
    virtual void blockAlloc() {}
    virtual void blockFree() {}
    virtual void bufAlloc() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Array {
    ComponentTransformTrackers* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_hclTransformSetUsageTracker();
};

void Array::hkArray_dtor_hclTransformSetUsageTracker()
{
    ComponentTransformTrackers* arr = data;
    for (int i = size - 1; i >= 0; --i) {
        arr[i].~ComponentTransformTrackers();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(ComponentTransformTrackers));
    }
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_dtor_hclTransformSetUsageTracker

// @f4 0x141fb1e00
namespace ns_hclTransformSetUsageTracker_ComponentTransformTrackers_dtor {
typedef uint8_t SlotStorage48[0x48];
extern void hclTransformSetUsage_TransformTracker_dtor(SlotStorage48*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy2SlotsInReverse(SlotStorage48* slots) {
    SlotStorage48* end = slots + 2;
    for (int remaining = 1; remaining >= 0; --remaining) {
        hclTransformSetUsage_TransformTracker_dtor(--end);
    }
}
}   // namespace ns_hclTransformSetUsageTracker_ComponentTransformTrackers_dtor

// @f4 0x141fb1f10  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.h:58
namespace ns_hclTransformSetUsageTracker_ComponentTransformTrackers_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hclTransformSetUsageTracker_ComponentTransformTrackers_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace ns_hclTransformSetUsageTracker_ComponentTransformTrackers_operator_delete

// @f4 0x141fb1f80
namespace ns_hclTransformSetUsageTracker_ComponentTransformTrackers_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void BlockFree(void* memory, int size);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

struct TransformTracker
{
    uint8_t unk00[0x48];

    void hclTransformSetUsage_TransformTracker_dtor();
};

struct ComponentTransformTrackers
{
    TransformTracker elements[2];

    static void operator delete(void* memory, size_t size)
    {
        if (memory)
        {
            MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            router->heap->BlockFree(memory, static_cast<int>(size));
        }
    }

    ComponentTransformTrackers* hclTransformSetUsageTracker_ComponentTransformTrackers_scalar_deleting_dtor(uint32_t flags);
};

ComponentTransformTrackers* ComponentTransformTrackers::hclTransformSetUsageTracker_ComponentTransformTrackers_scalar_deleting_dtor(uint32_t flags)
{
    TransformTracker* element = elements + 2;
    int remaining = 1;
    do
    {
        --element;
        element->hclTransformSetUsage_TransformTracker_dtor();
    } while (--remaining >= 0);
    if (flags & 1)
        operator delete(this, sizeof(ComponentTransformTrackers));
    return this;
}
}   // namespace ns_hclTransformSetUsageTracker_ComponentTransformTrackers_scalar_deleting_dtor

// @f4 0x141fb20d0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hclTransformSetUsageTracker {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)




// class key unknown (no RTTI)
class hclTransformSetUsageTracker {
public:
    // class key unknown (no RTTI)
    struct ComponentTransformTrackers {
        uint8_t data[0x90];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hclTransformSetUsageTracker::ComponentTransformTrackers));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_reserve_hclTransformSetUsageTracker

// @f4 0x141fb23d0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.inl:78
void hkBitFieldBase_setSizeAndFill(void* array, int value, int count, int flags);

// Sets up the object's three 0x18-byte arrays (hkBitFieldBase_setSizeAndFill) for `count` entries each.
void hclTransformSetUsage_TransformTracker_setNumberOfTransforms(char* object, int count)
{
    hkBitFieldBase_setSizeAndFill(object, 0, count, 0);
    hkBitFieldBase_setSizeAndFill(object + 0x18, 0, count, 0);
    hkBitFieldBase_setSizeAndFill(object + 0x30, 0, count, 0);
}
