// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>
#include "TESForm.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include <atomic>
#include <utility>
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/ArrayCount.h"
#include "shared/BlockPool.h"
#include "shared/BucketNode.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DatabaseHandles.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/HkReferencedObject.h"
#include "shared/IFormFactory.h"
#include "shared/InitObject.h"
#include "shared/InstancePool.h"
#include "shared/NodeQueue.h"
#include "shared/OwnedRef.h"
#include "shared/Page.h"
#include "shared/Point3.h"
#include "shared/PointerBlockPool.h"
#include "shared/PointerEntry.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolBlock.h"
#include "shared/PoolState.h"
#include "shared/Position.h"
#include "shared/QueryFilterData.h"
#include "shared/QueueNode.h"
#include "shared/RefBase.h"
#include "shared/RefCountedObject.h"
#include "shared/RefObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SourceStruct.h"
#include "shared/TableEntry.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "havok_base.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"
#include "shared/NoOpFunctor.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiPoint4.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "types/NiNode.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSLightingTemplate.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "types/BSXFlags.h"
#include "types/LOADED_CELL_DATA.h"
#include "types/BSShaderManager.h"
#include "types/NiCamera.h"
#include "enums/BSContainer.h"

// @f4 0x1403cefd0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_756b4062 {
struct RunAnimationsParams;
class NiAVObject;
class TESObjectREFR;

namespace CELLJobs
{
    void Queue3D(NiAVObject* apObject, const RunAnimationsParams& arParams, bool abFlag);
}

struct TESObjectREFRVTable
{
    void (*methods[0x5b0 / sizeof(void*)])();
    void* (*GetReferenceData)(TESObjectREFR* apThis);
};

class TESObjectREFR
{
public:
    const TESObjectREFRVTable* vtable;

    void* GetReferenceData()
    {
        return vtable->GetReferenceData(this);
    }
};

class NiAVObject
{
public:
    uint8_t objectState[0x110];
    TESObjectREFR* userData;
};

class NiNode : public NiAVObject
{
public:
    uint64_t nodeFlags;
    uint64_t childArrayVtable;
    NiAVObject** childrenBase;
    uint16_t childrenCapacity;
    uint16_t childrenCount;

    bool GetChildAt(uint32_t auiIndex, NiAVObject*& arpChild) const
    {
        if (auiIndex >= childrenCount)
            return false;
        arpChild = childrenBase[auiIndex];
        return true;
    }

    int32_t ForEachChild(const RunAnimationsParams* const& arpParams);
};

int32_t NiNode::ForEachChild(const RunAnimationsParams* const& aFunctor)
{
    uint32_t uiIndex = 0;
    NiAVObject* pChild = 0;
    while (GetChildAt(uiIndex, pChild))
    {
        if (pChild)
        {
            TESObjectREFR* pRef = pChild->userData;
            if (!pRef || !pRef->GetReferenceData())
            {
                CELLJobs::Queue3D(pChild, *aFunctor, true);
            }
        }
        ++uiIndex;
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_756b4062

// @f4 0x1403cf4e0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_CELLJobs_TransUpdateFunctor {
uint32_t CELLJobs_TransUpdateFunctor_operator_call(void* context, void* entry);

struct NiNode
{
    uint8_t unk000[0x128];
    void** m_kChildren_m_pBase;
    uint8_t unk130[0x2];
    uint16_t m_kChildren_m_usSize;
    uint32_t ForEachChild(void* context);
};

uint32_t NiNode::ForEachChild(void* aFunctor)
{
    uint32_t index = 0;
    uint32_t result = 1;
    do
    {
        if (index >= m_kChildren_m_usSize)
            break;
        void* entry = m_kChildren_m_pBase[index];
        if (entry != 0)
            result = CELLJobs_TransUpdateFunctor_operator_call(aFunctor, entry);
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace ns_NiNode_ForEachChild_CELLJobs_TransUpdateFunctor

// @f4 0x1403cf750  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSMultiBoundNode {
struct VisitEntry {
    int value;
    uint32_t unk04;
    void* payload;
    void* target;
};

struct VisitList {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    VisitEntry* data;
};

int TESObjectCELL_lambda_2c43fc5d_operator_call(void* context, int* value, void* payload);

static int VisitOne(void* context, int value, void* payload) {
    return TESObjectCELL_lambda_2c43fc5d_operator_call(context, &value, payload);
}

static bool IsEmpty(const VisitEntry* current, const VisitEntry* end) {
    return current < end && current->target == 0;
}

int BSTScatterTableBase_ForEachImpl_BSMultiBoundNode(VisitList* self, void* aFunctor) {
    VisitEntry* limit = 0;
    VisitEntry* it = 0;
    VisitEntry* end = 0;
    if (self->data) {
        it = self->data;
        end = self->data + self->count;
        while (IsEmpty(it, end))
            ++it;
    }
    if (self->data)
        limit = self->data + self->count;
    int result = 1;
    while (it != limit && result == 1) {
        result = VisitOne(aFunctor, it->value, &it->payload);
        do {
            ++it;
        } while (it < end && it->target == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSMultiBoundNode

// @f4 0x1403cf810  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_dd194855 {
class CollectedObjectData;

namespace BSContainer
{
enum ForEachResult : int
{
    kStop = 0,
    kContinue = 1
};
}

// The set of form IDs already handed on (BSTScrapSet<unsigned int>, a B-tree policy).

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int PAGE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& aKey, const Value& aValue);
};

typedef BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0> FormIDSet;

// Where a successful map lookup writes the value it found.
struct ObjectDataOut
{
    CollectedObjectData** ppData;
};

// The collected geometry map: a B-tree from form ID to collected object data.
struct CollectedObjectEntry
{
    unsigned int uiKey;
    CollectedObjectData* pValue;
};

struct CollectedGeomNode
{
    CollectedObjectEntry Entries[10];
    CollectedGeomNode* pChildren[11];
    unsigned int uiUsedEntries;
};

struct CollectedGeomMap
{
    void* pAllocator;        // roles of the first two fields are not known
    unsigned __int64 uiSize;
    CollectedGeomNode* pRoot;

    bool GetAt(unsigned int aKey, ObjectDataOut aOut) const
    {
        CollectedGeomNode* pNode = pRoot;
        while (pNode) {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiUsed;
            while (uiLow < uiHigh) {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (aKey <= pNode->Entries[uiMid].uiKey)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiUsed && pNode->Entries[uiHigh].uiKey == aKey) {
                *aOut.ppData = pNode->Entries[uiHigh].pValue;
                return true;
            }
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }
};

// The array-processing lambda the cell passes in; its body is its own function.
struct lambda_d9f67374fabd858d6f53c7d65ae3d1a3;
BSContainer::ForEachResult TESObjectCELL_lambda_d9f67374_operator_call(const lambda_d9f67374fabd858d6f53c7d65ae3d1a3* aClosure, unsigned int aFormID, CollectedObjectData* apData, NiNode* apNode);

// The node-to-reference lambda: its captures, all by reference.
struct lambda_dd194855c58ab7dd252817ac9369bf16
{
    const CollectedGeomMap& collectedgeommap;
    CollectedObjectData*& pobjdata;
    FormIDSet& addedset;
    const lambda_d9f67374fabd858d6f53c7d65ae3d1a3& processarrayfunc;

    BSContainer::ForEachResult operator()(NiNode* apNode, TESObjectREFR* apRef) const;
};

inline BSContainer::ForEachResult lambda_dd194855c58ab7dd252817ac9369bf16::operator()(NiNode* apNode, TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int uiFormID = apRef->GetFormID();
    ObjectDataOut out = { &pobjdata };
    if (collectedgeommap.GetAt(uiFormID, out)) {
        unsigned int uiAdded = apRef->GetFormID();
        addedset.SetAtImpl(uiAdded, uiAdded);
        eResult = TESObjectCELL_lambda_d9f67374_operator_call(&processarrayfunc, apRef->GetFormID(), pobjdata, apNode);
    }
    return eResult;
}

// The cell's scatter table from 3D node to reference.
struct BSTScatterTableEntry
{
    NiNode* pKey;
    TESObjectREFR* pValue;
    BSTScatterTableEntry* pNext;   // null for an empty slot
};

struct BSTScatterTableIterator
{
    BSTScatterTableEntry* pEntry;
    BSTScatterTableEntry* pEnd;

    bool AtEmptySlot() const { return pEntry < pEnd && pEntry->pNext == nullptr; }
};

class BSTScatterTableBase
{
public:
    void ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    BSTScatterTableEntry* pSentinel;
    void* pAllocator;
    BSTScatterTableEntry* pTable;
};

// src: PC_PDB_2019 0x1403cf810
void BSTScatterTableBase::ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const
{
    BSTScatterTableEntry* pIter = nullptr;
    BSTScatterTableEntry* pIterEnd = nullptr;
    if (pTable) {
        BSTScatterTableIterator begin;
        begin.pEntry = pTable;
        begin.pEnd = begin.pEntry + uiCapacity;
        while (begin.AtEmptySlot())
            ++begin.pEntry;
        pIter = begin.pEntry;
        pIterEnd = begin.pEnd;
    }

    BSTScatterTableEntry* pStop;
    if (pTable)
        pStop = pTable + uiCapacity;
    else
        pStop = nullptr;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (pIter != pStop) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(pIter->pKey, pIter->pValue);
        do {
            ++pIter;
        } while (pIter < pIterEnd && pIter->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_dd194855

// @f4 0x1403cf990  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager {
// addr: 0x1403cf990
// src: reasoned from PC_PDB_2019 0x1403cf990
// BSTScatterTableBase::ForEachImpl over a set of water update objects:
// visits every used slot and applies the functor, which sets the disabled
// state on each update.

struct BGSWaterUpdateI;

void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(BGSWaterUpdateI* apUpdate, bool abDisabled);

struct WaterUpdateEntry
{
    static bool IsSlotUnused(const WaterUpdateEntry* apEntry, const WaterUpdateEntry* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    BGSWaterUpdateI* Value; // +0x00
    WaterUpdateEntry* pNext;                          // +0x08
};

struct WaterUpdateFunctor
{
    const bool* pDisabled;
};

struct WaterUpdateTable
{
    unsigned int uiPad00;           // +0x00
    unsigned int uiSize;            // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiGood;            // +0x0C
    void* pEOL;                     // +0x10
    void* pAllocPad;                // +0x18
    const WaterUpdateEntry* pTable; // +0x20

    void BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager(WaterUpdateFunctor& aFunctor) const;
};

void WaterUpdateTable::BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager(WaterUpdateFunctor& aFunctor) const
{
    const WaterUpdateEntry* pEntry = nullptr;
    const WaterUpdateEntry* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (WaterUpdateEntry::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const WaterUpdateEntry* pLast = nullptr;
    if (pTable)
        pLast = pTable + uiSize;
    while (pEntry != pLast)
    {
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(pEntry->Value, *aFunctor.pDisabled);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager

// @f4 0x1403cfa30  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27a055d1 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A reference.  src: RTTI

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::RemoveReference  // src: modding community (Buffout 4 PDB)
    void RemoveReference(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* QInstance();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_27a055d1(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_27a055d12f660b1e4fab961db4ce5fd2_>: takes each reference out of the visibility manager (the lambda's type has no name in C++).
struct Visibility27a055d1 {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance()->RemoveReference(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::BSTScatterTableBase_ForEachImpl_lambda_27a055d1<Visibility27a055d1>(Visibility27a055d1& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27a055d1

// @f4 0x1403cfad0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2f03e60b {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


class TESObjectREFR;

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AddReference  // src: modding community (Buffout 4 PDB)
    void AddReference(TESObjectREFR* ref, bool loading);
};

// A reference.  src: RTTI; layout src: modding community (CommonLibF4 TESObjectREFR, parent cell at +0xb8)
class TESObjectREFR {
public:
    uint8_t pad000[0xb8];
    TESObjectCELL* parentCell;
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_2f03e60b(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_2f03e60bd840cd64ca8da24f58fb71d0_>: adds each reference to its cell again (the
// lambda's type has no name in C++).
struct AddToCells2f03e60b {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        if (ref && ref->parentCell) {
            ref->parentCell->AddReference(ref, false);
        }
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::BSTScatterTableBase_ForEachImpl_lambda_2f03e60b<AddToCells2f03e60b>(AddToCells2f03e60b& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2f03e60b

// @f4 0x1403cfb70  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b592087f {
extern "C" {
    void* __fastcall BSTObjectArenaScrapAlloc_Allocate(void* arena, uint32_t size);
}

struct RefObj {
    uint8_t pad00[0x28];
    long refCount;
};

struct Chunk {
    RefObj* items[64];
    Chunk* next;
};

struct Arena {
    uint64_t pad00;
    uint64_t pad08;
    Chunk** tailNext;
    Chunk* curChunk;
    Chunk* freeChunks;
    RefObj** curPos;
    Chunk* headChunk;
    uint32_t count;

    __forceinline void Push(RefObj* obj) {
        if (!curChunk || curPos == &curChunk->items[64]) {
            Chunk* c = freeChunks;
            if (c) {
                freeChunks = c->next;
            } else {
                c = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk));
            }
            if (c) {
                c->next = 0;
                *tailNext = c;
                tailNext = &c->next;
            } else {
                c = 0;
            }
            curChunk = c;
            curPos = c->items;
            if (!headChunk) {
                headChunk = c;
            }
        }
        RefObj** slot = curPos;
        ++count;
        curPos = slot + 1;
        if (slot) {
            *slot = obj;
            if (obj) {
                _InterlockedIncrement(&obj->refCount);
            }
        }
    }
};

struct IterEntry {
    RefObj* key;
    IterEntry* next;
};

struct Iter {
    IterEntry* cur;
    IterEntry* end;

    __forceinline Iter(IterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Visitor {
    Arena** arenaPtr;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry* entries;

    // Iterates occupied scatter table entries and pushes each reference-counted key into the visitor object arena.
    // src: PC_PDB_2019 0x1403cfb70
    void ForEach(Visitor* vis);
};

void Table::ForEach(Visitor* aFunctor) {
    Iter it(entries, capacity);
    IterEntry* endPtr = entries ? entries + capacity : 0;
    while (it.cur != endPtr) {
        (*aFunctor->arenaPtr)->Push(it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b592087f

// @f4 0x1403cfcb0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bb39035f {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A reference.  src: RTTI

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::AddReference  // src: modding community (Buffout 4 PDB)
    void AddReference(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* QInstance();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_bb39035f(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_bb39035f80370dd9bc4a628a96084238_>: puts each reference in the visibility manager (the lambda's type has no name in C++).
struct Visibilitybb39035f {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance()->AddReference(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::BSTScatterTableBase_ForEachImpl_lambda_bb39035f<Visibilitybb39035f>(Visibilitybb39035f& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bb39035f

// @f4 0x1403cfd50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e6907606 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI; layout src: reasoned (its flags at +0x10)
class TESForm {
public:
    // TESForm::InitItem  // src: modding community (Buffout 4 PDB)
    void InitItem();

    bool IsFlag8() const { return (formFlags >> 3) & 1; }

    uint8_t pad00[0x10];
    uint32_t formFlags;
};

// A reference in the world.  src: RTTI
class TESObjectREFR : public TESForm {
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_e6907606(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e690760692bbf7265b44fc24dfeec642_: sets up each reference that is not yet set up (its type has no name in C++).
struct InitReferences {
    void operator()(TESObjectREFR* key) const
    {
        TESObjectREFR* ref = key;
        if (!ref->IsFlag8()) {
            ref->InitItem();
            ref->formFlags &= ~0x200000u;
        }
    }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_lambda_e6907606<SetForEachConstShimFunctor<InitReferences>>(SetForEachConstShimFunctor<InitReferences>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e6907606

// @f4 0x1403cfe40  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_9d229b4f {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda
{
    char data[8];
};

class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_lambda_9d229b4f(LocalGridCellArray* apGrid, const LoadedCellLambda& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult TESObjectCELL_lambda_9d229b4f_operator_call(const LoadedCellLambda& arFunc, TESObjectCELL* apCell);   // lambda operator()

class TES
{
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell_lambda_9d229b4f(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;
TESObjectCELL* TES_GetSkyCell(const TES* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_lambda_9d229b4f(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = TESObjectCELL_lambda_9d229b4f_operator_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_lambda_9d229b4f(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = TESObjectCELL_lambda_9d229b4f_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_9d229b4f

// @f4 0x1403cff60  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_BuildTeleportDoorsA {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int BuildTeleportDoorsA_operator_call(void* context, void* entry);

struct TESObjectCELL {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

int TESObjectCELL::ForEachReference(void* aFunc)
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(this->entries.data);
        result = BuildTeleportDoorsA_operator_call(aFunc, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_BuildTeleportDoorsA

// @f4 0x1403d0000  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor {
struct Reference;
struct ReferenceVisitor;
struct ReferenceHandle
{
    Reference* reference;
};

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long depth;

    void Release()
    {
        const long previousDepth = depth;
        const long remaining = previousDepth - 1;
        if (remaining == 0)
        {
            OwningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previousDepth);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
VisitResult PickRandomTeleportDoorInSpaceFunctor_operator_call(ReferenceVisitor* visitor, const ReferenceHandle& handle);

struct ReferenceArray
{
    ReferenceHandle* volatile entries;
    uint32_t capacity;
    uint32_t growth;
    int32_t count;

    const ReferenceHandle& At(uint32_t index) const { return entries[index]; }
};

struct TESObjectCELL
{
    uint8_t collectionHeader[0x70];
    ReferenceArray ReferencesA;
    uint8_t collectionMetadata[0x38];
    BSSpinLock kSpinLock;
    VisitResult ForEachReference(ReferenceVisitor* visitor);
};

struct ReferenceLockScope
{
    BSSpinLock* lock;
    void Enter(BSSpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

VisitResult TESObjectCELL::ForEachReference(ReferenceVisitor* aFunc)
{
    ReferenceLockScope scope;
    scope.Enter(&kSpinLock);
    VisitResult result = Continue;
    for (int32_t index = ReferencesA.count - 1; index >= 0 && result == Continue; --index)
        result = PickRandomTeleportDoorInSpaceFunctor_operator_call(aFunc, ReferencesA.At(index));
    scope.Leave();
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor

// @f4 0x1403d00a0  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_TestRefs {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int TestRefs_operator_call(void* context, void* entry);

struct TESObjectCELL {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

int TESObjectCELL::ForEachReference(void* aFunc)
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(this->entries.data);
        result = TestRefs_operator_call(aFunc, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_TestRefs

// @f4 0x1403d0320  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL

// @f4 0x1403d0390  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL {
bool BSTScatterTableKernel_GetAt_TESObjectCELL(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL

// @f4 0x1403d0400  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL {
struct BSFadeNode;

struct ReferenceVtable
{
    void (*destroy)(BSFadeNode* reference);
    void (*deleteThis)(BSFadeNode* reference);
};

struct BSFadeNode
{
    const ReferenceVtable* vtable;
    volatile long refCount;
};

struct ReferencePtr
{
    BSFadeNode* value;

    void Assign(BSFadeNode* next)
    {
        BSFadeNode* previous = value;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->refCount);
            value = next;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                previous->vtable->deleteThis(previous);
        }
    }
};

struct TableKey;
struct Entry
{
    const TableKey* key;
    ReferencePtr reference;
    Entry* next;
};

struct ReferenceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;

    const Entry* Find(Entry* entries, uint32_t hash, const TableKey* const& key) const
    {
        const Entry* found = 0;
        if (entries)
        {
            Entry* entry = entries + ((capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(const ReferenceTable* table, Entry* apTable, uint32_t auiHashValue,
                   const TableKey* const& aKey, ReferencePtr& aValue)
{
    const Entry* entry = table->Find(apTable, auiHashValue, aKey);
    const bool found = entry ? true : false;
    if (found)
        aValue.Assign(entry->reference.value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL

// @f4 0x1403d04a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_2 {
struct BSMultiBoundNode {
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct HashEntry {
    uint32_t key;
    uint32_t unk04;
    BSMultiBoundNode* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    HashEntry* end;
    uint64_t unk18;
    HashEntry* buckets;
};

bool BSTScatterTableKernel_GetAt_TESObjectCELL_2(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, BSMultiBoundNode** aValue)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[(table->mask - 1) & auiHashValue];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSMultiBoundNode* incoming = found->value;
        BSMultiBoundNode* current = *aValue;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            *aValue = incoming;
            if (current && _InterlockedDecrement((long*)&current->m_uiRefCount) == 0)
                current->DeleteThis();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_2

// @f4 0x1403d0540  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL {
struct NiNode {
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct HashEntry {
    uint32_t key;
    uint32_t unk04;
    NiNode* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    HashEntry* end;
    uint64_t unk18;
    HashEntry* buckets;
};

bool BSTScatterTableKernel_GetAt_NiPointer_NiNode(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, NiNode** aValue)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[(table->mask - 1) & auiHashValue];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        NiNode* incoming = found->value;
        NiNode* current = *aValue;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            *aValue = incoming;
            if (current && _InterlockedDecrement((long*)&current->m_uiRefCount) == 0)
                current->DeleteThis();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL

// @f4 0x1403d06a0  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d3d174a3 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_d3d174a3(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d3d174a3(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d3d174a3

// @f4 0x1403d0810  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")
namespace ns_TESForm_InitItemTT_BGSLightingTemplate {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
#define F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSLightingTemplate(FormReference<BGSLightingTemplate>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSLightingTemplate*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSLightingTemplate
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")

// @f4 0x1403d0890  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_TESObjectCELL {
typedef unsigned Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry &operator=(const TreeEntry &other) {
    key = other.key;
    value = other.value;
    return *this;
  }
  TreeEntry() : key(0), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[10];
  TreePage *children[11];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_CollectedObjectData(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_CollectedObjectData(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_CollectedObjectData(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_TESObjectCELL(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
                   Promotion &arAccum, const Key &arKey, const Value &arValue,
                   InsertResult &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned count = apNode->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (arKey <= apNode->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && apNode->records[last].key == arKey) {
      arPreviousValue.added = 0;
      if (!abRequireUnique) {
        apNode->records[last].value = arValue;
        return true;
      }
      return false;
    }
  }
  Promotion accum;
  if (apNode->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry_TESObjectCELL(tree, apNode->children[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.entry.key = arKey;
    accum.entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 10) {
    BSTBTreePolicy_ShiftRight_CollectedObjectData(apNode, last, count);
    apNode->putEntry(last, accum);
    apNode->count = count + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_CollectedObjectData(tree);
    if (last < 5) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(&arAccum, apNode, 4);
      unsigned move = 4 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(apNode->records + last + 1, bytes, apNode->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(apNode->children + 2 + last, bytes, apNode->children + 1 + last,
                  bytes);
      }
      apNode->putEntry(last, accum);
      memcpy_s(right->records, 5 * sizeof(TreeEntry), apNode->records + 5,
               5 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 5 * sizeof(TreePage *), apNode->children + 6,
               5 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 5;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(&arAccum, apNode, 5);
        BSTBTreePolicy_MoveToNode_CollectedObjectData(right, 0, apNode, 6, distance - 1);
        right->putEntry(distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 5)
        BSTBTreePolicy_MoveToNode_CollectedObjectData(right, index, apNode, 5 + index, 5 - index);
    }
    apNode->count = 5;
    right->count = 5;
    right->children[0] = arAccum.right;
    arAccum.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_TESObjectCELL

// @f4 0x1403d0bf0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor {
struct Node;

struct EntryAccum {
    unsigned int key;
    void *pValue;
    Node *pNode;
};

struct PreviousValueInvokedDetect {
    void *rHandler;
    unsigned int uiUniqueKey;
};

struct Node {
    unsigned int Entries_Key;        // +0x00
    void *Entries_pValue;           // +0x08
    char pad_0x10[0x90];            // +0x10 to +0xa0
    Node *pNodes[2];      // +0xa0 (pNodes[0]), +0xa8 (pNodes[1])
    char pad_0xb0[0x48];            // +0xb0 to +0xf8
    unsigned int uiUsedEntries;     // +0xf8
};

struct LocalBSTBTreePolicy {
    char pad_0x00[0x08];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    char pad_0x10[0x04];
    Node *pAvailNodes;
};

// Callee declarations
bool BSTBTreePolicy_InsertEntry_TESObjectCELL(
    LocalBSTBTreePolicy *this_ptr,
    Node *node,
    unsigned int *uiheightModified,
    EntryAccum *accum,
    unsigned int *arKey,
    void *arValue,
    PreviousValueInvokedDetect *pvhid,
    bool abRequireUnique);

void *BSTObjectArenaScrapAlloc_Allocate(LocalBSTBTreePolicy *this_ptr, unsigned int size);

// The target function
// PDB name: BSTBTreePolicy<unsigned int, CollectedObjectData*, ...>::InsertEntry<...::NoOpFunctor>  // src: PDB 1.10.155
int BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(
    LocalBSTBTreePolicy *this_ptr,
    Node **arpNode,
    unsigned int *arKey,
    void *arValue,
    void *arPreviousValue,
    bool abRequireUnique)
{
    Node *node = *arpNode;

    EntryAccum accum;
    accum.key = 0;
    accum.pValue = nullptr;
    accum.pNode = nullptr;

    unsigned int uiheightModified = 0;

    PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;

    bool result = BSTBTreePolicy_InsertEntry_TESObjectCELL(
        this_ptr,
        node,
        &uiheightModified,
        &accum,
        arKey,
        arValue,
        &pvhid,
        abRequireUnique);

    if (uiheightModified != 0) {
        Node *pAvailNodes = this_ptr->pAvailNodes;
        if (pAvailNodes != nullptr) {
            this_ptr->pAvailNodes = pAvailNodes->pNodes[0];
        } else {
            pAvailNodes = (Node *)BSTObjectArenaScrapAlloc_Allocate(this_ptr, 0x100u);
            this_ptr->uiAllocatedSize += 10;
        }
        pAvailNodes->uiUsedEntries = 1;
        pAvailNodes->pNodes[0] = node;
        pAvailNodes->Entries_Key = accum.key;
        pAvailNodes->Entries_pValue = accum.pValue;
        pAvailNodes->pNodes[1] = accum.pNode;
        *arpNode = pAvailNodes;
    }

    this_ptr->uiActiveEntry += pvhid.uiUniqueKey;
    return result;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor

// @f4 0x1403d0cf0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_a[0xa0];
    PoolNode *next;
    char pad_b[0x50];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode *slot;
    PoolNode *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long arKey,
                             unsigned long long arValue, unsigned long long arPreviousValue, bool abRequireUnique) {
    if (pool->slot == 0) {
        PoolNode *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
            pool->node_count += 0xa;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(pool, (void *)&pool->slot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData

// @f4 0x1403d0db0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_cf5dae61 {
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
};

// B-tree set of form IDs (order 9).
struct FormIDSet : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        uint32_t Keys[8];
        Node* pChildren[9];
        uint32_t uiUsedEntries;
    };

    bool Contains(uint32_t auiKey) const
    {
        for (const Node* pNode = pRoot; pNode; )
        {
            const uint32_t uiCount = pNode->uiUsedEntries;
            uint32_t uiLow = 0;
            uint32_t uiHigh = uiCount;
            while (uiLow < uiHigh)
            {
                uint32_t uiMid = (uiLow + uiHigh) >> 1;
                if (auiKey <= pNode->Keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->Keys[uiHigh] == auiKey)
                return true;
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }

    Node* pRoot;
    Node* pAvailNodes;
};

namespace {
struct CollectedObjectData;
}

struct CollectedObjectEntry
{
    uint32_t uiFormID;
    CollectedObjectData* pData;
};

// Handles one collected object that is not in the skip set.
struct ProcessCollectedObjectFunctor
{
    void operator()(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

// The inner functor's operator() is the separately compiled lambda.
struct ProcessCollectedObjectLambda
{
    void TESObjectCELL_lambda_d9f67374_operator_call(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

struct ForEachCollectedObjectFunctor
{
    const FormIDSet* pSkipSet;
    const ProcessCollectedObjectLambda* pProcess;
    const TESObjectCELL* pCell;

    BSContainer::ForEachResult operator()(const CollectedObjectEntry& arEntry) const
    {
        const FormIDSet& rSkipSet = *pSkipSet;
        CollectedObjectData* pData = arEntry.pData;
        uint32_t uiFormID = arEntry.uiFormID;
        if (!rSkipSet.Contains(uiFormID))
        {
            if (!(uiFormID & 0x40000000))
                pProcess->TESObjectCELL_lambda_d9f67374_operator_call(uiFormID, pData, pCell->CombinedObjectNode());
            else
                pProcess->TESObjectCELL_lambda_d9f67374_operator_call(uiFormID, pData, 0);
        }
        return BSContainer::kContinue;
    }
};

struct CollectedObjectMapPolicy
{
    struct Node
    {
        CollectedObjectEntry Entries[10];
        Node* pChildren[11];
        uint32_t uiUsedEntries;
    };

    static BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_cf5dae61(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d0db0
BSContainer::ForEachResult CollectedObjectMapPolicy::BSTBTreePolicy_IterateNode_lambda_cf5dae61(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor)
{
    uint32_t uiCount = apNode->uiUsedEntries;
    if (uiCount)
    {
        Node* const* ppChild = apNode->pChildren;
        const CollectedObjectEntry* pEntry = apNode->Entries;
        do
        {
            if (*ppChild)
            {
                BSContainer::ForEachResult eResult = BSTBTreePolicy_IterateNode_lambda_cf5dae61(*ppChild, arFunctor);
                if (eResult != BSContainer::kContinue)
                    return eResult;
            }
            arFunctor(*pEntry);
            ++pEntry;
            ++ppChild;
        } while (--uiCount);

        return *ppChild ? BSTBTreePolicy_IterateNode_lambda_cf5dae61(*ppChild, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_cf5dae61

// @f4 0x1403d0ee0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_e4265967 {

// src: reasoned names for the traversal outcome and callback state.
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace {
// src: reasoned names for the cell scene and its child array.
struct CellSceneRoot {
    std::aligned_storage<0x120, 8>::type objectState;
    const void* childArrayVtable;
    NiNode* const* children;
    uint16_t capacity;
    uint16_t childEnd;
};

struct LoadedCellData {
    std::aligned_storage<0x1c0, 8>::type runtimeState;
    const CellSceneRoot* root;
};

struct CollectedObjectData;

// src: PC_PDB_2019 0x1403d0ee0
struct CollectedObjectEntry {
    enum { kUseCellChild = 1u << 30 };
    uint32_t formID;
    CollectedObjectData* data;
};

// src: reasoned name for the B-tree traversal node.
struct CollectedObjectNode {
    CollectedObjectEntry entries[10];
    const CollectedObjectNode* children[11];
    uint32_t entryCount;
};
}

// src: RTTI
class TESObjectCELL {
public:
    NiNode* CombinedObjectNode() const;

    std::aligned_storage<0xd0, 8>::type formState;
    const LoadedCellData* loadedData;
};

// src: reasoned name for the inner callable.
struct CollectedObjectCallback {
    BSContainer::ForEachResult TESObjectCELL_lambda_d9f67374_operator_call(uint32_t formID, CollectedObjectData* data,
                                           NiNode* node) const;
};

// src: reasoned name for the captured callback and cell.
struct CollectedObjectVisitor {
    const CollectedObjectCallback* callback;
    const TESObjectCELL* cell;

    BSContainer::ForEachResult operator()(CollectedObjectData* data, uint32_t formID) const
    {
        NiNode* sceneNode;
        if ((formID & CollectedObjectEntry::kUseCellChild) != 0) {
            const uint16_t childIndex = 9;
            const LoadedCellData* loadedData = cell->loadedData;
            const CellSceneRoot* root = loadedData ? loadedData->root : 0;
            sceneNode = root && childIndex < root->childEnd ? root->children[childIndex] : 0;
        } else {
            sceneNode = cell->CombinedObjectNode();
        }
        return callback->TESObjectCELL_lambda_d9f67374_operator_call(formID, data, sceneNode);
    }
};

// src: PC_PDB_2019 0x1403d0ee0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_e4265967(const CollectedObjectNode* apNode,
                                       const CollectedObjectVisitor& arFunctor)
{
    struct Cursor {
        const CollectedObjectEntry* entry;
        const CollectedObjectNode* const* child;
        uint32_t remaining;
    };
    Cursor cursor;
    cursor.entry = apNode->entries;
    cursor.remaining = apNode->entryCount;
    if (cursor.remaining != 0) {
        cursor.child = apNode->children;
        BSContainer::ForEachResult result;
        do {
            if (*cursor.child) {
                result = BSTBTreePolicy_IterateNode_lambda_e4265967(*cursor.child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }

            result = arFunctor(cursor.entry->data, cursor.entry->formID);
            if (result != BSContainer::kContinue)
                return result;

            ++cursor.entry;
            ++cursor.child;
        } while (--cursor.remaining);

        if (*cursor.child)
            result = BSTBTreePolicy_IterateNode_lambda_e4265967(*cursor.child, arFunctor);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_e4265967

// @f4 0x1403d0fe0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSMultiBoundNode_BSPointerHandle {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSMultiBoundNode_BSPointerHandle(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSMultiBoundNode_BSPointerHandle
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403d10a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiNode_TESObjectREFR {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_NiNode_TESObjectREFR(Map* m, DestroyFn aFunctor, bool abFreeMemory) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                aFunctor(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiNode_TESObjectREFR

// @f4 0x1403d1140  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_bhkPhysicsSystem_BSTScatterTableScrapAllocator(Map* m, DestroyFn aFunctor, bool abFreeMemory) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                aFunctor(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403d11e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_NiNode {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_NiNode(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_NiNode

// @f4 0x1403d12a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_TESForm {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_TESForm(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_TESForm

// @f4 0x1403d1360  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSMultiBoundNode {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct HashEntry
{
    uint32_t key;
    uint32_t unk04;
    NiRefObject* value;
    NiRefObject* unk10;
};

struct HashTable
{
    int unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* end;
    int m_version;
    HashEntry* buckets;
};

typedef void (*ReleaseEntryFn)(uint32_t* key, NiRefObject** value);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);

void BSTScatterTableBase_KillTable_NiPointer_BSMultiBoundNode(HashTable* table, ReleaseEntryFn aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->unk10 != 0)
            {
                uint32_t key = entry->key;
                aFunctor(&key, &entry->value);
                NiRefObject* value = entry->value;
                entry->unk10 = 0;
                if (value != 0 && _InterlockedDecrement(&value->m_uiRefCount) == 0)
                    value->DeleteThis();
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            HashEntry* block = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSMultiBoundNode

// @f4 0x1403d1440  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSWaterCollisionManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class BGSWaterUpdateI {
public:
    virtual ~BGSWaterUpdateI();

    volatile long refCount;
};

struct TableEntry {
    BGSWaterUpdateI* value;
    TableEntry* next;
};

typedef void (*EntryCallback)(TableEntry* entry, TableEntry* same);

struct ScatterTable {
    void BSTScatterTableBase_KillTable_BGSWaterCollisionManager(EntryCallback callback, bool release);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;
};

// Clears every entry (optionally freeing the storage).
void ScatterTable::BSTScatterTableBase_KillTable_BGSWaterCollisionManager(EntryCallback aFunctor, bool abFreeMemory) {
    TableEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                aFunctor(entry, entry);
                BGSWaterUpdateI* value = entry->value;
                entry->next = 0;
                if (value && _InterlockedDecrement(&value->refCount) == 0) {
                    delete value;
                }
            }
            ++entry;
        }
        if (abFreeMemory) {
            TableEntry* block = entries;
            GetMemoryManager()->Deallocate(block, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    uint32_t size = capacity;
    free = size;
    unk0c = size;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSWaterCollisionManager

// @f4 0x1403d1550  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR_ArrayEqualFunctor {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_NiPointer_TESObjectREFR_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR_ArrayEqualFunctor

// @f4 0x1403d15c0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_NiPointer(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR

// @f4 0x1403d1630  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_CollectedObjectData {
unsigned char BSTBTreePolicy_Search_CollectedObjectData(__int64 apNode, __int64 arKey, __int64 arFunctor)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1001;
    unsigned char v1016;
    __int64 v1019;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v1004 = (__int64)((__int64)(arKey));
    v1005 = (__int64)((__int64)(apNode));
    do {
        v1006 = (unsigned int)(*(int*)((char*)(v1005) + 248));
        v1007 = (unsigned int)((unsigned int)0);
        v1008 = (unsigned int)(v1006);
        if (v1006 != (unsigned int)0) {
            v1009 = (unsigned int)(*(int*)((char*)(v1004)));
            do {
                v1010 = (unsigned int)(v1008 + v1007);
                v1011 = (unsigned int)(v1010 >> (int)1);
                v1012 = (unsigned int)(v1011);
                v1013 = (__int64)(v1012 + v1012);
                if (v1009 <= (unsigned int)*(int*)((char*)(v1005) + (v1013)*8)) {
                    v1008 = (unsigned int)(v1011);
                } else {
                    v1007 = (unsigned int)(v1011 + (unsigned int)1);
                }
            } while (v1007 < v1008);
            if (v1008 < v1006) {
                v1014 = (unsigned int)(v1008);
                v1015 = (__int64)(v1014 + v1014);
                if ((int)*(int*)((char*)(v1005) + (v1015)*8) == (int)(v1009)) goto LocalL;
            }
        }
        v1001 = (unsigned int)(v1008);
        v1005 = (__int64)(*(__int64*)((char*)(v1005) + (v1001)*8 + 160));
    } while (v1005 != (__int64)0);
    v1016 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1016);
    LocalL:;
    v1019 = (__int64)(*(__int64*)((char*)((__int64)(arFunctor))));
    v1022 = (unsigned int)(v1008);
    v1023 = (__int64)(v1022 + v1022);
    v1024 = (__int64)(*(__int64*)((char*)(v1005) + (v1023)*8 + 8));
    *(__int64*)((char*)(v1019)) = (__int64)(v1024);
    v1025 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1025);
}
}   // namespace ns_BSTBTreePolicy_Search_CollectedObjectData

// @f4 0x1403d16d0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSPointerHandle {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool BSTBTreePolicy_Search_BSPointerHandle(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::BSTBTreePolicy_Search_BSPointerHandle(const uint32_t* arKey)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *arKey;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSPointerHandle

// @f4 0x1403d1760  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL

// @f4 0x1403d18d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x1403d1a40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BGSWaterUpdateI {
    void* vftable;
    volatile long refCount;
};
struct WaterUpdatePtr {
    BGSWaterUpdateI* pPtr;
    WaterUpdatePtr(const WaterUpdatePtr& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
    }
    WaterUpdatePtr& operator=(const WaterUpdatePtr& arOther) {
        pPtr = arOther.pPtr;
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
        return *this;
    }
};
struct HandleEntry {
    WaterUpdatePtr key;
    HandleEntry* next;
};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_TESObjectCELL(HandleEntry* apTable, unsigned int auiHashValue, const WaterUpdatePtr& aKey, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d1a40
bool HandleKernel::BSTScatterTableKernel_SetAt_TESObjectCELL(HandleEntry* apTable, unsigned int auiHashValue, const WaterUpdatePtr& aKey, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            new (&pEntry->key) WaterUpdatePtr(aKey);
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key.pPtr == aKey.pPtr) {
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key.pPtr), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        new (&pFree->key) WaterUpdatePtr(aKey);
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        new (&pEntry->key) WaterUpdatePtr(aKey);
                                    pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL

// @f4 0x1403d1ba0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor

// @f4 0x1403d1bc0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_TESObjectCELL(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL

// @f4 0x1403d1be0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL {
void BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL

// @f4 0x1403d1c70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x1403d1d00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL {
void BSTScatterTableBase_Rehash_BGSWaterCollisionManager(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESObjectCELL(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSWaterCollisionManager(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL

// @f4 0x1403d1d90  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55 {
struct TraversalVisitor;

int TESObjectCELL_lambda_c8770e55_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESObjectCELL_lambda_c8770e55_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55

// @f4 0x1403d1e60  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a {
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
int TESObjectCELL_lambda_27a7d64a_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = TESObjectCELL_lambda_27a7d64a_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a

// @f4 0x1403d1f20  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c {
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
int TESObjectCELL_lambda_9ff6a16c_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = TESObjectCELL_lambda_9ff6a16c_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c

// @f4 0x1403d1fe0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESObjectCELL_lambda_5939b18c_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = TESObjectCELL_lambda_5939b18c_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c

// @f4 0x1403d20c0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17 {
extern uint8_t g_vectorfConstants_2_m128_f32_0;

struct NiObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual void* IsbhkNPCollisionObject();
};

struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void* v4();

    int BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(void* arg2);
};

int bhkNPCollisionObject_SetVelocity(void* a, void* b, void* c);

int NiAVObject::BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(void* visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        NiObject* next = *(NiObject**)((uint8_t*)this + 0x100);
        if (next) {
            if (next->IsbhkNPCollisionObject()) {
                bhkNPCollisionObject_SetVelocity(next, &g_vectorfConstants_2_m128_f32_0, &g_vectorfConstants_2_m128_f32_0);
            }
        }
        void* inner = this->v4();
        if (inner) {
            uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    NiAVObject* child = *(NiAVObject**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                    result = child->BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(visitor);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17

// @f4 0x1403d2190  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_82343323 {
// Stand-in types for the object graph walked by BSVisit_TraverseScenegraphNPCollision_lambda_82343323.
// src: reasoned name — recursive search over a node tree.

struct NiAVObject;

struct SearchData {
    char unused[0x10];
};

// Object stored at Node+0x100.  Its vtable entry at +0xc8 is the probe below.
struct NiObject {
    virtual void p00() {}
    virtual void p01() {}
    virtual void p02() {}
    virtual void p03() {}
    virtual void p04() {}
    virtual void p05() {}
    virtual void p06() {}
    virtual void p07() {}
    virtual void p08() {}
    virtual void p09() {}
    virtual void p10() {}
    virtual void p11() {}
    virtual void p12() {}
    virtual void p13() {}
    virtual void p14() {}
    virtual void p15() {}
    virtual void p16() {}
    virtual void p17() {}
    virtual void p18() {}
    virtual void p19() {}
    virtual void p20() {}
    virtual void p21() {}
    virtual void p22() {}
    virtual void p23() {}
    virtual void p24() {}
    virtual void* test() { return 0; }
};

// The child collection returned by the Node vtable entry at +0x20.
struct ChildList {
    char pad0[0x128];
    NiAVObject** items;
    char pad1[0x2];
    uint16_t count;
};

// Recursive node.  The vtable entry at +0x20 yields the child collection.
struct NiAVObject {
    virtual void n00() {}
    virtual void n01() {}
    virtual void n02() {}
    virtual void n03() {}
    virtual ChildList* children() { return 0; }
    char pad0[0xF8];
    NiObject* m_spCollisionObject;
};

void bhkNPCollisionObject_ReleaseSystemInstance(NiObject* p);

int BSVisit_TraverseScenegraphNPCollision_lambda_82343323(NiAVObject* apAVObject, SearchData* visitor) {
    uint32_t i = 0;
    int found = 0;
    if (apAVObject) {
        NiObject* p = apAVObject->m_spCollisionObject;
        if (p && p->test()) bhkNPCollisionObject_ReleaseSystemInstance(p);
        ChildList* cl = apAVObject->children();
        if (cl) {
            uint16_t count = cl->count;
            for (; i < count; ++i) {
                if (found == 1) break;
                NiAVObject* child = cl->items[i];
                found = BSVisit_TraverseScenegraphNPCollision_lambda_82343323(child, visitor);
            }
        }
    }
    return found;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_82343323

// @f4 0x1403d2250  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_afb79482 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESObjectCELL_lambda_afb79482_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_afb79482(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = TESObjectCELL_lambda_afb79482_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_afb79482(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_afb79482

// @f4 0x1403d2330  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d5143600 {
class NiNode;

class NiCollisionObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void* GetTarget();
};

void bhkNPCollisionObject_ReleaseSystemInstance(NiCollisionObject* controller);

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();

    uint8_t unk008[0xf8];
    NiCollisionObject* controller;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk108[0x18];
    ChildArray children;
};

// Updates every controller in the subtree; stops when a visit returns 1.
uint32_t BSVisit_TraverseScenegraphNPCollision_lambda_d5143600(NiAVObject* apAVObject, void* visitor) {
    uint32_t i = 0;
    uint32_t result = 0;
    if (apAVObject) {
        NiCollisionObject* controller = apAVObject->controller;
        if (controller && controller->GetTarget()) {
            bhkNPCollisionObject_ReleaseSystemInstance(controller);
        }
        NiNode* node = apAVObject->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphNPCollision_lambda_d5143600(node->children.GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d5143600

// @f4 0x1403d2400  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL

// @f4 0x1403d25c0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_FOCollisionListener {
// hkSignal2_subscribe_FOCollisionListener: subscribes a member function of an FOCollisionListener to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_FOCollisionListener(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __multiple_inheritance FOCollisionListener;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (FOCollisionListener::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::hkSignal2_subscribe_FOCollisionListener<FOCollisionListener, CollisionHandler>(FOCollisionListener* object, CollisionHandler method, const char* name);
}   // namespace ns_hkSignal2_subscribe_FOCollisionListener

// @f4 0x1403d2650  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_Actor_ctor_TESObjectCELL {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_Actor_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_Actor_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_Actor_ctor_TESObjectCELL

// @f4 0x1403d2680  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_NiPointer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ctor_NiPointer();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ctor_NiPointer()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_NiPointer

// @f4 0x1403d26b0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor

// @f4 0x1403d2700  bscore/BSTArray.inl:43
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL

// @f4 0x1403d2730  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkNPCollisionObjectBase {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_bhkNPCollisionObjectBase();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_bhkNPCollisionObjectBase()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_bhkNPCollisionObjectBase

// @f4 0x1403d2760  bscore/BSTArray.inl:43
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_ctor

// @f4 0x1403d2780  bscore/BSTArray.inl:43
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_ctor

// @f4 0x1403d27a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESObjectCELL {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_TESObjectCELL();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_TESObjectCELL()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_TESObjectCELL

// @f4 0x1403d27d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ctor

// @f4 0x1403d27f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1403d2850  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_TESObjectCELL {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_TESObjectCELL(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_TESObjectCELL

// @f4 0x1403d2950  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_TESObjectCELL {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_TESObjectCELL(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_TESObjectCELL

// @f4 0x1403d29a0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_CollectedObjectData {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t unknown0f8;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_CollectedObjectData(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x100);
    result->unknown0f8 = 0;
    result->unknown0a0 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_CollectedObjectData

// @f4 0x1403d2a00  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_TESObjectCELL {
struct ScrapHeap;

struct PoolBlock
{
    PoolBlock*& Next()
    {
        const size_t nextOffset = 0x20;
        return *reinterpret_cast<PoolBlock**>(
            this + nextOffset);
    }

    uint32_t& UsedCount()
    {
        const size_t usedCountOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(
            this + usedCountOffset);
    }
};

struct BlockPool
{
    ScrapHeap* heap;
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* firstBlock;
    PoolBlock* spareBlock;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockPool* pool);
PoolBlock* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, uint32_t bytes);

BlockPool* BSTBTreePolicy_ctor_TESObjectCELL(BlockPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 8;
    pool->count = 0;
    pool->firstBlock = 0;
    pool->spareBlock = 0;
    const uint32_t blockSize = 128;
    PoolBlock* block = BSTObjectArenaScrapAlloc_Allocate(pool, blockSize);
    block->UsedCount() = 0;
    block->Next() = 0;
    pool->firstBlock = block;
    return pool;
}
}   // namespace ns_BSTBTreePolicy_ctor_TESObjectCELL

// @f4 0x1403d2a50  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_CollectedObjectData {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t unknown0f8;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_CollectedObjectData(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x100);
    result->unknown0f8 = 0;
    result->unknown0a0 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_CollectedObjectData

// @f4 0x1403d2b30  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_NiNode_TESObjectREFR_ctor {
void BSTScatterTableBase_ctor_NiNode_TESObjectREFR(void* apThis);

void* BSTDefaultScrapScatterTable_NiNode_TESObjectREFR_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_NiNode_TESObjectREFR(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_NiNode_TESObjectREFR_ctor

// @f4 0x1403d2b50  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_bhkPhysicsSystem_bhkPhysicsSystem_ctor {
extern const char BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_bhkPhysicsSystem_bhkPhysicsSystem_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_bhkPhysicsSystem_bhkPhysicsSystem_ctor

// @f4 0x1403d2c40  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_uint_TESObjectCELL {
struct AllocNode {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    void* unk20;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
};

struct Target {
    void* unk00;
    int unk08;
    int unk0C;
    AllocNode* unk10;
    void* unk18;
};

void BSTObjectArenaScrapAllocBase_ctor(Target* p);
AllocNode* BSTObjectArenaScrapAlloc_Allocate(Target* p, uint32_t count);

Target* BSTHashMapBase_ctor_uint_TESObjectCELL(Target* p) {
    BSTObjectArenaScrapAllocBase_ctor(p);
    p->unk08 = 0;
    p->unk0C = 8;
    p->unk10 = 0;
    p->unk18 = 0;
    AllocNode* node = BSTObjectArenaScrapAlloc_Allocate(p, 0x80);
    node->unk68 = 0;
    node->unk20 = 0;
    p->unk10 = node;
    return p;
}
}   // namespace ns_BSTHashMapBase_ctor_uint_TESObjectCELL

// @f4 0x1403d2c90  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_CollectedObjectData {
struct PoolSlot
{
    void* object;
    PoolSlot* next;
};
struct PoolPage
{
    PoolSlot slots[10];
    PoolPage* next;
    uint8_t pageStorage[0x50];
    uint32_t used;
};
struct PoolAllocator;
struct PagePool
{
    PoolAllocator* allocator;
    uint32_t size;
    uint32_t slotsPerPage;
    PoolPage* firstPage;
    PoolSlot* freeSlots;
};

PoolAllocator** BSTObjectArenaScrapAllocBase_ctor(PoolAllocator** allocator);
PoolPage* BSTObjectArenaScrapAlloc_Allocate(PagePool* pool, uint32_t bytes);

PagePool* BSTHashMapBase_ctor_CollectedObjectData(PagePool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(&pool->allocator);
    pool->slotsPerPage = 10;
    pool->size = 0;
    pool->firstPage = 0;
    pool->freeSlots = 0;

    PoolPage* page = BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
    page->used = 0;
    page->next = 0;
    pool->firstPage = page;
    return pool;
}
}   // namespace ns_BSTHashMapBase_ctor_CollectedObjectData

// @f4 0x1403d2d10  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_NiNode_TESObjectREFR {
void BSTScatterTableBase_ctor_NiNode_TESObjectREFR(void*);

void* BSTHashMapBase_ctor_NiNode_TESObjectREFR(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiNode_TESObjectREFR(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_NiNode_TESObjectREFR

// @f4 0x1403d2d30  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable {
extern unsigned char BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void*, unsigned*);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);

struct TableTail
{
    void* pThreadScrapHeap;
    void* pTable;
};

struct PhysicsHashMap
{
    char m_gap0[0xc];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    TableTail m_tail;

    PhysicsHashMap* BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable();
};

PhysicsHashMap* PhysicsHashMap::BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable()
{
    pTerminator = BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    TableTail tail = { MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), nullptr };
    m_tail = tail;
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable

// @f4 0x1403d2df0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d2e30  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d2e70  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_ctor

// @f4 0x1403d2eb0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d2ef0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1403d2f30  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1403d2f70  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1403d2fb0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d30b0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_NiNode_TESObjectREFR {

// The engine's memory manager.  src: modding community (GetThreadScrapHeap is bound in the shared symbol map)
class MemoryManager
{
public:
	ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// The end-of-chain marker of a hash map's entries (filled with 0xDEADBEEF).
extern int BSTScatterTableKernel_deadbeef_NiNode_TESObjectREFR;

// One entry of the hash map: key, value, next entry in its chain.
struct ScrapHashMapEntry
{
	void* m_key;                               // 00
	void* m_value;                             // 08
	ScrapHashMapEntry* m_next;       // 10
};

// A hash map whose entries live on the thread's scrap heap.
struct ScrapHashMap
{
	uint32_t m_unk00;                          // 00
	uint32_t m_capacity;                       // 04
	uint32_t m_free;                           // 08
	uint32_t m_good;                           // 0C
	const void* m_sentinel;                    // 10
	ScrapHeap* m_allocator;                    // 18
	ScrapHashMapEntry* m_entries;    // 20

	ScrapHashMap* BSTScatterTableBase_ctor_NiNode_TESObjectREFR(uint32_t a_count);
};

// Sets the map up for a_count entries: the capacity is a_count rounded up to a power of two, the entries come from
// the thread's scrap heap with every chain link cleared; returns the map.
ScrapHashMap* ScrapHashMap::BSTScatterTableBase_ctor_NiNode_TESObjectREFR(uint32_t auiSize)
{
	uint32_t capacity;
	if (auiSize)
	{
		capacity = 1;
		int shifts = 31;
		while (capacity < auiSize)
		{
			if (shifts-- == 0)
				break;
			capacity += capacity;
		}
	}
	else
		capacity = 0;
	m_capacity = capacity;
	m_free = capacity;
	m_good = capacity;
	m_sentinel = &BSTScatterTableKernel_deadbeef_NiNode_TESObjectREFR;
	m_allocator = GetMemoryManager().GetThreadScrapHeap();
	ScrapHashMapEntry* entries = auiSize ? static_cast<ScrapHashMapEntry*>(m_allocator->Allocate(m_capacity * sizeof(ScrapHashMapEntry), 16)) : 0;
	m_entries = entries;
	if (auiSize && entries)
	{
		for (uint32_t count = m_capacity; count; --count, ++entries)
			entries->m_next = 0;
	}
	return this;
}
}   // namespace ns_BSTScatterTableBase_ctor_NiNode_TESObjectREFR

// @f4 0x1403d31a0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_bhkPhysicsSystem {
extern const char BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_bhkPhysicsSystem(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_bhkPhysicsSystem

// @f4 0x1403d34c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_NiNode_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_NiNode_TESObjectREFR(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_NiNode_TESObjectREFR

// @f4 0x1403d3500  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_bhkPhysicsSystem {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_bhkPhysicsSystem(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_bhkPhysicsSystem

// @f4 0x1403d3540  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_NiNode_TESObjectREFR_ctor {
void BSTScatterTableBase_ctor_NiNode_TESObjectREFR(void*);

void* BSTScrapHashMap_NiNode_TESObjectREFR_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiNode_TESObjectREFR(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_NiNode_TESObjectREFR_ctor

// @f4 0x1403d3560  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_bhkPhysicsSystem_bhkPhysicsSystem_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_bhkPhysicsSystem_bhkPhysicsSystem_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_bhkPhysicsSystem_bhkPhysicsSystem_ctor

// @f4 0x1403d35c0  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_unsigned_int_ctor_TESObjectCELL {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_unsigned_int_ctor_TESObjectCELL(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTScrapSet_unsigned_int_ctor_TESObjectCELL

// @f4 0x1403d36c0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectCELL_63_ctor {
class TESObjectCELL;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(63, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_ctor

// @f4 0x1403d3970  shared/tesforms/world/TESObjectCELL.cpp:299
namespace ns_CollectedObjectData_ctor {
namespace {
    struct Arena : BSTObjectArenaScrapAllocBase {
        void* m_head;
        void** m_tail;
        void* m_a;
        void* m_b;
        void* m_c;
        void* m_d;
        unsigned int m_count;
        Arena();
    };
    Arena::Arena() : m_head(0) {
        m_tail = &m_head; m_a = 0; m_b = 0; m_c = 0; m_d = 0; m_count = 0;
    }

    struct CollectedObjectData {
        Arena m_a0, m_a1, m_a2;
        CollectedObjectData();
    };
    CollectedObjectData::CollectedObjectData() {}
}
}   // namespace ns_CollectedObjectData_ctor

// @f4 0x1403d3a90  shared/tesforms/world/TESObjectCELL.cpp:9940
extern void* DecalApplier_vftable[];
void TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(void* apThis);

void** DecalApplier_ctor(void** apThis)
{
	*apThis = DecalApplier_vftable;
	TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(apThis);
	return apThis;
}

// @f4 0x1403d3ea0  shared/tesforms/world/TESObjectCELL.cpp:597
namespace ns_CELLJobs_TransUpdateFunctor_ctor {
uint64_t CELLJobs_TransUpdateFunctor_operator_call(uint64_t, uint64_t);

uint64_t CELLJobs_TransUpdateFunctor_ctor(uint64_t self, uint64_t arData, uint64_t arUpdateData)
{
    *reinterpret_cast<uint64_t*>(self) = arData;
    *reinterpret_cast<uint64_t*>(self + 0x8) = arUpdateData;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arData);
    CELLJobs_TransUpdateFunctor_operator_call(self, value3);
    return self;
}
}   // namespace ns_CELLJobs_TransUpdateFunctor_ctor

// @f4 0x1403d3fa0
namespace ns_BSScrapArray_Actor_dtor {
struct Actor;  // Actor
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_Actor_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void ActorPtrArrayScrap::BSScrapArray_Actor_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_Actor_dtor

// @f4 0x1403d3fe0
namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_dtor {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::BSScrapArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_dtor

// @f4 0x1403d4010  bscore/BSTArray.inl:155
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_Actor_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_Actor_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_dtor

// @f4 0x1403d4040  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkNPCollisionObjectBase {


// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1403d4040
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
}

template BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t>, BSScrapArrayAllocator>::~BSTArray();
}   // namespace ns_BSTArray_dtor_bhkNPCollisionObjectBase

// @f4 0x1403d40b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; uint64_t unk08; uint64_t unk10; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor

// @f4 0x1403d4120  bscore/BSTArray.inl:155
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void LOADED_CELL_DATA_AnimatedRefObjectArray::BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor

// @f4 0x1403d4160  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESObjectCELL {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_TESObjectCELL();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_TESObjectCELL()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_TESObjectCELL

// @f4 0x1403d4190  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor

// @f4 0x1403d4200  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* formVtable;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    NiRefObject handleRef;
};

struct ReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(ReferenceArray* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(ReferenceArray* array);

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(ReferenceArray* array)
{
    ObjectReference** entry = array->entries;
    if (entry)
    {
        if (uint32_t count = array->size)
        {
            size_t remaining = count;
            do
            {
                ObjectReference* reference = *entry;
                if (reference)
                {
                    reference->handleRef.Release();
                }
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(array);
        array->size = 0;
    }

    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor

// @f4 0x1403d42f0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_CollectedObjectData {
// src: PC_PDB_2019 0x1403d42f0
struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* m_heap;
    ~BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void*) const throw();
};
extern "C" void BSTBTreePolicy_ClearNode_CollectedObjectData(void* self, void* node, void* functor, bool flag) throw();
namespace {
    struct NoOpFunctor {};
    struct Entry { char pad[0xa0]; void* next; };
    struct Node {
        char pad[0xa0];
        void* children[11];
        unsigned int count;
    };
    struct TreePolicy : BSTObjectArenaScrapAlloc {
        unsigned int m_scrapCount;
        unsigned int m_count;
        Node* m_root;
        void* m_scrap;
        ~TreePolicy() throw();
    };
    TreePolicy::~TreePolicy() throw() {
        Node* root = m_root;
        if (root) {
            unsigned int count = root->count;
            if (count) {
                struct ChildRef { void** p; } child = { root->children };
                NoOpFunctor functor;
                do {
                    BSTBTreePolicy_ClearNode_CollectedObjectData(this, child.p, &functor, true);
                    ++child.p;
                    --count;
                } while (count);
                BSTBTreePolicy_ClearNode_CollectedObjectData(this, child.p, &functor, true);
            }
            Deallocate(root);
            m_count -= 10;
        }
        m_root = 0;
        void** pScrap = &m_scrap;
        if (*pScrap) {
            void* scrap = *pScrap;
            do {
                void* cur = scrap;
                scrap = ((Entry*)scrap)->next;
                Deallocate(cur);
            } while (scrap);
        }
        m_scrapCount = 0;
    }
}
}   // namespace ns_BSTBTreePolicy_dtor_CollectedObjectData

// @f4 0x1403d44d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint64_t items[64];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d45f0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor {
// BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor  // src: PC_PDB_2019 0x1403d45f0
// BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena

extern "C" void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
extern "C" void BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
extern "C" void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* block);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* arena);

struct ArenaPage
{
    char cBuffer[0x3000];
    ArenaPage* pNext;
};

struct CollectedObjectArena
{
    void* pScrapAlloc;            // 0x00 BSTObjectArenaScrapAlloc
    ArenaPage* pHead;             // 0x08
    ArenaPage** ppTail;           // 0x10
    ArenaPage* pCurr;             // 0x18
    ArenaPage* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(ArenaPage* page)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
    }
};

void BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor(CollectedObjectArena* aArena)
{
    if (aArena->Size != 0)
    {
        ArenaPage** p_pHead = &aArena->pHead;
        do
        {
            char* pCurrHeadPos = aArena->pCurrHeadPos;
            BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(pCurrHeadPos + 0x80);
            BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(pCurrHeadPos + 0x40);
            BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(pCurrHeadPos);

            ArenaPage* pPage = *p_pHead;
            aArena->pCurrHeadPos += 0xC0;
            if (aArena->pCurrHeadPos >= (char*)&pPage->pNext)
            {
                ArenaPage* pNextPage = pPage->pNext;
                if (pPage == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(pPage);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    ArenaPage** pHead2 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        ArenaPage* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = pHead2;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = pHead2;
    if (aArena->pAvail != nullptr)
    {
        ArenaPage* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    BSTObjectArenaScrapAllocBase_dtor(aArena);
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d4730  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor {
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena  // src: PDB 1.10.155

extern "C" void hkStringPtr_dtor(void* aString);                    // hkStringPtr::~hkStringPtr // src: PDB 1.10.155
extern "C" void ScrapHeap_Deallocate(void* aHeap, void* aBlock);        // ScrapHeap::Deallocate // src: PDB 1.10.155
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* aArena);                     // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase // src: PDB 1.10.155

struct ArenaPage
{
    char cBuffer[0xC00];
    ArenaPage* pNext;
};

struct RefCountedObject
{
    void** pVTable;  // 0x00
    union {
        volatile long m_memSizeAndRefCount;  // 0x08
        struct {
            unsigned short m_refCount;  // 0x08
            unsigned short m_memSize;   // 0x0a
        };
    };
};

struct ArenaElement
{
    char _pad00[0x20];
    char m_stringPtr[8];  // hkStringPtr // src: PDB 1.10.155
    char _pad28[0x30];
    RefCountedObject* m_refObject;  // 0x58
};

struct BodyCinfoArena
{
    void* pScrapHeap;             // 0x00 BSTObjectArenaScrapAlignAlloc<16>
    ArenaPage* pHead;             // 0x08
    ArenaPage** ppTail;           // 0x10
    void* pCurr;                  // 0x18
    ArenaPage* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(ArenaPage* page)
    {
        ScrapHeap_Deallocate(this->pScrapHeap, page);
    }
};

void BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor(BodyCinfoArena* aArena)
{
    if (aArena->Size != 0)
    {
        ArenaPage** p_pHead = &aArena->pHead;
        do
        {
            ArenaElement* pElement = (ArenaElement*)aArena->pCurrHeadPos;
            RefCountedObject* pRefObject = pElement->m_refObject;
            if (pRefObject != nullptr && pRefObject->m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = pRefObject->m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&pRefObject->m_memSizeAndRefCount, updated, previous) != previous);
                if ((unsigned short)updated == 0)
                {
                    ((void(__fastcall**)(RefCountedObject*))pRefObject->pVTable)[3](pRefObject);
                }
            }
            pElement->m_refObject = nullptr;
            hkStringPtr_dtor(pElement->m_stringPtr);
            ArenaPage* v6 = *p_pHead;
            aArena->pCurrHeadPos += sizeof(ArenaElement);
            if (aArena->pCurrHeadPos >= (char*)&v6->pNext)
            {
                ArenaPage* pNextPage = v6->pNext;
                if (v6 == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(v6);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    ArenaPage** pHead2 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        ArenaPage* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = pHead2;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = pHead2;
    if (aArena->pAvail != nullptr)
    {
        ArenaPage* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    BSTObjectArenaScrapAllocBase_dtor(aArena);
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor

// @f4 0x1403d48b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[64];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d49f0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    NiRefObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront() {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1403d4c50  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    NiRefObject ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases remaining handle-ref items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1403d4d90  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[64];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d4f20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle {
// BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle: clears a hash map. Every occupied entry is destroyed and unlinked, the entry
// block goes back to the pool, and the map is left empty.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle(MapEntry* a_entry, void** a_value);

struct EntryMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    MapEntry* entries;
};

void BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(EntryMap* a_map)
{
    MapEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        MapEntry* block = a_map->entries;
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        a_map->capacity = 0;
        a_map->free = 0;
        a_map->entries = 0;
        a_map->good = 0;
    } else {
        a_map->capacity = 0;
        a_map->free = 0;
        a_map->good = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403d4fe0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiNode_TESObjectREFR {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_NiNode_TESObjectREFR(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_NiNode_TESObjectREFR

// @f4 0x1403d5080  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403d5120  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_NiNode {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_BSPointerHandle_NiNode(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode(&key, &entry->value);
                entry->next = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_NiNode

// @f4 0x1403d51f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_TESForm {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_BSPointerHandle_TESForm(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_TESForm

// @f4 0x1403d52c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct BSMultiBoundNode
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct EntryValue
{
    BSMultiBoundNode* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode(&key, &entry->value);
                BSMultiBoundNode* resource = entry->value.resource;
                entry->next = 0;
                if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
                    resource->DeleteThis();
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode

// @f4 0x1403d5390  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSWaterCollisionManager {
struct BGSWaterUpdateI
{
    virtual void unk00(int flags) = 0;
    long uiRefCount;
};

struct Object
{
    BGSWaterUpdateI* object;
    Object* next;
};

struct Table
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Object* buckets;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager(Object* entry, Object* context);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

void BSTScatterTableBase_dtor_BGSWaterCollisionManager(Table* table)
{
    Object* entry = table->buckets;
    if (entry != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager(entry, entry);
                    BGSWaterUpdateI* object = entry->object;
                    entry->next = 0;
                    if (object != 0 && _InterlockedDecrement(&object->uiRefCount) == 0)
                        object->unk00(1);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = table->buckets;
        if ((*&MemoryManager_Instance_uiinitFence) != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (int*)(&MemoryManager_Instance_uiinitFence));
        MemoryManager_Deallocate((uint64_t*)(&MemoryManager_Instance_cbuffer), entry, false);
        table->count = 0;
        table->unk08 = 0;
        table->buckets = 0;
        table->unk0c = 0;
    } else {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSWaterCollisionManager

// @f4 0x1403d5710  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectCELL_63_dtor {
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory()
{
    UnregisterFormFactory(63);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_dtor

// @f4 0x1403d5840
namespace ns_CollectedObjectData_dtor {
struct Member40
{
	char data[0x40];
};

struct Member80
{
	char data[0x8];
};

struct CollectedObjectData
{
	char pad00[0x40];
	Member40 HavokArray;
	Member80 LeafAnimArray;
};
void BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(void* apThis);
void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(void* apThis);
void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(CollectedObjectData* apThis);

void CollectedObjectData_dtor(CollectedObjectData* apThis)
{
	BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(&apThis->LeafAnimArray);
	BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(&apThis->HavokArray);
	BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(apThis);
}
}   // namespace ns_CollectedObjectData_dtor

// @f4 0x1403d58e0  shared/tesforms/world/TESObjectCELL.cpp:9946
namespace ns_DecalApplier_dtor {
extern void* DecalApplier_vftable[];
extern void* BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable[];
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void* apThis);

void DecalApplier_dtor(void** apThis)
{
	*apThis = DecalApplier_vftable;
	TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(apThis);
	*apThis = BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;
}
}   // namespace ns_DecalApplier_dtor

// @f4 0x1403d5920  shared/havok/ExteriorCellSingleton.h:31
namespace ns_ExteriorCellSingleton_dtor {
// src: modding community (NiRefObject: reference count at 0x08)
struct bhkWorldM
{
    virtual ~bhkWorldM();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS; // the current instance

// src: reasoned
struct ExteriorCellSingleton
{
    void ExteriorCellSingleton_dtor();

    bhkWorldM* spExteriorWorld; // 0x00
};

// Drops the held reference and clears the current instance.
void ExteriorCellSingleton::ExteriorCellSingleton_dtor()
{
    bhkWorldM* o = spExteriorWorld;
    if (o && _InterlockedDecrement(&o->refCount) == 0)
    {
        o->DeleteThis();
    }
    BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = NULL;
}
}   // namespace ns_ExteriorCellSingleton_dtor

// @f4 0x1403d5980
namespace ns_LOADED_CELL_DATA_dtor {
struct LOADED_CELL_DATA;
struct NiNode;
struct NiRefObject;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct BSPortalGraph;
struct QueuedFile;
struct Object10;
struct EntryQueue;
struct Entry;

struct LOADED_CELL_DATA
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x2f];
    unsigned char m38;
    uint8_t pad39[0x2f];
    unsigned char m68;
    uint8_t pad69[0x2f];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x17];
    unsigned char md8;
    uint8_t padd9[0x17];
    void* AnimatedRefA_pBuffer;
    uint8_t padf8[0x8];
    int AnimatedRefA_iSize;
    uint8_t pad104[0x4];
    void* FlickeringLightA_pBuffer;
    uint8_t pad110[0x8];
    int FlickeringLightA_iSize;
    uint8_t pad11c[0x4];
    void* MovingRefs_pBuffer;
    uint8_t pad128[0x8];
    int MovingRefs_iSize;
    uint8_t pad134[0x4];
    void* DecalRefsA_pBuffer;
    uint8_t pad140[0x8];
    int DecalRefsA_iSize;
    uint8_t pad14c[0x4];
    void* SkyActorsA_pBuffer;
    uint8_t pad158[0x8];
    int SkyActorsA_iSize;
    uint8_t pad164[0x4];
    void* FlightAvoidAreasA_pBuffer;
    uint8_t pad170[0x8];
    int FlightAvoidAreasA_iSize;
    uint8_t pad17c[0xc];
    void* hCombinedGeometry_pEntry;
    QueuedFile* spCombinedGeometryTask_m_pObject;
    unsigned char m198;
    uint8_t pad199[0xf];
    unsigned char m1a8;
    uint8_t pad1a9[0xf];
    BSPortalGraph* spPortalGraph_m_pObject;
    Object7* spCell3D_m_pObject;
    Object6* spLightMarkerNode_m_pObject;
    Object5* spSoundMarkerNode_m_pObject;
    Object4* spMultiBoundNode_m_pObject;
    NiRefObject* spCombinedObjects_m_pObject;
    NiNode* spCombinedStaticCollision_m_pObject;
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object4
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct BSPortalGraph
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct QueuedFile
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount;
};

struct Object10
{
    uint8_t pad0[0x980];
    uint8_t queues[0x78 * 0x18];
    uint8_t pad14c0[0xc0];
    uint32_t m1580;
};

extern "C" Object10* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
void* BSSimpleList_dtor(void*);
extern "C" void BSResource_EntryQueue_Push_Data(EntryQueue*, Entry*);
void* BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(void*);
void* BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(void*);
void* BSTScatterTableBase_dtor_BSPointerHandle_NiNode(void*);
void BSTScatterTableBase_dtor_BSPointerHandle_TESForm(void*);
void* BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);

void LOADED_CELL_DATA_dtor(LOADED_CELL_DATA* apThis)
{
    if (apThis->spCombinedStaticCollision_m_pObject != 0)
    {
        NiNode* value = apThis->spCombinedStaticCollision_m_pObject;
        long c1 = _InterlockedDecrement((long*)&apThis->spCombinedStaticCollision_m_pObject->m_uiRefCount);
        if (c1 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apThis->spCombinedObjects_m_pObject != 0)
    {
        NiRefObject* value3 = apThis->spCombinedObjects_m_pObject;
        long c2 = _InterlockedDecrement((long*)&apThis->spCombinedObjects_m_pObject->m_uiRefCount);
        if (c2 == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apThis->spMultiBoundNode_m_pObject != 0)
    {
        Object4* value5 = apThis->spMultiBoundNode_m_pObject;
        long c3 = _InterlockedDecrement((long*)&apThis->spMultiBoundNode_m_pObject->m_uiRefCount);
        if (c3 == 0)
        {
            value5->DeleteThis();
        }
    }
    if (apThis->spSoundMarkerNode_m_pObject != 0)
    {
        Object5* value7 = apThis->spSoundMarkerNode_m_pObject;
        long c4 = _InterlockedDecrement((long*)&apThis->spSoundMarkerNode_m_pObject->m_uiRefCount);
        if (c4 == 0)
        {
            value7->DeleteThis();
        }
    }
    if (apThis->spLightMarkerNode_m_pObject != 0)
    {
        Object6* value9 = apThis->spLightMarkerNode_m_pObject;
        long c5 = _InterlockedDecrement((long*)&apThis->spLightMarkerNode_m_pObject->m_uiRefCount);
        if (c5 == 0)
        {
            value9->DeleteThis();
        }
    }
    if (apThis->spCell3D_m_pObject != 0)
    {
        Object7* value11 = apThis->spCell3D_m_pObject;
        long c6 = _InterlockedDecrement((long*)&apThis->spCell3D_m_pObject->m_uiRefCount);
        if (c6 == 0)
        {
            value11->DeleteThis();
        }
    }
    if (apThis->spPortalGraph_m_pObject != 0)
    {
        BSPortalGraph* value13 = apThis->spPortalGraph_m_pObject;
        long c7 = _InterlockedDecrement((long*)&apThis->spPortalGraph_m_pObject->m_uiRefCount);
        if (c7 == 0)
        {
            value13->DeleteThis();
        }
    }
    BSSimpleList_dtor(&apThis->m1a8);
    BSSimpleList_dtor(&apThis->m198);
    if (apThis->spCombinedGeometryTask_m_pObject != 0)
    {
        QueuedFile* value17 = apThis->spCombinedGeometryTask_m_pObject;
        long c8 = _InterlockedDecrement((long*)&apThis->spCombinedGeometryTask_m_pObject->iRefCount);
        if (c8 == 0)
        {
            value17->vf0(1);
        }
    }
    void* value23 = apThis->hCombinedGeometry_pEntry;
    if (apThis->hCombinedGeometry_pEntry != 0)
    {
        void* value19 = apThis->hCombinedGeometry_pEntry;
        Object10* value20 = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
        unsigned char result11 = BSResource_EntryDBBaseUtil_ReleaseEntryAction(apThis->hCombinedGeometry_pEntry);
        if (result11 != 0)
        {
            const uint32_t& q = value20->m1580 + 0x7f;
            uint32_t index = q & 0x7f;
            EntryQueue* queue = (EntryQueue*)((uint8_t*)value20 + (uint64_t)index * 3 * 8 + 0x980);
            BSResource_EntryQueue_Push_Data(queue, (Entry*)value19);
        }
        value23 = value19;
    }
    if (apThis->FlightAvoidAreasA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->FlightAvoidAreasA_pBuffer);
        apThis->FlightAvoidAreasA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->FlightAvoidAreasA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->FlightAvoidAreasA_pBuffer);
    if (apThis->SkyActorsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->SkyActorsA_pBuffer);
        apThis->SkyActorsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->SkyActorsA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->SkyActorsA_pBuffer);
    if (apThis->DecalRefsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->DecalRefsA_pBuffer);
        apThis->DecalRefsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->DecalRefsA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->DecalRefsA_pBuffer);
    if (apThis->MovingRefs_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->MovingRefs_pBuffer);
        apThis->MovingRefs_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->MovingRefs_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->MovingRefs_pBuffer);
    if (apThis->FlickeringLightA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->FlickeringLightA_pBuffer);
        apThis->FlickeringLightA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->FlickeringLightA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->FlickeringLightA_pBuffer);
    if (apThis->AnimatedRefA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->AnimatedRefA_pBuffer);
        apThis->AnimatedRefA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->AnimatedRefA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->AnimatedRefA_pBuffer);
    BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(&apThis->md8);
    BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(&apThis->mc0);
    BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(&apThis->m98);
    BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(&apThis->m68);
    BSTScatterTableBase_dtor_BSPointerHandle_NiNode(&apThis->m38);
    BSTScatterTableBase_dtor_BSPointerHandle_TESForm(&apThis->m8);
}
}   // namespace ns_LOADED_CELL_DATA_dtor

// @f4 0x1403d5c40  shared/pathfinding/navmesh/NavMeshArray.h:179
namespace ns_NavMeshArray_dtor {
void BSTArray_dtor_BSTSmartPointer_NavMesh(void*);
void NavMeshArray_ClearAllMeshes(void*);

void NavMeshArray_dtor(void* apArg1)
{
    NavMeshArray_ClearAllMeshes(apArg1);
    BSTArray_dtor_BSTSmartPointer_NavMesh(apArg1);
}
}   // namespace ns_NavMeshArray_dtor

// @f4 0x1403d5c80  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_FOCollisionListener {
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


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_FOCollisionListener()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_FOCollisionListener

// @f4 0x1403d5cb0  bshavok/bhkWorld.h:334
namespace ns_bhkWorld_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* bhkWorld_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_bhkWorld_operator_new

// @f4 0x1403d5d10  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_FOCollisionListener {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* unknown058;
};

void hkSignal2_MemberSlot_operator_delete_FOCollisionListener(void* p)
{
    if (p == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    unsigned int size = 0x28;
    void* target = p;
    threadData->unknown058->blockFree(target, size);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_FOCollisionListener

// @f4 0x1403d5d50  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpEventHandlerInput {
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
void hkSignal2_Slot_operator_delete_hknpEventHandlerInput(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpEventHandlerInput

// @f4 0x1403d5d90  Havok/common/base/types/hkSignalSlots.h:39
namespace ns_hkSlot_operator_delete {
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
void hkSlot_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSlot_operator_delete

// @f4 0x1403d5e20  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_AutoWater {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_AutoWater(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_AutoWater(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AutoWater

// @f4 0x1403d5e60  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_TESObjectCELL {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSPrecomputedVisibility_CellVisibilityData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_TESObjectCELL(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSPrecomputedVisibility_CellVisibilityData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESObjectCELL

// @f4 0x1403d5ee0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSMultiBoundNode_operator_assign_TESObjectCELL {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSMultiBoundNode_operator_assign_TESObjectCELL(OwnedRef** destination, OwnedRef* const* arPtr) {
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
}   // namespace ns_NiPointer_BSMultiBoundNode_operator_assign_TESObjectCELL

// @f4 0x1403d5f20  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSPortalGraph_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSPortalGraph_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSPortalGraph_operator_assign

// @f4 0x1403d5f70  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BSPrecomputedVisibility {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSPrecomputedVisibility {
    class CellVisibilityData;
    namespace BSVisDB {
        struct DBTraits {};
    }
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> VisDB;
typedef BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, VisDB>::CArgs> VisEntry;

namespace BSResource {
    template <> class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> {
    public:
        uint8_t unk000[0x2700];
        EntryBucketQueue<VisEntry, 32> ReleaseQueue;
    };
}

extern "C" VisDB* BSTSingletonSDMBase_pinstanceS_BSVisDB;

// src: PC_PDB_2019 0x1403d5f70
template <>
BSResource::RHandleType<VisEntry, VisDB>& BSResource::RHandleType<VisEntry, VisDB>::operator=(VisEntry* apRhs) {
    VisEntry* pOld = pEntry;
    if (apRhs != pOld) {
        pEntry = apRhs;
        if (pOld) {
            VisDB* pDB = BSTSingletonSDMBase_pinstanceS_BSVisDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld))
                pDB->ReleaseQueue.Push(pOld);
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_BSPrecomputedVisibility

// @f4 0x1403d5ff0  bsmain/Setting.h:1058
struct FloatHolder {
    void* unk00;
    float value;
};

void SettingHandlerMap_SettingUpdated(FloatHolder* self);

FloatHolder* SettingT_GameSettingCollection_operator_assign_float(FloatHolder* self, float value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}

// @f4 0x1403d6090  bshavok/bhkAutoWorldMark.h:85
namespace ns_bhkAutoWorldMark_operator_assign {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

void hknpBSWorld_unmarkForRead(unsigned __int64);
void hknpBSWorld_unmarkForWrite(unsigned __int64);

Object* bhkAutoWorldMark_operator_assign(Object* apThis, Arg1* aRhs)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0 != aRhs->u0)
	{
	if (v0)
	{
	if (!apThis->u8)
	{
	hknpBSWorld_unmarkForRead(v0);
	}
	else
	{
	hknpBSWorld_unmarkForWrite(v0);
	}
	apThis->u0 = 0;
	apThis->u8 = 2;
	}
	apThis->u0 = aRhs->u0;
	apThis->u8 = aRhs->u8;
	aRhs->u0 = 0;
	aRhs->u8 = 2;
	}
	return apThis;
}
}   // namespace ns_bhkAutoWorldMark_operator_assign

// @f4 0x1403d67f0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSLightingTemplate_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLightingTemplate.
BGSLightingTemplate* TESForm_DefaultFormIDResolver_BGSLightingTemplate_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSLightingTemplate*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSLightingTemplate_operator_call

// @f4 0x1403d6820  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call {
struct BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target;
void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target* target, uint8_t value);

// Reasoned: applies the referenced byte value to the target; continues.
struct BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Functor
{
    int32_t BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call(BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target** target);

    const uint8_t* value; // 0x00
};

int32_t BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Functor::BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call(BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target** akKey)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(*akKey, *value);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call

// @f4 0x1403d6840  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_27a055d1_operator_call {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_RemoveReference(unsigned __int64, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_27a055d1_operator_call(void*, Arg1* akKey)
{
	unsigned __int64 v0 = akKey->u0;
	unsigned __int64 instance = BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
	BGSObjectVisibilityManager_RemoveReference(instance, v0);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_27a055d1_operator_call

// @f4 0x1403d6870  bscore/bstset.h:155
uint64_t TESObjectCELL_AddReference_TESObjectCELL_Reference(uint64_t, uint64_t, uint32_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_2f03e60b_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(akKey);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xb8);
    if (value2 == 0) {
        return 1;
    }
    TESObjectCELL_AddReference_TESObjectCELL_Reference(value2, value1, 0);
    return 1;
}

// @f4 0x1403d68a0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b592087f_operator_call {
uint64_t BSTObjectArena_Reserve_TESObjectREFR_64(uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_b592087f_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(akKey);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t callResult151 = BSTObjectArena_Reserve_TESObjectREFR_64(value121);
    if (!(callResult151 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult151) = value91;
        if (!(value91 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value91)->value);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b592087f_operator_call

// @f4 0x1403d68e0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_bb39035f_operator_call {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_AddReference(unsigned __int64, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_bb39035f_operator_call(void*, Arg1* akKey)
{
	unsigned __int64 v0 = akKey->u0;
	unsigned __int64 instance = BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
	BGSObjectVisibilityManager_AddReference(instance, v0);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_bb39035f_operator_call

// @f4 0x1403d6910  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_e6907606_operator_call {
uint64_t TESForm_InitItem(uint64_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_e6907606_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(akKey);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 3)) & 1) != 0) {
        return BSContainer::Continue;
    }
    TESForm_InitItem(value1);
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) & 0xffdfffffu);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_e6907606_operator_call

// @f4 0x1403d6c50  shared/tesforms/world/TESObjectCELL.cpp:6028
namespace ns_PickRandomTeleportDoorInSpaceFunctor_operator_call {
struct TESObjectDOOR {
    void* vtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct TESObjectREFR {
    void* vtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refCount;
    uint32_t unk2c;
    void* unk30[22];
    TESObjectDOOR* data_pObjectReference;

    bool GetFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool GetFlag11() const { return ((iFormFlags >> 11) & 1) != 0; }
    bool GetFlag23() const { return ((iFormFlags >> 23) & 1) != 0; }
};

struct Context {
    void* arg0;
    void* list;
};

bool TESObjectDOOR_IsRandomDoor(TESObjectDOOR* form);
bool TESObjectDOOR_RandomlyTeleportsTo(TESObjectDOOR* form, void* arg);
void* TESObjectREFR_GetTeleport(TESObjectREFR* obj);
void BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR(void* list, TESObjectREFR** obj);

int PickRandomTeleportDoorInSpaceFunctor_operator_call(Context* ctx, TESObjectREFR** item)
{
    TESObjectREFR* obj = *item;
    if (obj) {
        if (obj->data_pObjectReference->cFormType == 0x20 &&
            !obj->GetFlag5() &&
            !obj->GetFlag11() &&
            !obj->GetFlag23())
        {
            TESObjectDOOR* form = obj->data_pObjectReference;
            if (form &&
                TESObjectDOOR_IsRandomDoor(form) &&
                TESObjectDOOR_RandomlyTeleportsTo(form, ctx->arg0) &&
                !TESObjectREFR_GetTeleport(*item))
            {
                TESObjectREFR* raw = *item;
                if (raw) {
                    _InterlockedIncrement(&raw->refCount);
                }
                TESObjectREFR* p = raw;
                BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR(ctx->list, &p);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PickRandomTeleportDoorInSpaceFunctor_operator_call

// @f4 0x1403d6d10  shared/tesforms/world/TESObjectCELL.cpp:12774
namespace ns_TestRefs_operator_call {
struct Ref;
struct Cell;

struct VTable {
    uint64_t pad[0x460 / 8];
    Cell* (*getCell)(Ref*);
};

struct Ref {
    VTable* vt;
    uint8_t pad8[0xc8];
    float x;
    float y;
    float z;
};

struct Cell {
    VTable* vt;
    uint8_t pad8[0xa8];
    float x;
    float y;
    float z;
};

struct TestData {
    int64_t a;
    uint64_t b;
    uint8_t result;
};

extern "C" bool TESObjectCELL_RenderTestPos(int64_t a, uint64_t b, uint64_t c);

struct TestRef {
    int64_t a;
    uint64_t b;
    uint8_t result;

    uint64_t operator()(Ref*& aspRef) const;
};

uint64_t TestRef::operator()(Ref*& aspRef) const
{
    float testpos[3];
    Ref* __restrict ref = aspRef;
    if (nullptr != ref)
    {
        testpos[0] = (&ref->x)[0];
        *(1 + testpos) = (&ref->y)[0];
        *(2 + testpos) = (&ref->z)[0];
        Cell* __restrict cell = (&ref->vt)[0]->getCell(ref);
        if (cell != 0)
        {
            cell = (&aspRef->vt)[0]->getCell(aspRef);
            testpos[0] = (&cell->x)[0];
            testpos[1] = (&cell->y)[0];
            *(2 + testpos) = (&cell->z)[0];
        }
        if (!TESObjectCELL_RenderTestPos(a, (uint64_t)testpos, b))
        {
            const_cast<uint8_t&>(result) = 0;
        }
    }
    return 1u;
}
}   // namespace ns_TestRefs_operator_call

// @f4 0x1403d6f80
namespace ns_BSTEventSink_TESCellReadyToApplyDecalsEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESCellReadyToApplyDecalsEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_TESCellReadyToApplyDecalsEvent_scalar_deleting_dtor

// @f4 0x1403d6fd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry::BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403d7020
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct NiNodeTESObjectREFREntry {
    void* key;
    void* value;
    NiNodeTESObjectREFREntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    NiNodeTESObjectREFREntry* BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
NiNodeTESObjectREFREntry* NiNodeTESObjectREFREntry::BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR

// @f4 0x1403d7070
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntry {
    void* key;
    void* value;
    BhkPhysicsSystemBhkPhysicsSystemEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemBhkPhysicsSystemEntry* BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BhkPhysicsSystemBhkPhysicsSystemEntry* BhkPhysicsSystemBhkPhysicsSystemEntry::BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage

// @f4 0x1403d70c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode

// @f4 0x1403d7110
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm

// @f4 0x1403d7160
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSMultiBoundNode {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSMultiBoundNode(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSMultiBoundNode

// @f4 0x1403d71d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Holder of one counted reference and a second pointer that is cleared on destruction.
struct RefHolder {
    RefCountedObject* object;
    void* unk08;

    RefHolder* BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager(uint32_t flags);
};

// Scalar deleting destructor: clears the second pointer, drops the reference and frees the block when asked.
RefHolder* RefHolder::BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager(uint32_t flags)
{
    unk08 = 0;
    RefCountedObject* current = object;
    if (current && _InterlockedDecrement(&current->refCount) == 0)
        delete current;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager

// @f4 0x1403d7250
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSTTuple_scalar_deleting_dtor_bhkNPCollisionObjectBase {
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

NiRefObject** BSTTuple_scalar_deleting_dtor_bhkNPCollisionObjectBase(NiRefObject** object, unsigned int flags)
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_bhkNPCollisionObjectBase
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d72c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectCELL_63_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectCELL;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectCELL, 63>* ConcreteFormFactory_TESObjectCELL_63_scalar_deleting_dtor(ConcreteFormFactory<TESObjectCELL, 63>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403d7330
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_FOCollisionListener {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfFOCollisionListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfFOCollisionListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_FOCollisionListener

// @f4 0x1403d7370
namespace ns_NiPointer_Actor_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct Actor {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    Actor* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* NiPointer_Actor_scalar_deleting_dtor(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    Actor* obj = self->ptr;
    if (obj != nullptr) {
        Actor* base = reinterpret_cast<Actor*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiPointer_Actor_scalar_deleting_dtor

// @f4 0x1403d73f0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSLeafAnimNode_scalar_deleting_dtor {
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

NiRefObject** NiPointer_BSLeafAnimNode_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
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
}   // namespace ns_NiPointer_BSLeafAnimNode_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d7460
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_CELLJobs_AnimatedRefJobData_scalar_deleting_dtor {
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

NiRefObject** CELLJobs_AnimatedRefJobData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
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
}   // namespace ns_CELLJobs_AnimatedRefJobData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d74d0
namespace ns_BGSTerrainVisibilityData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSTerrainVisibilityData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTerrainVisibilityData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSTerrainVisibilityData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTerrainVisibilityData_scalar_deleting_dtor

// @f4 0x1403d7530
namespace ns_CollectedObjectData_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Object made of three parts: a base block, a member at 0x40 and a member at 0x80.
struct CollectedObjectData
{
    uint8_t baseData[0x40];
    uint8_t middle[0x40];  // 0x40
    uint8_t tail[0x40];    // 0x80
};

void BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(void* tail);
void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(void* middle);
void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(CollectedObjectData* object);

// Deleting destructor: destroys the members in reverse order, then the base, and frees the object when asked to.
CollectedObjectData* CollectedObjectData_scalar_deleting_dtor(CollectedObjectData* object, uint32_t flags)
{
    BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(object->tail);
    BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(object->middle);
    BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(object);
    if (flags & 1)
        GameHeapFree(object);
    return object;
}
}   // namespace ns_CollectedObjectData_scalar_deleting_dtor

// @f4 0x1403d75a0
namespace ns_CollectedObjectEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CollectedObjectEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_CollectedObjectEntry_scalar_deleting_dtor

// @f4 0x1403d75f0
namespace ns_DecalApplier_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DecalApplier_vftable[];
    extern char BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct DecalApplier_scalar_deleting_dtor {
    void* vptr;

    DecalApplier_scalar_deleting_dtor(int flag);
};

DecalApplier_scalar_deleting_dtor::DecalApplier_scalar_deleting_dtor(int flag)
{
    vptr = DecalApplier_vftable;
    TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(this);
    vptr = BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_DecalApplier_scalar_deleting_dtor

// @f4 0x1403d7660
namespace ns_EXTERIOR_DATA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void EXTERIOR_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* EXTERIOR_DATA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    EXTERIOR_DATA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_EXTERIOR_DATA_scalar_deleting_dtor

// @f4 0x1403d76c0
namespace ns_ExteriorCellSingleton_scalar_deleting_dtor {
struct ExteriorCellSingleton;
struct bhkWorldM;

struct ExteriorCellSingleton
{
    bhkWorldM* spExteriorWorld; // +0x0
};

struct bhkWorldM
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExteriorCellSingleton_scalar_deleting_dtor(ExteriorCellSingleton* apArg1, int apArg2)
{
    if (apArg1->spExteriorWorld != 0)
    {
        bhkWorldM* value = apArg1->spExteriorWorld;
        if (_InterlockedDecrement((long*)&apArg1->spExteriorWorld->m_uiRefCount) == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = 0;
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
}   // namespace ns_ExteriorCellSingleton_scalar_deleting_dtor

// @f4 0x1403d7730
namespace ns_TESObjectCELL_IDecalRefFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESObjectCELL_IDecalRefFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESObjectCELL_IDecalRefFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESObjectCELL_IDecalRefFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESObjectCELL_IDecalRefFunctor_scalar_deleting_dtor

// @f4 0x1403d7780
namespace ns_LOADED_CELL_DATA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void LOADED_CELL_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* LOADED_CELL_DATA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    LOADED_CELL_DATA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_LOADED_CELL_DATA_scalar_deleting_dtor

// @f4 0x1403d77e0
namespace ns_NavMeshArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_dtor_BSTSmartPointer_NavMesh(void*);
void NavMeshArray_ClearAllMeshes(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshArray_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshArray_ClearAllMeshes(apArg1, apArg2);
    BSTArray_dtor_BSTSmartPointer_NavMesh(apArg1);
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
}   // namespace ns_NavMeshArray_scalar_deleting_dtor

// @f4 0x1403d7840
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpEventHandlerInput {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t size);
    virtual void Free(void* address, int32_t size);
};

struct HavokThreadMemory
{
    hkMemoryAllocator* GetHeap() const
    {
        const size_t heapOffset = 0x58;
        return *reinterpret_cast<hkMemoryAllocator* const*>(
            this + heapOffset);
    }
};

struct HavokSlot
{
    const void* const* vtable;
    void* object;
    void* callback;
};

extern const void* const hkSlot_vftable[];
extern unsigned long hkMemoryRouter_s_memoryRouter;

HavokSlot* hkSignal2_Slot_scalar_deleting_dtor_hknpEventHandlerInput(HavokSlot* slot, uint32_t deletionFlags)
{
    slot->vtable = hkSlot_vftable;
    if (deletionFlags & 1)
    {
        HavokThreadMemory* memory = static_cast<HavokThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        memory->GetHeap()->Free(slot, sizeof(HavokSlot));
    }
    return slot;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpEventHandlerInput

// @f4 0x1403d7880
namespace ns_TESObjectCELL_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectCELL_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectCELL_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectCELL_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectCELL_scalar_deleting_dtor

// @f4 0x1403d78e0
namespace ns_hkSlot_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkSlot_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSlot_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkSlot_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkSlot_scalar_deleting_dtor

// @f4 0x1403d7990  shared/tesforms/world/TESObjectCELL.h:1282
namespace ns_TESObjectCELL_ActorNode {
struct TESObjectCELL;

struct NiNode
{
    uint8_t unknown000[0x128];
    TESObjectCELL** m_kChildren_m_pBase;
    uint8_t unknown130[2];
    uint16_t m_kChildren_m_usSize;
};

struct LOADED_CELL_DATA
{
    uint8_t unknown000[0x1c0];
    NiNode* spCell3D;
};

struct TESObjectCELL
{
    uint8_t unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    TESObjectCELL* ActorNode();
};

TESObjectCELL* TESObjectCELL::ActorNode()
{
    LOADED_CELL_DATA* inner = pLoadedData;
    TESObjectCELL* result = nullptr;
    if (inner != nullptr && inner->spCell3D != nullptr)
    {
        NiNode* entry = inner->spCell3D;
        if (0 < entry->m_kChildren_m_usSize)
            result = entry->m_kChildren_m_pBase[0];
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ActorNode

// @f4 0x1403d79d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add {
struct ArrayItem;
struct ScrapAllocatorVTable;

struct ScrapArray
{
    void* scratchHeap;
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const ScrapAllocatorVTable BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct ArrayGrowth
{
    const ScrapAllocatorVTable* vtable;
    ScrapArray* array;

    explicit ArrayGrowth(ScrapArray* owner) : vtable(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), array(owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayGrowth* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Actor_BSScrapArrayAllocator_Add(ScrapArray* array, ArrayItem* const& aValue)
{
    ArrayGrowth allocator(array);
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity, sizeof(ArrayItem*));
    if (index != uint32_t(-1))
    {
        new (array->entries + index) ArrayItem*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add

// @f4 0x1403d7a30  bscore/BSTArray.inl:602
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Add {
struct Object;
struct AnimatedRefJobData;
struct Elem2_0;
struct NiAVObject;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct AnimatedRefJobData
{
	NiAVObject* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
};

struct Elem2_0
{
	NiAVObject* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
};

struct NiAVObject
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Add(Object* apThis, AnimatedRefJobData* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->p0 = amValue->p0;
	NiAVObject* v3 = amValue->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = amValue->u8;
	v2->uc = amValue->uc;
	v2->u10 = amValue->u10;
	v2->u14 = (unsigned char)amValue->u14;
	}
	return v1;
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Add

// @f4 0x1403d7ac0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_TESObjectCELL {
// `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData {
    TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(const TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData));
    new (&static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData*>(data)[index]) TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(amValue);
    return index;
}
}   // namespace ns_BSTArray_Add_TESObjectCELL

// @f4 0x1403d7b20  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSPointerHandle_TESObjectCELL {
// Scrap heap allocator block.  src: RTTI (vtable name of the scrap allocator functor)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* dataBlock;
    uint32_t blockCapacity;
    uint32_t pad;

    uint32_t* data() { return static_cast<uint32_t*>(dataBlock); }
    uint32_t getCapacity() { return blockCapacity; }
};

// 32-bit value array using the scrap allocator.  src: reasoned name (field offsets from the target)
class ScrapU32Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t* value);
};

// Append a value, growing the backing block through the scrap allocator.
uint32_t ScrapU32Array::BSTArray_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t* amValue) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, getCapacity(), 4);
    uint32_t* dst = data() + index;
    if (dst != nullptr)
        *dst = *amValue;
    return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_TESObjectCELL

// @f4 0x1403d7b80  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add {


// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiNodeNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiNode>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiNodeNiPtrArray::Add(const NiPointer<NiNode>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiNode>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiNode>*>(data)[index]) NiPointer<NiNode>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add

// @f4 0x1403d7bf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add(RefArray* array, RefObject* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = aValue;
            RefObject* object = aValue;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add

// @f4 0x1403d7c60  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_TESObjectCELL {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3ArrayScrap::Add(const NiPoint3& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_TESObjectCELL

// @f4 0x1403d7ce0  bscore/BSTObjectArena.h:176
void** BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}

// @f4 0x1403d7d10  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Add {
void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Add

// @f4 0x1403d7d40  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve_NiPointer_TESObjectREFR();

uint32_t BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add(TargetObject* object, RefCounted** arElem)
{
    Wrapper* wrapper = BSTObjectArena_Reserve_NiPointer_TESObjectREFR();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *arElem;
        RefCounted* value = *arElem;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        wrapper->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x1403d7d80  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Add {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve_TESObjectREFR_64();

uint32_t BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Add(TargetObject* object, RefCounted** arElem)
{
    Wrapper* wrapper = BSTObjectArena_Reserve_TESObjectREFR_64();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *arElem;
        RefCounted* value = *arElem;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        wrapper->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Add

// @f4 0x1403d7df0  bscore/bstlist.inl:311
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_AddBack {
// Node of a BSTList; the list head is a sentinel of the same type. // src: PDB 1.10.155
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
};

// Intrusive list storing NiPointer<TESObjectREFR> values. // src: PDB 1.10.155
struct BSTList
{
    BSTListNode* pList;
};

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateList // src: PDB 1.10.155
extern bool BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList(BSTList* self);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateNode // src: PDB 1.10.155
extern BSTListNode* BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode(BSTList* self, const void* aValue);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::AddBack // src: PDB 1.10.155
bool BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_AddBack(BSTList* self, const void* aValue)
{
    if (self->pList != nullptr || BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList(self))
    {
        BSTListNode* node = BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode(self, aValue);
        if (node != nullptr)
        {
            node->pNext = self->pList;
            node->pPrev = self->pList->pPrev;
            self->pList->pPrev->pNext = node;
            self->pList->pPrev = node;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_AddBack

// @f4 0x1403d7eb0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail

// @f4 0x1403d7f80  gamebryo/corelibs/nimain/nitpointerlistbase.inl:220
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_AddTail {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct ListEntry
{
    ListEntry* next;
    ListEntry* prev;
    void* value;
};

struct List
{
    ListEntry* head;
    ListEntry* tail;
    uint32_t count;
    uint32_t unk14;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

void NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_AddTail(List* list, void** element)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ListEntry* entry = (ListEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);

    entry->value = *element;
    entry->next = 0;
    entry->prev = list->tail;

    if (list->tail)
    {
        list->tail->next = entry;
        ++list->count;
        list->tail = entry;
    }
    else
    {
        ++list->count;
        list->head = entry;
        list->tail = entry;
    }
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_AddTail

// @f4 0x1403d8010  bscore/BSTArray.inl:731
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_AddUninitialized {
struct Actor;  // Actor
class ScrapHeap;

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Actor*));
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403d8050  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CELLJobs {
struct CELLJobs_AnimatedRefJobData;  // CELLJobs::AnimatedRefJobData

// BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>
struct CELLJobs_AnimatedRefJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CELLJobs_AnimatedRefJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CELLJobs::AnimatedRefJobData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CELLJobs

// @f4 0x1403d8090  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESObjectCELL {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectCELL

// @f4 0x1403d80d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerNiNode;  // NiPointer<NiNode>

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiPointerNiNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1403d8110  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1403d8150  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_AddUninitialized {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403d8190  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData_Struct* self, uint8_t* apNode, uint32_t auiIndex)
{
    memcpy_s(self, 0x10, apNode + (static_cast<uint64_t>(auiIndex) << 4), 0x10);
    uint32_t i = auiIndex + 1;
    self->unk10 = *reinterpret_cast<uint64_t*>(apNode + static_cast<uint64_t>(i) * 8 + 0xa0);
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData

// @f4 0x1403d81e0  bscore/bsscraplist.h:51
namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Allocate {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a fixed size and alignment.
void* Allocate24ByteScrapBlock()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, 24, 8);
}
}   // namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Allocate

// @f4 0x1403d8230  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Allocate {
void* BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve(void);
void CollectedObjectData_ctor(void*);

void BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Allocate(void)
{
    void* result = BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve();
    if (result != 0)
    {
        CollectedObjectData_ctor(result);
    }
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Allocate

// @f4 0x1403d8250  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_hknpBodyCinfo {
void* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void);
void hknpBodyCinfo_ctor(void*);

void BSTObjectArena_Allocate_hknpBodyCinfo(void)
{
    void* result = BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve();
    if (result != 0)
    {
        hknpBodyCinfo_ctor(result);
    }
}
}   // namespace ns_BSTObjectArena_Allocate_hknpBodyCinfo

// @f4 0x1403d8270  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSWaterCollisionManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSWaterCollisionManager(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSWaterCollisionManager

// @f4 0x1403d8300  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_NiTListItem_TESObjectCELL_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTListItem_TESObjectCELL_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTListItem_TESObjectCELL_Allocate

// @f4 0x1403d8410  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin

// @f4 0x1403d8480  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryC00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xc00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Begin

// @f4 0x1403d84f0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin {
struct StreamChunk
{
    uint8_t payload[512];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin

// @f4 0x1403d8560  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSLeafAnimNode {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BSLeafAnimNode(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSLeafAnimNode

// @f4 0x1403d85d0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1403d8640  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1403d86b0  bscore/BSTObjectArena.h:554
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[32];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}
};

struct PagedQueue
{
    QueuePage** appendLink;
    QueuePage* firstPage;
    QueuePage* freePages;
    QueuePage* lastPage;
    QueuePage* recycledPages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueRecord* EndPosition(QueueRecord* finish) const
    {
        if (lastPage && finish >= lastPage->records + 32 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return finish;
    }

    QueueIterator BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin() const;
};

QueueIterator PagedQueue::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin() const
{
    QueueRecord* position = readCursor;
    QueueRecord* finish = writeCursor;
    const QueueIterator& iterator = position == finish
        ? QueueIterator(EndPosition(finish))
        : QueueIterator(position, firstPage);
    return iterator;
}

// @f4 0x1403d8720  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin

// @f4 0x1403d8970  bshavok/bhkWorldM.h:47
namespace ns_bhkWorldM_CheckForMove_NiPoint3 {
struct PhysicsObject;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

extern float fBS2HkScaleSC_TESObjectCELL;
void bhkWorldM_CheckForMove_hkVector4f(PhysicsObject* object, const hkVector4f& value);

void bhkWorldM_CheckForMove_NiPoint3(PhysicsObject* object, const Point3& arPos)
{
    const float scale = fBS2HkScaleSC_TESObjectCELL;
    const hkVector4f pos = { scale * arPos.x, scale * arPos.y, scale * arPos.z, 0.0f };
    bhkWorldM_CheckForMove_hkVector4f(object, pos);
}
}   // namespace ns_bhkWorldM_CheckForMove_NiPoint3

// @f4 0x1403d89c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Actor_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_Actor_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Clear

// @f4 0x1403d89f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkNPCollisionObjectBase {
// Reference-counted collision object: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct bhkNPCollisionObjectBase
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// NiPointer<bhkNPCollisionObjectBase> is a raw pointer // src: PDB 1.10.155
// BSTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int> is 16 bytes
struct BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint
{
    bhkNPCollisionObjectBase* pPtr;
    unsigned int value;
};

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator> // src: PDB 1.10.155
struct BSTArray_Tuple
{
    void* allocator;
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint* pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSScrapArrayAllocator::Deallocate // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(BSTArray_Tuple* apArray);

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::Clear // src: PDB 1.10.155
void BSTArray_Clear_bhkNPCollisionObjectBase(BSTArray_Tuple* this_, bool abFreeMemory)
{
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                bhkNPCollisionObjectBase* pObject = pBuffer->pPtr;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkNPCollisionObjectBase

// @f4 0x1403d8a70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear {
struct Elem24 {
    RefBase* obj;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapArr {
    Elem24* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem24* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8af0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Clear {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void LOADED_CELL_DATA_AnimatedRefObjectArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8b20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESObjectCELL {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_TESObjectCELL(bool enable);
};

void NiCamera::BSTArray_Clear_TESObjectCELL(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectCELL

// @f4 0x1403d8b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8bd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, NiRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (abFreeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8c60  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[8];
    };

    struct Page {
        Elem items[64];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool abFreeMemory) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 64) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (abFreeMemory) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (abFreeMemory) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Clear

// @f4 0x1403d8f20  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Clear {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A Havok body's construction info (0x60 bytes, read from the page size).  src: PC_PDB_2019 (class name); layout src: reasoned
struct hknpBodyCinfo {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    // BSTObjectArena::ClearFront  // src: PC_PDB_2019 0x1403d9870
    void ClearFront(bool freePage);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x1403d8f20
template <>
void BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool abFreeMemory)
{
    while (size) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (abFreeMemory) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Clear

// @f4 0x1403d9020  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[64];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Clear

// @f4 0x1403d9190  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSLeafAnimNode {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    NiRefObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Releases remaining smart pointers and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(abFreeMemory); --count; }
    while (head != NULL) { PopFront(abFreeMemory); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSLeafAnimNode

// @f4 0x1403d92f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    NiRefObject* ptr;

    ~Item() {
        NiRefObject* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1403d9450  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    NiRefObject ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining handle-ref items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1403d95c0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[64];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Clear

// @f4 0x1403d9770  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_bhkNPCollisionObject_64 {
struct Page {
    uint64_t items[64];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool abFreeMemory)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(cur) + 0x200)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_bhkNPCollisionObject_64

// @f4 0x1403d9800  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CollectedObjectData {
uint64_t BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(uint64_t);
uint64_t BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(uint64_t);
uint64_t BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_CollectedObjectData(uint64_t, uint32_t);

void BSTObjectArena_ClearFront_CollectedObjectData(uint64_t self, uint8_t abFreeMemory)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(value1 + 0x80);
    BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(value1 + 0x40);
    BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x30) = (*reinterpret_cast<const uint64_t*>(self + 0x30) + 0xc0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value7 < (value5 + 0x3000))) {
        BSTObjectArena_RemoveHeadPage_CollectedObjectData(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
    return;
}
}   // namespace ns_BSTObjectArena_ClearFront_CollectedObjectData

// @f4 0x1403d9870  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_hknpBodyCinfo {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x37];
    void* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};

void* BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(Object*, int);
void* hkStringPtr_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_hknpBodyCinfo(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value2 = apArg1->m30;
    if (apArg1->m30->m58 != 0)
    {
        void* value = apArg1->m30;
        HkRemoveReference(apArg1->m30->m58);
        value2 = (Object2*)value;
    }
    value2->m58 = 0;
    hkStringPtr_dtor(&value2->m20);
    Object3* value4 = apArg1->m8;
    (*(__int64*)&apArg1->m30) += 0x60;
    if (apArg1->m30 >= (void*)&value4->mc00)
    {
        BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(apArg1, abFreeMemory);
    }
    --apArg1->m38;
}
}   // namespace ns_BSTObjectArena_ClearFront_hknpBodyCinfo

// @f4 0x1403d9910  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ClearFront {
extern "C" void BSTObjectArena_RemoveHeadPage_Actor_64(void* self, uint8_t flag);

// The reference counted part of an entry.
// src: reasoned name
struct NiRefObject {
    virtual void DeleteThis(uint32_t flags);  // slot 0
    virtual void Release();                   // slot 1
    volatile long refCount;                   // +0x08
};

// An entry with its counted payload at +0x20.
// src: reasoned name
struct Entry {
    char pad0[0x20];
    NiRefObject counted;  // +0x20
};

// A cursor walking an array of entry pointers.
// src: reasoned name
struct Cursor {
    char pad0[8];
    void* base;        // +0x08
    char pad10[0x20];
    Entry** current;   // +0x30
    uint32_t counter;  // +0x38
};

// Releases the current entry, advances the cursor and refills when the block is done.
// src: reasoned name
void AdvanceCursor(Cursor* self, bool abFreeMemory)
{
    Entry* entry = *self->current;
    if (entry) {
        NiRefObject* counted = &entry->counted;
        long count = _InterlockedDecrement(&counted->refCount);
        if ((count & 0x3ff) == 0)
            counted->Release();
    }
    self->current = reinterpret_cast<Entry**>(reinterpret_cast<char*>(self->current) + 8);
    if (reinterpret_cast<char*>(self->current) >= reinterpret_cast<char*>(self->base) + 0x200)
        BSTObjectArena_RemoveHeadPage_Actor_64(self, abFreeMemory);
    --self->counter;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ClearFront

// @f4 0x1403d9980  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSLeafAnimNode {
// A reference-counted object; the second virtual slot is its release.  src: reasoned name
struct NiRefObject {
    virtual void Destroy();
    virtual void Release();
    int32_t m_uiRefCount;  // +0x08
};

// One 0x100-byte block of entry pointers; the next block follows the entries.
// src: reasoned name
struct EntryBlock {
    NiRefObject* entries[0x20];  // +0x000
    EntryBlock* next;                 // +0x100
};

// A list of entry blocks walked by a cursor.  src: reasoned name
struct EntryList {
    char pad00[8];           // +0x00
    EntryBlock* block;       // +0x08
    char pad10[0x20];        // +0x10
    NiRefObject** cursor;  // +0x30
    uint32_t count;          // +0x38
};

extern "C" void BSTObjectArena_RemoveHeadPage_BSLeafAnimNode(EntryList* self, bool trim);

// Releases the entry under the cursor, then advances and trims the block when
// it is exhausted.  src: reasoned name
void PopEntry(EntryList* self, bool abFreeMemory)
{
    NiRefObject* object = *self->cursor;
    if (object != NULL) {
        long count = _InterlockedDecrement((long*)&object->m_uiRefCount);
        if (count == 0)
            object->Release();
    }

    ++self->cursor;
    if (self->cursor >= (NiRefObject**)((char*)self->block + 0x100))
        BSTObjectArena_RemoveHeadPage_BSLeafAnimNode(self, abFreeMemory);

    --self->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSLeafAnimNode

// @f4 0x1403d99e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTriShape {

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BSTriShape(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_BSTriShape(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_BSTriShape(bool abFreeMemory)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_BSTriShape(this, abFreeMemory);
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTriShape

// @f4 0x1403d9a40  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiPointer_TESObjectREFR {
// BSTObjectArena_ClearFront_NiPointer_TESObjectREFR: drops the front entry of a block-based queue of handle-counted objects. The
// entry's reference is released, the cursor steps to the next slot, and a_flag is passed on when
// the cursor runs off the end of its 32-slot block.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class QueueObjectBase
{
public:
    virtual ~QueueObjectBase();

    unsigned char pad08[0x18];
};

class QueueObject : public QueueObjectBase, public NiRefObject
{
};

struct ObjectQueue
{
    void* unk00;
    QueueObject** block;
    unsigned char pad10[0x20];
    QueueObject** front;
    int count;
};

void BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR(ObjectQueue* a_queue, bool a_flag);

void BSTObjectArena_ClearFront_NiPointer_TESObjectREFR(ObjectQueue* a_queue, bool abFreeMemory)
{
    QueueObject* object = *a_queue->front;
    if (object) {
        NiRefObject* counted = object;
        if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }
    ++a_queue->front;
    if (a_queue->front >= a_queue->block + 32) {
        BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR(a_queue, abFreeMemory);
    }
    --a_queue->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_NiPointer_TESObjectREFR

// @f4 0x1403d9ab0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_TESObjectREFR_64 {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long packedCount;
};

struct QueuedReference
{
    uint8_t referenceState[0x20];
    NiRefObject counted;
};

struct ReferenceQueue
{
    void* blocks;
    QueuedReference** frontBlock;
    uint8_t blockState[0x20];
    QueuedReference** front;
    uint32_t count;

    void BSTObjectArena_ClearFront_TESObjectREFR_64(bool releaseBlock);
};

void BSTObjectArena_RemoveHeadPage_TESObjectREFR_64(ReferenceQueue* queue, bool releaseBlock);

void ReferenceQueue::BSTObjectArena_ClearFront_TESObjectREFR_64(bool abFreeMemory)
{
    QueuedReference* reference = *front;
    if (reference)
    {
        NiRefObject* counted = &reference->counted;
        const long remaining = _InterlockedExchangeAdd(&counted->packedCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            counted->DeleteThis();
    }

    ++front;
    if (front >= frontBlock + 64)
        BSTObjectArena_RemoveHeadPage_TESObjectREFR_64(this, abFreeMemory);
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_TESObjectREFR_64

// @f4 0x1403d9b20  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_CollectedObjectData {
extern void BSTBTreePolicy_ClearNode_CollectedObjectData(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_CollectedObjectData(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_CollectedObjectData(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0xa0);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_CollectedObjectData

// @f4 0x1403d9c50  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectCELL_63_Create {
class MemoryManager;
class TESObjectCELL;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCELL* TESObjectCELL_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCELL* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCELL* ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xf0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectCELL_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_Create

// @f4 0x1403d9ca0  bscore/bstlist.inl:1057
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList {
extern "C" void MemoryManager_UpdateInitState(void* self, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct List {
    void* head;
};

extern "C" bool BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList(List* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* node = ScrapHeap_Allocate(heap, 0x18, 8);
    self->head = node;
    if (node != nullptr) {
        *(void**)node = node;
        void* head = self->head;
        *(void**)((uint8_t*)head + 8) = head;
    }
    return self->head != nullptr;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList

// @f4 0x1403d9d10  bscore/bstlist.inl:1095
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode {
struct ScrapListAllocator;

class TESFileArray;
struct TESObjectREFR
{
    const void* vtable;
    TESFileArray* SourceFiles;
    void* metadata;
    void* context;
    uint64_t identifier;
    long m_uiRefCount;
};

struct SharedObjectPtr
{
    TESObjectREFR* object;

    SharedObjectPtr(const SharedObjectPtr& source)
    {
        object = source.object;
        TESObjectREFR* retained = source.object;
        if (retained)
        {
            _InterlockedIncrement(&retained->m_uiRefCount);
        }
        object = retained;
    }
};

struct ScrapListNode
{
    ScrapListNode* next;
    ScrapListNode* previous;
    SharedObjectPtr value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

inline ScrapHeap* GetThreadScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
}

ScrapListNode* BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode(ScrapListAllocator*, const SharedObjectPtr& aP0)
{
    ScrapListNode* node = static_cast<ScrapListNode*>(
        ScrapHeap_Allocate(GetThreadScrapHeap(), sizeof(ScrapListNode), __alignof(ScrapListNode)));
    if (node)
    {
        new (&node->value) SharedObjectPtr(aP0);
    }
    return node;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode

// @f4 0x1403d9d80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMultiBoundNode_BSPointerHandle {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSMultiBoundNode_BSPointerHandle(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403d9dc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_NiNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_NiNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_NiNode

// @f4 0x1403d9e00  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESForm(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1403d9e40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSMultiBoundNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSMultiBoundNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSMultiBoundNode

// @f4 0x1403d9e80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSWaterCollisionManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSWaterCollisionManager(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSWaterCollisionManager

// @f4 0x1403d9ee0  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_NiTListItem_TESObjectCELL_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTListItem_TESObjectCELL_Deallocate(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_NiTListItem_TESObjectCELL_Deallocate

// @f4 0x1403d9f20  gamebryo/corelibs/nimain/nitpointerlistbase.inl:50
namespace ns_NiTPointerListBase_DeleteItem_TESObjectCELL {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

struct PooledNode {
    void* unk00;
    void* unk08;
    void* next;
};

struct NodeAllocator {
    void Free(PooledNode* node);
};

// src: reasoned name (clears the node's link and returns it to the memory pool)
void NodeAllocator::Free(PooledNode* pkItem)
{
    pkItem->next = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pkItem, 0);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_TESObjectCELL

// @f4 0x1403d9f70  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_CollectedObjectData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct BSTBTreePolicy_DeleteNode_CollectedObjectData_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BSTBTreePolicy_DeleteNode_CollectedObjectData(BSTBTreePolicy_DeleteNode_CollectedObjectData_Struct* self, uint8_t* apNode, uint8_t abFreeMemory)
{
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->unk0c += 0xFFFFFFF6;
        return;
    }
    void* prev = self->unk18;
    *reinterpret_cast<uint32_t*>(apNode + 0xF8) = 0;
    *reinterpret_cast<void**>(apNode + 0xA0) = prev;
    self->unk18 = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_CollectedObjectData

// @f4 0x1403da060  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_bhkNPCollisionObjectBase {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
    uint32_t unk0c;
};

struct Slot
{
    NiRefObject* object;
    uint64_t unk08;
};

struct SlotArray
{
    uint64_t unk00;
    Slot* slots;
};

void BSTArray_DestructItems_bhkNPCollisionObjectBase(SlotArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot* slot = &array->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        NiRefObject* object = slot->object;
        if (object && _InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
            object->DeleteThis();
        ++slot;
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkNPCollisionObjectBase

// @f4 0x1403da0b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_DestructItems {
// MSVC recognizes this name as an intrinsic; declare it explicitly so the
// translation unit builds without pulling in a platform header.
extern "C" long _InterlockedDecrement(volatile long* addend);

// Refcounted target: vtable pointer at +0, refcount at +8.
struct NiRefObject {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    volatile long refCount;   // +8
};

struct Element {
    NiRefObject* target;   // +0
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder {
    Element* data;   // +0
};

// Releases the refcounted target held by each element in a range.
void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_DestructItems(Holder* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* elem = self->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* p = elem->target;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->vfn1();
        }
        ++elem;
    }
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403da120  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403da170  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_DestructItems {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct RefPointerArray
{
    TESObjectREFR** data;
};

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_DestructItems(RefPointerArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    TESObjectREFR** entry = array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        TESObjectREFR* ref = entry[i];
        if (ref)
        {
            BSHandleRefObject* obj = &ref->handleRefObject;
            if ((_InterlockedDecrement((long*)&obj->refCount) & 0x3FF) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403da640  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_NiPointer_NiNode {
// BSTHashMapBase_GetAt_NiPointer_NiNode: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_NiPointer_NiNode(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_NiPointer_NiNode(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_NiPointer_NiNode(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_NiPointer_NiNode(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_NiPointer_NiNode

// @f4 0x1403da6a0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSGeometry {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSGeometry(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSGeometry

// @f4 0x1403da7a0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSMultiBoundNode {
// BSTHashMapBase_GetAt_BSMultiBoundNode: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_TESObjectCELL_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_BSMultiBoundNode(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_BSMultiBoundNode(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_TESObjectCELL_2(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSMultiBoundNode

// @f4 0x1403da800  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL_2 {
// One slot of a hash table keyed by a 32-bit id.
struct IDHashEntry {
    uint32_t key;
    void* value;
    IDHashEntry* next;
};

// The header of that hash table.
struct IDHashTable {
    uint32_t pad;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    IDHashEntry* sentinel;
};

// src: reasoned name: finds the entry for key in the chain its hash selects
IDHashEntry* IDHashTableFind(IDHashTable* table, IDHashEntry* apTable, uint32_t aHashValue, const uint32_t* aKey)
{
    IDHashEntry* result = 0;
    if (apTable) {
        IDHashEntry* entry = &apTable[aHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL_2

// @f4 0x1403da860  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2

// @f4 0x1403da8c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2

// @f4 0x1403da920  bscore/BSTScatterTable.h:301
struct BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* next;
};

struct BSTScatterTableKernel_GetAt_TESObjectCELL_3_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* BSTScatterTableKernel_GetAt_TESObjectCELL_3(BSTScatterTableKernel_GetAt_TESObjectCELL_3_Table* table, BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* result = 0;
    if (entries) {
        BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// @f4 0x1403da980  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESObjectCELL_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESObjectCELL_4(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_4

// @f4 0x1403da9e0  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_uint {
class CollectedObjectData;

struct CollectedObjectEntry
{
	unsigned int Key;
	CollectedObjectData* pValue;
};

struct Node
{
	CollectedObjectEntry entries[10];
	Node* children[11];
	unsigned int count;
};

struct ExtractValueFunctor
{
	CollectedObjectData** pValue;

	void operator()(const CollectedObjectEntry& e) { *pValue = e.pValue; }
};

// src: PC_PDB_2019 0x1403da9e0
class CollectedTree
{
public:
	static bool Search(const Node* apNode, const unsigned int& arKey, ExtractValueFunctor& arFunctor)
	{
		bool bFound = false;
		do
		{
			unsigned int count = apNode->count;
			unsigned int lo = 0;
			unsigned int hi = count;
			if (count != 0)
			{
				unsigned int key = arKey;
				do
				{
					unsigned int mid = (lo + hi) >> 1;
					if (key <= apNode->entries[mid].Key)
						hi = mid;
					else
						lo = mid + 1;
				} while (lo < hi);
				if (hi < count && apNode->entries[hi].Key == key)
				{
					bFound = true;
					arFunctor(apNode->entries[hi]);
					break;
				}
			}
			apNode = apNode->children[hi];
		} while (apNode);
		return bFound;
	}

	bool BSTBTreePolicy_GetAtImpl_uint(const unsigned int& arKey, CollectedObjectData*& arValue) const;

	void* unk00;
	void* unk08;
	Node* root;
};

bool CollectedTree::BSTBTreePolicy_GetAtImpl_uint(const unsigned int& arKey, CollectedObjectData*& arValue) const
{
		ExtractValueFunctor functor = { &arValue };
		bool bFound = false;
		if (root)
			bFound = Search(root, arKey, functor);
		return bFound;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_uint

// @f4 0x1403daab0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiNode {
// BSTScatterTableBase_GetAtImpl_NiPointer_NiNode: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_NiPointer_NiNode(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_NiPointer_NiNode(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_NiPointer_NiNode(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_NiPointer_NiNode(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiNode

// @f4 0x1403dab00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFadeNode {
// BSTScatterTableBase_GetAtImpl_BSFadeNode: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFadeNode(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFadeNode(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFadeNode

// @f4 0x1403dab60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiNode_TESObjectREFR {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_NiNode_TESObjectREFR(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiNode_TESObjectREFR

// @f4 0x1403dac00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403dad20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode {
// BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_TESObjectCELL_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_TESObjectCELL_2(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode

// @f4 0x1403dad90  shared/tesforms/world/BGSCombinedCellGeometryDB.h:170
namespace ns_BGSCombinedCellGeometryDB_Data_GetClone {
class BSGeometry;
// BGSCombinedCellGeometryDB_Data_GetClone: looks a_key up in the map at +0x08 and writes the found value to a_value.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_uint64(HashCode* a_out, void* a_key, int a_unk);

struct PointerMap
{
    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(void* a_entries, unsigned int a_hash, void** a_key, void** a_value);

    unsigned char pad00[0x20];
    void* entries;
};

struct Data
{
    bool BGSCombinedCellGeometryDB_Data_GetClone(void* a_key, void** a_value);

    void* unk00;
    PointerMap map;
};

bool Data::BGSCombinedCellGeometryDB_Data_GetClone(void* apGeom, void** arspOutClone)
{
    PointerMap* table = &map;
    HashCode hash;
    BSCRC32_GenerateCRC_uint64(&hash, apGeom, 0);
    return table->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(table->entries, hash.value, &apGeom, arspOutClone);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetClone

// @f4 0x1403daee0  bsmain/BSXFlags.h:140
namespace ns_BSXFlags_GetFlags {

struct NiObjectNET;
BSXFlags* BSXFlags_Find(NiObjectNET* object);

// Reasoned: the object's data flags under the mask, 0 without data.
struct NiObjectNET
{
    uint32_t BSXFlags_GetFlags(uint32_t mask);
};

uint32_t NiObjectNET::BSXFlags_GetFlags(uint32_t aiFlags)
{
    BSXFlags* data = BSXFlags_Find(this);
    if (data)
        return data->m_iValue & aiFlags;
    return 0;
}
}   // namespace ns_BSXFlags_GetFlags

// @f4 0x1403daf20  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCELL factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCELLFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3f);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormID

// @f4 0x1403daf30  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormName {
class TESObjectCELLFactory
{
public:
    virtual ~TESObjectCELLFactory();
    virtual const char* ConcreteFormFactory_TESObjectCELL_63_GetFormName() const;

private:
    const char* formName;
};

const char* TESObjectCELLFactory::ConcreteFormFactory_TESObjectCELL_63_GetFormName() const
{
    return formName;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormName

// @f4 0x1403daf40  shared/tesforms/world/TESObjectCELL.h:723
namespace ns_TESObjectCELL_GetFullySeen {
// Flags of the object: the low bit marks the state this accessor reports.
struct FlagBits
{
    uint8_t unkbit0 : 1;            // bit 0
    uint8_t unkRest : 7;            // bits 1-7
};

// Stand-in for the object whose flag byte at 0x40 is tested.
struct TESObjectCELL
{
    uint8_t unk00[0x40];
    FlagBits unk40;       // 0x40
    uint8_t GetFullySeen() const;
};

// Reports whether the low flag bit is set.
uint8_t TESObjectCELL::GetFullySeen() const
{
    return unk40.unkbit0;
}
}   // namespace ns_TESObjectCELL_GetFullySeen

// @f4 0x1403daf50  gamebryo/corelibs/nimain/nitlistbase.inl:48
namespace ns_NiTListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetHeadPos {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiTListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetHeadPos(Owner* p) { return p->value; }
}   // namespace ns_NiTListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetHeadPos

// @f4 0x1403daf60  shared/formcomponents/TESForm.h:531
namespace ns_TESForm_GetInPlaceableWater {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetInPlaceableWater() const;
};
unsigned char TESForm::GetInPlaceableWater() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 6);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetInPlaceableWater

// @f4 0x1403daf70  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_LOADED_CELL_DATA {
int64_t BSTArray_GetIndex_LOADED_CELL_DATA(uintptr_t rcx, uintptr_t aWhere)
{
    int64_t a = *reinterpret_cast<int64_t*>(aWhere);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_GetIndex_LOADED_CELL_DATA

// @f4 0x1403daf80  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_TESObjectCELL {
typedef uint8_t Entry[16];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count10ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[1];
}
}   // namespace ns_BSTArray_GetIndex_TESObjectCELL

// @f4 0x1403daf90  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_BSPointerHandle {
typedef uint8_t Entry[4];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count4ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[0];
}
}   // namespace ns_BSTArray_GetIndex_BSPointerHandle

// @f4 0x1403dafa0  bscore/BSTArray.inl:865
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_GetIndex {
int64_t BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t aWhere)
{
    int64_t a = *reinterpret_cast<int64_t*>(aWhere);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_GetIndex

// @f4 0x1403dafb0  bscore/bstscrapset.h:56
namespace ns_BSTScrapSet_GetIsElement {
void BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle();

void BSTScrapSet_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle();
    return;
}
}   // namespace ns_BSTScrapSet_GetIsElement

// @f4 0x1403dafc0  gamebryo/corelibs/nimain/NiCamera.inl:106
namespace ns_NiCamera_GetLODAdjust {
float NiCamera_GetLODAdjust(const NiCamera* self)
{
    return self->m_fLODAdjust;
}
}   // namespace ns_NiCamera_GetLODAdjust

// @f4 0x1403dafd0  shared/water/TESWater.h:545
struct TESWaterSystem {
    char m_pad_0x0[0x110];
    TESObjectCELL* pLastWaterCell;
    TESObjectCELL* GetLastWaterCell();
};

TESObjectCELL* TESWaterSystem::GetLastWaterCell() { return pLastWaterCell; }

// @f4 0x1403dafe0  shared/tesforms/world/TESObjectCELL.h:1527
namespace ns_TESObjectCELL_GetLoadedData {
struct TESObjectCELL {
    char m_pad_0x0[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    LOADED_CELL_DATA* GetLoadedData();
};

LOADED_CELL_DATA* TESObjectCELL::GetLoadedData() { return pLoadedData; }
}   // namespace ns_TESObjectCELL_GetLoadedData

// @f4 0x1403daff0  shared/pathfinding/navmesh/NavMeshArray.h:255
namespace ns_NavMeshArray_GetNavMeshByID {
typedef uint64_t code_t(...);

extern uint64_t NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(uint64_t);
void BSReadWriteLock_UnlockRead(uint64_t);

int64_t * NavMeshArray_GetNavMeshByID(int64_t *a1,int64_t *a2,unsigned int auiNavMeshID)
{
  int64_t *pl2;
  uint32_t u4;

  BSReadWriteLock_LockForRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
  u4 = 0;
  if (*(uint32_t *)(a1 + 2) != 0) {
    int64_t l1;
    pl2 = (int64_t *)*a1;
    do {
      if (*(int *)(*pl2 + 0x14) == auiNavMeshID) {
        l1 = ((int64_t *)*a1)[u4];
        *a2 = l1;
        if (l1 != 0) {
          _InterlockedIncrement((long *)(l1 + 0x30));
        }
        {
          BSReadWriteLock_UnlockRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
    return a2;
        }
      }
      ++u4;
      pl2 = pl2 + 1;
    } while (u4 < *(uint32_t *)(a1 + 2));
  }
  *a2 = 0;
BSReadWriteLock_UnlockRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
  return a2;
}
}   // namespace ns_NavMeshArray_GetNavMeshByID

// @f4 0x1403db070  shared/pathfinding/navmesh/NavMeshArray.h:236
namespace ns_NavMeshArray_GetNavMeshByIndex {

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw() { lock->UnlockRead(); }

    BSReadWriteLock* lock;
};

class NavMesh
{
public:
    char pad00[0x30];
    volatile long refCount;     // 0x30
};

struct NavMeshPtr
{
    NavMeshPtr() throw() : pPtr(0) {}
    explicit NavMeshPtr(NavMesh* p) throw() : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }
    NavMesh* pPtr;
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray
{
public:
    NavMesh** data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    // src: PC_PDB_2019 0x1403db070
    NavMeshPtr GetNavMeshByIndex(uint32_t aiNavMeshIndex);
};

NavMeshPtr NavMeshArray::GetNavMeshByIndex(uint32_t aiNavMeshIndex)
{
    BSAutoReadLock guard(&NavMeshArray_ArrayAccessLock);
    if (aiNavMeshIndex >= size)
        return NavMeshPtr();
    return NavMeshPtr(data[aiNavMeshIndex]);
}
}   // namespace ns_NavMeshArray_GetNavMeshByIndex

// @f4 0x1403db0f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR {
// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct NiNodeTESObjectREFREntry {
    void* key;
    void* value;
    NiNodeTESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys NiNode* and values TESObjectREFR*: the counts of a hash table.
struct NiNodeTESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiNodeTESObjectREFREntry* BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(NiNodeTESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiNodeTESObjectREFREntry* NiNodeTESObjectREFREntryKernel::BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(NiNodeTESObjectREFREntry* apTable)
{
    NiNodeTESObjectREFREntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR

// @f4 0x1403db150  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntry {
    void* key;
    void* value;
    BhkPhysicsSystemBhkPhysicsSystemEntry* next;
};

// BSTScatterTableKernel for keys bhkPhysicsSystem* and values bhkPhysicsSystem*: the counts of a hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemBhkPhysicsSystemEntry* BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BhkPhysicsSystemBhkPhysicsSystemEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkPhysicsSystemBhkPhysicsSystemEntry* BhkPhysicsSystemBhkPhysicsSystemEntryKernel::BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BhkPhysicsSystemBhkPhysicsSystemEntry* apTable)
{
    BhkPhysicsSystemBhkPhysicsSystemEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403db1b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager

// @f4 0x1403db200  gamebryo/corelibs/nimain/nitpointerlistbase.inl:70
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext {
// A chain of fixed nodes whose head pointer lives inside another object, so this function is
// handed the address of that pointer rather than the pointer itself. Only the first link slot is
// followed and only the address of the payload is handed back, so nothing here claims what the
// other slot holds or what the payload is; the first argument is never consulted either.
struct Node
{
    Node* links[2];
    unsigned long long payload;
};

void* NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext(void* context, Node** kPos)
{
    void* result = &(*kPos)->payload;
    Node* next = (*kPos)->links[0];
    *kPos = next;
    return result;
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext

// @f4 0x1403db210  shared/tesforms/world/BGSEncounterZone.h:141
extern void* BGSEncounterZone_pNoZone;

void* BGSEncounterZone_GetNoZone()
{
    return BGSEncounterZone_pNoZone;
}

// @f4 0x1403db220  shared/tesforms/world/TESWorldSpace.h:643
namespace ns_TESWorldSpace_GetNorthRotation {
float TESWorldSpace_GetNorthRotation(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x2b8);
}
}   // namespace ns_TESWorldSpace_GetNorthRotation

// @f4 0x1403db230  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_NiNode_BSTScatterTableScrapAllocator {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_NiNode_BSTScatterTableScrapAllocator(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_NiNode_BSTScatterTableScrapAllocator

// @f4 0x1403db250  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy {
// BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1403db270  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_NiNode {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSPointerHandle_NiNode(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_NiNode

// @f4 0x1403db290  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_TESForm {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSPointerHandle_TESForm(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_TESForm

// @f4 0x1403db2b0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSMultiBoundNode {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSMultiBoundNode(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSMultiBoundNode

// @f4 0x1403db2d0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager {
// BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager

// @f4 0x1403db2f0  shared/tesforms/world/BGSCombinedCellGeometryDB.h:174
namespace ns_BGSCombinedCellGeometryDB_Data_GetPhysicsNode {
struct NiNode
{
    virtual void unk00();
    virtual void release();

    long m_uiRefCount;
};

struct Data
{
    char unk00[0x60];
    NiNode* PhysicsNode;
    void GetPhysicsNode(NiNode** slot);
};

void Data::GetPhysicsNode(NiNode** arOutNode)
{
    NiNode* previous = *arOutNode;
    NiNode* incoming = PhysicsNode;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->m_uiRefCount);

        *arOutNode = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
            previous->release();
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetPhysicsNode

// @f4 0x1403db320  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_AutoWater {
// Returns the first pointer-sized field of the object. Name unknown.
struct BSTSmartPointer_GetPtr_AutoWater_Holder
{
    void* pFirst;  // 00
};

void* BSTSmartPointer_GetPtr_AutoWater(const BSTSmartPointer_GetPtr_AutoWater_Holder* apHolder)
{
    return apHolder->pFirst;
}
}   // namespace ns_BSTSmartPointer_GetPtr_AutoWater

// @f4 0x1403db330  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_BSPrecomputedVisibility {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_GetPtr_BSPrecomputedVisibility(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_GetPtr_BSPrecomputedVisibility

// @f4 0x1403db340  shared/tesforms/world/BGSCombinedCellGeometryDB.h:179
namespace ns_BGSCombinedCellGeometryDB_Data_GetRootNode {
struct Data;
struct Local8;

struct Member38_Object
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Data
{
	char pad00[0x38];
	Member38_Object k38;
    void GetRootNode(unsigned int auiArg1, unsigned __int64 auiArg2);
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC_2(void*, unsigned int, unsigned int);
void BSTScatterTableKernel_GetAt_NiPointer_NiNode(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void Data::GetRootNode(unsigned int aKey, unsigned __int64 arOutNode)
{
	Member38_Object* t = &k38;
	Local8 kLocal8;
	BSCRC32_GenerateCRC_2(&kLocal8, aKey, 0);
	BSTScatterTableKernel_GetAt_NiPointer_NiNode(t, t->u20, kLocal8.u0, &aKey, arOutNode);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetRootNode

// @f4 0x1403db430  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiNode_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_NiNode_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiNode_Hash

// @f4 0x1403db450  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash

// @f4 0x1403db470  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BGSWaterCollisionManager {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_BGSWaterCollisionManager(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BGSWaterCollisionManager

// @f4 0x1403db5d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1403db720  gamebryo/corelibs/nimain/NiMatrix3.inl:491
namespace ns_NiMatrix3_MakeXRotation {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR0;
extern "C" const __m128 DirectX_g_XMNegateY;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationX_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX_ M;
    M.r[0] = DirectX_g_XMIdentityR0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}


class NiMatrix3 {
public:
    void MakeXRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1403db720
void NiMatrix3::MakeXRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationX_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace ns_NiMatrix3_MakeXRotation

// @f4 0x1403db790  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LOADED_CELL_DATA {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LOADED_CELL_DATA_AnimatedRefObjectArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace ns_BSTArray_MoveItems_LOADED_CELL_DATA

// @f4 0x1403db7c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESObjectCELL {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_TESObjectCELL(char* apThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_TESObjectCELL

// @f4 0x1403db7f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_MoveItems {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESObjectREFRArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_MoveItems

// @f4 0x1403db820  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_CollectedObjectData {
void BSTBTreePolicy_MoveToNode_CollectedObjectData(int64_t apDestNode,uint32_t auiDestIndex,int64_t apSourceNode,uint64_t auiSourceIndex,uint32_t auiCount)

{

  if (auiCount != 0) {

    memcpy_s((void*)((uint64_t)auiDestIndex * 0x10 + apDestNode), (size_t)((uint64_t)auiCount << 4), (const void*)((auiSourceIndex & 0xffffffff) * 0x10 + apSourceNode), (size_t)((uint64_t)auiCount << 4));

    memcpy_s((void*)(apDestNode + ((uint64_t)auiDestIndex + 0x15) * 8), (size_t)((uint64_t)auiCount * 8), (const void*)((auiSourceIndex & 0xffffffff) * 8 + 0xa8 + apSourceNode), (size_t)((uint64_t)auiCount * 8));

  }

  return;

}
}   // namespace ns_BSTBTreePolicy_MoveToNode_CollectedObjectData

// @f4 0x1403db8c0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:43
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem

// @f4 0x1403db900  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_CollectedObjectData {
struct FreeNode;

void* BSTObjectArenaScrapAlloc_Allocate(void* allocator, uint32_t size);

struct FreeNode
{
    uint8_t unk00[0xA0];
    FreeNode* next;
    uint8_t unk00A8[0x50];
    uint32_t unk0F8;
};

struct NodePool
{
    uint8_t unk00[0x0C];
    uint32_t allocatedCount;
    uint8_t unk10[0x08];
    FreeNode* freeList;
};

FreeNode* BSTBTreePolicy_NewNode_CollectedObjectData(NodePool* pool)
{
    FreeNode* node = pool->freeList;

    if (node != 0)
    {
        pool->freeList = node->next;
    }
    else
    {
        node = (FreeNode*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
        pool->allocatedCount += 10;
    }

    node->next = 0;
    node->unk0F8 = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_CollectedObjectData

// @f4 0x1403db950  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403db960  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR

// @f4 0x1403db970  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator()
{
}

// @f4 0x1403db980  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode

// @f4 0x1403db990  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm

// @f4 0x1403db9a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode

// @f4 0x1403db9b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager {
void BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager

// @f4 0x1403db9c0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd {
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403db9d0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x3000); }
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403db9e0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0xc00); }
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd

// @f4 0x1403db9f0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd {
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403dba00  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSLeafAnimNode {
void* BSTObjectArena_PageEnd_BSLeafAnimNode(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEnd_BSLeafAnimNode

// @f4 0x1403dba10  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1403dba20  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_NiPointer_TESObjectREFR(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1403dba30  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_TESObjectREFR_64(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x1403dba40  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT {
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT

// @f4 0x1403dba50  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_hknpBodyCinfo {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_hknpBodyCinfo(Obj* apPage) { return (Obj*)(apPage + 0xc00); }
}   // namespace ns_BSTObjectArena_PageEndT_hknpBodyCinfo

// @f4 0x1403dba60  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT {
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT

// @f4 0x1403dba70  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSLeafAnimNode {
void* BSTObjectArena_PageEndT_BSLeafAnimNode(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSLeafAnimNode

// @f4 0x1403dba80  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1403dba90  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1403dbaa0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_NiPointer_TESObjectREFR {
void* BSTObjectArena_PageEndT_NiPointer_TESObjectREFR(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_NiPointer_TESObjectREFR

// @f4 0x1403dbab0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_TESObjectREFR_64(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x1403dbac0  shared/tesforms/world/TESObjectCELL.cpp:9955
extern "C" {
    void TESObjectCELL_UpdateAllDecals(void* param);
}

int32_t DecalApplier_ProcessEvent(void* self, void** arEvt)
{
    void* ptr = *arEvt;

    if (ptr != nullptr)
    {
        TESObjectCELL_UpdateAllDecals(ptr);
        return 0;
    }

    return 0;
}

// @f4 0x1403dbb40  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle(BTree* tree, const uint32_t* arKey)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*arKey <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *arKey)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle

// @f4 0x1403dc250  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiNode_TESObjectREFR {
// BSTScatterTableBase_Rehash_NiNode_TESObjectREFR: grows a hash map. Doubles its capacity (8 when empty), allocates and clears a
// new entry block, re-inserts every occupied entry of the old block by its key's hash, and
// frees the old block.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_uint64(HashCode* a_out, void* a_key, int a_unk);

struct ScrapAllocator;

void* ScrapHeap_Allocate(ScrapAllocator* a_allocator, unsigned __int64 a_size, unsigned int a_alignment);
void ScrapHeap_Deallocate(ScrapAllocator* a_allocator, void* a_block);

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

struct ScrapMap
{
    void BSTScatterTableBase_Rehash_NiNode_TESObjectREFR();
    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(MapEntry* a_entries, unsigned int a_hash, MapEntry* a_entry);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    ScrapAllocator* allocator;
    MapEntry* entries;
};

void ScrapMap::BSTScatterTableBase_Rehash_NiNode_TESObjectREFR()
{
    unsigned int oldCapacity = capacity;
    MapEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    MapEntry* newEntries = static_cast<MapEntry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(MapEntry), 0x10));
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;
    if (newEntries) {
        MapEntry* entry = newEntries;
        for (unsigned int i = newCapacity; i != 0; --i) {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries) {
        MapEntry* entry = oldEntries;
        unsigned int remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                HashCode hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(entries, hash.value, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiNode_TESObjectREFR

// @f4 0x1403dc320  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403dc3f0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSWaterCollisionManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSWaterCollisionManager(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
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
                BSTScatterTableKernel_SetAt_TESObjectCELL_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSWaterCollisionManager
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403dc5c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Remove {
void BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Remove

// @f4 0x1403dc620  bscore/BSTArray.inl:1040
void BSTArray_Remove_TESObjectCELL(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}

// @f4 0x1403dc690  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove {
struct NiRefObject {
    virtual void Vfunc0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Counted {
    char pad[0x20];
    NiRefObject ref;
};

static void Release(NiRefObject* r)
{
    if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0) {
        r->DeleteThis();
    }
}

struct PtrArray {
    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);

    Counted** data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;
};

void PtrArray::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        Counted** p = data;
        if (p) {
        if (size) {
            uint64_t n = size;
            do {
                if (*p) { Release(&(*p)->ref); }
                ++p;
            } while (--n);
        }
            size = 0;
        }
    } else {
        Counted** q = data + aiIndex;
        if (aiHowMany) {
            uint64_t n = aiHowMany;
            do {
                if (*q) { Release(&(*q)->ref); }
                ++q;
            } while (--n);
        }
        ((BSTArrayBase*)&size)->MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, 8);
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove

// @f4 0x1403dc790  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSWaterCollisionManager {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSWaterCollisionManager(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSWaterCollisionManager

// @f4 0x1403dc7b0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_RemoveAll_TESObjectCELL {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct List {
    void* head;
    void* unk08;
    uint32_t count;
};

struct Node {
    Node* next;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTPointerListBase_RemoveAll_TESObjectCELL(List* self)
{
    Node* node = static_cast<Node*>(self->head);
    if (node != nullptr) {
        do {
            Node* cur = node;
            node = node->next;
            cur->unk10 = 0;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk08 = nullptr;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_TESObjectCELL

// @f4 0x1403dc830  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_LOADED_CELL_DATA {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt_LOADED_CELL_DATA(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt_LOADED_CELL_DATA(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_LOADED_CELL_DATA

// @f4 0x1403dc8d0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESObjectCELL {
void BSTArrayBase_MoveItems(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t);

uint8_t * BSTArray_RemoveAt_TESObjectCELL(uint8_t *self,uint8_t *a1,int64_t *aWhere)
{
    uint8_t *v1;
    uint32_t v2;
    struct { uint64_t v; } w_v3;

    v1 = *(uint8_t **)(self + 8);
    w_v3.v = (*aWhere - (int64_t)v1) >> 4;
    v2 = (uint32_t)w_v3.v;
    if (*(int *)(self + 0x18) == 1) {
        if (v1 != (uint8_t *)0x0) {
            *(uint32_t *)(self + 0x18) = 0;
        }
    }
    else {
        BSTArrayBase_MoveItems((uint8_t *)(self + 0x18),v1,v2,v2 + 1, (*(int *)(self + 0x18) - v2) - 1,0x10);
        *(int *)(self + 0x18) = *(int *)(self + 0x18) + -1;
    }
    if (*(int *)(self + 0x18) == 0) {
        *(int64_t *)a1 = 0;
    }
    else {
        *(uint64_t *)a1 = (w_v3.v & 0xffffffff) * 0x10 + *(int64_t *)(self + 8);
    }
    return a1;
}
}   // namespace ns_BSTArray_RemoveAt_TESObjectCELL

// @f4 0x1403dc970  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESObjectREFR {

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};


// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1403dc970
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >);
}   // namespace ns_BSTArray_RemoveAt_TESObjectREFR

// @f4 0x1403dca10  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt {


// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1403dca10
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<TESObjectREFR> > BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<TESObjectREFR> >);
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1403dca90  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_BGSWaterCollisionManager {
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
void BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_BGSWaterCollisionManager(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(table, table->unk20, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BGSWaterCollisionManager

// @f4 0x1403dcae0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator

// @f4 0x1403dcb70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void LOADED_CELL_DATA_AnimatedRefObjectArray::BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint

// @f4 0x1403dcbd0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_RunAnimationsParams {
class ScrapHeap;
namespace {
struct AttachedRefData {
    unsigned char storage[16];
};
}

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<AttachedRefData, BSScrapArrayAllocator> AttachedRefDataArray;
typedef BSTArrayIterator<AttachedRefData> AttachedRefDataIterator;

template<>
// src: PC_PDB_2019 0x1403dcbd0
AttachedRefDataIterator AttachedRefDataArray::RemoveFast(AttachedRefDataIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(AttachedRefData));
    --size;
    return AttachedRefDataIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_RunAnimationsParams

// @f4 0x1403dcc60  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TESObjectCELL_RunAnimations {
void BSTArray_RemoveFast_TESObjectCELL(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    base->MoveItems(*reinterpret_cast<void**>(raw + 8), aiIndex, base->size - moveCount, moveCount, 0x10);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectCELL_RunAnimations

// @f4 0x1403dccc0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTArrayIterator {
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ReferenceHandle, BSTArrayHeapAllocator> ReferenceHandleArray;
typedef BSTArrayIterator<ReferenceHandle> ReferenceHandleIterator;

template<>
// src: PC_PDB_2019 0x1403dccc0
ReferenceHandleIterator ReferenceHandleArray::RemoveFast(ReferenceHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ReferenceHandle));
    --size;
    return ReferenceHandleIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTArrayIterator

// @f4 0x1403dcd50  bscore/BSTArray.inl:1121
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1403dcdc0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    NiRefObject handle;
};

struct ObjectReferencePtr
{
    ObjectReference* reference;

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceArrayStorage
{
    ObjectReferencePtr* entries;
    uint32_t capacity;
};

struct ReferenceArray
{
    ReferenceArrayStorage storage;
    uint32_t size;

    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t first, uint32_t count);
};

void BSTArrayBase_MoveItems(uint32_t* size, ObjectReferencePtr* entries, uint32_t first,
                   uint32_t last, uint32_t shift, uint32_t stride);

void ReferenceArray::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    const uint32_t trailing = size - aiIndex - aiHowMany;
    const uint32_t shift = trailing < aiHowMany ? trailing : aiHowMany;
    ObjectReferencePtr* entry = storage.entries + aiIndex;
    if (aiHowMany)
    {
        size_t remaining = aiHowMany;
        do
        {
            entry->Release();
            ++entry;
        } while (--remaining);
    }
    BSTArrayBase_MoveItems(&size, storage.entries, aiIndex, size - shift,
                  shift, sizeof(ObjectReferencePtr));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1403dce90  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_64 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_64(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_64

// @f4 0x1403dcf10  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CollectedObjectData {
// src: PDB 1.10.155
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage

void BSTObjectArenaScrapAlloc_Deallocate(void* a_arena, void* a_page); // src: PDB 1.10.155 (BSTObjectArenaScrapAlloc::Deallocate)

struct BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page
{
	char cBuffer[0x3000]; // 00
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pNext; // 3000
};

struct BSTObjectArena_RemoveHeadPage_CollectedObjectData_Arena
{
	void* allocator; // 00
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pHead; // 08
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page** ppTail; // 10
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pCurr; // 18
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pAvail; // 20
	char* pCurrAddPos; // 28
	char* pCurrHeadPos; // 30
};

void BSTObjectArena_RemoveHeadPage_CollectedObjectData(BSTObjectArena_RemoveHeadPage_CollectedObjectData_Arena* a_this, bool abFreeMemory)
{
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page** p_pHead = &a_this->pHead;
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pHead = a_this->pHead;
	char* cBuffer = pHead->pNext->cBuffer;

	if (pHead == a_this->pCurr)
	{
		a_this->ppTail = p_pHead;
		a_this->pCurrAddPos = 0;
		a_this->pCurrHeadPos = 0;
		a_this->pCurr = 0;
	}
	else
	{
		a_this->pCurrHeadPos = cBuffer;
	}

	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(a_this, pHead);
		*p_pHead = (BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page*)cBuffer;
	}
	else
	{
		pHead->pNext = a_this->pAvail;
		BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* v6 = *p_pHead;
		*p_pHead = (BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page*)cBuffer;
		a_this->pAvail = v6;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CollectedObjectData

// @f4 0x1403dcf90  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_hknpBodyCinfo {
struct Page {
    char data[0xc00];
    Page* next;
};

struct Pool {
    void* alloc;
    Page* cur;
    Page** tail;
    Page* last;
    Page* freeList;
    void* p28;
    Page* p30;

    void BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(bool release);
};

void ScrapHeap_Deallocate(void* alloc, void* page) throw();

void Pool::BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(bool abFreeMemory)
{
    Page* page = cur;
    Page* next = page->next;
    if (page == last) {
        tail = &cur;
        p28 = 0;
        p30 = 0;
        last = 0;
    } else {
        p30 = next;
    }
    if (abFreeMemory) {
        ScrapHeap_Deallocate(alloc, page);
        cur = next;
    } else {
        page->next = freeList;
        Page* old = cur;
        cur = next;
        freeList = old;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_hknpBodyCinfo

// @f4 0x1403dd010  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Actor_64 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_Actor_64(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Actor_64

// @f4 0x1403dd090  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSLeafAnimNode {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSLeafAnimNode(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSLeafAnimNode

// @f4 0x1403dd110  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTriShape {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSTriShape(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTriShape

// @f4 0x1403dd190  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR {
struct QueueBlock
{
    uint8_t payload[0x100];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR(BlockQueue* queue, bool abFreeMemory)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR

// @f4 0x1403dd210  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectREFR_64 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_TESObjectREFR_64(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectREFR_64

// @f4 0x1403dd290  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSWaterCollisionManager {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSWaterCollisionManager

// @f4 0x1403dd2e0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1403dd370  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve

// @f4 0x1403dd400  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x3000];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x3000)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x3008);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0xc0;
    return result;
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve

// @f4 0x1403dd490  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve {
void* ScrapHeap_Allocate(void* heap, size_t size, size_t align);

struct Pool {
    void* heap;
    uint64_t unk08;
    uint8_t** tail;
    uint8_t* curBlock;
    uint8_t* freeList;
    uint8_t* cursor;
    uint8_t* first;
    int32_t count;

    uint8_t* Next();
};

uint8_t* Pool::Next()
{
    if (!curBlock || cursor == curBlock + 0xc00) {
        uint8_t* block = freeList;
        if (block) {
            freeList = *(uint8_t**)(block + 0xc00);
        } else {
            block = (uint8_t*)ScrapHeap_Allocate(heap, 0xc08, 0x10);
        }
        if (block) {
            uint8_t** link = (uint8_t**)(block + 0xc00);
            *link = 0;
            *tail = block;
            tail = link;
        }
        curBlock = block;
        cursor = block;
        if (!first) {
            first = block;
        }
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 0x60;
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve

// @f4 0x1403dd520  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve

// @f4 0x1403dd5b0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSLeafAnimNode {
struct Entry
{
    uintptr_t value;
};

struct EntryBlock
{
    Entry entries[32];
    EntryBlock* next;
};

struct EntryPool
{
    void* vtable;
    EntryBlock* firstBlock;
    EntryBlock** appendLink;
    EntryBlock* currentBlock;
    EntryBlock* freeBlocks;
    Entry* nextEntry;
    EntryBlock* firstActiveBlock;
    uint32_t entryCount;
};

EntryBlock* BSTObjectArenaScrapAlloc_Allocate(EntryPool* pool, size_t size);

Entry* BSTObjectArena_Reserve_BSLeafAnimNode(EntryPool* pool)
{
    if (!pool->currentBlock || pool->nextEntry == pool->currentBlock->entries + 32)
    {
        EntryBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(EntryBlock));

        if (block)
        {
            block->next = 0;
            *pool->appendLink = block;
            pool->appendLink = &block->next;
        }

        pool->currentBlock = block;
        pool->nextEntry = block ? block->entries : 0;
        if (!pool->firstActiveBlock)
            pool->firstActiveBlock = block;
    }

    ++pool->entryCount;
    return pool->nextEntry++;
}
}   // namespace ns_BSTObjectArena_Reserve_BSLeafAnimNode

// @f4 0x1403dd640  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve {
struct Chunk
{
    void* items[32];            // 0x00
    Chunk* next;      // 0x100
};

void* BSTObjectArenaScrapAlloc_Allocate(void* self, size_t size);

class ChunkList
{
public:
    void** BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve();

    char pad00[0x10];
    Chunk** tail;     // 0x10
    Chunk* current;   // 0x18
    Chunk* freeList;  // 0x20
    void** cursor;              // 0x28
    Chunk* first;     // 0x30
    uint32_t count;             // 0x38
};

void** ChunkList::BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve()
{
    if (!current || cursor == (void**)&current->next)
    {
        Chunk* chunk = freeList;
        if (chunk)
            freeList = chunk->next;
        else
            chunk = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk));
        if (chunk)
        {
            chunk->next = 0;
            *tail = chunk;
            tail = &chunk->next;
        }
        current = chunk;
        cursor = (void**)chunk;
        if (!first)
            first = chunk;
    }
    void** slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1403dd6d0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_NiPointer_TESObjectREFR {
// A block of a block queue: 32 slots, then the link to the next block.
struct QueueBlock {
    void* slots[32];
    QueueBlock* next;
};

// A queue stored in a chain of fixed-size blocks, with used blocks kept for reuse.
struct BlockQueue {
    void* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);
    void** BSTObjectArena_Reserve_NiPointer_TESObjectREFR();

    void* unk00;
    void* unk08;
    QueueBlock** tailLink;
    QueueBlock* currentBlock;
    QueueBlock* spareBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

// Reserves the next slot at the back of the queue and returns it. When the current block is full (or there is
// none yet) a spare block is reused or a new one allocated and linked to the end of the chain.
void** BlockQueue::BSTObjectArena_Reserve_NiPointer_TESObjectREFR()
{
    if (!currentBlock || writeCursor == currentBlock->slots + 32) {
        QueueBlock* block = spareBlocks;
        if (block) {
            spareBlocks = block->next;
        } else {
            block = static_cast<QueueBlock*>(BSTObjectArenaScrapAlloc_Allocate(sizeof(QueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        currentBlock = block;
        writeCursor = block->slots;
        if (!readCursor) {
            readCursor = block->slots;
        }
    }
    void** slot = writeCursor;
    ++count;
    writeCursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_NiPointer_TESObjectREFR

// @f4 0x1403dd760  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_TESObjectREFR_64 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_TESObjectREFR_64(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_TESObjectREFR_64

// @f4 0x1403dd840  bscore/BSTArray.inl:451
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1403dd880  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_TESObjectCELL {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_TESObjectCELL(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_TESObjectCELL(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_TESObjectCELL

// @f4 0x1403dd8c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1403dd940  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2

// @f4 0x1403dda90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem

// @f4 0x1403ddbe0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_2 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_2

// @f4 0x1403ddd80  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint_TESObjectCELL {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0xa0];
    void* ma0;
};

struct Object3
{
    uint8_t pad0[0xa0];
    void* ma0;
    uint8_t pada8[0x50];
    int mf8;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x90];
    void* ma0;
    void* ma8;
    uint8_t padb0[0x48];
    int mf8;
};

struct StackObj50
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

struct StackObj40
{
    void* m0;
    int m8;
};

unsigned char BSTBTreePolicy_InsertEntry_TESObjectCELL(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_uint_TESObjectCELL(Object* arKey, void* arValue, void* apArg1)
{
    int tmp4;
    StackObj40 tmp2;
    StackObj50 tmp3;
    char tmp;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x100);
            arKey->mc += 0xa;
            value4 = (Object3*)result;
        }
        value4->mf8 = 0;
        arKey->m10 = value4;
        value4->ma0 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m0 = 0;
    tmp3.m8 = 0;
    tmp3.m10 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_TESObjectCELL(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x100);
            arKey->mc += 0xa;
            value9 = (Object4*)result3;
        }
        value9->mf8 = 1;
        value9->ma0 = value5;
        value9->m0 = tmp3.m0;
        value9->m8 = tmp3.m8;
        value9->ma8 = tmp3.m10;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint_TESObjectCELL

// @f4 0x1403dded0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_ExtraDataList(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_TESObjectCELL_2(Object* arKey, void* arValue, void* apArg1)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m0 = 0;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_ExtraDataList(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL_2

// @f4 0x1403de000  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2

// @f4 0x1403de090  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bhkPhysicsSystem {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bhkPhysicsSystem(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bhkPhysicsSystem

// @f4 0x1403de120  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSWaterCollisionManager(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSWaterCollisionManager(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_2

// @f4 0x1403de370  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};


// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x1403de370
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetSize

// @f4 0x1403de6c0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_CollectedObjectData {
// src: reasoned (16-byte entry)
struct CollectedObjectEntry
{
    uint64_t q[2];
};

// src: reasoned (two parallel fixed arrays)
struct Lists
{
    void BSTBTreePolicy_ShiftRight_CollectedObjectData(uint32_t index, uint32_t end);

    CollectedObjectEntry entries[10];   // 0x00
    uint64_t        unkA0;
    void*           values[10];    // 0xA8
};

// Opens a gap at the index: moves the entries and values in [index, end) up by one.
void Lists::BSTBTreePolicy_ShiftRight_CollectedObjectData(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count)
    {
        memmove_s(entries + auiStart + 1, count * sizeof(CollectedObjectEntry), entries + auiStart, count * sizeof(CollectedObjectEntry));
        memmove_s(values + auiStart + 1, count * sizeof(void*), values + auiStart, count * sizeof(void*));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_CollectedObjectData

// @f4 0x1403de9e0  bsshader/BSShaderManager.h:277

// A callback that fills one slot from the packed index and a flag.
// src: reasoned name
typedef float (*SlotCallback)(int32_t index, bool flag);

// The callback the slots are filled from.  src: reasoned name
extern "C" SlotCallback BSShaderManager_pTimerFunction;

// The five computed slot values.  src: reasoned name
extern "C" float BSShaderManager_St_fTimerValues_0[5];

// The timing state updated after the slots.  src: reasoned names
extern "C" float BSShaderManager_St_fTimerValues_4;
extern "C" float BSShaderManager_St_fTimerValues_1;
extern "C" float BSShaderManager_St_fTimerValues_5;
extern "C" int32_t BSShaderManager_St_uiFrameCount;
extern "C" float BSShaderManager_St_fBoneTintingTiming;

// Fills the five slots and advances the timing counters.
// src: reasoned name
void BSShaderManager::UpdateTimers(bool flag)
{
    for (int32_t i = 0; i < 5; ++i) {
        float value;
        if (BSShaderManager_pTimerFunction != NULL)
            value = BSShaderManager_pTimerFunction(i, flag);
        else
            value = 0.0f;
        BSShaderManager_St_fTimerValues_0[i] = value;
    }

    BSShaderManager_St_fTimerValues_5 += BSShaderManager_St_fTimerValues_1;
    BSShaderManager_St_uiFrameCount = (int32_t)(int64_t)BSShaderManager_St_fTimerValues_4;
    BSShaderManager_St_fBoneTintingTiming += BSShaderManager_St_fTimerValues_1;
}


// @f4 0x1403dea80  bscore/BSSpinLock.h:112
namespace ns_BSSpinLock_Wait {
// The thread yield used while spinning.  src: reasoned name (Win32 import)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock is free, then issues a full barrier.  src: reasoned name
void BSSpinLock_Wait(volatile BSSpinLock* self)
{
    uint32_t spinCount = 0;

    while (self->lockCount != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    _mm_mfence();
}
}   // namespace ns_BSSpinLock_Wait

// @f4 0x1403debe0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin

// @f4 0x1403dec50  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin {
struct StreamBlock
{
    uint8_t data[3072];
    StreamBlock* next;
};

struct StreamIterator
{
    const uint8_t* position;
    const StreamBlock* block;
};

struct BlockStream
{
    StreamBlock* firstBlock;
    StreamBlock* readBlock;
    StreamBlock* writeBlock;
    StreamBlock* lastBlock;
    const uint8_t* begin;
    const uint8_t* end;
    const uint8_t* current;

    StreamIterator BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin() const;
};

StreamIterator BlockStream::BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin() const
{
    StreamIterator endIterator;
    StreamIterator currentIterator;
    const StreamIterator* selected;
    if (current == end)
    {
        const uint8_t* position = end;
        if (lastBlock && position >= lastBlock->data + sizeof(lastBlock->data) && lastBlock->next)
            position = lastBlock->next->data;

        endIterator.position = position;
        endIterator.block = 0;
        selected = &endIterator;
    }
    else
    {
        currentIterator.block = readBlock;
        currentIterator.position = readBlock ? current : 0;
        selected = &currentIterator;
    }
    return *selected;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin

// @f4 0x1403decc0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin

// @f4 0x1403ded30  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSLeafAnimNode {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_BSLeafAnimNode(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSLeafAnimNode

// @f4 0x1403deda0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1403dee10  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1403dee80  bscore/BSTObjectArena.h:555
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1403deef0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin

// @f4 0x1403def60  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_FOCollisionListener {
// A bound callback: a function taking a pointer, and the target it is called on (base plus a byte offset).
struct BoundCallback {
    void* unk00;
    void* unk08;
    char* base;
    void (*function)(void* target);
    int32_t offset;
};

// Calls the bound function on its target.
void hkSignal2_MemberSlot_call_FOCollisionListener(BoundCallback* callback)
{
    callback->function(callback->base + callback->offset);
}
}   // namespace ns_hkSignal2_MemberSlot_call_FOCollisionListener

// @f4 0x1403def70  bscore/BSTArray.inl:308
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_end

// @f4 0x1403defa0  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_TESObjectCELL {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* elements;
    uint8_t unknown010[0x8];
    uint32_t count;
};

Element** BSTArray_end_TESObjectCELL(Object* object, Element** result)
{
    if (object->count == 0)
    {
        *result = nullptr;
        return result;
    }
    *result = &object->elements[object->count];
    return result;
}
}   // namespace ns_BSTArray_end_TESObjectCELL

// @f4 0x1403defd0  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_NavMesh {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_end_NavMesh(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace ns_BSTArray_end_NavMesh

// @f4 0x1403df000  bscore/BSTArray.inl:308
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL

// @f4 0x1403df030  bscore/BSTArray.inl:297
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2

// @f4 0x1403df060  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_end

// @f4 0x1403df0a0  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundaryC00(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0xc00) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_end

// @f4 0x1403df0e0  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_end

// @f4 0x1403df120  bscore/BSTObjectArena.h:551
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
