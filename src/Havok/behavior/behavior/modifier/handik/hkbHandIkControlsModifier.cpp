// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "hkbContext.h"
#include "types/hkbHandle.h"

// @f4 0x141edf850  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.cpp:33
namespace ns_hkbHandIkControlsModifier_deactivate {
class hkbHandIkControlsModifier {
    struct Hand { char controls[48]; hkReferencedObject* target; char handState[56]; };
    char modifierState[0x50];
    Hand* hands; int count;
public:
    virtual void deactivate(const hkbContext&);
};
void hkbHandIkControlsModifier::deactivate(const hkbContext&) {
    for (int i=0; i<count; ++i) {
        if (hands[i].target) {
            hands[i].target->removeReference();
            hands[i].target=0;
        }
    }
}
}   // namespace ns_hkbHandIkControlsModifier_deactivate

// @f4 0x141edfa40  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.cpp:79
namespace ns_hkbHandIkControlsModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbHandIkControlsModifier_ctor(uint64_t, uint64_t);

void hkbHandIkControlsModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbHandIkControlsModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbHandIkControlsModifier_cloneNode

// @f4 0x141edfa90  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.cpp:84
void hkbHandIkControlsModifierUtils_modifyInternal(void*, void*, void*);

void hkbHandIkControlsModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbHandIkControlsModifierUtils_modifyInternal(apArg1, apArg3, apArg3);
}

// @f4 0x141edfaa0  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.cpp:25
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbHandIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbHandIkControlsModifier();
  hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbHandIkControlsModifier::hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x4e;
}

// @f4 0x141edffc0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbHandIkControlsModifier_Hand_hkContainerHeapAllocator_dtor {
// addr: 0x1400603a0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_hkbHandIkControlsModifier_Hand_hkContainerHeapAllocator_dtor(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbHandIkControlsModifier_Hand_hkContainerHeapAllocator_dtor

// @f4 0x141ee0030
namespace ns_hkbHandIkControlsModifier_dtor {
class LocalObject;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern LocalObject hkContainerHeapAllocator_s_alloc;

void hkbNode_dtor(void* object);

struct hkbHandIkControlsModifier {
    uint8_t unk000[0x58];
    void* m_hands_m_data;
    uint32_t m_hands_m_size;
    int32_t m_hands_m_capacityAndFlags;
};

void hkbHandIkControlsModifier_dtor(hkbHandIkControlsModifier* object)
{
    int32_t count = object->m_hands_m_capacityAndFlags;
    object->m_hands_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(object->m_hands_m_data, bytes);
    }
    object->m_hands_m_data = 0;
    object->m_hands_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    hkbNode_dtor(object);
}
}   // namespace ns_hkbHandIkControlsModifier_dtor

// @f4 0x141ee0090  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.h:24
namespace ns_hkbHandIkControlsModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbHandIkControlsModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbHandIkControlsModifier_operator_new

// @f4 0x141ee00c0  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbHandIkControlsModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ee0110  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbHandIkControlsModifier {

struct hkbHandIkControlData {
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT = 0, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY };

    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkbHandle* m_targetHandle;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_extrapolationTimeStep;
    hkReal m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier {
public:
    struct Hand {
        hkbHandIkControlData m_controlData;
        hkInt32 m_handIndex;
        hkBool m_enable;
    };
};

typedef hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator> HandArray;

// src: PC_PDB_2019 0x141ee0110
HandArray& hkArray_operator_assign_hkbHandIkControlsModifier(HandArray* self, const HandArray& a)
{
    *self = a;
    return *self;
}
}   // namespace ns_hkArray_operator_assign_hkbHandIkControlsModifier

// @f4 0x141ee0a00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbHandIkControlsModifier_Hand_clearAndDeallocate {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbHandIkControlsModifier
{
public:
    struct Hand
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
    };
};

// src: PC_PDB_2019 0x141ee0a00
template <>
void hkArrayBase<hkbHandIkControlsModifier::Hand>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkbHandIkControlsModifier::Hand>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbHandIkControlsModifier_Hand_clearAndDeallocate

// @f4 0x141ee0a60  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbHandIkControlsModifier_Hand_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141ee0ad0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbHandIkControlsModifier {
// addr: 0x1400603a0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_clearAndDeallocate_hkbHandIkControlsModifier(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbHandIkControlsModifier

// @f4 0x141ee0b30  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkbHandIkControlsModifier_Hand_copy {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint32_t hkUint32;





template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141ee0b30
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkbHandIkControlData
{
    enum HandleChangeMode
    {
    };

    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkbHandle* m_targetHandle;
    float m_transformOnFraction;
    float m_normalOnFraction;
    float m_fadeInDuration;
    float m_fadeOutDuration;
    float m_extrapolationTimeStep;
    float m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier
{
public:
    struct Hand
    {
        hkbHandIkControlData m_controlData;
        int m_handIndex;
        hkBool m_enable;
    };
};

template void hkArrayBase<hkbHandIkControlsModifier::Hand>::copy(hkbHandIkControlsModifier::Hand* dst, const hkbHandIkControlsModifier::Hand* src, int n);
}   // namespace ns_hkArrayBase_hkbHandIkControlsModifier_Hand_copy
