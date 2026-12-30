// Functions of Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <emmintrin.h>
#include "shared/HashSlot.h"
#include "shared/TwoPointers.h"
#include "shared/ValueBuffer.h"

// @f4 0x141e19e00  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:37
TwoPointers* hkaNpRagdollPenetrationDetector_Setup_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x141e19e20  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:44
// Initialises the record: the 32-bit header to 0x10000 and the two vectors at +0x10 and +0x20 to zero; returns it.
char* hkaNpRagdollPenetrationDetector_BonePenetration_ctor(char* record)
{
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<uint32_t*>(record) = 0x10000;
    *reinterpret_cast<__m128*>(record + 0x10) = zero;
    *reinterpret_cast<__m128*>(record + 0x20) = zero;
    return record;
}

// @f4 0x141e19e40  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:61
// Does nothing (an empty override or callback).
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor()
{
}

// @f4 0x141e1a200  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:50
struct IntArrayOwner
{
    char unk00[0x28];
    int* items;
    int count;
    uint32_t unk34;
    uint8_t flag;
};

void hkaNpRagdollPenetrationDetector_resetBoneStates(IntArrayOwner* owner)
{
    int index = 0;
    if (owner->count > 0) {
        do {
            owner->items[index] = 1;
            ++index;
        } while (index < owner->count);
    }
    owner->flag = 0;
}

// @f4 0x141e1a240  Havok/common/base/container/array/hkArrayUtil.inl:33
struct Rotation {
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

// Copies the rotation into `count` consecutive slots (placement copies; null slots are skipped).
void hkArrayUtil_constructWithCopy_BonePenetration(Rotation* slot, int count, const Rotation* value)
{
    int64_t left = count;
    if (count > 0) {
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}

// @f4 0x141e1a270  Havok/common/base/container/array/hkArrayUtil.inl:33
// Copies one source value into a run of destination slots.  src: reasoned name
void hkArrayUtil_constructWithCopy_BonePenetrationStatus(uint32_t* puiDst, int32_t iCount, const uint32_t* puiSrc)
{
    int64_t iLeft = iCount;
    if (iLeft > 0)
    {
        do
        {
            if (puiDst != NULL)
                *puiDst = *puiSrc;
            ++puiDst;
        } while (--iLeft != 0);
    }
}

// @f4 0x141e1a290  Havok/common/base/container/array/hkArrayUtil.inl:66
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector()
{
}

// @f4 0x141e1a2a0  Havok/common/base/types/hkBaseTypes.h:57
void* hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetration(void* self, long long off)
{
    return (char*)self + off;
}

// @f4 0x141e1a2b0  Havok/common/base/types/hkBaseTypes.h:57
void* hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetrationStatus(void* self, long long off)
{
    return (char*)self + off;
}

// @f4 0x141e1a2c0  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_ctor_hkaNpRagdollPenetrationDetector {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_ctor_hkaNpRagdollPenetrationDetector(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArray_ctor_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a2e0  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor

// @f4 0x141e1a300  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_BonePenetrationStatus {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hkaNpRagdollPenetrationDetector(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_BonePenetrationStatus

// @f4 0x141e1a370
namespace ns_hkaNpRagdollPenetrationDetector_dtor {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkaNpRagdollPenetrationDetector {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_setup_m_ragdollSkeleton;
    uint64_t m_setup_m_raycastInterface;
    uint64_t unk20;
    void* m_boneStates_m_data;
    uint32_t m_boneStates_m_size;
    int32_t m_boneStates_m_capacityAndFlags;
};

void hkaNpRagdollPenetrationDetector_dtor(hkaNpRagdollPenetrationDetector* object)
{
    int32_t count = object->m_boneStates_m_capacityAndFlags;
    object->m_boneStates_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(object->m_boneStates_m_data, bytes);
    }
    object->vtable = hkBaseObject_vftable;
    object->m_boneStates_m_data = 0;
    object->m_boneStates_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_dtor

// @f4 0x141e1a3d0  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.h:40
namespace ns_hkaNpRagdollPenetrationDetector_operator_delete {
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




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaNpRagdollPenetrationDetector_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_operator_delete

// @f4 0x141e1a430
namespace ns_hkaNpRagdollPenetrationDetector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot


class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class LocalHkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};




class __declspec(novtable) hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    virtual ~hkaNpRagdollPenetrationDetector() throw() {}
    void* hkaNpRagdollPenetrationDetector_scalar_deleting_dtor(uint32_t flags);

    char m_setup[0x10];             // 0x10
    int m_numBones;                 // 0x20
    hkArray<int> m_boneStates;      // 0x28
    bool m_ragdollIsOut;            // 0x38
};

// src: PC_PDB_2019 0x141e1a430
void* hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector_scalar_deleting_dtor(uint32_t flags)
{
    this->hkaNpRagdollPenetrationDetector::~hkaNpRagdollPenetrationDetector();
    if (flags & 1)
        operator delete(this, sizeof(hkaNpRagdollPenetrationDetector));
    return this;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_scalar_deleting_dtor

// @f4 0x141e1a4d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_BonePenetrationStatus {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e1a4d0)


struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_BonePenetrationStatus

// @f4 0x141e1a530  Havok/common/base/container/array/hkarray.inl:274
struct Object
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_pushBack(EntryArray* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x30);

    Object* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
        slot->unk20 = entry->unk20;
    }

    array->size++;
}

// @f4 0x141e1a5a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkaNpRagdollPenetrationDetector {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_reserve_hkaNpRagdollPenetrationDetector(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a5f0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector {

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141e1a5f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP = 0
    };
};

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_setSize(hkMemoryAllocator& alloc, int n, hkaNpRagdollPenetrationDetector::BonePenetrationStatus const& fill);
}   // namespace ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a690  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BonePenetrationStatus {
// src: PC_PDB_2019 0x140060630 (twin 0x141e1a690)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_BonePenetrationStatus

// @f4 0x141e1a710  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector {
extern char hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc); }
};
class hkVector4f {
public:
    __m128 m_quad;
};
class hkaNpRagdollPenetrationDetector {
public:
    struct BonePenetration {
        int16_t m_boneBeginIndex;
        int16_t m_boneEndIndex;
        hkVector4f m_penetrationPoint;    // 10
        hkVector4f m_penetrationNormal;   // 20
    };
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

typedef hkaNpRagdollPenetrationDetector::BonePenetration BonePenetration;

// src: PC_PDB_2019 0x141e1a710
template <>
void hkArray<BonePenetration, hkContainerHeapAllocator>::pushBack(const BonePenetration& e) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(BonePenetration));
    new (m_data + m_size) BonePenetration(e);
    m_size++;
}
}   // namespace ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a780  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hkaNpRagdollPenetrationDetector {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkResult
{
    int m_value;
};

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        BONE_PENETRATION_STATUS_NONE
    };
};

template <class T, class A>
class hkArray
{
public:
    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141e1a780
template <>
void hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::setSize(int size, const hkaNpRagdollPenetrationDetector::BonePenetrationStatus& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, size < doubled ? doubled : size, 4);
    }
    int count = size - m_size;
    __int64 remaining = count;
    hkaNpRagdollPenetrationDetector::BonePenetrationStatus* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
                *dst = fill;
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkaNpRagdollPenetrationDetector
