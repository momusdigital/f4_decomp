// Functions of shared/nvflex/DebrisInstanceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdio>
#include <stdio.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "shared/AlwaysMatch.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/OwnedRef.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/MapEntry.h"
#include "NiPointer.h"
#include "shared/RefCountedObject.h"
#include "shared/NiRefObj.h"
#include "shared/Visitor.h"
#include "types/ScrapHeap.h"
#include "types/NiRTTI.h"
#include "types/BSGeometry.h"
#include "NiObject.h"
#include "enums/BSVisit.h"

// @f4 0x140263af0  shared/nvflex/DebrisInstanceManager.cpp:35
namespace ns_NVFlex_DebrisInstanceManager_ctor {
struct NiNode {
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41(int, __int64);
};

extern unsigned char NiRefObject_vftable[];
extern unsigned char NVFlex_DebrisInstanceManager_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_DebrisInstanceGroup[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern __int64 BSTSingletonSDMBase_pinstanceS_NVFlex;
extern unsigned char NiRefObject_ms_uiObjects[];
extern __int64 BSShaderManager_St;
__int64 MemoryManager_Allocate(__int64, int, int, unsigned char);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 NiNode_ctor(__int64, int);

__int64 NVFlex_DebrisInstanceManager_ctor(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 ptr;
    __int64 value = obj + 16;
    if (value != 0) {
        BSTSingletonSDMBase_pinstanceS_NVFlex = value + -16;
    } else {
        BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
    }
    *(int*)(obj + 8) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)obj = (__int64)NiRefObject_vftable;
    _InterlockedIncrement((long*)(__int64)NiRefObject_ms_uiObjects);
    *(__int64*)obj = (__int64)NVFlex_DebrisInstanceManager_vftable;
    if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
    }
    __int64 allocate = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, 320, 16, 1);
    if (allocate != 0) {
        ptr = NiNode_ctor(allocate, 64);
    } else {
        ptr = 0;
    }
    *(__int64*)(obj + 0x18) = ptr;
    if (ptr != 0) {
        _InterlockedIncrement((long*)(ptr + 8));
    }
    *(__int64*)(obj + 0x2c) = 0;
    *(int*)(obj + 0x34) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)(obj + 0x48) = 0;
    *(__int64*)(obj + 0x38) = (__int64)BSTScatterTableKernel_deadbeef_DebrisInstanceGroup;
    __int64 ptr2 = *(__int64*)(obj + 0x18);
    *(__int64*)(ptr2 + 0x108) |= (__int64)2048;
    *(int*)(ptr2 + 0xbc) = 1065353216;
    ((NiNode*)BSShaderManager_St)->Unk_41(10, *(__int64*)(obj + 0x18));
    return obj;
}
}   // namespace ns_NVFlex_DebrisInstanceManager_ctor

// @f4 0x140263bf0  shared/nvflex/DebrisInstanceManager.cpp:44
namespace ns_NVFlex_DebrisInstanceManager_dtor {
extern long NiRefObject_ms_uiObjects;
extern void* BSTSingletonSDMBase_pinstanceS_NVFlex;

struct NiRefObject {
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
        BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
    }
    virtual void DeleteThis() {}
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
    long refCount;
    int refPad;
};
struct FlexList {
    char data;
};

namespace NVFlex {
struct DebrisInstanceManager : NiRefObject {
    virtual ~DebrisInstanceManager() throw();
    void* reserved10;
    NiRefObject* resource;
    void* reserved20;
    FlexList list;
};
} // namespace NVFlex

void NiNode_DetachAllChildren(NiRefObject* obj);
void BSTScatterTableBase_dtor_DebrisInstanceGroup(FlexList* list);

// src: RTTI DebrisInstanceManager@NVFlex
NVFlex::DebrisInstanceManager::~DebrisInstanceManager() throw()
{
    NiNode_DetachAllChildren(resource);
    BSTScatterTableBase_dtor_DebrisInstanceGroup(&list);
    if (resource)
        resource->DecRef();
}
}   // namespace ns_NVFlex_DebrisInstanceManager_dtor

// @f4 0x140263c60  shared/nvflex/DebrisInstanceManager.cpp:52
namespace ns_NVFlex_DebrisInstanceManager_Reset {
struct DebrisInstanceManager;
struct Object2;
struct NiRefObject;

struct DebrisInstanceManager
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0xc];
    int m2c;
    uint32_t m30;
    int m34;
    bool pad38[0x10];
    void* m48;
    void Reset();
};

struct Object2
{
    uint8_t pad0[8];
    NiRefObject* m8;
    void* m10;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void BSTScatterTableKernel_NoOpFunctor_DebrisInstanceGroup(void*, void*);
void NiNode_DetachAllChildren(void*);

void DebrisInstanceManager::Reset()
{
    int cur2;
    Object2* cur;
    NiRefObject* value7;
    if (this->m18)
    {
        NiNode_DetachAllChildren((this->m18));
    }
    Object2* value10;
    if (0 != this->m48) {
        if (!this->m2c)
        {
            goto L_83;
        }
        cur = (Object2*)this->m48;
        cur2 = this->m2c;
        do
        {
            --cur2;
            if (cur->m10 != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_DebrisInstanceGroup(cur, ((uint8_t*)cur) + 0x8);
                value7 = cur->m8;
                cur->m10 = 0;
                if (value7)
                {
                    long count0;
                    count0 = _InterlockedDecrement((long*)&value7->m_uiRefCount);
                    if (0 == count0)
                    {
                        value7->DeleteThis();
                    }
                }
            }
            cur = (Object2*)(0x18 + ((char*)cur));
        } while ((cur2) != 0);
        value10 = cur;
    } else {
        cur2 = 0;
        this->m2c = cur2;
        L_83: ;
    }
    this->m30 = this->m2c;
    value10 = (Object2*)this->m48;
    this->m34 = this->m2c;
}
}   // namespace ns_NVFlex_DebrisInstanceManager_Reset

// @f4 0x140264050  shared/nvflex/DebrisInstanceManager.cpp:101
namespace ns_NVFlex_DebrisInstanceManager_RemoveDebrisInstance {
struct Local18;

struct Local18
{
	unsigned __int64 u0;
};

extern unsigned char bNVFlexInstanceDebris_uValue_str;
void BSVisit_TraverseScenegraphNodes_lambda_1ae946bb(unsigned __int64, void*);

void NVFlex_DebrisInstanceManager_RemoveDebrisInstance(unsigned __int64 auiArg0, unsigned __int64 obj)
{
	Local18 kLocal18;
	if (bNVFlexInstanceDebris_uValue_str)
	{
	kLocal18.u0 = auiArg0;
	BSVisit_TraverseScenegraphNodes_lambda_1ae946bb(obj, &kLocal18);
	}
}
}   // namespace ns_NVFlex_DebrisInstanceManager_RemoveDebrisInstance

// @f4 0x140264090  shared/nvflex/DebrisInstanceManager.cpp:68
namespace ns_DebrisInstanceManager_lambda_8bc22d20_operator_call {
// An object whose reference count sits after its vtable.
struct RefCountedObject
{
    void* vtable;
    long referenceCount;
};

// Scrap-heap allocator of the array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* scrapHeap;
    RefCountedObject** entries;
    uint32_t capacity;
};

// The array: the scrap allocator followed by the element count.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct ArrayCollector
{
    ScrapArray* results;
};

// Appends the object to the collector's array and takes a reference on it.
uint32_t DebrisInstanceManager_lambda_8bc22d20_operator_call(ArrayCollector* collector, RefCountedObject* geom)
{
    ScrapArray* array = collector->results;
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity,
                                             sizeof(RefCountedObject*));
    if (index != UINT32_MAX)
    {
        RefCountedObject** slot = array->entries + index;
        if (slot)
        {
            *slot = geom;
            if (geom)
            {
                _InterlockedIncrement(&geom->referenceCount);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_DebrisInstanceManager_lambda_8bc22d20_operator_call

// @f4 0x140264110  shared/nvflex/DebrisInstanceManager.cpp:105
namespace ns_DebrisInstanceManager_lambda_1ae946bb_operator_call {


class NiAVObject : public NiObject
{
};


namespace NVFlex
{
    class DebrisInstanceNode : public NiAVObject
    {
    public:
        char pad010[0x130];
        unsigned __int64 uiKey;   // 0x140
    };

    class DebrisInstanceGroup : public NiAVObject
    {
    public:
        void Remove(DebrisInstanceNode* apInstance) throw();

        unsigned int GetNumInstances() const { return uiNumInstances; }

        char pad010[0x190];
        unsigned int uiNumInstances;   // 0x1a0
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

// NVFlex::DebrisInstanceNode::ms_RTTI
extern const NiRTTI NVFlex_DebrisInstanceNode_ms_RTTI;

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode) throw();
};

// TaskQueueInterface singleton instance
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct DebrisGroupEntry
{
    unsigned __int64 uiKey;
    NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
    DebrisGroupEntry* pNext;
};

class DebrisGroupMap;
struct DebrisGroupEntry;

// BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>
bool BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(DebrisGroupMap* apMap, DebrisGroupEntry* apEntries, unsigned int auiCRC, const unsigned __int64& arKey, AlwaysMatchFunctor& arFunctor) throw();

class DebrisGroupMap
{
public:

    __forceinline DebrisGroupEntry* Find(unsigned __int64 auiKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiKey, 0);
        DebrisGroupEntry* pFound = 0;
        if (pEntries)
        {
            DebrisGroupEntry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const unsigned __int64& arKey, NiPointer<NVFlex::DebrisInstanceGroup>& arGroup) const
    {
        DebrisGroupEntry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arGroup = pEntry->spGroup;
        return bFound;
    }

    __forceinline bool Remove(const unsigned __int64& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        AlwaysMatchFunctor kFunctor;
        return BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(this, pEntries, uiCRC, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    DebrisGroupEntry* pSentinel;   // 0x10
    void* pAllocatorPad;        // 0x18
    DebrisGroupEntry* pEntries;    // 0x20
};

class DebrisInstanceManager
{
public:
    char pad000[0x28];
    DebrisGroupMap kGroups;   // 0x28
};

struct lambda_1ae946bbfd6cd9a0091b8d83c51cf854
{
    DebrisInstanceManager* pThis;

    int operator()(NiAVObject* node) const throw();
};

// src: PC_PDB_2019 0x140264110
int lambda_1ae946bbfd6cd9a0091b8d83c51cf854::operator()(NiAVObject* node) const throw()
{
    if (!node || node->GetRTTI() != &NVFlex_DebrisInstanceNode_ms_RTTI)
        return 0;

    NVFlex::DebrisInstanceNode* pInstance = static_cast<NVFlex::DebrisInstanceNode*>(node);
    pInstance->IncRefCount();
    {
        NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
        if (pThis->kGroups.GetAt(pInstance->uiKey, spGroup))
        {
            spGroup->Remove(pInstance);
            if (spGroup->GetNumInstances() == 0)
            {
                unsigned __int64 uiKey = pInstance->uiKey;
                pThis->kGroups.Remove(uiKey);
                TaskQueueInterface_pInstance->QueueNodeDetach(spGroup);
            }
        }
    }
    pInstance->DecRefCount();
    return 2;
}
}   // namespace ns_DebrisInstanceManager_lambda_1ae946bb_operator_call

// @f4 0x140264290  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_Add_BSGeometry {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_Add_BSGeometry(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_Add_BSGeometry

// @f4 0x140264300  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiRefObject* ptr;

    __forceinline ~NiPtr() {
        NiRefObject* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x140264300
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup

// @f4 0x140264450  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager {
// BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); NiRefObject and
// NiPointer after CommonLibF4 (NiSmartPointer.h, NiRefObject.h).



class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        NiPointer<NiRefObject> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(Entry* table, uint32_t hash, const uint64_t& key, NiPointer<NiRefObject>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(Entry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                 NiPointer<NiRefObject>& aValue) const
{
    Entry* result = 0;
    if (apTable)
    {
        Entry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager

// @f4 0x1402644f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_DebrisInstanceGroup {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}



namespace NVFlex {
// src: PC_PDB_2019
class DebrisInstanceGroup : public NiRefObject {
};
}

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x1402644f0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (abFreeMemory) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<uint64_t, NiPointer<NVFlex::DebrisInstanceGroup>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<uint64_t, NiPointer<NVFlex::DebrisInstanceGroup>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint64_t>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(uint64_t const&, NiPointer<NVFlex::DebrisInstanceGroup> const&), bool freeEntries);
}   // namespace ns_BSTScatterTableBase_KillTable_DebrisInstanceGroup

// @f4 0x1402645c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager

// @f4 0x140264790  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_DebrisInstanceGroup(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_DebrisInstanceGroup(table);
    }
}

// @f4 0x140264820  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_8bc22d20 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DebrisInstanceManager_lambda_8bc22d20_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_8bc22d20(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = DebrisInstanceManager_lambda_8bc22d20_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_8bc22d20(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_8bc22d20

// @f4 0x1402648e0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_1ae946bb {
// BSVisit_TraverseScenegraphNodes_lambda_1ae946bb: walks a scene graph depth first. Each node is handed to DebrisInstanceManager_lambda_1ae946bb_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};


uint32_t DebrisInstanceManager_lambda_1ae946bb_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_1ae946bb(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = DebrisInstanceManager_lambda_1ae946bb_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_1ae946bb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_1ae946bb

// @f4 0x1402649a0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiPointer_BSGeometry_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiPointer_BSGeometry_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiPointer_BSGeometry_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiPointer_BSGeometry_ctor

// @f4 0x1402649d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_ctor

// @f4 0x140264c60  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_dtor {

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);





// BSTArray<NiPointer<BSGeometry>, BSScrapArrayAllocator>
struct NiPointerBSGeometryArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerBSGeometryArray::BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_dtor()
{
    if (data) {
        NiPointer<BSGeometry>* items = (NiPointer<BSGeometry>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSGeometry>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_dtor

// @f4 0x140264d30  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_DebrisInstanceGroup {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    NiRefObject* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_DebrisInstanceGroup(Entry* apEntry, NiRefObject** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_DebrisInstanceGroup(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_DebrisInstanceGroup(pEntry, &pEntry->value);
                NiRefObject* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_DebrisInstanceGroup

// @f4 0x140264ef0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NVFlex_DebrisInstanceGroup_operator_assign_DebrisInstanceManager(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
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

// @f4 0x140264f30  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_NVFlex_DebrisInstanceGroup_operator_assign_DebrisInstanceManager_2(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x140265000
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DebrisInstanceGroup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x8];
	NiRefObject* p8;
	unsigned __int64 u10;
};


Object* BSTScatterTableEntry_scalar_deleting_dtor_DebrisInstanceGroup(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DebrisInstanceGroup

// @f4 0x140265070
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSGeometry_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSGeometry_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSGeometry_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402650e0
namespace ns_NVFlex_DebrisInstanceManager_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern void* NVFlex_DebrisInstanceManager_vftable[]; // ??_7DebrisInstanceManager@NVFlex@@6B@
extern void* NiRefObject_vftable[];           // ??_7NiRefObject@@6B@
extern volatile long NiRefObject_ms_uiObjects;              // NiRefObject::ms_uiObjects
extern void*         BSTSingletonSDMBase_pinstanceS_NVFlex;              // the manager instance

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

void NiNode_DetachAllChildren(NiRefObject* solver); // detaches from the solver
void BSTScatterTableBase_dtor_DebrisInstanceGroup(void* member);                  // destroys the instance list

namespace NVFlex
{
// src: RTTI
class DebrisInstanceManager
{
public:
    DebrisInstanceManager* NVFlex_DebrisInstanceManager_scalar_deleting_dtor(uint32_t flags);

    void**                 vtable;     // 0x00
    volatile long          refCount;   // 0x08
    uint64_t               unk10;
    NiRefObject* solver;     // 0x18
    uint64_t               unk20;
    uint8_t                instances[0x20]; // 0x28
};
}

// Virtual slot 0, the scalar deleting destructor: detaches, destroys the members and the NiRefObject part, clears
// the instance pointer and frees the block when asked.
NVFlex::DebrisInstanceManager* NVFlex::DebrisInstanceManager::NVFlex_DebrisInstanceManager_scalar_deleting_dtor(uint32_t flags)
{
    vtable = NVFlex_DebrisInstanceManager_vftable;
    NiNode_DetachAllChildren(solver);
    BSTScatterTableBase_dtor_DebrisInstanceGroup(instances);
    NiRefObject* s = solver;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        s->DeleteThis();
    }
    vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    BSTSingletonSDMBase_pinstanceS_NVFlex = NULL;
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_NVFlex_DebrisInstanceManager_scalar_deleting_dtor

// @f4 0x1402651b0  bscore/BSTArray.inl:731
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_AddUninitialized(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((self + 0x18), reinterpret_cast<uintptr_t>(&localState1), value1, 8);
    return callResult1;
}

// @f4 0x1402651f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_DebrisInstanceGroup {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>: one slot of the hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry {
    uint64_t key;
    void* value;
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>>
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_DebrisInstanceGroup(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryAllocator::BSTScatterTableHeapAllocator_Allocate_DebrisInstanceGroup(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_DebrisInstanceGroup

// @f4 0x140265240  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_Clear {
struct NiRefObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t m_uiRefCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_Clear(RefCountedArray* array, bool abFreeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            NiRefObject** entry = static_cast<NiRefObject**>(array->allocator.data);
            do {
                NiRefObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSScrapArrayAllocator_Clear

// @f4 0x140265320  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_DebrisInstanceGroup(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140265380  bscore/BSTArray.inl:1452
class RefCounted { public: virtual ~RefCounted(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray { void* owner; RefCounted** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray::ReleaseRange(uint32_t index, uint32_t count) { RefCounted** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }

// @f4 0x1402653d0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_DebrisInstanceGroup {
struct MappedValue;


struct PointerMap
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFreeIndex;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;
};

struct MapOwner
{
    void* vtable;
    PointerMap map;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(PointerMap* map, MapEntry* entries, uint32_t hash,
                   const uint64_t* key, MappedValue** value);

bool BSTHashMapBase_GetAt_DebrisInstanceGroup(MapOwner* owner, const uint64_t* aKey, MappedValue** aValue)
{
    PointerMap* map = &owner->map;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(map, map->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_DebrisInstanceGroup

// @f4 0x140265430  bscore/BSTScatterTable.h:301
// Chain entry of a 64-bit keyed scatter table: key, mapped value and the next entry in the bucket chain.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Table header: bucket count is a power of two, and the chain walk stops at the sentinel entry.
struct ScatterTable64 {
    uint32_t reserved0;
    uint32_t hashSize;
    uint64_t reserved8;
    ScatterTableEntry64* sentinel;
};

// Returns the entry holding the key in the bucket selected by the hash, or null when it is absent.
ScatterTableEntry64* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager_2(ScatterTable64* table, ScatterTableEntry64* buckets, uint32_t hash,
                                   const uint64_t* keyPtr)
{
    ScatterTableEntry64* found = nullptr;
    if (buckets != nullptr) {
        ScatterTableEntry64* entry = &buckets[hash & (table->hashSize - 1)];
        if (entry != nullptr && entry->next != nullptr) {
            const uint64_t key = *keyPtr;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != table->sentinel);
        }
    }
    return found;
}

// @f4 0x140265490  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_DebrisInstanceGroup {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

bool BSTScatterTableBase_GetAtImpl_DebrisInstanceGroup(HashTable* table, void* const& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, aKey, 0);
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(table, table->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_DebrisInstanceGroup

// @f4 0x1402654f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup {
// BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>: one slot of the hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry {
    uint64_t key;
    void* value;
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<NVFlex::DebrisInstanceGroup>: the counts of a hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryKernel::BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* apTable)
{
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup

// @f4 0x1402655c0  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_DebrisInstanceGroup()
{
}

// @f4 0x1402655d0  bsshader/DebrisInstanceGroup.h:55
namespace ns_NVFlex_DebrisInstanceGroup_QEmpty {
// NVFlex_DebrisInstanceGroup_QEmpty: whether the 32-bit value at +0x1A0 is zero.
// src: reasoned (name unknown)
struct DebrisInstanceGroup {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_instanceDataPool_pBuffer;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t m_visibleInstances;  // 180
    uint64_t m_geometry;  // 188
    uint64_t m_instanceNodes_pBuffer;  // 190
    uint64_t unk198;  // 198
    uint32_t m_instanceNodes_iSize;  // 1A0

    bool NVFlex_DebrisInstanceGroup_QEmpty();
};

bool DebrisInstanceGroup::NVFlex_DebrisInstanceGroup_QEmpty()
{
    return m_instanceNodes_iSize == 0;
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_QEmpty

// @f4 0x1402655e0  bscore/bstsingleton.h:81
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_NVFlex[];

void* BSTSingletonSDMBase_QInstancePtr_NVFlex()
{
    return BSTSingletonSDMBase_pinstanceS_NVFlex;
}

// @f4 0x1402655f0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_DebrisInstanceGroup(void* value)
{
    return value;
}

// @f4 0x140265600  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_DebrisInstanceGroup(void* value)
{
    return value;
}

// @f4 0x140265610  bsshader/DebrisInstanceNode.h:40
struct Obj {
    char m_pad_0x0[0x140];
    void* m_value;
};

void* NVFlex_DebrisInstanceNode_QKey(Obj* self) { return self->m_value; }

// @f4 0x140265620  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_DebrisInstanceGroup[];

void* BSTScatterTableKernel_QTerminatorAddr_DebrisInstanceGroup()
{
    return BSTScatterTableKernel_deadbeef_DebrisInstanceGroup;
}

// @f4 0x140265630  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_DebrisInstanceGroup {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_DebrisInstanceGroup(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_DebrisInstanceGroup

// @f4 0x140265640  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_DebrisInstanceGroup {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_DebrisInstanceGroup(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_DebrisInstanceGroup

// @f4 0x140265650  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_DebrisInstanceGroup {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_DebrisInstanceGroup(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_DebrisInstanceGroup
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402657c0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_DebrisInstanceGroup {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_DebrisInstanceGroup(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_DebrisInstanceGroup

// @f4 0x140265810  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_DebrisInstanceGroup {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_DebrisInstanceGroup(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_DebrisInstanceGroup(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_DebrisInstanceGroup

// @f4 0x140265830  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_DebrisInstanceGroup {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_DebrisInstanceGroup(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_DebrisInstanceGroup

// @f4 0x140265890  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DebrisInstanceGroup(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1402659e0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_DebrisInstanceGroup(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_DebrisInstanceManager(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_DebrisInstanceGroup(map);
}
