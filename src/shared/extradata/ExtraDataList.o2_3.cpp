// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/SubgraphHandle.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "fields/BSExtraData.h"
#include "types/TESFaction.h"
#include "TESForm.h"
#include "types/OcclusionPlaneLinkedRefData.h"
#include "types/PatrolRefData.h"
#include "types/PortalLinkedRefData.h"
#include "types/RoomRefData.h"

// @f4 0x1400b5a30  bscore/BSTScatterTable.h:370
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}

// @f4 0x1400b5bd0  bscore/bstbtree.h:291
struct BTreeNode
{
    uint32_t key;
    uint8_t unk04[0x1c];
    BTreeNode* child;
    void* value;
    uint8_t unk30[0x38];
    uint32_t count;
    uint8_t unk6C[0x14];
};

struct BTreeSplit
{
    uint32_t key;
    void* value;
};

struct BTreeInsertResult
{
    bool* found;
    int32_t added;
};

class BTree
{
public:
    void* unk00;
    int32_t size;
    int32_t allocated;
    BTreeNode* root;
    BTreeNode* freeList;

    BTreeNode* AllocateNode();
    bool BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList_2(void* key, void* value);
};

extern BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
extern bool BSTBTreePolicy_InsertEntry_ExtraDataList(BTree* tree, BTreeNode* node, int32_t* split, BTreeSplit* promoted, void* key, void* value,
                          BTreeInsertResult* result, bool replace);

inline BTreeNode* BTree::AllocateNode()
{
    BTreeNode* node = freeList;
    if (node)
    {
        freeList = node->child;
    }
    else
    {
        node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(BTreeNode));
        allocated += 8;
    }
    return node;
}

bool BTree::BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList_2(void* key, void* value)
{
    if (!root)
    {
        BTreeNode* node = AllocateNode();
        node->count = 0;
        root = node;
        node->child = nullptr;
    }
    BTreeNode* oldRoot = root;
    BTreeSplit promoted;
    promoted.key = 0;
    promoted.value = nullptr;
    int32_t split = 0;
    bool found;
    BTreeInsertResult result;
    result.found = &found;
    result.added = 1;
    bool inserted = BSTBTreePolicy_InsertEntry_ExtraDataList(this, oldRoot, &split, &promoted, key, value, &result, true);
    if (split)
    {
        BTreeNode* node = AllocateNode();
        node->count = 1;
        node->child = oldRoot;
        node->key = promoted.key;
        node->value = promoted.value;
        root = node;
    }
    size += result.added;
    return inserted;
}

// @f4 0x1400b5d00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct FormIdEntry
{
    uint32_t id;
    FormIdEntry* next;
};

struct FormIdSet;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(FormIdSet* set, FormIdEntry* buckets, uint32_t hash,
                   const uint32_t& id, void* insertionContext, bool* inserted);
void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(FormIdSet* set);

struct FormIdSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;

    void BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const uint32_t& id, void* insertionContext);
};

void FormIdSet::BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const uint32_t& aKey, void* aValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, aKey, 0);
    uint32_t hash = hashOutput;
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(this, buckets, hash, aKey, aValue, &functor))
        BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400b5df0  game/magic/MagicCaster.h:189
class MagicCaster;

// src: RTTI and CommonLibF4, MagicCaster::SetDualCasting, slot 0x18.
extern "C" void MagicCaster_SetDualCasting(MagicCaster*, bool)
{
}

// @f4 0x1400b5e00  shared/extradata/ExtraDataObjects.h:2918
// A record whose status word sits at 0x30.
struct StatusRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t status;                 // 0x30
};

// Sets the record's status word.
void ExtraMissingRefIDs_SetEnableParentID(StatusRecord* record, uint32_t status)
{
    record->status = status;
}

// @f4 0x1400b5e10  shared/extradata/ExtraDataObjects.h:4103
namespace ns_ExtraEssentialProtected_SetEssential {
// Stand-in for the owner class until include/ defines it.
struct ExtraEssentialProtected {
    uint8_t unknown0[24];
    bool Essential;
    void SetEssential(bool value);
};

// Stores the incoming value into the object's field.
void ExtraEssentialProtected::SetEssential(bool aStatus) { Essential = aStatus; }
}   // namespace ns_ExtraEssentialProtected_SetEssential

// @f4 0x1400b5e20  shared/extradata/ExtraDataList.h:739
namespace ns_BSExtraData_SetExtraType {
// Stand-in for the owner class until include/ defines it.
struct BSExtraData {
    uint8_t unknown0[18];
    bool cEtype;
    void SetExtraType(bool value);
};

// Stores the incoming value into the object's field.
void BSExtraData::SetExtraType(bool acType) { cEtype = acType; }
}   // namespace ns_BSExtraData_SetExtraType

// @f4 0x1400b5e30  shared/extradata/ExtraDataObjects.h:3202
struct Flags18 { char pad[0x18]; uint32_t flags; };
void SetFlagMask(Flags18* s, uint32_t mask, bool set) { if (set) s->flags |= mask; else s->flags &= ~mask; }

// @f4 0x1400b5e40  shared/extradata/ExtraDataList.h:749
void BSExtraData_SetFlags(int64_t self,uint16_t ausFlags,char abTF)
{
  ((fields::BSExtraData *)self)->usFlags = abTF != '\0'
    ? (((fields::BSExtraData *)self)->usFlags | ausFlags)
    : (((fields::BSExtraData *)self)->usFlags & ~ausFlags);
  return;
}

// @f4 0x1400b5e60  shared/extradata/MapMarkerData.h:172
// Stand-in for the owner class until include/ defines it.
struct MapMarkerData {
    uint8_t unknown0[16];
    bool cFlags;
    void SetFlags(bool value);
};

// Stores the incoming value into the object's field.
void MapMarkerData::SetFlags(bool value) { cFlags = value; }

// @f4 0x1400b5e70  game/savegame/buffers/BGSSaveFormBuffer.h:46
struct BGSSaveFormBuffer {
    uint64_t unk00;
    uint64_t Buffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* pForm;
    void SetForm(TESForm* value);
};

void BGSSaveFormBuffer::SetForm(TESForm* value) {
    pForm = value;
}

// @f4 0x1400b5e80  bscore/bstbtree.h:188
struct Src {
    unsigned int a;          // 0
    unsigned int unk04;      // 4
    unsigned long long b;    // 8
};

struct Self {
    unsigned int arrA[8];            // 0x0
    unsigned long long arrB[8];      // 0x20
};

void BSTBTreePolicy_Node_SetFromAccum_BSPointerHandle(Self* self, unsigned int index, Src* src)
{
    unsigned int* p = &self->arrA[index];
    if (p)
        *p = src->a;
    self->arrB[index + 1] = src->b;
}

// @f4 0x1400b5ea0  shared/tesforms/world/TESObjectREFR.h:2100
void TESForm_SetInGameFormFlags(unsigned __int64, unsigned int, unsigned int);

void TESObjectREFR_SetHasAttachData(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	TESForm_SetInGameFormFlags(auiArg0, 4, (unsigned char)auiArg1);
}

// @f4 0x1400b5eb0  shared/extradata/ExtraDataObjects.h:1157
namespace ns_ExtraEnableStateParent_SetInverse {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit zero according to the supplied Boolean.
void SetFirstFlag(Record* record, bool abVal)
{
    if (abVal)
        record->flags |= 1;
    else
        record->flags &= 0xfe;
}
}   // namespace ns_ExtraEnableStateParent_SetInverse

// @f4 0x1400b5ec0  bscore/BSSimpleList.inl:62
// src: reasoned - copies the source integer only when it is nonzero.
void CopyNonzeroInteger(unsigned int* destination, const unsigned int* source)
{
    if (*source != 0)
        *destination = *source;
}

// @f4 0x1400b5ed0  shared/extradata/ExtraDataObjects.h:2390
// Stores a 32-bit value through the destination pointer.
void CollisionData_SetLayer(int* dst, int value)
{
    *dst = value;
}

// @f4 0x1400b5ee0  bscore/bstbtree.h:182
void BSTBTreePolicy_Node_SetLeftEntryNode_BSPointerHandle(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index) + 4] = value;
}

// @f4 0x1400b5ef0  bsmain/BSCurrent.h:73
// src: reasoned name

void* BSCurrent_Velocities_SetVel(void*, void*);

void* BSCurrent_Velocities_SetLinear3(char* rcx, char* rdx)
{
    return BSCurrent_Velocities_SetVel(rdx, rcx);
}

// @f4 0x1400b5f00  bsmain/BSOcclusionPlane.h:115
// src: reasoned - assigns a 64-bit slot after thirty-four leading slots.
void SetIndexedSlot34(unsigned __int64* values, int index, unsigned __int64 value)
{
    values[static_cast<__int64>(index) + 34] = value;
}

// @f4 0x1400b5f10  game/savegame/buffers/BGSLoadFormBuffer.h:88
namespace ns_BGSLoadFormData_SetLoadingPackageFromExtraData {
struct BGSLoadFormData {
    unsigned char unk00[0x20];
    unsigned short usFlags;   // 0x20
    void SetLoadingPackageFromExtraData(bool set);
};

void BGSLoadFormData::SetLoadingPackageFromExtraData(bool abValue)
{
    if (abValue)
        usFlags |= 0x20;
    else
        usFlags &= (unsigned short)0xffdf;
}
}   // namespace ns_BGSLoadFormData_SetLoadingPackageFromExtraData

// @f4 0x1400b5f30  bsmain/BSPortal.h:134
namespace ns_BSPortal_SetMultiBoundRoomLeft {
class BSMultiBoundRoom;
struct BSPortal {
    char m_pad_0x0[0x130];
    void* m_value;
    void SetMultiBoundRoomLeft(BSMultiBoundRoom* v);
};

void BSPortal::SetMultiBoundRoomLeft(BSMultiBoundRoom* apRoom) { m_value = apRoom; }
}   // namespace ns_BSPortal_SetMultiBoundRoomLeft

// @f4 0x1400b5f40  bsmain/BSPortal.h:137
namespace ns_BSPortal_SetMultiBoundRoomRight {
class BSMultiBoundRoom;
struct BSPortal {
    char m_pad_0x0[0x138];
    void* m_value;
    void SetMultiBoundRoomRight(BSMultiBoundRoom* v);
};

void BSPortal::SetMultiBoundRoomRight(BSMultiBoundRoom* apRoom) { m_value = apRoom; }
}   // namespace ns_BSPortal_SetMultiBoundRoomRight

// @f4 0x1400b5f50  shared/extradata/ExtraDataObjects.h:2296
struct ExtraOcclusionPlaneRefData {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    void* pData;
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* value);
};

void ExtraOcclusionPlaneRefData::SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* value) {
    pData = value;
}

// @f4 0x1400b5f60  game/savegame/buffers/BGSLoadFormBuffer.h:73
namespace ns_BGSLoadFormData_SetOldChangeFlags {
// Stand-in for the owner class until include/ defines it.
struct BGSLoadFormData {
    uint8_t unknown0[28];
    int iOldChangeFlags;
    void SetOldChangeFlags(int value);
};

// Stores the incoming value into the object's field.
void BGSLoadFormData::SetOldChangeFlags(int aiChangeFlags) { iOldChangeFlags = aiChangeFlags; }
}   // namespace ns_BGSLoadFormData_SetOldChangeFlags

// @f4 0x1400b5f70  shared/extradata/ExtraDataObjects.h:872
// ExtraReferenceHandles_SetOrigReference: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct ExtraReferenceHandles {
    void* f00; void* f08; void* f10;
    int hOriginalRef;
    void SetOrigReference(int* src);
};
void ExtraReferenceHandles::SetOrigReference(int* src) { hOriginalRef = *src; }

// @f4 0x1400b5f80  shared/extradata/ExtraDataObjects.h:2236
struct ExtraPatrolRefData {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    void* pPatrolData;
    void SetPatrolRefData(PatrolRefData* value);
};

void ExtraPatrolRefData::SetPatrolRefData(PatrolRefData* value) {
    pPatrolData = value;
}

// @f4 0x1400b5f90  shared/extradata/ExtraDataObjects.h:1159
namespace ns_ExtraEnableStateParent_SetPopIn {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit one according to the supplied Boolean.
void SetSecondFlag(Record* record, bool abVal)
{
    if (abVal)
        record->flags |= 2;
    else
        record->flags &= 0xfd;
}
}   // namespace ns_ExtraEnableStateParent_SetPopIn

// @f4 0x1400b5fa0  shared/extradata/ExtraDataObjects.h:1161
namespace ns_ExtraEnableStateParent_SetPopOut {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit two according to the supplied Boolean.
void SetThirdFlag(Record* record, bool abVal)
{
    if (abVal)
        record->flags |= 4;
    else
        record->flags &= 0xfb;
}
}   // namespace ns_ExtraEnableStateParent_SetPopOut

// @f4 0x1400b5fb0  shared/extradata/ExtraDataObjects.h:2329
struct ExtraPortalRefData {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    void* pData;
    void SetPortalLinkedRefData(PortalLinkedRefData* value);
};

void ExtraPortalRefData::SetPortalLinkedRefData(PortalLinkedRefData* value) {
    pData = value;
}

// @f4 0x1400b5fc0  shared/extradata/ExtraDataObjects.h:4105
// Stand-in for the owner class until include/ defines it.
struct ExtraEssentialProtected {
    uint8_t unknown0[25];
    bool Protected;
    void SetProtected(bool value);
};

// Stores the incoming value into the object's field.
void ExtraEssentialProtected::SetProtected(bool value) { Protected = value; }

// @f4 0x1400b5fd0  game/savegame/buffers/BGSLoadFormBuffer.h:84
struct BGSLoadFormData {
    unsigned char unk00[0x20];
    unsigned short usFlags;   // 0x20
    void SetReconstructedForm(bool set);
};

void BGSLoadFormData::SetReconstructedForm(bool set)
{
    if (set)
        usFlags |= 8;
    else
        usFlags &= (unsigned short)0xfff7;
}

// @f4 0x1400b5ff0  shared/extradata/ExtraDataObjects.h:548
// ExtraOriginalReference_SetReference: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct ExtraOriginalReference {
    void* f00; void* f08; void* f10;
    int hReference;
    void SetReference(int* src);
};
void ExtraOriginalReference::SetReference(int* src) { hReference = *src; }

// @f4 0x1400b6000  bscore/bstbtree.h:186
void BSTBTreePolicy_Node_SetRightEntryNode_BSPointerHandle(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 4] = value;
}

// @f4 0x1400b6010  shared/extradata/ExtraDataObjects.h:2363
struct ExtraRoomRefData {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    void* pData;
    void SetRoomLinkedRefData(RoomRefData* value);
};

void ExtraRoomRefData::SetRoomLinkedRefData(RoomRefData* value) {
    pData = value;
}

// @f4 0x1400b6020  bscore/BSTArray.inl:380
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_DismemberedLimb_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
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
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b60b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(PointerArray* array, uint32_t aiNewSize)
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
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList

// @f4 0x1400b6140  bscore/BSTArray.inl:380
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// BSTArray of 8-byte elements.
struct PointerSizedArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool BSTArray_TESForm_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the element count, growing the block first when needed; returns false when the allocation fails.
bool PointerSizedArray::BSTArray_TESForm_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;  // already the right size
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 8);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 8);
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b61d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetSize {
struct FACTION_RANK
{
    FACTION_RANK() throw() : pFaction(0), cRank(0) {}

    TESFaction* pFaction;
    int8_t cRank;
};

bool BSTArrayHeapAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }
};

// src: PC_PDB_2019 0x1400b61d0
template <>
bool BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(FACTION_RANK));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(FACTION_RANK));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b62c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize {
struct ArrayEntry
{
    uint32_t key;
    uint32_t metadata;

    ArrayEntry() : key(0) {}
};

struct EntryArray
{
    ArrayEntry* data;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

bool BSTArrayHeapAllocator_Allocate(EntryArray* array, uint32_t capacity, uint32_t elementSize);
bool BSTArrayHeapAllocator_Reallocate(EntryArray* array, uint32_t capacity, uint32_t count,
                   uint32_t firstIndex, uint32_t flags, uint32_t elementSize);

inline void InitializeEntries(ArrayEntry* entry, uint32_t count)
{
    if (count)
    {
        size_t remaining = count;
        do
        {
            new (entry) ArrayEntry;
            ++entry;
        } while (--remaining);
    }
}

bool BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize(EntryArray* array, uint32_t aiNewSize)
{
    bool resized = true;
    if (!aiNewSize)
    {
        if (array->data)
            array->count = 0;
    }
    else if (aiNewSize == array->count)
        resized = true;
    else
    {
        if (aiNewSize > array->capacity)
        {
            if (!array->capacity)
                resized = BSTArrayHeapAllocator_Allocate(array, aiNewSize, sizeof(ArrayEntry));
            else
                resized = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, array->count, 0, 0, sizeof(ArrayEntry));
            if (resized)
                InitializeEntries(array->data + array->count, aiNewSize - array->count);
        }
        else if (aiNewSize >= array->count)
        {
            InitializeEntries(array->data + array->count, aiNewSize - array->count);
        }
    }
    if (resized)
        array->count = aiNewSize;
    return resized;
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b63b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_SetSize {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool ExtraGuardedRefData_GuardInfoArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b6440  bscore/BSTArray.inl:380
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize {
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

// BSTSmallArrayHeapAllocator<16>  // src: PDB 1.10.155
struct SmallArrayAllocator
{
    union
    {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[24];
    } ExtendedBuffer;
};

// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
struct SubgraphHandleArray : SmallArrayAllocator, BSTArrayBase
{
    // BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>::SetSize  // src: PDB 1.10.155
    bool BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize(unsigned int aiNewSize);
};

// BSTSmallArrayHeapAllocatorCore::Allocate  // src: PDB 1.10.155
bool BSTSmallArrayHeapAllocatorCore_Allocate(SmallArrayCore* core, unsigned int count, unsigned int itemSize, unsigned int alignment);

// BSTSmallArrayHeapAllocatorCore::Reallocate  // src: PDB 1.10.155
bool BSTSmallArrayHeapAllocatorCore_Reallocate(SmallArrayCore* core, unsigned int minCount, unsigned int frontCount,
                   unsigned int shiftCount, unsigned int backCount, unsigned int itemSize,
                   unsigned int alignment);

// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems  // src: PDB 1.10.155
void BSTArray_ConstructDefaultItems_SubgraphHandle_16(SmallArrayCore* array, unsigned int startIndex, unsigned int count);

bool SubgraphHandleArray::BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize(unsigned int aiNewSize)
{
    bool result = true;
    unsigned int iSize;

    if (aiNewSize == 0)
    {
        unsigned __int64 pBuffer;
        if (ExtendedBuffer.Core.uiUsingInternalBuffer != 0)
            pBuffer = reinterpret_cast<unsigned __int64>(&ExtendedBuffer.Core.Buffer);
        else
            pBuffer = reinterpret_cast<unsigned __int64>(ExtendedBuffer.Core.Buffer.pExternal);
        if (pBuffer != 0)
            size = 0;
        goto applyNewSize;
    }

    iSize = size;
    if (aiNewSize == iSize)
    {
        result = true;
        goto applyNewSize;
    }

    unsigned int uiAllocSize = ExtendedBuffer.Core.uiAllocSize;
    if (aiNewSize > uiAllocSize)
    {
        bool allocated;
        if (uiAllocSize == 0)
            allocated = BSTSmallArrayHeapAllocatorCore_Allocate(&ExtendedBuffer.Core, aiNewSize, 8u, 0x10u);
        else
            allocated = BSTSmallArrayHeapAllocatorCore_Reallocate(&ExtendedBuffer.Core, aiNewSize, iSize, 0, 0, 8u, 0x10u);
        result = allocated;
        if (!allocated)
            goto done;
        iSize = size;
        BSTArray_ConstructDefaultItems_SubgraphHandle_16(&ExtendedBuffer.Core, iSize, aiNewSize - iSize);
    }
    else
    {
        if (aiNewSize < iSize)
            goto applyNewSize;
        BSTArray_ConstructDefaultItems_SubgraphHandle_16(&ExtendedBuffer.Core, iSize, aiNewSize - iSize);
    }

applyNewSize:
    size = aiNewSize;
done:
    return result;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x1400b6500  bscore/BSTArray.inl:380
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize {
struct FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

bool BSTArrayHeapAllocator_Allocate(FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize* array, uint32_t newSize, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize);

static inline void FillLowest(float* e, uint32_t n)
{
    if (n) {
        size_t cnt = n;
        do {
            if (e)
                *e = -3.402823466e+38f;
            ++e;
            --cnt;
        } while (cnt);
    }
}

bool BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize(FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->count.size = 0;
        }
    } else {
        uint32_t size = array->count.size;
        if (aiNewSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->allocator.capacity;
            if (aiNewSize > capacity) {
                if (capacity == 0)
                    ok = BSTArrayHeapAllocator_Allocate(array, aiNewSize, 4);
                else
                    ok = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, size, 0, 0, 4);
                if (ok)
                    FillLowest(static_cast<float*>(array->allocator.data) + array->count.size, aiNewSize - array->count.size);
            } else if (aiNewSize >= size) {
                FillLowest(static_cast<float*>(array->allocator.data) + size, aiNewSize - size);
            }
        }
    }
    if (ok)
        array->count.size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b6610  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize {
struct TBO_InstanceData
{
    virtual void vf0(int);
    long uiRefCount;
};

class TESForm;
struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData_pPtr;
};

extern "C" void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems(void*, uint32_t, uint32_t);
extern "C" void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class BSTArray_BGSObjectInstance : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize);
};

bool BSTArray_BGSObjectInstance::BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                BGSObjectInstance* entry = (BGSObjectInstance*)data;
                uint64_t count = size;
                do
                {
                    TBO_InstanceData* obj = entry->spInstanceData_pPtr;
                    if (obj != nullptr)
                    {
                        if (_InterlockedDecrement(&obj->uiRefCount) == 0)
                        {
                            obj->vf0(1);
                        }
                    }
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x10);
            }
            else
            {
                result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, 0x10);
            }
            if (result)
            {
                BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b6710  bscore/BSTArray.inl:380
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400b6710 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)




// src: PDB 1.10.155 (the nested item type); a private stand-in until include/ has it
class ExtraAttachedArrows3D
{
public:
    class DataItem;
};

// src: PDB 1.10.155 (the size, 0x18, and the arrow's pointer, whose destructor the item's compiler-generated one
// runs; the other members are not used here); a private stand-in until include/ has it
class ExtraAttachedArrows3D::DataItem
{
public:
    NiPointer<NiAVObject> spArrow3D;

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); Clear and DestructItems with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Size 0 empties the array; a
// larger size than the block holds grows the block first (a first allocation or a reallocation that keeps the items)
// and fails without changing the size when it cannot; new items are default-constructed, removed ones destroyed.
template <>
bool BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(ExtraAttachedArrows3D::DataItem));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(ExtraAttachedArrows3D::DataItem));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400b6800  game/magic/MagicCaster.h:150
// Does nothing (an empty override or callback).
void MagicCaster_SetSkipCheckCast()
{
}

// @f4 0x1400b6810  shared/extradata/ExtraDataObjects.h:2498
// Stand-in for the owner class until include/ defines it.
struct ExtraSayToTopicInfo {
    uint8_t unknown0[84];
    int SoundID;
    void SetSoundID(unsigned int value);
};

// Stores the incoming value into the object's field.
void ExtraSayToTopicInfo::SetSoundID(unsigned int value) { SoundID = value; }

// @f4 0x1400b6820  bscore/BSTScatterTable.h:221
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}

// @f4 0x1400b6830  shared/extradata/ExtraDataObjects.h:1839
// ExtraHeadingTarget_SetTarget: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct ExtraHeadingTarget {
    void* f00; void* f08; void* f10;
    int hTarget;
    void SetTarget(int* src);
};
void ExtraHeadingTarget::SetTarget(int* src) { hTarget = *src; }

// @f4 0x1400b68f0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSPointerHandle {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*imp_memmove_s)(void*, uint64_t, const void*, uint64_t);

void BSTBTreePolicy_ShiftRight_BSPointerHandle(Object* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    imp_memmove_s(apNode->unknown000 + auiStart + 1, bytes, apNode->unknown000 + auiStart, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    imp_memmove_s(apNode->unknown028 + auiStart + 1, otherBytes, apNode->unknown028 + auiStart, otherBytes);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSPointerHandle

// @f4 0x1400b69c0  game/magic/MagicCaster.h:105
// Does nothing (an empty override or callback).
void MagicCaster_SpellCast()
{
}

// @f4 0x1400b69d0  game/magic/MagicCaster.h:92
void MagicCaster_ReleaseCast(void*, int, unsigned char);

void MagicCaster_StartCastImpl(void* apArg1)
{
    MagicCaster_ReleaseCast(apArg1, 0, 1);
}

// @f4 0x1400b69e0  game/magic/MagicCaster.h:90
struct Object;
void MagicCaster_StartReady(Object* object);

// Runs the update on the object and always reports success.
bool MagicCaster_StartChargeImpl(Object* object)
{
    MagicCaster_StartReady(object);
    return true;
}

// @f4 0x1400b69f0  game/magic/MagicCaster.h:91
extern "C" void MagicCaster_StartCast(void* self);
// src: PC_PDB_2019 0x1400b69f0
void MagicCaster_StartReadyImpl(void* self) { MagicCaster_StartCast(self); }

// @f4 0x1400b6a00  bscore/BSTArray.h:346
struct Swap18 { void* p; uint32_t a; uint32_t pad; uint32_t b; };
template <class T> inline void Swap2(T& x, T& y) { T t = x; x = y; y = t; }
void SwapEntryFields(Swap18* x, Swap18* y) { Swap2(y->b, x->b); Swap2(y->a, x->a); Swap2(y->p, x->p); }

// @f4 0x1400b6a30  shared/extradata/ExtraDataList.h:860
namespace ns_ExtraDataList_UnlinkExtra {
void BSReadWriteLock_LockForWrite( void* lock ) throw();
void BSReadWriteLock_UnlockWrite( void* lock ) throw();
void* BaseExtraList_UnlinkExtra( void* extraList, uint8_t type ) throw();

struct PresenceBitfield  // src: reasoned
{
	uint8_t bits[0x1b];

	bool HasType( uint32_t type ) const
	{
		uint32_t byteIndex = type >> 3;
		if ( byteIndex >= 0x1b )
		{
			return false;
		}
		return ( bits[byteIndex] & ( 1 << ( type & 7 ) ) ) != 0;
	}
};

class BSExtraData;
struct BaseExtraList  // src: reasoned
{
	BSExtraData* head;
	void* tail;
	PresenceBitfield* presence;

	bool HasType( uint8_t type ) const
	{
		return presence && presence->HasType( type );
	}
};

struct ScopedReadLock  // src: reasoned
{
	void* lock;
	ScopedReadLock( void* l ) : lock( l ) { BSReadWriteLock_LockForWrite( lock ); }
	~ScopedReadLock()
	{
		if ( lock )
		{
			BSReadWriteLock_UnlockWrite( lock );
		}
	}
};

struct ExtraDataList  // src: reasoned
{
	void* vftable;
	BaseExtraList extraData;
	uint64_t ExtraRWLock;

	void* ExtraDataList_UnlinkExtra( uint8_t type );  // src: reasoned
};

void* ExtraDataList::ExtraDataList_UnlinkExtra( uint8_t acType )
{
	ScopedReadLock guard( &ExtraRWLock );
	if ( extraData.HasType( acType ) )
	{
		return BaseExtraList_UnlinkExtra( &extraData, acType );
	}
	return nullptr;
}
}   // namespace ns_ExtraDataList_UnlinkExtra

// @f4 0x1400b6ca0  bscore/BSTObjectArena.h:555
struct IteratorOwner;

struct EntryBlock
{
    void* entries[32];
    void* continuation;
};

struct EntryIterator
{
    void* entry;
    IteratorOwner* owner;

    explicit EntryIterator(void* position) : entry(position), owner(0) {}
    EntryIterator(void* position, IteratorOwner* source)
        : entry(source ? position : 0), owner(source) {}
};

struct IteratorOwner
{
    void* virtualFunctions;
    IteratorOwner* nextOwner;
    void* allocationContext;
    EntryBlock* block;
    void* blockCursor;
    void* current;
    void* limit;

    EntryIterator BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_begin();
};

inline void* ResolvePosition(EntryBlock* block, void* position)
{
    if (block && position >= &block->continuation)
    {
        void* continuation = block->continuation;
        if (continuation)
        {
            position = continuation;
        }
    }
    return position;
}

EntryIterator IteratorOwner::BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_begin()
{
    void* end = limit;
    void* position = current;
    return end == position
        ? EntryIterator(ResolvePosition(block, position))
        : EntryIterator(end, nextOwner);
}

// @f4 0x1400b6fb0  bscore/newoverloads.inl:22
void* ourMemcpy(void* dst, const void* src, size_t n)
{
    memcpy(dst, src, n);
    return dst;
}

// @f4 0x1429a5ec0  shared/extradata/ExtraDataList.cpp:278
extern uint32_t BaseExtraList_ExtraCritSection_uiLockCount;

void init_BaseExtraList_ExtraCritSection()
{
    BaseExtraList_ExtraCritSection_uiLockCount = 0;
}

// @f4 0x1429a5ed0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList);
}

// @f4 0x1429a5f00  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataList(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a5f10  shared/extradata/ExtraDataList.cpp:16246
extern uint32_t ExtraInteraction_Lock_uiLockCount;

void init_ExtraInteraction_Lock()
{
    ExtraInteraction_Lock_uiLockCount = 0;
}

// @f4 0x1429a5f20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList);
}

// @f4 0x1429a5f30  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList);
}

// @f4 0x1429a5f40  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList);
}

// @f4 0x1429a5f50  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList);
}

// @f4 0x1429a5f60  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList);
}

// @f4 0x1429a5f70  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList);
}

// @f4 0x1429a5f80  bscore/bscoremath.h:47
extern float DEG_1_ExtraDataList;
extern float DEG_15_ExtraDataList;

// Derives one global setting from another at startup.
void init_DEG_15_ExtraDataList()
{
    DEG_15_ExtraDataList = DEG_1_ExtraDataList * 15.0f;
}

// @f4 0x1429a5fa0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_ExtraDataList;
extern float DEG_1_ExtraDataList;

void init_DEG_1_ExtraDataList()
{
    DEG_1_ExtraDataList = DEG_TO_RAD_ExtraDataList;
}

// @f4 0x1429a5fc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ExtraDataList[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataList()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ExtraDataList, 0);
}

// @f4 0x1429a5fd0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ExtraDataList;
extern float fBS2HkScaleSC_ExtraDataList;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ExtraDataList()
{
    fBS2HkScaleSC_ExtraDataList = 1.0f / fHk2BSScaleSC_ExtraDataList;
}

// @f4 0x1429a5ff0  bspathfinding/MovementDefines.h:247
extern float DEG_15_ExtraDataList;
extern float fMaxAngleToConsiderForwardC_ExtraDataList;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataList()
{
    fMaxAngleToConsiderForwardC_ExtraDataList = DEG_15_ExtraDataList;
}

// @f4 0x1429a6010  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_ExtraDataList;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList = DEG_15_ExtraDataList;
}

// @f4 0x1429a6030  bspathfinding/MovementDefines.h:205
extern float DEG_1_ExtraDataList;
extern float fSmallAngleS_ExtraDataList;

void init_Movement_Constants_fSmallAngleS_ExtraDataList()
{
    fSmallAngleS_ExtraDataList = DEG_1_ExtraDataList;
}

// @f4 0x1429a6050  bspathfinding/MovementDefines.h:208
extern float DEG_1_ExtraDataList;
extern float fSmallAngleSpeedS_ExtraDataList;

void init_Movement_Constants_fSmallAngleSpeedS_ExtraDataList()
{
    fSmallAngleSpeedS_ExtraDataList = DEG_1_ExtraDataList;
}

// @f4 0x1429a60d0  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_ExtraDataList;
extern "C" float vBS2HkScaleSC_ExtraDataList;
extern "C" float vBS2HkScaleSC_m128_f32_1_ExtraDataList;
extern "C" float vBS2HkScaleSC_m128_f32_2_ExtraDataList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_ExtraDataList()
{
    float v = fBS2HkScaleSC_ExtraDataList;
    vBS2HkScaleSC_ExtraDataList = v;
    vBS2HkScaleSC_m128_f32_1_ExtraDataList = v;
    vBS2HkScaleSC_m128_f32_2_ExtraDataList = v;
}

// @f4 0x1429a6100  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_ExtraDataList;
extern "C" float vHk2BSScaleSC_ExtraDataList;
extern "C" float vHk2BSScaleSC_m128_f32_1_ExtraDataList;
extern "C" float vHk2BSScaleSC_m128_f32_2_ExtraDataList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_ExtraDataList()
{
    float v = fHk2BSScaleSC_ExtraDataList;
    vHk2BSScaleSC_ExtraDataList = v;
    vHk2BSScaleSC_m128_f32_1_ExtraDataList = v;
    vHk2BSScaleSC_m128_f32_2_ExtraDataList = v;
}

// @f4 0x142b54320
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList

// @f4 0x142b54380
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList()
{
}

// @f4 0x142b54390
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList()
{
}

// @f4 0x142b543a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList()
{
}

// @f4 0x142b543b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList()
{
}

// @f4 0x142b543c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList()
{
}

// @f4 0x142b543d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList()
{
}

// @f4 0x142b543e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocalizedString_QEmptyString_empty;
void BSFixedStringCS_dtor(void *object);

void atexit_BGSLocalizedString_QEmptyString_empty() { BSFixedStringCS_dtor(&BGSLocalizedString_QEmptyString_empty); }

// @f4 0x142b543f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFixedStringCS_QEmptyString_empty;
void BSFixedStringCS_dtor(void *object);

void atexit_BSFixedStringCS_QEmptyString_empty() { BSFixedStringCS_dtor(&BSFixedStringCS_QEmptyString_empty); }

// @f4 0x142b54440
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
struct Shared {
    long references;  // 00
};
extern Shared* spanim_ExtraDataList;
void BipedAnim_dtor(Shared* object);

// Drops the reference held at 0x1458d06a0; on the last one destroys the object (BipedAnim_dtor) and frees it on the engine heap.
void atexit_ExtraDataList_GetBiped_spanim()
{
    Shared* object = spanim_ExtraDataList;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BipedAnim_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
