// Functions of gamebryo/corelibs/nianimation/NiKeyframeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "shared/OwnedRef.h"
#include "NiPointer.h"
#include "shared/NiTMapItem.h"
#include "types/NiRTTI.h"
#include "types/NiKeyframeManager.h"
#include "types/NiSequence.h"

// @f4 0x141c3b3b0  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:115
namespace ns_NiKeyframeManager_LinkObject {
uint64_t NiTimeController_LinkObject();
uint64_t NiStream_GetNumberOfLinkIDs(uint64_t);
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NiTStringTemplateMap_SetAt_NiPointer(uint64_t, uint64_t, uint64_t);

uint64_t NiKeyframeManager_LinkObject(uint64_t self, uint64_t kStream)
{
    uint64_t outputValue1;
    NiTimeController_LinkObject();
    const uint64_t callResult241 = NiStream_GetNumberOfLinkIDs(kStream);
    if (static_cast<uint32_t>(callResult241) == 0) {
        return callResult241;
    } else {
        uint64_t loopValue1 = static_cast<uint64_t>(static_cast<uint32_t>(callResult241));
        for (;;) {
            const uint64_t callResult431 = NiStream_GetObjectFromLinkID(kStream);
            outputValue1 = callResult431;
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult431 + 0x10);
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult431)->value);
            const uint64_t callResult701 = NiTStringTemplateMap_SetAt_NiPointer(self + 0x48, value531, reinterpret_cast<uintptr_t>(&outputValue1));
            loopValue1 = (loopValue1 - 1);
            if (loopValue1 != 0) {
                continue;
            } else {
                return callResult701;
            }
        }
    }
}
}   // namespace ns_NiKeyframeManager_LinkObject

// @f4 0x141c3b420  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:140
namespace ns_NiKeyframeManager_RegisterStreamables {
void NiTimeController_RegisterStreamables();

void NiKeyframeManager_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace ns_NiKeyframeManager_RegisterStreamables

// @f4 0x141c3b430  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:146
void NiTimeController_SaveBinary();

void NiKeyframeManager_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}

// @f4 0x141c3b440  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:152
namespace ns_NiKeyframeManager_IsEqual {
void NiTimeController_IsEqual();

void NiKeyframeManager_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace ns_NiKeyframeManager_IsEqual

// @f4 0x141c3b4e0  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:29
namespace ns_NiKeyframeManager_ctor {
uint64_t NiTimeController_ctor();
uint64_t NiMalloc_uint64(uint32_t);
uint64_t memset_2(uint64_t, uint32_t, uint64_t);

extern unsigned char NiKeyframeManager_vftable[];
extern unsigned char NiTMapBase_vftable_NiPointer[];
extern unsigned char NiTStringPointerMap_NiPointer_NiSequence_vftable[];

uint64_t NiKeyframeManager_ctor(uint64_t self)
{
    NiTimeController_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiKeyframeManager_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x50) = 0x25;
    *reinterpret_cast<uint32_t*>(self + 0x60) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x48) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_NiPointer);
    const uint64_t callResult2 = NiMalloc_uint64(0x128);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(self + 0x50);
    *reinterpret_cast<uint64_t*>(self + 0x58) = callResult2;
    memset_2(callResult2, 0, (static_cast<uint64_t>(value7) << 3));
    *reinterpret_cast<uint8_t*>(self + 0x68) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x48) = reinterpret_cast<uintptr_t>(NiTStringPointerMap_NiPointer_NiSequence_vftable);
    return self;
}
}   // namespace ns_NiKeyframeManager_ctor

// @f4 0x141c3b550  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:33
namespace ns_NiKeyframeManager_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct NiKeyframeManager
{
    uint8_t unknown000[0x38];
    NiObjectNET* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiKeyframeManager_TargetIsRequiredType(const NiKeyframeManager* object)
{
    NiObjectNET* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_NiKeyframeManager_TargetIsRequiredType

// @f4 0x141c3b640  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:57
namespace ns_NiKeyframeManager_Add_NiSequence {
extern "C" void NiTStringTemplateMap_SetAt_NiPointer(void* container, void* value, void** ref);

// src: reasoned name
struct NiSequence
{
    uint8_t  m_auGap00[8];
    long     m_uiRefCount;   // 0x08
    uint8_t  m_auGap0c[4];
    void*    m_pcName;    // 0x10
};

// src: reasoned name
struct NiKeyframeManager
{
    uint8_t m_auGap00[0x48];
    uint8_t m_kField48[8];  // 0x48
    bool Add(NiSequence* object);
};

// src: reasoned name — adds a referenced value to the container at +0x48.
bool NiKeyframeManager::Add(NiSequence* pkSequence)
{
    void* value = pkSequence->m_pcName;
    NiSequence* ref = pkSequence;
    _InterlockedIncrement(&pkSequence->m_uiRefCount);
    NiTStringTemplateMap_SetAt_NiPointer(&m_kField48, value, (void**)&ref);
    return true;
}
}   // namespace ns_NiKeyframeManager_Add_NiSequence

// @f4 0x141c3b670  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:67
// Same code as 0x14019c020 (matched). Original name unknown.
void NiKeyframeManager_CreateObject();

void CreateNS_NiKeyframeManager_Create(void)
{
    NiKeyframeManager_CreateObject();
    return;
}

// @f4 0x141c3b6c0  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_NiPointer {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_NiPointer;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_NiPointer(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_NiPointer(unsigned int uiHashSize)
{
    this->bucketCount = uiHashSize;
    this->vtable = &NiTMapBase_vftable_NiPointer;
    this->size = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_NiPointer

// @f4 0x141c3b710  gamebryo/corelibs/nimain/nitpointermap.h:29
namespace ns_NiTPointerMap_char_NiPointer_NiSequence_ctor {
class NiSequence;
template <class T> class NiPointer;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDV?$NiPointer@VNiSequence@@@@@@6B@)
template <>
NiTPointerMap<const char*, NiPointer<NiSequence>>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, NiPointer<NiSequence>>(hashSize)
{
}
}   // namespace ns_NiTPointerMap_char_NiPointer_NiSequence_ctor

// @f4 0x141c3b770  gamebryo/corelibs/nimain/nitstringmap.inl:27
namespace ns_NiTStringPointerMap_NiPointer_NiSequence_ctor {
void* NiMalloc_uint64(uint32_t size);

// src: RTTI
class NiSequence;

// src: RTTI
template <class T0>
class NiPointer;

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_uint64(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<NiPointer<NiSequence > > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiPointer<NiSequence > >, NiPointer<NiSequence > > {
public:
    NiTStringPointerMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<NiPointer<NiSequence > >::NiTStringPointerMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiPointer<NiSequence > >, NiPointer<NiSequence > >(hashSize, copy)
{
}
}   // namespace ns_NiTStringPointerMap_NiPointer_NiSequence_ctor

// @f4 0x141c3b7e0  gamebryo/corelibs/nimain/nitstringmap.inl:34
namespace ns_NiTStringTemplateMap_ctor_NiPointer {
// src: RTTI (vtable symbols), Gamebryo SDK layout.
void* NiMalloc_uint64(uint32_t bytes) throw();

class NiSequence;


template <class T>
class NiTPointerAllocator
{
};

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    explicit NiTMapBase(uint32_t hashSize) throw() : hashSize(hashSize), count(0)
    {
        table = static_cast<void**>(NiMalloc_uint64(hashSize * 8));
        memset(table, 0, (size_t)this->hashSize * 8);
    }

    virtual ~NiTMapBase();
    virtual uint32_t KeyToHashIndex(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;

    uint32_t hashSize;      // 0x08
    void** table;           // 0x10
    uint32_t count;         // 0x18
};

template <class Key, class Value>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Value>
{
public:
    explicit NiTPointerMap(uint32_t hashSize) throw()
        : NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Value>(hashSize) {}
};

template <class Base, class Value>
class NiTStringTemplateMap : public Base
{
public:
    NiTStringTemplateMap(uint32_t hashSize, bool copyKeys) throw();

    virtual ~NiTStringTemplateMap();

    bool copyKeys;          // 0x20
};

template <class Base, class Value>
NiTStringTemplateMap<Base, Value>::NiTStringTemplateMap(uint32_t hashSize, bool copyKeys) throw()
    : Base(hashSize), copyKeys(copyKeys)
{
}

template NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence> >, NiPointer<NiSequence> >::NiTStringTemplateMap(uint32_t, bool) throw();
}   // namespace ns_NiTStringTemplateMap_ctor_NiPointer

// @f4 0x141c3b870  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_NiPointer {
uint64_t NiTMapBase_RemoveAll_NiPointer();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_NiPointer[];

uint64_t NiTMapBase_dtor_NiPointer(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_NiPointer);
    NiTMapBase_RemoveAll_NiPointer();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_dtor_NiPointer

// @f4 0x141c3b8a0  gamebryo/corelibs/nimain/nitpointermap.inl:18
namespace ns_NiTPointerMap_char_NiPointer_NiSequence_dtor {
// NiTPointerMap<const char*, NiPointer<NiSequence>> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_char_NiPointer_NiSequence {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_char_NiPointer_NiSequence_vftable[];
extern const void* const NiTMapBase_vftable_NiPointer[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_NiPointer(NiTPointerMap_char_NiPointer_NiSequence* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTPointerMap<const char*, NiPointer<NiSequence>> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_char_NiPointer_NiSequence(NiTPointerMap_char_NiPointer_NiSequence* map)
{
    map->vtable = NiTPointerMap_char_NiPointer_NiSequence_vftable;
    NiTMapBase_RemoveAll_NiPointer(map);
    map->vtable = NiTMapBase_vftable_NiPointer;
    NiTMapBase_RemoveAll_NiPointer(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_char_NiPointer_NiSequence_dtor

// @f4 0x141c3b8f0  gamebryo/corelibs/nimain/nitstringmap.inl:40
namespace ns_NiTStringTemplateMap_dtor_NiPointer {
// Reference: saved FNV nitstringmap.inl copied-key destructor. Target template identities and all three vtable transitions independently resolved.
extern void NiFree(void*);
extern const unsigned char NiTStringTemplateMap_vftable_NiPointer[],NiTPointerMap_char_NiPointer_NiSequence_vftable[],NiTMapBase_vftable_NiPointer[];
class NiSequence;template<class T>class NiPointer;template<class Key,class Value>class NiTPointerMap;
struct Node {Node* next;const char* key;void* value;};
// src: original RTTI NiTStringTemplateMap<NiTPointerMap<const char*,NiPointer<NiSequence>>,NiPointer<NiSequence>>.
// Explicit ABI storage view; node value and unknown map fields are not otherwise interpreted.
template<class Base,class Value>class NiTStringTemplateMap {public:const void* vtable;unsigned bucketCount,fieldc;Node** table;unsigned elementCount,field1c;bool copy;void NiTMapBase_RemoveAll_NiPointer();~NiTStringTemplateMap();};
template<> NiTStringTemplateMap<NiTPointerMap<const char*,NiPointer<NiSequence>>,NiPointer<NiSequence>>::~NiTStringTemplateMap(){vtable=NiTStringTemplateMap_vftable_NiPointer;if(copy){for(unsigned i=0;i<bucketCount;++i){Node* item=table[i];while(item){Node* old=item;item=item->next;NiFree((void*)old->key);}}}vtable=NiTPointerMap_char_NiPointer_NiSequence_vftable;NiTMapBase_RemoveAll_NiPointer();vtable=NiTMapBase_vftable_NiPointer;NiTMapBase_RemoveAll_NiPointer();NiFree(table);}
}   // namespace ns_NiTStringTemplateMap_dtor_NiPointer

// @f4 0x141c3b990
namespace ns_NiKeyframeManager_dtor {
// NiKeyframeManager_dtor: runs NiTStringTemplateMap_dtor_NiPointer on its part at +0x48, then NiTimeController_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void NiTStringTemplateMap_dtor_NiPointer();
};

struct NiKeyframeManager {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_pkTarget;  // 38
    uint64_t m_spNext;  // 40
    Inner part;  // 48

    void NiTimeController_dtor();
    void NiKeyframeManager_dtor();
};

void NiKeyframeManager::NiKeyframeManager_dtor()
{
    part.NiTStringTemplateMap_dtor_NiPointer();
    NiTimeController_dtor();
}
}   // namespace ns_NiKeyframeManager_dtor

// @f4 0x141c3b9b0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_NiSequence_operator_assign_NiKeyframeManager {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiSequence_operator_assign_NiKeyframeManager(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiSequence_operator_assign_NiKeyframeManager

// @f4 0x141c3b9f0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiSequence_operator_assign_NiKeyframeManager_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141c3ba50
void NiTMapBase_RemoveAll_NiPointer(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMapBase_vftable_NiPointer[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseNiTPointerAllocatorUnsignedInt64CharConstNiPointerNiSequence; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseNiTPointerAllocatorUnsignedInt64CharConstNiPointerNiSequence(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_NiPointer;
    NiTMapBase_RemoveAll_NiPointer(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x141c3bac0
namespace ns_NiTPointerMap_char_NiPointer_NiSequence_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_NiPointer(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTPointerMap_char_NiPointer_NiSequence_vftable[];
extern const void* const NiTMapBase_vftable_NiPointer[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTPointerMapCharConstNiPointerNiSequence; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTPointerMapCharConstNiPointerNiSequence(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTPointerMap_char_NiPointer_NiSequence_vftable;
    NiTMapBase_RemoveAll_NiPointer(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_NiPointer;
    NiTMapBase_RemoveAll_NiPointer(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTPointerMap_char_NiPointer_NiSequence_scalar_deleting_dtor

// @f4 0x141c3bb40
namespace ns_NiTStringPointerMap_NiPointer_NiSequence_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTStringTemplateMap_dtor_NiPointer(void*, int);

void* NiTStringPointerMap_NiPointer_NiSequence_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTStringTemplateMap_dtor_NiPointer(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTStringPointerMap_NiPointer_NiSequence_scalar_deleting_dtor

// @f4 0x141c3bba0
namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiPointer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTStringTemplateMap_dtor_NiPointer(void*, int);

void* NiTStringTemplateMap_scalar_deleting_dtor_NiTPointerMap(void* apArg1, int apArg2)
{
    NiTStringTemplateMap_dtor_NiPointer(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiPointer

// @f4 0x141c3bc00
namespace ns_NiKeyframeManager_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiTStringTemplateMap_dtor_NiPointer(void* ptr);
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiKeyframeManager_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    NiTStringTemplateMap_dtor_NiPointer(self + 72);
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiKeyframeManager_scalar_deleting_dtor

// @f4 0x141c3bc80  gamebryo/corelibs/nimain/nitmapbase.inl:197
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_NiPointer()
{
}

// @f4 0x141c3bc90  gamebryo/corelibs/nimain/nitstringmap.inl:106
namespace ns_NiTStringTemplateMap_ClearValue_NiPointer {
struct NiTStringTemplateMap_ClearValue_NiTMap_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint8_t flag_20;
    uint32_t unk_field_5;
    uint16_t unk_field_6;
    uint8_t unk_field_7;
};

extern "C" void NiFree_NiMemoryDefines(void* ptr);

extern "C" void NiTStringTemplateMap_ClearValue_NiPointer(NiTStringTemplateMap_ClearValue_NiTMap_Target* rcx, void* pkItem)
{
    if (rcx->flag_20 != 0)
    {
        struct NiTStringTemplateMap_ClearValue_NiTMap_RDX
        {
            void* unk00;
            void* unk08;
        };

        NiTStringTemplateMap_ClearValue_NiTMap_RDX* rdx_struct = (NiTStringTemplateMap_ClearValue_NiTMap_RDX*)pkItem;
        NiFree_NiMemoryDefines(rdx_struct->unk08);
    }
}
}   // namespace ns_NiTStringTemplateMap_ClearValue_NiPointer

// @f4 0x141c3bcb0  gamebryo/corelibs/nimain/nitpointermap.inl:34
namespace ns_NiTPointerMap_char_NiPointer_NiSequence_DeleteItem {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(ListEntry* a_entry);
};

struct EntryListOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	EntryList m_list;  // 18

	void NiTPointerMap_char_NiPointer_NiSequence_DeleteItem(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x18.
void EntryListOwner::NiTPointerMap_char_NiPointer_NiSequence_DeleteItem(ListEntry* pkItem)
{
	NiRefObject* old = pkItem->m_object10.m_object;
	if (old) {
		pkItem->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(pkItem);
}
}   // namespace ns_NiTPointerMap_char_NiPointer_NiSequence_DeleteItem

// @f4 0x141c3bd00  gamebryo/corelibs/nianimation/NiKeyframeManager.h:30
extern const NiRTTI NiKeyframeManager_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiKeyframeManager::GetRTTI() const
{
    return &NiKeyframeManager_ms_RTTI;
}

// @f4 0x141c3bd10  gamebryo/corelibs/nimain/nitstringmap.inl:71
namespace ns_NiTStringTemplateMap_HashChar {
unsigned int NiTStringTemplateMap_HashChar(void*, unsigned char cKey, unsigned int uiCurrentHash)
{

	return (signed char)((unsigned char)cKey) + ((unsigned int)uiCurrentHash * 0x21);
}
}   // namespace ns_NiTStringTemplateMap_HashChar

// @f4 0x141c3bd20  gamebryo/corelibs/nimain/nitmapbase.inl:181
bool NiTMapBase_IsKeysEqual_NiPointer(void *, const void *left, const void *right) {
  return left == right;
}

// @f4 0x141c3bd30  gamebryo/corelibs/nimain/nitstringmap.inl:79
bool NiTStringTemplateMap_IsKeysEqual_NiPointer(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}

// @f4 0x141c3bd50  gamebryo/corelibs/nimain/nitmapbase.inl:171
namespace ns_NiTMapBase_KeyToHashIndex_NiPointer {
unsigned int NiTMapBase_KeyToHashIndex_NiPointer(char* apThis, unsigned __int64 key)
{
	return static_cast<unsigned int>(key % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_NiPointer

// @f4 0x141c3bd60  gamebryo/corelibs/nimain/nitstringmap.inl:59
unsigned int NiTStringTemplateMap_KeyToHashIndex_NiPointer(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}

// @f4 0x141c3bd90  gamebryo/corelibs/nimain/nitpointermap.inl:27
namespace ns_NiTPointerMap_char_NiPointer_NiSequence_NewItem {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_char_NiPointer_NiSequence_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m18);
}
}   // namespace ns_NiTPointerMap_char_NiPointer_NiSequence_NewItem

// @f4 0x141c3bda0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiSequence_Release {
// NiPointer_NiSequence_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiSequence {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiSequence_Release(NiSequence* a_object);
};

void Object::NiPointer_NiSequence_Release(NiSequence* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiSequence_Release

// @f4 0x141c3bdc0  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_NiPointer {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void KeyToHashIndex();
    virtual void IsKeysEqual();
    virtual void SetValue();
    virtual void ClearValue(MapEntry*);
    virtual void NewItem();
    virtual void DeleteItem(MapEntry*);

    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    int m_kAllocator_m_uiCount;

    void __thiscall NiTMapBase_RemoveAll_NiPointer();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll_NiPointer()
{
    unsigned int index;

    for (index = 0; index < this->m_uiHashSize; ++index)
    {
        while (this->m_ppkHashTable[index] != 0)
        {
            MapEntry* item = this->m_ppkHashTable[index];
            this->m_ppkHashTable[index] = this->m_ppkHashTable[index]->next;
            this->ClearValue(item);
            this->DeleteItem(item);
        }
    }

    this->m_kAllocator_m_uiCount = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_NiPointer

// @f4 0x141c3bf80  gamebryo/corelibs/nianimation/NiSequence.inl:42
// src: PC_PDB_2019 0x141c3bf80 (NiSequence::SetName, NiKeyframeManager.cpp)

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);


void NiSequence::SetName(const char* apcName)
{
    NiFree(m_pcName);
    m_pcName = 0;
    if (apcName)
    {
        size_t stLen = strlen(apcName) + 1;
        m_pcName = (char*)NiMalloc(stLen);
        strcpy_s(m_pcName, stLen, apcName);
    }
}

// @f4 0x141c3bff0  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_NiPointer {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

class NiSequence : public NiRefObject {};

template <class T>
class NiPointer
{
    T* m_pObject;

public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        T* previous = m_pObject;
        T* next = other.m_pObject;
        if (previous != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template <class T> class NiTPointerAllocator;

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual void SetValue(NiTMapItem<K, V>* pkItem, K key, V val);
};

template <>
// src: PC_PDB_2019 0x141c3bff0
void NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, NiPointer<NiSequence> >::SetValue(
    NiTMapItem<const char*, NiPointer<NiSequence> >* pkItem, const char* key, NiPointer<NiSequence> val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}
}   // namespace ns_NiTMapBase_SetValue_NiPointer

// @f4 0x141c3c110  gamebryo/corelibs/nianimation/NiKeyframeManager.h:42
namespace ns_NiKeyframeManager_Update {
class NiKeyframeManager;

void NiKeyframeManager_Update(NiKeyframeManager*)
{
}
}   // namespace ns_NiKeyframeManager_Update

// @f4 0x142af1810  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:23
namespace ns_init_NiKeyframeManager_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiKeyframeManager_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiKeyframeManager type by name.  src: STRING "NiKeyframeManager"
void init_NiKeyframeManager_ms_RTTI()
{
    NiRTTI_ctor(&NiKeyframeManager_ms_RTTI, "NiKeyframeManager", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_NiKeyframeManager_ms_RTTI
