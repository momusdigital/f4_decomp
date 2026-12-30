// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <algorithm>
#include <intrin.h>
#include <type_traits>
#include "hknpCollisionTypes.h"

// @f4 0x1414d4640  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_2147483647_hknpConstraintIdDiscriminant {
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element { uint32_t value; };
struct ArrayStorage
{
    Element* data;
    int size;
    int capacityAndFlags;
};

void hkArray_pushBack_hkHandle_2(ArrayStorage& array, const Element& e)
{
    if (array.size == (array.capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &array, sizeof(Element));
    }
    std::copy_n(&e, 1, array.data + array.size);
    ++array.size;
}
}   // namespace ns_hkArray_pushBack_2147483647_hknpConstraintIdDiscriminant

// @f4 0x1414d4690  Havok/common/base/container/array/hkarray.h:345
struct HavokAllocator;

struct BodyId
{
    uint32_t value;
};

struct BodyIdArray
{
    BodyId* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

extern HavokAllocator hkContainerTempAllocator_s_alloc;

void hkArrayUtil_reserveMore(HavokAllocator* allocator, BodyIdArray* array, uint32_t elementSize);

void hkArray_hknpBodyId_hkContainerTempAllocator_pushBack(BodyIdArray* array, const BodyId& id)
{
    const int32_t capacity = static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu);
    if (array->size == capacity)
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, sizeof(BodyId));

    BodyId* entry = array->entries + array->size;
    if (entry)
        *entry = id;
    ++array->size;
}

// @f4 0x1414d4740  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:152
// src: PC_PDB_2019 0x1414d4740  hknpBodyManager::removeSingleBodyFromPendingAddLists (Havok 2014.1, hknpBodyManager.cpp)


class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
        };
        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

protected:
    hkBool32 removeSingleBodyFromPendingAddLists(hknpBodyId bodyId);

public:

    hkUint8 m_pad0[0x88];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;
};

hkBool32 hknpBodyManager::removeSingleBodyFromPendingAddLists(hknpBodyId bodyId)
{
    int changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
    if (changeIndex == 0x7fffffff)
    {
        return 0;
    }
    ScheduledBodyChange& change = m_scheduledBodyChanges[changeIndex];
    if (!change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE))
    {
        return 0;
    }
    hkArray<hknpBodyId>& list = change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE) ? m_bodiesToAddAsActive : m_bodiesToAddAsInactive;
    int last = list.getSize() - 1;
    int index = change.m_pendingAddIndex;
    if (index != last)
    {
        hknpBodyId movedId = list[last];
        m_scheduledBodyChanges[m_scheduledBodyChangeIndices[movedId.value()]].m_pendingAddIndex = index;
        list[index] = movedId;
    }
    list.popBack();
    change.m_pendingAddIndex = 0x7fffffff;
    change.m_scheduledBodyFlags.clear(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE);
    return 1;
}

// @f4 0x1414d4800  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_reserve

// @f4 0x1414d4860  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpSolverVelocity_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_reserve

// @f4 0x1414d48e0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.inl:52
namespace ns_hknpDeactivationManager_reserveNumMotions {
struct ArrayStorage {
    void* data;
    unsigned size;
    unsigned capacity;
};

struct hknpDeactivationManager {
    char pad0[8];
    ArrayStorage m_deactivationStates;
    void reserveNumMotions(int count);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* table, ArrayStorage* array, int newCapacity, int elemSize);

void hknpDeactivationManager::reserveNumMotions(int count) {
    if (count > (int)m_deactivationStates.size) {
        int capacity = m_deactivationStates.capacity & 0x3fffffff;
        ArrayStorage* array = &m_deactivationStates;
        if (capacity < count) {
            int doubled = capacity * 2;
            int newCapacity = count < doubled ? doubled : count;
            int result;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCapacity, 0x10);
        }
        array->size = count;
    }
}
}   // namespace ns_hknpDeactivationManager_reserveNumMotions

// @f4 0x1414d4960  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. The object is an intrusively reference-counted node: a 16-bit count
// packed next to a 16-bit flag word, released through its vtable when the count drops to zero.
class hknpBodyQualityLibrary {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void getClassType();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. A single-owner handle that releases the object it used to point at.
class RefCountedHandle {
public:
    void hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount(hknpBodyQualityLibrary* object);

    hknpBodyQualityLibrary* m_ptr;
};

void RefCountedHandle::hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount(hknpBodyQualityLibrary* e)
{
    hknpBodyQualityLibrary* old = m_ptr;
    if (old && old != e && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = e;
}
}   // namespace ns_hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount

// @f4 0x1414d49d0  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpMaterialLibrary
{
public:
    virtual ~hknpMaterialLibrary();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpMaterialLibrary_setAndDontIncrementRefCount(hknpMaterialLibrary** slot, hknpMaterialLibrary* object)
{
    hknpMaterialLibrary* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x1414d4a40  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpMotionPropertiesLibrary
{
public:
    virtual ~hknpMotionPropertiesLibrary();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpMotionPropertiesLibrary_setAndDontIncrementRefCount(hknpMotionPropertiesLibrary** slot, hknpMotionPropertiesLibrary* object)
{
    hknpMotionPropertiesLibrary* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x1414d4ae0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hknpDeactivationState_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_setSize

// @f4 0x1414d4b40  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_setSize {
namespace hkBlockStreamBase {
class LinkedRange { public:
 unsigned __int64 field00; unsigned field08; unsigned m_numElements; void* m_next; unsigned __int64 field18;
 LinkedRange():m_numElements(0),m_next(0){}
};
}
// src: PC_PDB_2019 0x1414d4b40
void hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_setSize(hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>* self,int size){ self->setSize(size); }
}   // namespace ns_hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_setSize

// @f4 0x1414d4bd0  Havok/physics/physics/dynamics/world/grid/hknpgrid.inl:29
namespace ns_hknpGrid_hkBlockStreamBase_LinkedRange_setSize {
class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline Range() { m_numElements = 0; }

        Block* m_startBlock;           // 00
        int m_startByteLocation;       // 08
        int m_numElements;             // 0C
    };

    __declspec(align(16)) class LinkedRange : public Range
    {
    public:
        __forceinline LinkedRange() { m_next = nullptr; }

        __forceinline void clearRange()
        {
            m_startBlock = nullptr;
            m_numElements = 0;
            m_next = nullptr;
        }

        LinkedRange* m_next;           // 10
    };
};

template <typename T>
class hknpGrid
{
public:
    void setSize(int size);

    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1414d4bd0
template <>
void hknpGrid<hkBlockStreamBase::LinkedRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        m_entries[i].clearRange();
    }
}
}   // namespace ns_hknpGrid_hkBlockStreamBase_LinkedRange_setSize
