// Functions of gamebryo/corelibs/nianimation/BSAnimNoteListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <atomic>
#include "shared/NiTMallocInterface.h"
#include "fields/BSAnimNoteListener.h"

// @f4 0x141c26e00  gamebryo/corelibs/nianimation/BSAnimNoteListener.cpp:31
namespace ns_BSAnimNoteListener_ctor {
void* NiMalloc_uint64(size_t bytes);      // NiAlloc

namespace BSAnimNoteListener
{
    struct BSAnimReceiverType;
}


// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray() throw()
    {
        maxSize = 0;
        base = 0;
        size = 0;
        growBy = 1;
        usedSize = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray() throw()
        : NiTArray<T, NiTMallocInterface<T> >()
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

typedef NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*> Array;

Array* BSAnimNoteListener_ctor(Array* self)
{
    self->Array::NiTPrimitiveArray();
    return self;
}
}   // namespace ns_BSAnimNoteListener_ctor

// @f4 0x141c26e30  gamebryo/corelibs/nianimation/BSAnimNoteListener.cpp:35
extern unsigned char NiTArray_vftable_BSAnimNoteListener[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void NiFree_NiMemoryDefines(__int64);

void BSAnimNoteListener_dtor(__int64 obj)
{
    unsigned int value;
    __int64 count;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr;
    __int64 value5;
    value = *(unsigned short *)&((fields::BSAnimNoteListener *)obj)->ReceiverA_m_usSize;
    if (value != 0) {
        count = value;
        do {
            value2 = *(unsigned short *)&((fields::BSAnimNoteListener *)obj)->ReceiverA_m_usSize;
            if ((unsigned short)value2 == 0) {
                value3 = 0;
                goto done;
            }
            value4 = (unsigned int)(unsigned short)((unsigned short)value2 - 1);
            ptr = *(__int64 *)&((fields::BSAnimNoteListener *)obj)->ReceiverA_m_pBase;
            *(unsigned short *)&((fields::BSAnimNoteListener *)obj)->ReceiverA_m_usSize = (unsigned short)value4;
            value3 = *(__int64*)(ptr + value4 * 8);
            *(__int64*)(ptr + value4 * 8) = 0;
            if (value3 != 0) {
                *(unsigned short *)&((fields::BSAnimNoteListener *)obj)->ReceiverA_m_usESize += (unsigned short)65535;
            }
            done:
            if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value3, 0);
            --count;
        } while (count != 0);
    }
    value5 = *(__int64 *)&((fields::BSAnimNoteListener *)obj)->ReceiverA_m_pBase;
    *(__int64*)obj = (__int64)NiTArray_vftable_BSAnimNoteListener;
    NiFree_NiMemoryDefines(value5);
}

// @f4 0x141c26f00  gamebryo/corelibs/nianimation/BSAnimNoteListener.cpp:50
namespace ns_BSAnimNoteListener_Register {
class BSAnimNoteListener;

class IBSAnimNoteReceiver
{
public:
    virtual ~IBSAnimNoteReceiver();
};

namespace BSAnimNote
{
enum AnimNoteType
{
    kAnimNoteType_None = 0
};
}

class MemoryManager
{
    friend class BSAnimNoteListener;

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abClear);
};

extern "C"
{
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
}


template <class T, class Alloc>
class NiTArray
{
public:
    void SetSize(unsigned int auiNewSize);

    void* m_pkAllocator;
    T* m_pBase;
    unsigned short usSize;
    unsigned short usUsed;
    unsigned short usActive;
    unsigned short usGrowBy;
};

class BSAnimNoteListener
{
public:
    struct BSAnimReceiverType
    {
        BSAnimNote::AnimNoteType eType;
        IBSAnimNoteReceiver* pkReceiver;
    };

    NiTArray<BSAnimReceiverType*, NiTMallocInterface<BSAnimReceiverType*> > ReceiverA;

    bool Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver);
};

bool BSAnimNoteListener::Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver) // src: PC_PDB_2019 0x141c26f00
{
    int iFound = -1;
    unsigned int uiIndex = 0;
    unsigned int uiUsed = ReceiverA.usUsed;

    if (uiUsed)
    {
        BSAnimReceiverType** ppkReceiver = ReceiverA.m_pBase;
        for (; uiIndex < uiUsed; ++uiIndex)
        {
            BSAnimReceiverType* pkReceiver = *ppkReceiver;
            if (pkReceiver->eType == aeType && pkReceiver->pkReceiver == apReceiver)
                iFound = (int)uiIndex;
            ++ppkReceiver;
        }
        if (iFound != -1)
            return false;
    }

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSAnimReceiverType* pkNew = (BSAnimReceiverType*)MemoryManager_Instance_cbuffer.Allocate(sizeof(BSAnimReceiverType), 0, false);
    if (pkNew)
    {
        pkNew->eType = aeType;
        pkNew->pkReceiver = apReceiver;
    }
    else
        pkNew = nullptr;

    unsigned int uiOld = ReceiverA.usUsed;
    if (uiOld >= (unsigned int)ReceiverA.usSize)
        ReceiverA.SetSize(uiOld + ReceiverA.usGrowBy);

    unsigned int uiNewUsed = ReceiverA.usUsed;
    if (uiOld >= uiNewUsed)
    {
        ReceiverA.usUsed = (unsigned short)(uiOld + 1);
        if (pkNew)
            ++ReceiverA.usActive;
    }
    else
    {
        if (pkNew)
        {
            if (ReceiverA.m_pBase[uiOld] == nullptr)
                ++ReceiverA.usActive;
        }
        else if (ReceiverA.m_pBase[uiOld] != nullptr)
            --ReceiverA.usActive;
    }

    ReceiverA.m_pBase[uiOld] = pkNew;
    return false;
}
}   // namespace ns_BSAnimNoteListener_Register

// @f4 0x141c27020  gamebryo/corelibs/nianimation/BSAnimNoteListener.cpp:66
namespace ns_BSAnimNoteListener_Unregister {
struct IBSAnimNoteReceiver {};

namespace BSAnimNote
{
enum AnimNoteType : int {};
}

struct BSAnimReceiverType
{
    BSAnimNote::AnimNoteType type;
    uint32_t pad04;
    IBSAnimNoteReceiver* receiver;
};

struct NiTPrimitiveArrayReceiver
{
    uint8_t pad00[8];
    BSAnimReceiverType** entries;
    uint16_t pad10;
    uint16_t count;
    uint16_t esize;
};

struct BSAnimNoteListener
{
    NiTPrimitiveArrayReceiver ReceiverA;

    bool Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver);
};

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
}

void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool freeBlock);
void NiTArray_Compact(BSAnimNoteListener* array);

// src: PC_PDB_2019 0x141c27020
bool BSAnimNoteListener::Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver)
{
    uint32_t count = ReceiverA.count;
    uint32_t index = 0xffffffff;
    uint32_t i = 0;
    void* removed = 0;

    if (count != 0)
    {
        BSAnimReceiverType** entries = ReceiverA.entries;
        for (; i < count; ++i, ++entries)
        {
            BSAnimReceiverType* entry = *entries;
            if (entry->type == aeType && entry->receiver == apReceiver)
                index = i;
        }

        if (index == 0xffffffff)
            return false;

        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (index < count)
        {
            BSAnimReceiverType* ptr = ReceiverA.entries[index];
            ReceiverA.entries[index] = 0;
            if (ptr != nullptr)
                --ReceiverA.esize;
            uint32_t last = static_cast<uint16_t>(ReceiverA.count - 1);
            if (index == last)
                ReceiverA.count = last;
            removed = ptr;
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, removed, false);
        NiTArray_Compact(this);
        return true;
    }

    return false;
}
}   // namespace ns_BSAnimNoteListener_Unregister

// @f4 0x141c27100  gamebryo/corelibs/nianimation/BSAnimNoteListener.cpp:84
namespace ns_BSAnimNoteListener_UnregisterAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct BSAnimNoteListener {
    char pad0[8];
    void** ReceiverA_m_pBase;       // 0x08
    uint16_t ReceiverA_m_usMaxSize;
    uint16_t ReceiverA_m_usSize;     // 0x12
    uint16_t ReceiverA_m_usESize;      // 0x14

    void* Pop() throw()
    {
        void* item;
        if (ReceiverA_m_usSize == 0) {
            item = 0;
        } else {
            --ReceiverA_m_usSize;
            item = ReceiverA_m_pBase[ReceiverA_m_usSize];
            ReceiverA_m_pBase[ReceiverA_m_usSize] = 0;
            if (item)
                --ReceiverA_m_usESize;
        }
        return item;
    }

    bool BSAnimNoteListener_UnregisterAll();
};

bool BSAnimNoteListener::BSAnimNoteListener_UnregisterAll()
{
    uint32_t c = ReceiverA_m_usSize;
    if (c) {
        size_t n = c;
        do {
            void* item = Pop();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(item, false);
        } while (--n);
        return true;
    }
    return false;
}
}   // namespace ns_BSAnimNoteListener_UnregisterAll

// @f4 0x141c271c0  gamebryo/corelibs/nianimation/BSAnimNoteListener.cpp:123
class DispatchInterface_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void BSAnimNoteListener_Update(uint64_t self, uint64_t apNote)
{
    const uint16_t value231 = *reinterpret_cast<const uint16_t*>(self + 0x12);
    if (static_cast<uint16_t>(0) >= value231) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value321 + (static_cast<uint64_t>(loopValue1) * 8));
            const uint32_t value401 = *reinterpret_cast<const uint32_t*>(apNote + 0x10);
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361);
            if (!(value431 != value401)) {
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value361 + 0x8);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(value471);
                reinterpret_cast<DispatchInterface_39*>(value471)->Invoke(apNote);
            }
            const uint16_t value601 = *reinterpret_cast<const uint16_t*>(self + 0x12);
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < static_cast<uint32_t>(value601)) {
                continue;
            } else {
                return;
            }
        }
    }
}

// @f4 0x141c27260  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ctor_BSAnimNoteListener {
// NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (Gamebryo array of 8-byte BSAnimNoteListener::BSAnimReceiverType* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BSAnimNoteListenerBSAnimReceiverType {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (src: RTTI)
extern const void* const NiTArray_vftable_BSAnimNoteListener[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>>(maxSize, growBy)
NiTArray_BSAnimNoteListenerBSAnimReceiverType* ConstructNiTArray_BSAnimNoteListenerBSAnimReceiverType(NiTArray_BSAnimNoteListenerBSAnimReceiverType* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_BSAnimNoteListener;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ctor_BSAnimNoteListener

// @f4 0x141c272b0  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_BSAnimNoteListener_BSAnimReceiverType_ctor {
// NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*>, a NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> base and of NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*> (src: RTTI)
extern const void* const NiTArray_vftable_BSAnimNoteListener[];
extern const void* const NiTPrimitiveArray_BSAnimNoteListener_BSAnimReceiverType_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType* ConstructNiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType(NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_BSAnimNoteListener;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_BSAnimNoteListener_BSAnimReceiverType_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_BSAnimNoteListener_BSAnimReceiverType_ctor

// @f4 0x141c27360
namespace ns_NiTArray_scalar_deleting_dtor_BSAnimNoteListener {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_BSAnimNoteListener;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_BSAnimNoteListener(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_BSAnimNoteListener;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_BSAnimNoteListener

// @f4 0x141c273d0
namespace ns_NiTPrimitiveArray_scalar_deleting_dtor_BSAnimNoteListener {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_BSAnimNoteListener;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTPrimitiveArray_scalar_deleting_dtor_BSAnimNoteListener(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_BSAnimNoteListener;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTPrimitiveArray_scalar_deleting_dtor_BSAnimNoteListener

// @f4 0x141c27440  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_Add_BSAnimNoteListener {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize_BSAnimNoteListener(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_SetAt_BSAnimNoteListener(Object* object, uint32_t count, void* source);

uint32_t NiTArray_Add_BSAnimNoteListener(Object* object, void* element)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize_BSAnimNoteListener(object, count + object->unknown016, capacity);
    NiTArray_SetAt_BSAnimNoteListener(object, count, element);
    return count;
}
}   // namespace ns_NiTArray_Add_BSAnimNoteListener

// @f4 0x141c274a0  gamebryo/corelibs/nimain/NiTArray.inl:400
namespace ns_NiTArray_Compact_BSAnimNoteListener {
void* NiMalloc(unsigned long long size);
void NiFree(void* p);
struct BSAnimReceiverType;
class NiTArrayRecv
{
public:
    char unk00[8];
    BSAnimReceiverType** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    void NiTArray_Compact();
};
// src: PC_PDB_2019 0x141c274a0
void NiTArrayRecv::NiTArray_Compact()
{
    unsigned short usE = m_usESize;
    unsigned short usS = m_usSize;
    if (usE == usS)
        return;
    if (usE != 0)
    for (unsigned short i = 0, usDest = 0; i < m_usSize; i++)
    {
        BSAnimReceiverType* e = m_pBase[i];
        if (e)
        {
            if (m_pBase[usDest] != e)
                m_pBase[usDest] = e;
            usDest++;
        }
    }
    unsigned short usNew = m_usESize;
    BSAnimReceiverType** pOld = m_pBase;
    m_usSize = usNew;
    m_usMaxSize = usNew;
    if (usNew > 0)
    {
        m_pBase = (BSAnimReceiverType**)NiMalloc(usNew * sizeof(void*));
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = pOld[i];
    }
    else
    {
        m_pBase = 0;
    }
    NiFree(pOld);
}
}   // namespace ns_NiTArray_Compact_BSAnimNoteListener

// @f4 0x141c27650  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_SetAt_BSAnimNoteListener {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void NiTArray_SetAt_BSAnimNoteListener(SlotArray* array, unsigned int uiIndex, void** element)
{
    if (uiIndex >= array->size) {
        array->size = (unsigned short)(uiIndex + 1);
        if (*element) {
            ++array->occupied;
        }
    } else if (*element) {
        if (!array->slots[uiIndex]) {
            ++array->occupied;
        }
    } else if (array->slots[uiIndex]) {
        --array->occupied;
    }
    array->slots[uiIndex] = *element;
}
}   // namespace ns_NiTArray_SetAt_BSAnimNoteListener

// @f4 0x141c276c0  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_SetAtGrow_BSAnimNoteListener {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_BSAnimNoteListener(Object* object, uint32_t index);
void NiTArray_SetAt_BSAnimNoteListener(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_BSAnimNoteListener(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_SetSize_BSAnimNoteListener(object, object->offset + uiIndex);
    }
    NiTArray_SetAt_BSAnimNoteListener(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_SetAtGrow_BSAnimNoteListener

// @f4 0x141c27710  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_SetSize_BSAnimNoteListener {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct NiTArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_SetSize_BSAnimNoteListener(NiTArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_SetSize_BSAnimNoteListener
