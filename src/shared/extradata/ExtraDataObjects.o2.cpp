// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSScrapArray.h"
#include <stdint.h>
#include <Windows.h>
#include "BSSpinLock.h"
#include <type_traits>
#include "MemoryManager.h"
#include <string.h>
#include <float.h>
#include <intrin.h>
#include "shared/ColorValue.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/EntryNode.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ListNode.h"
#include "TESObjectREFR.h"
#include "shared/SubgraphHandle.h"
#include "shared/StringHandle.h"
#include "hknpCollisionTypes.h"
#include "Setting.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "havok_base.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/SubGraphData.h"
#include "types/BGSRefAliasInstanceData.h"

// @f4 0x1400d8a70  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Begin {
struct Chunk
{
    char items[0x100];
    char* next;                 // 0x100
};

struct Iterator
{
    char* current;              // 0x00
    void* owner;                // 0x08

    Iterator(char* current, void* owner) : current(current), owner(owner) {}
    Iterator(const Iterator& other) : current(other.current), owner(other.owner) {}
};

struct ChunkList
{
    char pad00[0x8];
    void* owner;                // 0x08
    char pad10[0x8];
    Chunk* chunk;     // 0x18
    char pad20[0x8];
    char* first;                // 0x28
    char* last;                 // 0x30

    Iterator BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Begin();
};

static inline char* Advance(Chunk* chunk, char* position)
{
    if (chunk && position >= (char*)&chunk->next)
    {
        char* next = chunk->next;
        if (next)
            position = next;
    }
    return position;
}

// Returns the list's starting iterator.
Iterator ChunkList::BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Begin()
{
    return last == first ? Iterator(Advance(chunk, first), 0) : Iterator(owner ? last : 0, owner);
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1400d8b70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Clear {
// BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

struct SmallArray {
    void BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray::BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Clear

// @f4 0x1400d8bb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear

// @f4 0x1400d8be0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear

// @f4 0x1400d8c10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x1400d8c40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Clear {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BreakableFXManager_ActiveFXArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8c70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Clear {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSRefAliasInstanceDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8ca0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray {
    void BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x1400d8ce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_Clear {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MarkerUsedDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8d10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray {
    void BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x1400d8d50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear

// @f4 0x1400d8d80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Clear {
// addr: 0x1400d8d80
// src: reasoned

extern void BSScrapArrayAllocator_Deallocate(void*);

struct Element {
    char pad[0x108];
    void* ptr;
    char pad110[8];

    ~Element() {
        if (ptr)
            ptr = 0;
    }
};


struct ScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;
};

void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Clear(ScrapArray* array, bool abFreeMemory) {
    if (array->data) {
        Element* e = (Element*)array->data;
        uint32_t n = array->base.size;
        for (uint32_t i = 0; i < n; ++i) {
            e[i].~Element();
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Clear

// @f4 0x1400d8de0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_Clear {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArray<SubgraphHandle,2> element layout.  // src: PDB 1.10.155
struct SmallSubgraphArray
{
    SmallArrayCore Core;
    unsigned char pad[8];
    unsigned int size;
    unsigned char pad2[4];
};

// BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SubgraphArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSTArrayBase_dtor(void* self);
// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

// BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>::Clear  // src: PDB 1.10.155
void BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_Clear(SubgraphArray* self, bool abFreeMemory)
{
    char* pBuffer = (char*)self->data;
    if (pBuffer != nullptr)
    {
        unsigned int iSize = self->size;
        if (iSize != 0)
        {
            unsigned __int64 i = iSize;
            do
            {
                SmallSubgraphArray* elem = (SmallSubgraphArray*)pBuffer;
                void* pData;
                if (elem->Core.uiUsingInternalBuffer != 0)
                    pData = &elem->Core.Buffer;
                else
                    pData = elem->Core.Buffer.pExternal;
                if (pData != nullptr)
                {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(pBuffer);
                    *(unsigned int*)(pBuffer + 0x18) = 0;
                }
                BSTArrayBase_dtor(pBuffer + 0x18);
                pBuffer += 0x20;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(self);
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8e80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Clear {
struct NiPoint3;  // NiPoint3

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint3Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8eb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bool_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_bool_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_bool_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_Clear

// @f4 0x1400d8f00  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage {
    QueueElem items[32];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x1400d9040  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc {
extern "C" {
void BSFixedString_dtor(uint8_t* entry);
void BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc(void* queue, uint8_t recycleBlock);
}

// src: reasoned name from removing the front entry and advancing the block cursor.
void PopFrontEntry(void* queue, uint8_t abFreeMemory)
{
    uint8_t* const state = static_cast<uint8_t*>(queue);
    uint8_t*& front = *reinterpret_cast<uint8_t**>(state + 0x28);

    BSFixedString_dtor(front);

    uint8_t* block = *reinterpret_cast<uint8_t**>(state);
    front += 0x18;
    if (front >= block + 0x300)
        BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc(queue, abFreeMemory);

    --*reinterpret_cast<uint32_t*>(state + 0x30);
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x1400d9100  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSTTuple_BSFixedString {
void BSFixedString_ctor(void* member);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_BSTTuple_BSFixedString(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != 0)
        {
            BSFixedString_ctor(&entry->unk00);
            BSFixedString_ctor(&entry->unk08);
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSTTuple_BSFixedString

// @f4 0x1400d9150  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BGSRefAliasInstanceData {
struct PointerTripleEntry {
  PointerTripleEntry() : first(0), second(0), third(0) {}
  void *first;
  void *second;
  void *third;
};

// src: reasoned construction of a range of empty three-pointer entries.
void ConstructPointerTripleRange(PointerTripleEntry *const *storage,
                                  uint32_t aiStartIndex, uint32_t aiCount) {
  PointerTripleEntry *entry = *storage + aiStartIndex;
  if (aiCount) {
    uint64_t remaining = aiCount;
    do {
      new (entry) PointerTripleEntry();
      ++entry;
    } while (--remaining);
  }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSRefAliasInstanceData

// @f4 0x1400d9190  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_ExtraPowerLinks {
// BSTArray_ConstructDefaultItems_ExtraPowerLinks: fills a run of slots of an array of object pointers with empty pointers, building each in place. The
// pointer and the array are private stand-ins in own words.

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    void* object;
};

struct PointerArray
{
    void BSTArray_ConstructDefaultItems_ExtraPowerLinks(uint32_t start, uint32_t count);

    ObjectPointer* entries;
};

void PointerArray::BSTArray_ConstructDefaultItems_ExtraPowerLinks(uint32_t aiStartIndex, uint32_t aiCount)
{
    ObjectPointer* slot = entries + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        new (&slot[i]) ObjectPointer();
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraPowerLinks

// @f4 0x1400d91c0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_ExtraLinkedRef {
// src: reasoned name
void ClearArrayElements16(void* storage, uint32_t aiStartIndex, uint32_t aiCount)
{
    if (*static_cast<uint32_t*>(storage) & 0x80000000u) {
        storage = static_cast<unsigned char*>(storage) + 8;
    } else {
        storage = *reinterpret_cast<void**>(
            static_cast<unsigned char*>(storage) + 8);
    }

    uint64_t* element = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uintptr_t>(storage) + static_cast<uintptr_t>(aiStartIndex) * 16);
    if (aiCount != 0) {
        size_t remaining = aiCount;
        do {
            if (element) {
                element[0] = 0;
                element[1] = 0;
            }
            element += 2;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraLinkedRef

// @f4 0x1400d9200  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_SubGraphData {

struct EntryArray
{
    uint32_t storageFlags;
    uint32_t size;
    union
    {
        SubGraphData* heapEntries;
        SubGraphData inlineEntries[1];
    };
};

SubGraphData* SubGraphData_ctor_BGSAnimationSubGraphDataSingleton(SubGraphData* entry);

void BSTArray_ConstructDefaultItems_SubGraphData(EntryArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    SubGraphData* entries = array->storageFlags & 0x80000000u ? array->inlineEntries : array->heapEntries;
    SubGraphData* entry = entries + aiStartIndex;
    if (aiCount == 0)
        return;

    for (size_t remaining = aiCount; remaining != 0; --remaining, ++entry)
    {
        if (entry)
            SubGraphData_ctor_BGSAnimationSubGraphDataSingleton(entry);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_SubGraphData

// @f4 0x1400d9260  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_SubgraphHandle_8 {
struct SmallItem;

void SubgraphHandle_ctor_BSSubGraphDataTypes(SmallItem* item) throw();

// Eight-byte element initialised by SubgraphHandle_ctor_BSSubGraphDataTypes.
struct SmallItem
{
    SmallItem() { SubgraphHandle_ctor_BSSubGraphDataTypes(this); }

    uint64_t value;
};

// Items kept inline while the top bit of the header is set, else on the heap.
struct SmallItemArray
{
    uint32_t header;
    uint32_t pad04;
    union
    {
        uint64_t inlineStorage[1];  // 0x08 (raw storage for inline items)
        SmallItem* heapItems;      // 0x08
    };

    SmallItem* data() { return (header & 0x80000000) ? reinterpret_cast<SmallItem*>(inlineStorage) : heapItems; }

    void BSTArray_ConstructDefaultItems_SubgraphHandle_8(uint32_t index, uint32_t count);
};

// Default-constructs count items starting at index.
void SmallItemArray::BSTArray_ConstructDefaultItems_SubgraphHandle_8(uint32_t aiStartIndex, uint32_t aiCount)
{
    SmallItem* item = &data()[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (item) SmallItem;
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_SubgraphHandle_8

// @f4 0x1400d92c0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSTSmallArray_2 {
struct Element
{
    uint32_t flags;         // 0x00
    char pad04[0x14];
    BSTArrayBase base;      // 0x18
    char pad1c[4];
};

void BSTArrayBase_ctor(BSTArrayBase* base);

struct ElementArray
{
    Element* data;

    void BSTArray_ConstructDefaultItems_BSTSmallArray(uint32_t index, uint32_t count);
};

void ElementArray::BSTArray_ConstructDefaultItems_BSTSmallArray(uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* e = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++e)
    {
        if (e)
        {
            e->flags = 0x80000000;
            BSTArrayBase_ctor(&e->base);
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSTSmallArray_2

// @f4 0x1400d9310  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_ctor();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSFixedStringArray::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->BSFixedString_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1400d9390  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ExtraAnimSounds {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_ExtraAnimSounds(TargetObject* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ExtraAnimSounds

// @f4 0x1400d9400  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate

// @f4 0x1400d9410  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate

// @f4 0x1400d9420  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMagicShaderParticles {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BSMagicShaderParticles(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMagicShaderParticles

// @f4 0x1400d9460  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSActionData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BGSActionData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSActionData

// @f4 0x1400d94b0  game/savegame/buffers/BGSLoadGameSubBuffer.h:43
namespace ns_BGSLoadGameSubBuffer_DeleteBuffer {
struct BGSLoadGameSubBuffer
{
    void* Buffer;
    void DeleteBuffer();
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSLoadGameSubBuffer::DeleteBuffer()
{
    void* link = Buffer;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    Buffer = NULL;
}
}   // namespace ns_BGSLoadGameSubBuffer_DeleteBuffer

// @f4 0x1400d9500  game/savegame/buffers/BGSSaveLoadBuffer.h:44
namespace ns_BGSSaveLoadBuffer_DeleteBuffer {
class BGSSaveLoadBuffer;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSSaveLoadBuffer_DeleteBuffer(BGSSaveLoadBuffer* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BGSSaveLoadBuffer_DeleteBuffer

// @f4 0x1400d95b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems {
void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400d95c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400d95d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ExtraLinkedRef()
{
}

// @f4 0x1400d95e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_MarkerUsedData_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400d95f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_DestructItems()
{
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_DestructItems

// @f4 0x1400d9600  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x1400d9650  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SubgraphHandle {
// src: reasoned name. Destroys a run of 0x20-byte BSTSmallArray elements (small-buffer allocator: the top bit of the
// capacity word marks inline storage) held in an outer array: frees each heap block, clears the size and runs the
// BSTArrayBase destructor.

// src: RTTI (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator
{
    void BSTSmallArrayHeapAllocatorCore_Deallocate();                 // Deallocate

    void* GetData() { return (capacityAndFlags & 0x80000000) ? (void*)&inlineData : heapData; }

    uint32_t capacityAndFlags;           // 00
    union {
        void* heapData;                  // 08
        char inlineData[0x10];           // 08
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct SmallArray : SmallArrayAllocator
{
    ~SmallArray()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayBase base;                   // 18
};

struct SmallArrayArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    SmallArray* data;
};

void SmallArrayArray::DestroyItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    SmallArray* item = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        item->~SmallArray();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_SubgraphHandle

// @f4 0x1400d97d0  game/magic/MagicCaster.h:93
class MagicCaster;

// src: RTTI slot 8. FinishCastImpl is inferred from the corresponding casting hooks.
extern "C" void MagicCaster_FinishCastImpl(MagicCaster*)
{
}

// @f4 0x1400d97e0  bsshader/BSFadeNode.h:271
namespace ns_BSFadeNode_ForceFadeOut {
// An engine object whose flag word is stored at offset 0x108.  The two bits
// touched here are the only state this function changes.
struct FlagHolder {
    char pad[0x108];
    uint64_t flags;

    void setFlags();
};

// Flip the two flags: clear bit 15, set bit 38.
void FlagHolder::setFlags() {
    flags &= ~(1ULL << 15);
    flags |= (1ULL << 38);
}
}   // namespace ns_BSFadeNode_ForceFadeOut

// @f4 0x1400d9800  shared/animation/IAnimationGraphManagerHolder.h:43
namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphManager {
struct IAnimationGraphManagerHolder {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void IAnimationGraphManagerHolder_GetAnimationGraphManager(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IAnimationGraphManagerHolder*)((__int64)(self)))->s4();
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphManager

// @f4 0x1400d9810  bscore/BSTArray.inl:481
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt {
// BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9820  bscore/BSTArray.inl:481
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt {
// BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9830  bscore/BSTArray.inl:481
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_GetAt {
struct GuardInfo
{
	void* pA;
	void* iGuardActiveTimeStamp;
	void* pC;
};

GuardInfo* BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_GetAt(GuardInfo** apThis, unsigned int aiIndex)
{
	return &(*apThis)[aiIndex];
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9840  bscore/BSTArray.inl:481
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt {
struct MarkerUsedData
{
    uint8_t data[0xc];
};

// Reasoned: element i (12-byte entries at 0x00).
struct BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Array
{
    MarkerUsedData* BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt(uint32_t index);
    MarkerUsedData* data;
};

MarkerUsedData* BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Array::BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9850  bscore/BSTArray.inl:481
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_GetAt {
// src: reasoned name (cursor to the value at an index).

struct ValueArray
{
    int32_t* m_pValues;  // 0x00
};

int32_t* BSTArray_AITimeStamp_BSTArrayHeapAllocator_GetAt(ValueArray* self, uint32_t aiIndex)
{
    return &self->m_pValues[aiIndex];
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9860  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSMaterialType {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSMagicShaderParticles(void*);

void BSTHashMapBase_GetAt_BGSMaterialType(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSMagicShaderParticles(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSMaterialType

// @f4 0x1400d9870  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_TESPackage {
// BSTHashMapBase_GetAt_TESPackage: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool BSTHashMapBase_GetAt_TESPackage(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::BSTHashMapBase_GetAt_TESPackage(TableKey* const& aKey, void*& aValue) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(aKey) & (capacity - 1)];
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
}   // namespace ns_BSTHashMapBase_GetAt_TESPackage

// @f4 0x1400d98d0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSKeywordForm {
// BSTHashMapBase_GetAt_BGSKeywordForm: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool BSTHashMapBase_GetAt_BGSKeywordForm(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::BSTHashMapBase_GetAt_BGSKeywordForm(TableKey* const& aKey, void*& aValue) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(aKey) & (capacity - 1)];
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
}   // namespace ns_BSTHashMapBase_GetAt_BGSKeywordForm

// @f4 0x1400d9930  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSOverridePackCollection {
// BSTHashMapBase_GetAt_BGSOverridePackCollection: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool BSTHashMapBase_GetAt_BGSOverridePackCollection(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::BSTHashMapBase_GetAt_BGSOverridePackCollection(TableKey* const& aKey, void*& aValue) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(aKey) & (capacity - 1)];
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
}   // namespace ns_BSTHashMapBase_GetAt_BGSOverridePackCollection

// @f4 0x1400d9990  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_ExtraAnimSounds {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_ExtraAnimSounds(void*);

void BSTHashMapBase_GetAt_ExtraAnimSounds(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_ExtraAnimSounds(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_ExtraAnimSounds

// @f4 0x1400d99a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_5 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_ExtraDataObjects_5(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_5

// @f4 0x1400d9a00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_ExtraDataObjects_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_TESPackage(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_ExtraDataObjects_2

// @f4 0x1400d9a60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSKeywordForm_ExtraDataObjects_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSKeywordForm_ExtraDataObjects_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSKeywordForm_ExtraDataObjects_2

// @f4 0x1400d9ac0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_6 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_ExtraDataObjects_6(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_6

// @f4 0x1400d9b20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_7 {
// The hash table that owns the bucket array.
struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* end;
    void* unk18;
    HashEntry* buckets;
};

HashEntry* BSTScatterTableKernel_GetAt_ExtraDataObjects_7(HashTable* table, HashEntry* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    HashEntry* result = nullptr;
    if (apTable != nullptr) {
        size_t index = (size_t)(table->bucketCount - 1) & aHashValue;
        HashEntry* item = &apTable[index];
        if (item != nullptr && item->next != nullptr) {
            uint64_t wanted = *aKey;
            do {
                if (item->key == wanted) {
                    result = item;
                    break;
                }
                item = item->next;
            } while (item != nullptr && item != table->end);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_7

// @f4 0x1400d9b80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSMagicShaderParticles {
struct InternedString;
struct CacheValue;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const InternedString* key, uint32_t seed);

struct CacheEntry
{
    const InternedString* key;
    CacheValue* value;
    CacheEntry* next;
};

struct StringCache
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;

    CacheEntry* Find(const InternedString* const& key, uint32_t hash) const
    {
        CacheEntry* result = 0;
        if (entries)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & hash;
            CacheEntry* entry = entries + index;
            if (entry && entry->next)
            {
                const InternedString* requested = key;
                do
                {
                    if (entry->key == requested)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return result;
    }
};

bool BSTScatterTableBase_GetAtImpl_BSMagicShaderParticles(const StringCache* cache, const InternedString* const& aKey, CacheValue*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    CacheEntry* entry = cache->Find(aKey, hash);
    bool found = entry != 0 ? true : false;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSMagicShaderParticles

// @f4 0x1400d9d40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ExtraAnimSounds {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_ExtraAnimSounds(void* dst, const void* src);

struct ScatterTable {  // src: reasoned
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableBase_GetAtImpl_ExtraAnimSounds(const uint64_t& key, void* outValue) const;  // src: reasoned
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_ExtraAnimSounds(const uint64_t& aKey, void* aValue) const {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);

    const ScatterEntry* found = nullptr;
    if (entries) {
        const ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool result = (found != nullptr);
    if (result) {
        BSTSmartPointer_operator_assign_ExtraAnimSounds(aValue, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ExtraAnimSounds

// @f4 0x1400d9de0  game/magic/MagicCaster.h:121
namespace ns_MagicCaster_GetCasterStatsObject {
// Returns zero.
int MagicCaster_GetCasterStatsObject()
{
    return 0;
}
}   // namespace ns_MagicCaster_GetCasterStatsObject

// @f4 0x1400d9df0  shared/extradata/ExtraDataObjects.h:3070
namespace ns_ExtraAttachedArrows3D_DataItem_GetClockTicksElapsed {
// src: reasoned — elapsed system ticks since the timer's stored starting tick.
uint64_t ElapsedSystemTicks(const void* timer)
{
    return GetTickCount64() - *reinterpret_cast<const uint64_t*>(
        static_cast<const uint8_t*>(timer) + 8);
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_GetClockTicksElapsed

// @f4 0x1400d9f10  shared/radiant story/BGSStoryTeller.h:93
namespace ns_BGSStoryTeller_GetIsQuestStarted {
// True when the pointer is in any of the object's three pointer arrays (+0x58 first, then +0x40, then +0x70).
// Real name unknown.

template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t GetItemIndex(T* item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (((T**)data)[i] == item)
                index = i;
        }
        return index;
    }
};

struct Item;

struct BGSStoryTeller
{
    bool BGSStoryTeller_GetIsQuestStarted(Item* item);

    char unk00[0x40];
    PointerArray<Item> first;    // 40
    PointerArray<Item> second;   // 58
    PointerArray<Item> third;    // 70
};

bool BGSStoryTeller::BGSStoryTeller_GetIsQuestStarted(Item* apQuest)
{
    return second.GetItemIndex(apQuest) != (uint32_t)-1 || first.GetItemIndex(apQuest) != (uint32_t)-1 || third.GetItemIndex(apQuest) != (uint32_t)-1;
}
}   // namespace ns_BGSStoryTeller_GetIsQuestStarted

// @f4 0x1400d9fc0  bscore/BSSimpleList.inl:80
void* BSSimpleList_TESObjectREFR_GetItem(void* value)
{
    return value;
}

// @f4 0x1400d9fd0  game/ai/ActorState.h:50
namespace ns_ActorState_GetLifeState {
struct ActorState
{
	char pad00[0x8];
	unsigned int uiFlags;
    unsigned int GetLifeState() const;
};

unsigned int ActorState::GetLifeState() const
{
	return (uiFlags >> 17) & 0xf;
}
}   // namespace ns_ActorState_GetLifeState

// @f4 0x1400d9fe0  game/magic/MagicCaster.h:129
// Returns zero.
int MagicCaster_GetMagicNode()
{
    return 0;
}

// @f4 0x1400d9ff0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles {
// BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>: one slot of the hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry {
    void* key;
    void* value;
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* next;
};

// BSTScatterTableKernel for keys BGSMaterialType* and values BSTSmallArray<BSMagicShaderParticles*,5>*: the counts of a hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryKernel::BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* apTable)
{
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles

// @f4 0x1400da050  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds

// @f4 0x1400da140  shared/tesforms/character/BGSRefAlias.h:236
namespace ns_BGSRefAlias_HasKeyword {
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};
class BGSRefAlias {
public:
    bool HasKeyword(const BGSKeyword* keyword) const;
};

template <class K, class V> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V> class BSTScatterTableKernel : BSTScatterTableTraits<K,V>, BSTScatterTableDefaultHashPolicy<K> {
protected:
    typedef BSTScatterTableEntry<K,V> Entry;
    uint32_t uiSize, uiFree, uiLastFree;
    Entry* pTerminator;

    const Entry* FindEntry(const Entry* table, unsigned hash, const K& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class K, class V> class BSTDefaultScatterTable : BSTScatterTableKernel<K,V> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
public:
    bool GetAt(K key, V& value) const
    {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern BSTDefaultScatterTable<const BGSRefAlias*, BGSKeywordForm*> BGSRefAlias_AllKeywordDataMap_at_8;

// src: PC_PDB_2019 0x1400da140
bool BGSRefAlias::HasKeyword(const BGSKeyword* apKeyword) const
{
    BGSKeywordForm* keywords = 0;
    BGSRefAlias_AllKeywordDataMap_at_8.GetAt(this, keywords);
    if (keywords)
        return keywords->HasKeyword(apKeyword, 0);
    return false;
}
}   // namespace ns_BGSRefAlias_HasKeyword

// @f4 0x1400da1c0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSMaterialType_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_BGSMaterialType_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSMaterialType_Hash

// @f4 0x1400da320  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1400da360  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSMagicShaderParticles {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTSmallArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSTSmallArrayHeapAllocator<0x28> allocator;  // 00
    BSTArrayBase base;                // 30

    bool BSTArray_InitialReserve_BSMagicShaderParticles(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSMagicShaderParticles(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSMagicShaderParticles

// @f4 0x1400da3a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da3e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da420  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSFixedString_TESForm {
// BSTArray_InitialReserve_BSFixedString_TESForm: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BSFixedString_TESForm(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_BSFixedString_TESForm(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_BSFixedString_TESForm

// @f4 0x1400da460  bscore/BSTArray.inl:1486
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1400da4a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da4e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 280-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 280);
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da520  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_SubgraphHandle {
// BSTArray_InitialReserve_SubgraphHandle: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 32-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_SubgraphHandle(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_SubgraphHandle(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_InitialReserve_SubgraphHandle

// @f4 0x1400da560  bscore/BSTArray.inl:1486
namespace ns_BSTArray_bool_BSScrapArrayAllocator_InitialReserve {
// BSTArray_bool_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 1-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_bool_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_bool_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 1);
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da5a0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_BSMagicShaderParticles {
template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heapStorage;
        char inlineStorage[InlineBytes];
    };
    uint32_t count;
};


typedef BSTSmallArrayHeapAllocator<40> PointerArray;
typedef BSTArrayAllocatorFunctor<PointerArray> PointerArrayAllocator;
bool BSTArrayBase_InitialReserve(uint32_t* count, PointerArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

void BSTArray_InitialSetup_BSMagicShaderParticles(PointerArray* array, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    array->count = 0;
    PointerArrayAllocator allocator(array);
    if (BSTArrayBase_InitialReserve(&array->count, &allocator, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(void*)) && aiInitialSize)
        array->count = aiInitialSize;
}
}   // namespace ns_BSTArray_InitialSetup_BSMagicShaderParticles

// @f4 0x1400da600  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_BSTSmallArray {
// src: PDB 1.10.155

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_InitialReserve(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);
extern "C" void BSTArrayBase_ctor(void* arrBase);

struct LocalFunc {
    void* vftable;
    void* allocator;
};

struct SmallArr {
    uint32_t cap;
    uint32_t unk04;
    uint64_t f08;
    uint64_t f10;
    uint32_t uiSize;
    uint32_t unk1c;
    SmallArr() : cap(0x80000000u) {
        BSTArrayBase_ctor(&uiSize);
    }
};

struct Arr {
    SmallArr* pData;
    uint32_t uiCapacity;
    uint32_t unk0c;
    uint32_t uiSize;

    bool InitialSetup(uint32_t initCap, uint32_t initSize);
};

bool Arr::InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uiSize = 0;
    uint32_t allocCap = (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize;
    LocalFunc func;
    func.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    func.allocator = this;
    bool ok = BSTArrayBase_InitialReserve(&uiSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(SmallArr));
    if (ok && aiInitialSize) {
        SmallArr* p = pData;
        for (uint32_t i = 0; i < aiInitialSize; ++i) {
            ::new (&p[i]) SmallArr();
        }
        uiSize = aiInitialSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_BSTSmallArray

// @f4 0x1400da6f0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert {
struct HeapPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase count;
};

struct ArrayElement {
    void* object;
    uint8_t flags;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert(HeapPointerArray* array, uint32_t aiIndex, const ArrayElement* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->count, allocator, static_cast<void**>(array->data),
                            array->capacity, aiIndex, sizeof(ArrayElement));
    if (ok) {
        ArrayElement* target = static_cast<ArrayElement*>(array->data) + aiIndex;
        if (target != 0) {
            target->object = aValue->object;
            target->flags = aValue->flags;
        }
    }
    return ok;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert

// @f4 0x1400da770  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert(Item24Array* array, uint32_t aiIndex, const BGSRefAliasInstanceData* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex,
                                  sizeof(BGSRefAliasInstanceData));
    if (inserted) {
        BGSRefAliasInstanceData* slot = &static_cast<BGSRefAliasInstanceData*>(array->allocator.data)[aiIndex];
        if (slot) {
            *slot = *aValue;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert

// @f4 0x1400da800  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BGSKeyword_bool {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayBase::InsertUninitialized (BSTArrayBase_InsertUninitialized)
extern bool __fastcall BSTArrayBase_InsertUninitialized(
    BSTArrayBase* pBase,
    BSTArrayBase::IAllocatorFunctor* pFunctor,
    void* pBuffer,
    uint32_t iAllocSize,
    uint32_t aiIndex,
    uint32_t itemSize);

// BSTArray template instantiation layout // src: PDB 1.10.155
struct BSTArray_KeywordBool {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>::InsertUninitialized // src: PDB 1.10.155
bool __fastcall BSTArray_InsertUninitialized_BGSKeyword_bool(
    BSTArray_KeywordBool* pArray,
    uint32_t aiIndex)
{
    uint32_t iAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(&pArray->allocator);

    return BSTArrayBase_InsertUninitialized(
        &pArray->base,
        &arFunctor,
        pBuffer,
        iAllocSize,
        aiIndex,
        0x10u);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSKeyword_bool

// @f4 0x1400da840  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BGSRefAliasInstanceData {
extern "C" uint32_t BSTArrayBase_InsertUninitialized(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* data,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: reasoned name
uint32_t InsertUninitialized24(BSTArrayHeapAllocator* heap, uint32_t aiIndex)
{
    const uint32_t capacity = heap->capacity;
    void* const data = heap->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(heap);
    return BSTArrayBase_InsertUninitialized(reinterpret_cast<BSTArrayBase*>(heap + 1),
                         allocator, data, capacity, aiIndex, 0x18);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSRefAliasInstanceData

// @f4 0x1400da910  bsshader/BSFadeNode.h:162
namespace ns_BSFadeNode_IsVisible {
struct Actor
{
    uint8_t unk000[0x108];
    uint64_t flags108;
    uint8_t unk110[0x1A0 - 0x110];
    float pPendingRegistersA_iSize;
};

extern bool BSFadeNode_bFadeEnabled;

// True unless flag bit 15 is clear, the global switch is on and the value at +0x1A0 is not positive.
bool BSFadeNode_IsVisible(Actor* actor)
{
    bool flagged = (actor->flags108 >> 15) & 1;
    if (flagged)
        return true;
    if (BSFadeNode_bFadeEnabled && actor->pPendingRegistersA_iSize <= 0.0f)
        return false;
    return true;
}
}   // namespace ns_BSFadeNode_IsVisible

// @f4 0x1400da940  bscore/BSSimpleList.inl:218
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_ItemsInList {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_REF_ACTIVATE_DATA_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_ItemsInList

// @f4 0x1400da960  bscore/BSSimpleList.inl:218
namespace ns_BSSimpleList_TESObjectREFR_ItemsInList {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_TESObjectREFR_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_ItemsInList

// @f4 0x1400da980  game/savegame/buffers/BGSLoadGameBuffer.h:94
namespace ns_BGSLoadGameBuffer_LoadData_NiColorA {
class BGSLoadGameBuffer;
class NiColorA;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiColorA(BGSLoadGameBuffer* apArg1, NiColorA* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiColorA

// @f4 0x1400da990  game/savegame/buffers/BGSLoadGameBuffer.h:85
namespace ns_BGSLoadGameBuffer_LoadData_int64 {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_int64(BGSLoadGameBuffer* apArg1, void* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 8);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_int64

// @f4 0x1400da9a0  game/savegame/buffers/BGSLoadGameBuffer.h:86
namespace ns_BGSLoadGameBuffer_LoadData_uint64 {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_uint64(BGSLoadGameBuffer* apArg1, void* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 8);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_uint64

// @f4 0x1400da9b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_MoveItems {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSKeywordBoolArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400da9e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTTuple_BSPointerHandle {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSTTuple_BSPointerHandle

// @f4 0x1400daa10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTTuple_BSFixedString {
struct BSTTupleBSFixedStringBSFixedString;  // BSTTuple<BSFixedString,BSFixedString>

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringBSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSFixedStringBSFixedStringArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSTTuple_BSFixedString

// @f4 0x1400daa40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_MoveItems {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BreakableFXManager_ActiveFXArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400daa70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_MoveItems {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSRefAliasInstanceDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(BGSRefAliasInstanceData) */);
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400daaa0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_MoveItems {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraGuardedRefData_GuardInfoArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400daad0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ExtraLinkedRef {
struct ExtraLinkedRef_LinkedRef;  // ExtraLinkedRef::LinkedRef

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRef_LinkedRefArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraLinkedRef_LinkedRefArraySmall16::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(GetData(), aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(ExtraLinkedRef::LinkedRef) */);
}
}   // namespace ns_BSTArray_MoveItems_ExtraLinkedRef

// @f4 0x1400dab10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_MoveItems {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void MarkerUsedDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 12  /* sizeof(MarkerUsedData) */);
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400dab40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_MoveItems {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void AITimeStampArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(AITimeStamp) */);
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400dab80  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSMagicShaderParticles()
{
}

// @f4 0x1400dab90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSActionData {
void BSTScatterTableKernel_NoOpFunctor_BGSActionData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSActionData

// @f4 0x1400daba0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1400dabb0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0xe00); }
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1400dabc0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1400dabd0  bsresource/bsresourceentryqueue.h:266
namespace ns_BSResource_EntryBucketQueue_Push_LipSynchAnim {
struct Entry
{
    uint64_t data[3];
};

struct Object
{
    Entry entries[2];
    volatile uint32_t uiStep;
};

extern "C" void BSResource_EntryQueue_Push_LipSynchAnim(Entry*, void*);

void BSResource_EntryBucketQueue_Push_LipSynchAnim(Object* obj, void* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += obj->uiStep;
    uiBucket &= 1;
    BSResource_EntryQueue_Push_LipSynchAnim(&obj->entries[uiBucket], apEntry);
}
}   // namespace ns_BSResource_EntryBucketQueue_Push_LipSynchAnim

// @f4 0x1400dabf0  shared/tesforms/character/BGSRefAlias.h:278
namespace ns_BGSRefAlias_QAliasOverridePackageData {
// Looks up a pointer key in a global hash map and returns its value, or 0 when absent.


struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap BGSRefAlias_AllOverridePacksMap;

unsigned long long BGSRefAlias_QAliasOverridePackageData(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllOverridePacksMap.GetAt(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_QAliasOverridePackageData

// @f4 0x1400dac50  shared/tesforms/character/BGSRefAlias.h:254
namespace ns_BGSRefAlias_QAliasPackageArray {

struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap BGSRefAlias_AllPackageArraysMap;

unsigned long long BGSRefAlias_QAliasPackageArray(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllPackageArraysMap.GetAt(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_QAliasPackageArray

// @f4 0x1400dacb0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400dacc0  bscore/BSTArray.inl:367
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_QAllocSize {
unsigned int BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_QAllocSize

// @f4 0x1400dacd0  bscore/BSTArray.inl:367
unsigned int BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}

// @f4 0x1400dace0  bscore/BSTArray.inl:367
namespace ns_BSTArray_QAllocSize_BSPointerHandle_TESObjectREFR {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_QAllocSize_BSPointerHandle_TESObjectREFR(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_QAllocSize_BSPointerHandle_TESObjectREFR

// @f4 0x1400dacf0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_BSFixedString_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400dad00  bscore/BSTSmallArray.inl:28
namespace ns_BSTSmallArrayHeapAllocator_40_QAllocSize {
unsigned int BSTSmallArrayHeapAllocator_40_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_40_QAllocSize

// @f4 0x1400dad10  bscore/BSTSmallArray.inl:28
namespace ns_BSTSmallArrayHeapAllocator_112_QAllocSize {
unsigned int BSTSmallArrayHeapAllocator_112_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_112_QAllocSize

// @f4 0x1400dad20  shared/tesforms/character/TESRace.h:628
namespace ns_TESRace_QBehaviorGraph {
// src: reasoned — dispatches a virtual operation on the indexed embedded task.
void DispatchIndexedEmbeddedTask(void* owner, int32_t aeSex)
{
    void* task = static_cast<uint8_t*>(owner) + 0x2E8 + static_cast<int64_t>(aeSex) * 0x30;
    typedef void (*TaskMethod)(void* task);
    TaskMethod* methods = *static_cast<TaskMethod**>(task);
    methods[7](task);
}
}   // namespace ns_TESRace_QBehaviorGraph

// @f4 0x1400dad40  bscore/BSTSmallArray.inl:68
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_40_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_40_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}

// @f4 0x1400dad60  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BGSMaterialType {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(void*);

void BSTHashMapBase_QContainsKey_BGSMaterialType(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BGSMaterialType

// @f4 0x1400dad70  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BGSMaterialType {
struct PointerEntry
{
    const void* key;
    void* value;
    PointerEntry* next;
};

struct PointerTable
{
    uint32_t availableCount;
    uint32_t capacity;
    PointerEntry* entries;
    PointerEntry* chainEnd;
};

bool BSTScatterTableKernel_QContainsKey_BGSMaterialType(const PointerTable* table, PointerEntry* apTable, uint32_t auiHashValue, const void* const* aKey)
{
    PointerEntry* found = 0;
    if (apTable)
    {
        const size_t index = size_t(table->capacity - 1) & size_t(auiHashValue);
        PointerEntry* entry = apTable + index;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BGSMaterialType

// @f4 0x1400dade0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType {
// CRC32 of a 64-bit value.
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed);


// Scatter table keyed by a 64-bit value: capacity at +4, end-of-chain sentinel at +0x10, entries at +0x20.
struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    bool BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(const uint64_t& key) const;
};

// Returns whether the table holds an entry for the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(const uint64_t& aKey) const
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, aKey, 0);
    ScatterEntry* found = 0;
    if (entries)
    {
        ScatterEntry* entry = &entries[crc & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType

// @f4 0x1400daec0  bssystem/BSFixedString.h:101
namespace ns_BSFixedString_QEmpty {
extern "C" int BSFixedString_QLength();
bool BSFixedString_QEmpty() { return BSFixedString_QLength() == 0; }
}   // namespace ns_BSFixedString_QEmpty

// @f4 0x1400daee0  bssystem/BSFixedString.h:256
namespace ns_BSFixedStringCS_QEmpty {
extern "C" int BSFixedStringCS_QLength();
bool BSFixedStringCS_QEmpty() { return BSFixedStringCS_QLength() == 0; }
}   // namespace ns_BSFixedStringCS_QEmpty

// @f4 0x1400db360  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSMagicShaderParticles {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_ExtraDataObjects_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSMagicShaderParticles(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_ExtraDataObjects_3(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSMagicShaderParticles
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400db470  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_ExtraAnimSounds {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_ExtraDataObjects_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_ExtraAnimSounds(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_ExtraDataObjects_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ExtraAnimSounds
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400db5c0  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_LipSynchAnimDB {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_LipSynchAnim(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_LipSynchAnim(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[1216];
    BucketQueue Queue;

    void Release(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1400db5c0
void EntryDBBase::Release(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        Queue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_LipSynchAnimDB

// @f4 0x1400db650  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_LipSynchAnim {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_LipSynchAnim(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_LipSynchAnim(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[1248];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

// src: PC_PDB_2019 0x1400db650
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_LipSynchAnim

// @f4 0x1400db6a0  bscore/BSTArray.inl:1040
void BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x1400db7e0  bscore/BSTArray.inl:1040
void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}

// @f4 0x1400db840  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Remove {
struct Buf {
    void* data;
    uint8_t unknown8[8];
    int count;
};

void BSTArrayBase_MoveItems(int* count, void* data, int start, int end, int remaining, int elemSize);

// Erases len elements starting at start, compacting the buffer or clearing it when fully consumed.
void BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Remove(Buf* buf, int aiIndex, int aiHowMany)
{
    if (aiHowMany == buf->count) {
        if (buf->data)
            buf->count = 0;
        return;
    }
    BSTArrayBase_MoveItems(&buf->count, buf->data, aiIndex, aiIndex + aiHowMany, buf->count - aiIndex - aiHowMany, 0x18);
    buf->count -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Remove

// @f4 0x1400db8a0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Remove {
void BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Remove

// @f4 0x1400db900  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove {
// src: reasoned name; removes a range of 16-byte elements from an array with inline storage.
void RemoveInlineArrayRange(void* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(storage + 0x18);

    if (aiHowMany == base->size) {
        void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
            ? (storage + 8)
            : *reinterpret_cast<void**>(storage + 8);
        if (items)
            base->size = 0;
        return;
    }

    uint32_t remaining = base->size - aiIndex - aiHowMany;
    void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
        ? (storage + 8)
        : *reinterpret_cast<void**>(storage + 8);
    base->MoveItems(items, aiIndex, aiIndex + aiHowMany, remaining, 16);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove

// @f4 0x1400db980  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveAll {

struct OwnedList
{
    ListNode* tail;
    ListNode* head;
};

void BSSimpleList_SayOnceTopicInfos_scalar_deleting_dtor(ListNode* node, uint32_t deleting);

void BSSimpleList_SayOnceTopicInfos_RemoveAll(OwnedList* list, void (*apDeallocateFn)(ListNode*, void*), void* apArg)
{
    if (list->head)
    {
        do
        {
            ListNode* next = list->head->next;
            list->head->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(list->head, apArg);
            else if (list->head)
                BSSimpleList_SayOnceTopicInfos_scalar_deleting_dtor(list->head, 1);
            list->head = next;
        } while (list->head);
    }
    list->tail = 0;
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveAll

// @f4 0x1400dba10  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BSTTuple_BSFixedString {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator Erase(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove_BSTTuple_BSFixedString(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::Erase(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_Remove_BSTTuple_BSFixedString(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_BSTTuple_BSFixedString

// @f4 0x1400dba80  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveAt {
struct BSMagicShaderParticles;

// BreakableFXManager::ActiveFX.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveFX
{
    BSMagicShaderParticles* pBreakableParticles;  // 0x00
    const void* pMaterialType;                    // 0x08
    unsigned __int64 ullExpireTime;               // 0x10
    unsigned __int64 ullStopTime;                 // 0x18
    bool bStopped;                                // 0x20
};

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct FXArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayIterator<BreakableFXManager::ActiveFX>.  src: PDB 1.10.155
struct FXIterator
{
    const ActiveFX* pCurrent;
};

// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt.  src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
FXIterator* BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveAt(FXArray* array, FXIterator* result, volatile ActiveFX* aWhere)
{
    __int64 index = ((const char*)aWhere->pBreakableParticles - (const char*)array->data) / 40;
    uint32_t iSize = array->size;
    if (iSize == 1)
    {
        if (array->data)
            array->size = 0;
    }
    else
    {
        array->MoveItems(array->data, (uint32_t)index, (uint32_t)index + 1u, iSize - (uint32_t)index - 1u, 40u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (const ActiveFX*)((const char*)array->data + 40 * (uint64_t)(uint32_t)index);
    return result;
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400dbb40  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt {
struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt(const VoltIter& it);
};

Iter NodeArray::BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt(const VoltIter& aWhere)
{
    uint32_t index = (uint32_t)(((__int64)aWhere.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400dbc00  bscore/BSTArray.inl:1076
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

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

Iterator PointerArray::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400dbca0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt {
struct LinkedRef
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator
{
    explicit BSTArrayIterator(LinkedRef* p) : ptr(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    LinkedRef* ptr;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRef* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRef* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRef*)&heapData;
        return heapData;
    }
    BSTArrayIterator BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere);
};

void BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove(SmallArray* self, uint32_t index, uint32_t count);

BSTArrayIterator SmallArray::BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere)
{
    BSTArrayIterator where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator(0);
    return BSTArrayIterator(Data() + index);
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt

// @f4 0x1400dbd30  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_BSPointerHandle {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSTTuple_BSPointerHandle(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::BSTArray_RemoveFast_BSTTuple_BSPointerHandle(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSPointerHandle

// @f4 0x1400dbd90  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_BSTArrayIterator {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast_BSTTuple_BSFixedString_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_BSTTuple_BSFixedString_uint(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast_BSTTuple_BSFixedString_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTTuple_BSFixedString_uint(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_BSTArrayIterator

// @f4 0x1400dbe00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_uint {
// One of the two reference-counted members an element owns.
// src: reasoned name
struct Member {
    void* pointer;    // +0
    ~Member();
};

extern "C" void BSFixedString_dtor(Member* member);

Member::~Member()
{
    BSFixedString_dtor(this);
}

// One 0x10-byte element: two smart pointers destroyed in reverse order.
// src: reasoned name
struct Element {
    Member first;     // +0x00
    Member second;    // +0x08
};

// The array: data at +0x00, capacity at +0x08, size at +0x10.
// src: reasoned name
struct Array {
    void*         data;       // +0x00
    uint32_t      capacity;   // +0x08
    uint32_t      pad0c;
    BSTArrayBase  base;       // +0x10
};

// Erases `count` elements starting at `first`, compacting the tail.
// src: reasoned name
void BSTArray_RemoveFast_BSTTuple_BSFixedString_uint(Array* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = self->base.size - aiIndex - aiHowMany;
    uint32_t move = aiHowMany;
    if (tail < aiHowMany)
        move = tail;

    Element* element = &((Element*)self->data)[aiIndex];
    for (uint32_t i = 0; i < aiHowMany; ++i)
        element[i].~Element();

    self->base.MoveItems(self->data, aiIndex, self->base.size - move, move, sizeof(Element));
    self->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_uint

// @f4 0x1400dbec0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
typedef std::aligned_storage<40, 8>::type ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry* position;

    explicit EntryIterator(ArrayEntry* position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& position);
};

EntryIterator EntryArray::BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& aWhere)
{
    const uint32_t index = IndexOf(aWhere);
    const uint32_t following = count - index - 1;
    const uint32_t replacementCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&count, entries, index, count - replacementCount, replacementCount, sizeof(*entries));
    if (!--count)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1400dbf70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_uint {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BreakableFXManager_ActiveFXArray::BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1400dbfd0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Elem {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Iter {
    Elem* ptr;
    Iter(Elem* p) : ptr(p) {}
};

class ElemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Elem* begin() const { return empty() ? 0 : (Elem*)data; }
    Iter erase(const Iter& it);
};

Iter ElemArray::erase(const Iter& aWhere)
{
    uint32_t index = (uint32_t)(aWhere.ptr - (Elem*)data);
    uint32_t count = 1;
    uint32_t tail = size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    for (Elem* p = (Elem*)data + index, *e = p + count; p != e; ++p) {
        p->~Elem();
    }
    MoveItems(data, index, size - moveCount, moveCount, sizeof(Elem));
    size -= count;
    return Iter(empty() ? 0 : (Elem*)data + index);
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1400dc090  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_uint {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSRefAliasInstanceDataArray::BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 24  /* sizeof(BGSRefAliasInstanceData) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1400dc0f0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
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
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1400dc180  bscore/BSTArray.inl:1146
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraGuardedRefData_GuardInfoArray::BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1400dc1e0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_BSTArrayIterator {
class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;
    };
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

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
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> LinkArray;
typedef BSTArrayIterator<ExtraLinkedRef::LinkedRef> LinkIterator;

template<>
// src: PC_PDB_2019 0x1400dc1e0
LinkIterator LinkArray::RemoveFast(LinkIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ExtraLinkedRef::LinkedRef));
    --size;
    return LinkIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_BSTArrayIterator

// @f4 0x1400dc2a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_uint {
// A 16-byte element.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

// Storage that keeps one element inside itself and moves to the heap when it grows past it.
// src: modding community (BSTSmallArrayHeapAllocator layout)
struct SmallArrayStorage {
    Item* GetData() { return local ? reinterpret_cast<Item*>(&storage) : storage.heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union Storage {
        Item* heap;
        uint64_t inlineItem[2];
    } storage;
};

// Small array of the elements.
struct ItemSmallArray : SmallArrayStorage, BSTArrayBase {
    void BSTArray_RemoveFast_ExtraLinkedRef(uint32_t index, uint32_t count);
};

// Removes count elements at an index without keeping the order: the gap is filled with elements from the end.
void ItemSmallArray::BSTArray_RemoveFast_ExtraLinkedRef(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t after = size - aiIndex - aiHowMany;
    uint32_t moved = after < aiHowMany ? after : aiHowMany;
    uint32_t source = size - moved;
    MoveItems(GetData(), aiIndex, source, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_uint

// @f4 0x1400dc300  bscore/BSTArray.inl:1146
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_MarkerUsedData_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1400dc360  bscore/BSTArray.inl:1146
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void AITimeStampArray::BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 4  /* sizeof(AITimeStamp) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1400dc3c0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(node, apArg);
        }
        else
        {
            BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveHead

// @f4 0x1400dc450  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveHead {
// BSSimpleList_SayOnceTopicInfos_RemoveHead: removes the first item of a simple list whose head node is kept in place: the second node's item and
// link move into the head, and that node is handed to the given deleter (with its context) or, without one, destroyed
// (BSSimpleList_SayOnceTopicInfos_dtor) and its memory returned to the heap. An empty list just clears the head's item. The list and its
// nodes are private stand-ins in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_SayOnceTopicInfos_dtor(ListNode* node);   // the node's destructor

struct SimpleList
{
    void BSSimpleList_SayOnceTopicInfos_RemoveHead(NodeDeleter deleter, void* context);

    ListNode head;
};

void SimpleList::BSSimpleList_SayOnceTopicInfos_RemoveHead(NodeDeleter apDeallocateFn, void* apArg)
{
    ListNode* second = head.next;
    if (second)
    {
        head.next = second->next;
        head.item = second->item;
        second->next = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(second, apArg);
        }
        else
        {
            BSSimpleList_SayOnceTopicInfos_dtor(second);
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        head.item = 0;
    }
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveHead

// @f4 0x1400dc4d0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc {

// A stand-in for BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier> (24 bytes, read from the page size).  src: reasoned
struct BSTTupleBSTTupleBSFixedStringBoolSubgraphIdentifierItem {
    uint8_t bytes[0x18];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBSTTupleBSFixedStringBoolSubgraphIdentifierItem, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x1400dc640  game/savegame/buffers/BGSSaveGameBuffer.h:98
namespace ns_BGSSaveGameBuffer_SaveData_NiColorA {
class NiColorA;
// addr: 0x1400dc640
// src: reasoned name -- save buffer raw write of a 16 byte block

struct Vec4
{
    float x, y, z, w;
};

struct Layout
{
    uint8_t pad[8];
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveGameBuffer : public Layout
{
public:
    void SaveDataEndian(const void* data, uint32_t size, uint32_t type, uint32_t meta);
    void SaveData16(const void* data, uint32_t size, uint32_t meta);
    void Put(Vec4 value, uint32_t size)
    {
        uint32_t next = position + size;
        if (next > capacity)
            ExpandBuffer(next);
        *reinterpret_cast<Vec4*>(buffer + position) = value;
        position = next;
    }

protected:
    void ExpandBuffer(uint32_t newSize);
};

void BGSSaveGameBuffer::SaveData16(const void* apData, uint32_t auiSize, uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == 16)
    {
        Put(*static_cast<const Vec4*>(apData), auiSize);
    }
    else
    {
        SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiColorA

// @f4 0x1400dc6b0  game/savegame/buffers/BGSSaveGameBuffer.h:89
namespace ns_BGSSaveGameBuffer_SaveData_int64 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t requiredSize);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* source, uint32_t sourceSize,
                             uint32_t valueSize, uint32_t flags);

// src: reasoned name from the eight-byte append and size conversion paths.
void AppendEightByteValue(void* buffer, const void* apData, uint32_t auiSize, uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == 8) {
        const uint64_t value = *static_cast<const uint64_t*>(apData);
        uint8_t* const fields = static_cast<uint8_t*>(buffer);
        uint32_t& size = *reinterpret_cast<uint32_t*>(fields + 0x14);
        const uint32_t newSize = size + auiSize;

        if (newSize > *reinterpret_cast<const uint32_t*>(fields + 0x10)) {
            BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
        }

        uint8_t* const data = *reinterpret_cast<uint8_t**>(fields + 0x08);
        *reinterpret_cast<uint64_t*>(data + size) = value;
        size = newSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(buffer, apData, auiSize, 8, aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_int64

// @f4 0x1400dc720  game/savegame/buffers/BGSSaveGameBuffer.h:90
namespace ns_BGSSaveGameBuffer_SaveData_uint64 {
struct BGSSaveGameBuffer {
    void* allocator;
    unsigned char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t requiredSize);
    void BGSSaveGameBuffer_SaveDataEndian(const void* source, uint32_t length, uint32_t alignment, uint32_t mode);
    void BGSSaveGameBuffer_SaveData_uint64(const void* source, uint32_t length, uint32_t mode);
};

void BGSSaveGameBuffer::BGSSaveGameBuffer_SaveData_uint64(const void* apData, uint32_t auiSize, uint32_t aiUnusuedMetaDataArg) {
    if (auiSize == sizeof(uint64_t)) {
        uint64_t value;
        memcpy(&value, apData, sizeof(value));
        const uint32_t nextSize = iBufferPosition + auiSize;
        if (nextSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(nextSize);
        memcpy(Buffer + iBufferPosition, &value, sizeof(value));
        iBufferPosition = nextSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(apData, auiSize, sizeof(uint64_t), aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_uint64

// @f4 0x1400dc7a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetAllocSize {
extern "C" bool BSTArrayBase_SetAllocSize(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    uint32_t capacity,
    uint32_t minimumCapacity,
    uint32_t itemSize);

// src: reasoned name
bool Reserve16ByteArrayStorage(BSTArrayHeapAllocator* storage, uint32_t aiAllocSize)
{
    const uint32_t capacity = storage->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(storage);
    return BSTArrayBase_SetAllocSize(
        reinterpret_cast<BSTArrayBase*>(storage + 1),
        allocator, capacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1400dc7e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTTuple_BSPointerHandle {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTTuple_BSPointerHandle

// @f4 0x1400dc820  bscore/BSTArray.inl:451
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetAllocSize {
struct SubGraphData;  // SubGraphData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>
struct SubGraphDataArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubGraphDataArraySmall112::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 112  /* sizeof(SubGraphData) */);
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetAllocSize

// @f4 0x1400dc860  bscore/BSTArray.inl:451
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetAllocSize {
struct SubgraphHandle;  // SubgraphHandle

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>
struct SubgraphHandleArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubgraphHandleArraySmall8::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(SubgraphHandle) */);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x1400dc8a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_ExtraDataObjects {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_ExtraDataObjects

// @f4 0x1400dc8e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetAllocSize {
struct BSFixedString;  // BSFixedString
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSFixedStringArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(BSFixedString) */);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1400dc940  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_3 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_ExtraDataObjects_3(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_3

// @f4 0x1400dca90  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_ExtraDataObjects_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds(table, entries);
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

// @f4 0x1400dcbe0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ExtraDataObjects(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSMagicShaderParticles(HashMap* map);

void BSTScatterTableBase_SetAtImpl_ExtraDataObjects_3(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ExtraDataObjects(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSMagicShaderParticles(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_3

// @f4 0x1400dcc70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ExtraDataObjects_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ExtraAnimSounds(HashMap* map);

void BSTScatterTableBase_SetAtImpl_ExtraDataObjects_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ExtraDataObjects_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ExtraAnimSounds(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_4

// @f4 0x1400dce00  bspathfinding/BSPathingSpline.h:176
namespace ns_BSPathingSpline_SetKeys_BSPathingSplineKey {
struct Arg2;
struct BSPathingSplineKey;

struct Memberc_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0xc];
	Memberc_Arg2 kc;
};

struct NiPoint3
{
	char data[0x8];
};

struct BSPathingSplineKey
{
	char pad00[0xc];
	NiPoint3 Tangent;
};

void BSPathingSpline_SetKeys_NiPoint3(unsigned __int64, BSPathingSplineKey*, void*, Arg2*, void*, unsigned char);

void BSPathingSpline_SetKeys_BSPathingSplineKey(unsigned __int64 auiArg0, BSPathingSplineKey* arKey1, Arg2* arKey2, bool ab3DSpace)
{
	BSPathingSpline_SetKeys_NiPoint3(auiArg0, arKey1, &arKey1->Tangent, arKey2, &arKey2->kc, (unsigned char)ab3DSpace);
}
}   // namespace ns_BSPathingSpline_SetKeys_BSPathingSplineKey

// @f4 0x1400dce30  bspathfinding/BSPathingSpline.h:188
namespace ns_BSPathingSpline_SetKeys_NiPoint3 {
struct NiPoint3 {
    float x, y, z;
    float PlanarLengthSquared() const { return x * x + y * y; }

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(scale * x, scale * y, scale * z);
    }
};

struct BSPathingSpline {
    NiPoint3 cubic, quadratic, linear, origin, displacement;
    float fOneOverDeltaSqrXYLength;
};

void BSPathingSpline_SetKeys_NiPoint3(BSPathingSpline& segment, const NiPoint3& arLocation1, const NiPoint3& arTangent1,
                   const NiPoint3& arLocation2, const NiPoint3& arTangent2, bool ab3DSpace)
{
    segment.cubic = arLocation1 * 2.0f;
    segment.cubic += arLocation2 * -2.0f;
    segment.cubic += arTangent1 * 1.0f;
    segment.cubic += arTangent2 * 1.0f;
    segment.quadratic = arLocation1 * -3.0f;
    segment.quadratic += arLocation2 * 3.0f;
    segment.quadratic += arTangent1 * -2.0f;
    segment.quadratic += arTangent2 * -1.0f;
    segment.linear = arTangent1;
    segment.origin = arLocation1;
    segment.displacement = arLocation2;
    segment.displacement -= arLocation1;

    if (ab3DSpace) {
        segment.fOneOverDeltaSqrXYLength = FLT_MAX;
        return;
    }
    const float lengthSquared = segment.displacement.PlanarLengthSquared();
    if (lengthSquared > 0.001f)
        segment.fOneOverDeltaSqrXYLength = 1.0f / lengthSquared;
    else
        segment.fOneOverDeltaSqrXYLength = FLT_MAX;
}
}   // namespace ns_BSPathingSpline_SetKeys_NiPoint3

// @f4 0x1400dd160  bscore/BSTArray.inl:380
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize {
struct IntegerArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void Clear()
    {
        if (entries)
            count = 0;
    }

    bool BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t requested);
};

bool BSTArrayHeapAllocator_Allocate(IntegerArray* array, uint32_t capacity, uint32_t stride);
bool BSTArrayHeapAllocator_Reallocate(IntegerArray* array, uint32_t capacity, uint32_t count,
                   uint32_t insertAt, uint32_t insertCount, uint32_t stride);

bool IntegerArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == count)
    {
        success = aiNewSize == count;
    }
    else if (aiNewSize > capacity)
    {
        success = capacity == 0
            ? BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(*entries))
            : BSTArrayHeapAllocator_Reallocate(this, aiNewSize, count, 0, 0, sizeof(*entries));
    }

    if (success)
        count = aiNewSize;
    return success;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd1f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_float_BSTArrayHeapAllocator_SetSize {
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FloatArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 4  /* sizeof(float) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 4  /* sizeof(float) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd280  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_SetSize {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSKeywordPtrArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(BGSKeyword*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BGSKeyword*));
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_SetSize

// @f4 0x1400dd310  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSKeyword_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd3a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetSize {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd430  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSFixedString {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<BSFixedString, BSFixedString> StringPair;

// src: PC_PDB_2019 0x1400dd430
template <>
bool BSTArray<StringPair, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            StringPair* it = (StringPair*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~StringPair();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(StringPair));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(StringPair));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSFixedString

// @f4 0x1400dd530  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_SetSize {
class TESQuest;
class BGSRefAlias;
class TESPackage;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

struct BGSRefAliasInstanceData
{
    ~BGSRefAliasInstanceData() {}

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

void BSTArray_ConstructDefaultItems_BGSRefAliasInstanceData(void* apArray, unsigned int auiStart, unsigned int auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    void Clear()
    {
        if (data != 0)
        {
            DestructItems(0, size);
            size = 0;
        }
    }

    bool SetSize(unsigned int aiNewSize);
};

// src: PC_PDB_2019 0x1400dd530
template <>
bool BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bSuccess = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == size)
    {
        bSuccess = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bSuccess = Allocate(aiNewSize, sizeof(BGSRefAliasInstanceData));
            else
                bSuccess = Reallocate(aiNewSize, size, 0, 0, sizeof(BGSRefAliasInstanceData));

            if (bSuccess)
                BSTArray_ConstructDefaultItems_BGSRefAliasInstanceData(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_BGSRefAliasInstanceData(this, size, aiNewSize - size);
        }
    }

    if (bSuccess)
        size = aiNewSize;

    return bSuccess;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd5d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_SetSize {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        clear();
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(uint64_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<uint64_t*>(data) + size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        ConstructRange(reinterpret_cast<uint64_t*>(data) + size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd6c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_SetSize {
extern "C" {
bool __fastcall BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize, uint32_t localBytes);
bool __fastcall BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize, uint32_t localBytes);
void __fastcall BSTArray_ConstructDefaultItems_ExtraLinkedRef(void* arr, uint32_t start, uint32_t count);
}

struct Arr {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        uint8_t localBuf[0x10];
        void* heapData;
    };
    uint32_t uiSize;

    void* GetData() { return local ? localBuf : heapData; }


    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1400dd6c0
bool Arr::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            uiSize = 0;
        }
    } else if (aiNewSize == uiSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTSmallArrayHeapAllocatorCore_Allocate(this, aiNewSize, 0x10, 0x10);
            } else {
                bResult = BSTSmallArrayHeapAllocatorCore_Reallocate(this, aiNewSize, uiSize, 0, 0, 0x10, 0x10);
            }
            if (bResult) {
                BSTArray_ConstructDefaultItems_ExtraLinkedRef(this, uiSize, aiNewSize - uiSize);
            }
        } else if (aiNewSize >= uiSize) {
            BSTArray_ConstructDefaultItems_ExtraLinkedRef(this, uiSize, aiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x1400dd780  bscore/BSTArray.inl:380
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetSize {
namespace bst_ss {

struct SmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[14];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? inlineData : heapData;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7FFFFFFFu;
    }
};

struct Arr {
    SmallAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss

extern "C" bool BSTSmallArrayHeapAllocatorCore_Allocate(bst_ss::SmallAlloc* alloc, uint32_t count, uint32_t itemSize, uint32_t inlineBytes);
extern "C" bool BSTSmallArrayHeapAllocatorCore_Reallocate(bst_ss::SmallAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t inlineBytes);
extern "C" void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_ConstructDefaultItems_SubGraphData(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetSize(bst_ss::Arr* self, uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (self->alloc.Data()) {
            BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (aiNewSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        uint32_t cap = self->alloc.Capacity();
        if (aiNewSize > cap) {
            if (cap == 0) {
                ok = BSTSmallArrayHeapAllocatorCore_Allocate(&self->alloc, aiNewSize, 112, 112);
            } else {
                ok = BSTSmallArrayHeapAllocatorCore_Reallocate(&self->alloc, aiNewSize, oldSize, 0, 0, 112, 112);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems_SubGraphData(self, self->base.size, aiNewSize - self->base.size);
            }
        } else if (aiNewSize < oldSize) {
            BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(self, aiNewSize, oldSize - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_SubGraphData(self, oldSize, aiNewSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetSize

// @f4 0x1400dd860  bscore/BSTArray.inl:380
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetSize {
// src: PC_PDB_2019 0x1400dd860


class BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(unsigned int auiCount, unsigned int auiItemSize, unsigned int auiAlignment);
    bool Reallocate(unsigned int auiMinCount, unsigned int auiFrontCount, unsigned int auiShiftCount,
                    unsigned int auiBackCount, unsigned int auiItemSize, unsigned int auiAlignment);

    // The block: the inline buffer while the flag bit is set, else the heap pointer.
    void* QBuffer() { return (uiCapacityAndFlags & 0x80000000) ? (void*)&pHeap : pHeap; }

    uint32_t uiCapacityAndFlags;
    void* pHeap;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
};

// Resizes the array, growing the block when needed and default-constructing new items.
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (QBuffer())
            size = 0;
    } else {
        unsigned int uiOldSize = size;
        if (aiNewSize == uiOldSize) {
            bResult = true;
        } else {
            unsigned int uiCapacity = uiCapacityAndFlags & 0x7fffffff;
            if (aiNewSize > uiCapacity) {
                if (uiCapacity == 0)
                    bResult = Allocate(aiNewSize, 8, 8);
                else
                    bResult = Reallocate(aiNewSize, uiOldSize, 0, 0, 8, 8);
                if (!bResult)
                    goto done;
                ConstructDefaultItems(size, aiNewSize - size);
            } else if (aiNewSize >= uiOldSize) {
                ConstructDefaultItems(uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    size = aiNewSize;
done:
    return bResult;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x1400dd920  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize {
struct StringArray
{
    StringHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;
};

void BSFixedString_dtor(StringHandle* handle);
bool BSTArrayHeapAllocator_Allocate(StringArray* array, uint32_t capacity, uint32_t stride);
bool BSTArrayHeapAllocator_Reallocate(StringArray* array, uint32_t capacity, uint32_t used,
                  uint32_t alignment, uint32_t allocationFlags, uint32_t stride);
void BSTArray_BSFixedString_BSTArrayHeapAllocator_DestructItems(StringArray* array, uint32_t start, uint32_t count);
void BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems(StringArray* array, uint32_t start, uint32_t count);


bool BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize(StringArray* array, uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        StringHandle* entry = array->entries;
        if (entry)
        {
            const uint32_t size = array->size;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    BSFixedString_dtor(entry);
                    ++entry;
                } while (--remaining);
            }
            array->size = 0;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (aiNewSize == size)
        {
            success = aiNewSize == size;
        }
        else
        {
            const uint32_t capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                success = capacity == 0
                    ? BSTArrayHeapAllocator_Allocate(array, aiNewSize, sizeof(StringHandle))
                    : BSTArrayHeapAllocator_Reallocate(array, aiNewSize, size, 0, 0, sizeof(StringHandle));
                if (!success)
                    goto finish;
                BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems(array, array->size, aiNewSize - array->size);
            }
            else if (aiNewSize < size)
            {
                BSTArray_BSFixedString_BSTArrayHeapAllocator_DestructItems(array, aiNewSize, size - aiNewSize);
            }
            else
            {
                BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems(array, size, aiNewSize - size);
            }
        }
    }
    array->size = aiNewSize;

finish:
    return success;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dda10  bscore/BSTArray.inl:380
namespace ns_BSTArray_bool_BSScrapArrayAllocator_SetSize {
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BoolArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 1  /* sizeof(bool) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 1  /* sizeof(bool) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_SetSize

// @f4 0x1400ddb50  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Swap(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Swap

// @f4 0x1400ddb90  bscore/BSTArray.inl:1300
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap {
struct Element
{
    uint64_t a;
    uint64_t b;
};

void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint64_t size);

struct SmallArray
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    union
    {
        Element* external;
        Element internal;
    };                                  // 0x08

    Element* GetData() { return isLocal ? &internal : external; }

    void BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap(uint32_t first, uint32_t second);
};

void SmallArray::BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap(uint32_t aiIndex1, uint32_t aiIndex2)
{
    Element temp;
    BSTArrayInternal_SwapElements(GetData() + aiIndex1, GetData() + aiIndex2, &temp, sizeof(Element));
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap

// @f4 0x1400ddbe0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_BGSKeyword_bool_16_Swap {
struct Record
{
    uint8_t unknown000[0x10];
};

void BSTArrayInternal_SwapElements(void* object, void* source, Record* record, uint32_t size);

void BSTArrayInternal_SwapItems_BSTTuple_BGSKeyword_bool_16_Swap(void* apItem1, void* apItem2)
{
    Record tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_BGSKeyword_bool_16_Swap

// @f4 0x1400ddc00  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_ExtraLinkedRef_LinkedRef_16_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_ExtraLinkedRef_LinkedRef_16_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[16];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ExtraLinkedRef_LinkedRef_16_Swap

// @f4 0x1400ddd10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpBodyId_clearAndDeallocate {


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hknpBodyId>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hknpBodyId)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpBodyId_clearAndDeallocate

// @f4 0x1400ddd70  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpBodyId_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int32_t elementSize);

// src: reasoned name
void AppendHavokArrayDword(void* array, void* alloc, const uint32_t* t)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    int32_t& size = *reinterpret_cast<int32_t*>(storage + 8);
    const int32_t capacity = *reinterpret_cast<const int32_t*>(storage + 12) & 0x3fffffff;

    if (size == capacity)
        hkArrayUtil_reserveMore(alloc, array, sizeof(*t));

    uint32_t* destination = *reinterpret_cast<uint32_t**>(storage) + size;
    if (destination)
        *destination = *t;

    ++size;
}
}   // namespace ns_hkArrayBase_hknpBodyId_pushBack

// @f4 0x1400de070  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin {
struct StorageBlock
{
    uint8_t data[0xe00];
    StorageBlock* next;
};

struct Cursor
{
    const uint8_t* position;
    const StorageBlock* block;

    explicit Cursor(const uint8_t* end) : position(end), block(0) {}
    Cursor(const uint8_t* start, const StorageBlock* storage) : position(storage ? start : 0), block(storage) {}
};

struct SegmentedStorage
{
    void* allocator;
    StorageBlock* firstBlock;
    StorageBlock* writeBlock;
    StorageBlock* lastBlock;
    size_t size;
    uint8_t* end;
    uint8_t* begin;

    Cursor BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin() const;
};


inline const uint8_t* EndPosition(const StorageBlock* lastBlock, const uint8_t* position)
{
    if (lastBlock && position >= lastBlock->data + sizeof(lastBlock->data) && lastBlock->next)
        position = lastBlock->next->data;
    return position;
}

Cursor SegmentedStorage::BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin() const
{
    return begin == end ? Cursor(EndPosition(lastBlock, end)) : Cursor(begin, firstBlock);
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1400de0e0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_begin {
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
Cursor* BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1400de170  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpBodyId_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400de610  Havok/physics/physics/dynamics/world/hknpWorld.inl:228
namespace ns_hknpWorld_getMotion {
// addr: 0x1400de610
// src: reasoned name -- read-locked motion lookup by motion id


struct hknpMotionId {
    int32_t m_value;
};

struct hknpThreadSafetyCheck {
    char pad[1];
};

extern "C" {
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check) throw();
}

struct ReadAccessGuard {
    hknpThreadSafetyCheck& check;

    ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard& operator=(const ReadAccessGuard&);
};

struct hknpWorld {
    char pad000[0xe0];
    hknpMotion* m_motionManager_m_motions_m_data;
    char pad0e8[0x690 - 0xe8];
    mutable hknpThreadSafetyCheck safetyCheck;

    const hknpMotion& hknpWorld_getMotion(hknpMotionId id) const;
};

const hknpMotion& hknpWorld::hknpWorld_getMotion(hknpMotionId motionId) const
{
    ReadAccessGuard guard(safetyCheck);
    return m_motionManager_m_motions_m_data[motionId.m_value];
}
}   // namespace ns_hknpWorld_getMotion

// @f4 0x1400de700  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_pushBack {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ValueArray
{
    uint32_t* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, ValueArray* array, uint32_t elementSize);

void hkArray_hknpBodyId_hkContainerHeapAllocator_pushBack(ValueArray* array, const uint32_t& e)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(e));

    new (array->entries + array->size) uint32_t(e);
    ++array->size;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_pushBack

// @f4 0x1429a6130  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects

// @f4 0x1429a6160  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataObjects(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a6170  shared/extradata/ExtraDataObjects.cpp:4002
extern uint32_t ExtraLargeRefOwnerCells_Lock_uiLockCount;

void init_ExtraLargeRefOwnerCells_Lock()
{
    ExtraLargeRefOwnerCells_Lock_uiLockCount = 0;
}

// @f4 0x1429a6180  shared/extradata/ExtraDataObjects.cpp:3962
namespace ns_init_ExtraPromotedRef_Lock {
extern uint32_t ExtraPromotedRef_Lock_uiLockCount;

void init_ExtraPromotedRef_Lock()
{
    ExtraPromotedRef_Lock_uiLockCount = 0;
}
}   // namespace ns_init_ExtraPromotedRef_Lock

// @f4 0x1429a6190  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects

// @f4 0x1429a61a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataObjects {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataObjects();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataObjects()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataObjects

// @f4 0x1429a61b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects

// @f4 0x1429a61c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects

// @f4 0x1429a61d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects

// @f4 0x1429a61e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects

// @f4 0x1429a61f0  shared/extradata/ExtraDataObjects.cpp:6463
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char BreakableFXManager_ActiveBreakableFXA[];
extern unsigned char BreakableFXManager_ActiveBreakableFXA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BreakableFXManager_ActiveBreakableFXA();

void init_BreakableFXManager_ActiveBreakableFXA()
{
    BSTArrayHeapAllocator_ctor(BreakableFXManager_ActiveBreakableFXA);
    BSTArrayBase_ctor(BreakableFXManager_ActiveBreakableFXA_iSize);
    atexit_atonexit(atexit_BreakableFXManager_ActiveBreakableFXA);
}

// @f4 0x1429a6220  shared/extradata/ExtraDataObjects.cpp:6428
namespace ns_init_BreakableFXManager_ActiveFXLock {
void atexit_BreakableFXManager_ActiveFXLock();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BreakableFXManager_ActiveFXLock()
{
    return atexit_atonexit(atexit_BreakableFXManager_ActiveFXLock);
}
}   // namespace ns_init_BreakableFXManager_ActiveFXLock

// @f4 0x1429a6230  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float DEG_15_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_DEG_15_ExtraDataObjects()
{
    DEG_15_ExtraDataObjects = DEG_1_ExtraDataObjects * 15.0f;
}
}   // namespace ns_init_DEG_15_ExtraDataObjects

// @f4 0x1429a6250  bscore/bscoremath.h:56
namespace ns_init_DEG_180_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float DEG_180_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_DEG_180_ExtraDataObjects()
{
    DEG_180_ExtraDataObjects = DEG_1_ExtraDataObjects * 180.0f;
}
}   // namespace ns_init_DEG_180_ExtraDataObjects

// @f4 0x1429a6270  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ExtraDataObjects {
extern float DEG_TO_RAD_ExtraDataObjects;
extern float DEG_1_ExtraDataObjects;

void init_DEG_1_ExtraDataObjects()
{
    DEG_1_ExtraDataObjects = DEG_TO_RAD_ExtraDataObjects;
}
}   // namespace ns_init_DEG_1_ExtraDataObjects

// @f4 0x1429a6290  bscore/bscoremath.h:52
namespace ns_init_DEG_90_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float DEG_90_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_DEG_90_ExtraDataObjects()
{
    DEG_90_ExtraDataObjects = DEG_1_ExtraDataObjects * 90.0f;
}
}   // namespace ns_init_DEG_90_ExtraDataObjects

// @f4 0x1429a62b0  shared/extradata/ExtraDataObjects.cpp:6142
namespace ns_init_ExtraObjectBreakableNS_DestructionNodeNameSC {
struct BSFixedString;
extern BSFixedString DestructionNodeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ExtraObjectBreakableNS_DestructionNodeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "DestructionNode" string and schedules its release.  src: STRING "DestructionNode"
int init_ExtraObjectBreakableNS_DestructionNodeNameSC()
{
    BSFixedString_ctor_char(&DestructionNodeNameSC, "DestructionNode");
    return atexit_atonexit(atexit_ExtraObjectBreakableNS_DestructionNodeNameSC);
}
}   // namespace ns_init_ExtraObjectBreakableNS_DestructionNodeNameSC

// @f4 0x1429a62e0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataObjects {
extern unsigned char EmptyIdentifierSC_ExtraDataObjects[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataObjects()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ExtraDataObjects, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataObjects

// @f4 0x1429a62f0  shared/extradata/ExtraDataObjects.cpp:6477
namespace ns_init_BreakableFXManager_LoadedBreakableFXMap {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// Registers the table's teardown routine.  src: traced callee
extern "C" void atexit_atonexit(void* routine);
extern "C" char atexit_BreakableFXManager_LoadedBreakableFXMap[];

// The shared table counters and its bucket array.  src: reasoned name
extern "C" uint32_t BreakableFXManager_LoadedBreakableFXMap_uiSize;
extern "C" uint32_t BreakableFXManager_LoadedBreakableFXMap_uiFree;
extern "C" uint32_t BreakableFXManager_LoadedBreakableFXMap_uiLastFree;
extern "C" void* BreakableFXManager_LoadedBreakableFXMap_pTable;

// One hash bucket: a key, the stored value and the chain link.  src: reasoned name
struct Bucket {
    uint32_t key;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t value;    // +0x08
    Bucket* next;      // +0x10
};

// Initialises the shared hash table: picks the bucket count, publishes it and
// clears every bucket's chain link.  src: reasoned name
void init_BreakableFXManager_LoadedBreakableFXMap()
{
    // Grow the bucket count to 0x100, stopping early when the shift budget
    // runs out.  src: reasoned name
    uint32_t count = 1;
    uint32_t remaining = 0x1f;
    for (;;) {
        uint32_t stopped = remaining--;
        if (stopped == 0)
            break;
        count += count;
        if (count < 0x100)
            continue;
        break;
    }

    BreakableFXManager_LoadedBreakableFXMap_uiSize = count;
    BreakableFXManager_LoadedBreakableFXMap_uiFree = count;
    BreakableFXManager_LoadedBreakableFXMap_uiLastFree = count;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Bucket* buckets = static_cast<Bucket*>(
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(count * sizeof(Bucket), 0, false));
    BreakableFXManager_LoadedBreakableFXMap_pTable = buckets;

    if (buckets != NULL) {
        uint32_t left = BreakableFXManager_LoadedBreakableFXMap_uiSize;
        if (left != 0) {
            Bucket* bucket = buckets;
            do {
                bucket->next = NULL;
                ++bucket;
            } while (--left);
        }
    }

    atexit_atonexit(atexit_BreakableFXManager_LoadedBreakableFXMap);
}
}   // namespace ns_init_BreakableFXManager_LoadedBreakableFXMap

// @f4 0x1429a63a0  shared/extradata/ExtraDataObjects.cpp:4204
namespace ns_init_fAttachedArrowAgeMax {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fAttachedArrowAgeMax;
void SettingDestructor_fAttachedArrowAgeMax();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fAttachedArrowAgeMax"
void InitGameSetting_fAttachedArrowAgeMax()
{
    GameSettingCollection::Register(&fAttachedArrowAgeMax, 30.0f);
    atexit_atonexit(SettingDestructor_fAttachedArrowAgeMax);
}
}   // namespace ns_init_fAttachedArrowAgeMax

// @f4 0x1429a6410  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ExtraDataObjects;
extern float fBS2HkScaleSC_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ExtraDataObjects()
{
    fBS2HkScaleSC_ExtraDataObjects = 1.0f / fHk2BSScaleSC_ExtraDataObjects;
}

// @f4 0x1429a6430  shared/extradata/ExtraDataObjects.cpp:6422
namespace ns_init_BreakableFXManager_fBreakableFXExpireTimeSec {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting BreakableFXManager_fBreakableFXExpireTimeSec;
void DestroyINISetting_fBreakableFXExpireTimeSec_Breakables();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBreakableFXExpireTimeSec:Breakables"
void InitINISetting_fBreakableFXExpireTimeSec_Breakables()
{
    INISettingCollection::Register(&BreakableFXManager_fBreakableFXExpireTimeSec, 2.5f);
    atexit_atonexit(DestroyINISetting_fBreakableFXExpireTimeSec_Breakables);
}
}   // namespace ns_init_BreakableFXManager_fBreakableFXExpireTimeSec

// @f4 0x1429a64a0  shared/extradata/ExtraDataObjects.cpp:6425
namespace ns_init_BreakableFXManager_fBreakableFXStopTimeSec {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting BreakableFXManager_fBreakableFXStopTimeSec;
void DestroyINISetting_fBreakableFXStopTimeSec_Breakables();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBreakableFXStopTimeSec:Breakables"
void InitINISetting_fBreakableFXStopTimeSec_Breakables()
{
    INISettingCollection::Register(&BreakableFXManager_fBreakableFXStopTimeSec, 1.0f);
    atexit_atonexit(DestroyINISetting_fBreakableFXStopTimeSec_Breakables);
}
}   // namespace ns_init_BreakableFXManager_fBreakableFXStopTimeSec

// @f4 0x1429a6a50  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataObjects {
extern float DEG_15_ExtraDataObjects;
extern float fMaxAngleToConsiderForwardC_ExtraDataObjects;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataObjects()
{
    fMaxAngleToConsiderForwardC_ExtraDataObjects = DEG_15_ExtraDataObjects;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataObjects

// @f4 0x1429a6a70  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects {
extern float DEG_15_ExtraDataObjects;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects = DEG_15_ExtraDataObjects;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects

// @f4 0x1429a6b00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float fSmallAngleS_ExtraDataObjects;

void init_Movement_Constants_fSmallAngleS_ExtraDataObjects()
{
    fSmallAngleS_ExtraDataObjects = DEG_1_ExtraDataObjects;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ExtraDataObjects

// @f4 0x1429a6b20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float fSmallAngleSpeedS_ExtraDataObjects;

void init_Movement_Constants_fSmallAngleSpeedS_ExtraDataObjects()
{
    fSmallAngleSpeedS_ExtraDataObjects = DEG_1_ExtraDataObjects;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExtraDataObjects

// @f4 0x1429a7680  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ExtraDataObjects {
extern "C" float fBS2HkScaleSC_ExtraDataObjects;
extern "C" float vBS2HkScaleSC_ExtraDataObjects;
extern "C" float vBS2HkScaleSC_m128_f32_1_ExtraDataObjects;
extern "C" float vBS2HkScaleSC_m128_f32_2_ExtraDataObjects;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_ExtraDataObjects()
{
    float v = fBS2HkScaleSC_ExtraDataObjects;
    vBS2HkScaleSC_ExtraDataObjects = v;
    vBS2HkScaleSC_m128_f32_1_ExtraDataObjects = v;
    vBS2HkScaleSC_m128_f32_2_ExtraDataObjects = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ExtraDataObjects

// @f4 0x1429a76b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ExtraDataObjects {
extern "C" float fHk2BSScaleSC_ExtraDataObjects;
extern "C" float vHk2BSScaleSC_ExtraDataObjects;
extern "C" float vHk2BSScaleSC_m128_f32_1_ExtraDataObjects;
extern "C" float vHk2BSScaleSC_m128_f32_2_ExtraDataObjects;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_ExtraDataObjects()
{
    float v = fHk2BSScaleSC_ExtraDataObjects;
    vHk2BSScaleSC_ExtraDataObjects = v;
    vHk2BSScaleSC_m128_f32_1_ExtraDataObjects = v;
    vHk2BSScaleSC_m128_f32_2_ExtraDataObjects = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ExtraDataObjects

// @f4 0x142b544a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects

// @f4 0x142b54500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataObjects

// @f4 0x142b54510
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataObjects()
{
}

// @f4 0x142b54520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataObjects

// @f4 0x142b54530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataObjects

// @f4 0x142b54540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataObjects

// @f4 0x142b54550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataObjects

// @f4 0x142b54560
namespace ns_atexit_BreakableFXManager_ActiveBreakableFXA {
// Global array storage and its element count.
extern "C" {
extern BSTArrayHeapAllocator BreakableFXManager_ActiveBreakableFXA;
extern uint32_t BreakableFXManager_ActiveBreakableFXA_iSize;
void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t, uint32_t count);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
}

// Tears down the global array and frees its block.
void atexit_BreakableFXManager_ActiveBreakableFXA()
{
    if (BreakableFXManager_ActiveBreakableFXA.data)
    {
        BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems(&BreakableFXManager_ActiveBreakableFXA, 0, BreakableFXManager_ActiveBreakableFXA_iSize);
        BreakableFXManager_ActiveBreakableFXA.Deallocate();
        BreakableFXManager_ActiveBreakableFXA_iSize = 0;
    }
    BSTArrayBase_dtor(&BreakableFXManager_ActiveBreakableFXA_iSize);
    BSTArrayHeapAllocator_dtor(&BreakableFXManager_ActiveBreakableFXA);
}
}   // namespace ns_atexit_BreakableFXManager_ActiveBreakableFXA

// @f4 0x142b545c0
namespace ns_atexit_BreakableFXManager_ActiveFXLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BreakableFXManager_ActiveFXLock()
{
}
}   // namespace ns_atexit_BreakableFXManager_ActiveFXLock

// @f4 0x142b545d0
namespace ns_atexit_ExtraObjectBreakableNS_DestructionNodeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DestructionNodeNameSC;
void BSFixedString_dtor(void *object);

void atexit_ExtraObjectBreakableNS_DestructionNodeNameSC() { BSFixedString_dtor(&DestructionNodeNameSC); }
}   // namespace ns_atexit_ExtraObjectBreakableNS_DestructionNodeNameSC

// @f4 0x142b545e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BreakableFXManager_LoadedBreakableFXMap_at_8;
void BSTScatterTableBase_dtor_BSMagicShaderParticles(void *object);

void atexit_BreakableFXManager_LoadedBreakableFXMap() { BSTScatterTableBase_dtor_BSMagicShaderParticles(&BreakableFXManager_LoadedBreakableFXMap_at_8); }

// @f4 0x142b545f0
namespace ns_atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_TextPairParserFunc_operator_TokenTag;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag() { BSFixedString_dtor(&anonymous_namespace_TextPairParserFunc_operator_TokenTag); }
}   // namespace ns_atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag

// @f4 0x142b54600
namespace ns_atexit_fAttachedArrowAgeMax {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct LoggerStub
{
    virtual void v0();
    virtual void Add();
    virtual void AddSetting(void *setting);
};
extern "C" LoggerStub *SettingT_GameSettingCollection_pCollection;

// src: STRING "fAttachedArrowAgeMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fAttachedArrowAgeMax;

void SettingDestructor_fAttachedArrowAgeMax()
{
    fAttachedArrowAgeMax = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->AddSetting(&fAttachedArrowAgeMax);

    Setting_dtor(&fAttachedArrowAgeMax);
}
}   // namespace ns_atexit_fAttachedArrowAgeMax

// @f4 0x142b54640
namespace ns_atexit_BreakableFXManager_fBreakableFXExpireTimeSec {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fBreakableFXExpireTimeSec:Breakables".
extern SettingT<INISettingCollection> BreakableFXManager_fBreakableFXExpireTimeSec;

// Exit-time destructor of the INI setting "fBreakableFXExpireTimeSec:Breakables".  src: STRING "fBreakableFXExpireTimeSec:Breakables" (the setting's key)
void DestroyINISetting_fBreakableFXExpireTimeSec_Breakables()
{
    BreakableFXManager_fBreakableFXExpireTimeSec.~SettingT();
}
}   // namespace ns_atexit_BreakableFXManager_fBreakableFXExpireTimeSec

// @f4 0x142b54680
namespace ns_atexit_BreakableFXManager_fBreakableFXStopTimeSec {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fBreakableFXStopTimeSec:Breakables".
extern SettingT<INISettingCollection> BreakableFXManager_fBreakableFXStopTimeSec;

// Exit-time destructor of the INI setting "fBreakableFXStopTimeSec:Breakables".  src: STRING "fBreakableFXStopTimeSec:Breakables" (the setting's key)
void DestroyINISetting_fBreakableFXStopTimeSec_Breakables()
{
    BreakableFXManager_fBreakableFXStopTimeSec.~SettingT();
}
}   // namespace ns_atexit_BreakableFXManager_fBreakableFXStopTimeSec

// @f4 0x142b55180
namespace ns_atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char supportNodeName;
void BSFixedString_dtor(void *object);

void atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName() { BSFixedString_dtor(&supportNodeName); }
}   // namespace ns_atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName
