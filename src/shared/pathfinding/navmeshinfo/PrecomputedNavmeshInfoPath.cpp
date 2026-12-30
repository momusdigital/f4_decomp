// Functions of shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/ArenaPage.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/EntryManager.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/ForEachReferenceFunc.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"

// @f4 0x140754f70  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:34
void BSPrecomputedNavmeshInfoPathMap_ctor();

void *PrecomputedNavmeshInfoPathMap_ctor(void *object) {
  BSPrecomputedNavmeshInfoPathMap_ctor();
  return object;
}

// @f4 0x140754f90  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:40
void BSPrecomputedNavmeshInfoPathMap_dtor(void*);
void BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths(void*);

void PrecomputedNavmeshInfoPathMap_dtor(void* apArg1)
{
    BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths(apArg1);
    BSPrecomputedNavmeshInfoPathMap_dtor(apArg1);
}

// @f4 0x140755390  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PrecomputedNavmeshInfoPath_lambda_bb642053_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PrecomputedNavmeshInfoPath_lambda_bb642053_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_bb642053_operator_call

// @f4 0x140755410  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PrecomputedNavmeshInfoPath_lambda_dbf33b2a_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1407554e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PrecomputedNavmeshInfoPath_lambda_de6c6672_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_operator_call

// @f4 0x140755530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PrecomputedNavmeshInfoPath_lambda_de6c6672_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_helper_func_cdecl

// @f4 0x1407555b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PrecomputedNavmeshInfoPath_lambda_9f6f04dc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_operator_call

// @f4 0x1407555d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PrecomputedNavmeshInfoPath_lambda_9f6f04dc_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_helper_func_cdecl

// @f4 0x140755630  bscore/bstarrayalg.h:364
namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_PrecomputedNavmeshInfoPath {
struct TESObjectREFR;

// src: PC_PDB_2019 0x140755630 (BSTObjectArena<TESObjectREFR const*,BSTObjectArenaScrapAlloc,32>, size field only)
struct Arena {
    uint8_t pad[0x38];   // src: reasoned
    uint32_t uiSize;     // src: reasoned
};

// src: PC_PDB_2019 Find<TESObjectREFR const*,ArrayEqualFunctor,BSTObjectArenaScrapAlloc,...>
int Find_TESObjectREFR_PrecomputedNavmeshInfoPath(Arena* arena, const TESObjectREFR* const* value, uint32_t* outIndex);
// src: PC_PDB_2019 BSTObjectArena<...>::Reserve
const TESObjectREFR** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath(Arena* arena);

uint32_t AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_PrecomputedNavmeshInfoPath(Arena& arObjectArena, const TESObjectREFR* const& arValue) {
    uint32_t index;
    uint32_t result = Find_TESObjectREFR_PrecomputedNavmeshInfoPath(&arObjectArena, &arValue, &index);
    if (result == (uint32_t)-1) {
        result = arObjectArena.uiSize;
        const TESObjectREFR** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath(&arObjectArena);
        if (slot) {
            *slot = arValue;
        }
    }
    return result;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_PrecomputedNavmeshInfoPath

// @f4 0x1407556b0  bscore/bstarrayalg.h:197
int32_t Find_BSNavmeshInfo_PrecomputedNavmeshInfoPath(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140755700  bscore/bstarrayalg.h:220
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_PrecomputedNavmeshInfoPath(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}

// @f4 0x140755750  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x140755830  shared/tesforms/world/TESWorldSpace.h:382
namespace ns_TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor {
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || entry->next; }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }

    E* entry;
    E* last;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
class BSTCellMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    iterator begin() const { return iterator(entries, size); }
    iterator end() const { return iterator(entries ? entries + size : 0); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    uint64_t unk00;
    uint32_t SourceFiles_pArray;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

namespace {
struct FindRoadMarkersFunctor;
}

class TESObjectCELL {
public:
    BSContainer::ForEachResult TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(const FindRoadMarkersFunctor& aFunc);
};

template <class F>
struct ForEachReferenceFunc {
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apCell)
            result = apCell->TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(rFunc);
        return result;
    }

    const F& rFunc;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetPersistentCell() const;

    template <class T>
    BSContainer::ForEachResult ForEachCell(T& aFunc, TESObjectCELL* apStartCell);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t TextureName_pData;
    BSTCellMap<int, TESObjectCELL*> CellMap;
};

// src: PC_PDB_2019 0x140755830
template <>
BSContainer::ForEachResult TESWorldSpace::ForEachCell<const ForEachReferenceFunc<FindRoadMarkersFunctor> >(
    const ForEachReferenceFunc<FindRoadMarkersFunctor>& aFunc, TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (GetPersistentCell())
        result = aFunc(GetPersistentCell());

    BSTCellMap<int, TESObjectCELL*>::iterator iterEnd = CellMap.end();
    BSTCellMap<int, TESObjectCELL*>::iterator iter = CellMap.begin();
    if (apStartCell) {
        while (iter != iterEnd && result == BSContainer::kContinue) {
            TESObjectCELL* pCell = 0;
            CellMap.GetAt(iter, pCell);
            ++iter;
            if (apStartCell == pCell) {
                result = aFunc(pCell);
                break;
            }
        }
    }
    while (iter != iterEnd && result == BSContainer::kContinue) {
        TESObjectCELL* pCell = 0;
        CellMap.GetAt(iter, pCell);
        ++iter;
        result = aFunc(pCell);
    }
    return result;
}
}   // namespace ns_TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor

// @f4 0x140755980  shared/fileio/TES.h:603
namespace ns_TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}


struct FindRoadMarkersFunctor;


class TESWorldSpace {
public:
    BSContainer::ForEachResult TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);   // TESWorldSpace::ForEachCell
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() : pPosition(0) {}
        bool operator!=(const iterator& arOther) const { return pPosition != arOther.pPosition; }
        iterator& operator++() { ++pPosition; return *this; }
        T& operator*() const { return *pPosition; }
        T* pPosition;
    };
    iterator begin() const { iterator it; if (size) it.pPosition = static_cast<T*>(data); return it; }
    iterator end() const { iterator it; if (size) it.pPosition = static_cast<T*>(data) + size; return it; }
};

class TESDataHandler {
public:
    BSContainer::ForEachResult ForEachInteriorCell(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);   // TESDataHandler::ForEachInteriorCell
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pObjectList;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    BSTArray<TESWorldSpace*> WorldSpaces;   // 758
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

class TES {
public:
    template <class F>
    BSContainer::ForEachResult TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(const F& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld);
};

template <>
BSContainer::ForEachResult TES::TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor<ForEachReferenceFunc<FindRoadMarkersFunctor> >(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld) {
    if (!apStartWorld) {
        BSContainer::ForEachResult eInteriorResult = BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachInteriorCell(arFunc, apStartCell);
        if (eInteriorResult != BSContainer::kContinue)
            return eInteriorResult;
    }
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (TESWorldSpace* pWorld : BSTSingletonSDMBase_pinstanceS_TESDataHandler->WorldSpaces) {
        if (pWorld) {
            eResult = pWorld->TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(arFunc, apStartCell);
            if (eResult == BSContainer::kStop)
                break;
        }
    }
    return eResult;
}
}   // namespace ns_TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor

// @f4 0x140755a20  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_TES {
// One pointer list of the owner.
struct ObjectList {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        void** current;
        Iterator(void** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        void* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<void**>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<void**>(items.data) + itemCount.size); }
};

struct TESDataHandler {
    uint8_t unknown00[0x68];
    ObjectList lists[1];
};

// Arguments and running result of a visit.
struct ObjectVisitContext {
    void* first;
    void* second;
    int result;
};

int TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(void* object, void* first, void* second);

// src: reasoned name (visits every object of one list until the visitor returns 0)
void TESDataHandler_ForEachFormOfType_TES(TESDataHandler* owner, int aeType, ObjectVisitContext* arFunc)
{
    ObjectList& list = owner->lists[aeType];
    for (ObjectList::Iterator it = list.begin(), end = list.end(); it != end; ++it) {
        if (*it) {
            arFunc->result = TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(*it, arFunc->first, arFunc->second);
            if (!arFunc->result)
                break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_TES

// @f4 0x140755ab0  shared/fileio/TESDataHandler.h:719
namespace ns_TESDataHandler_ForEachInteriorCell_FindRoadMarkersFunctor {
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >
// src: PC_PDB_2019 0x1405ea310
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace { struct CheckRefAgainstConditionsFunc { void* p; }; }

BSContainer::ForEachResult TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc); // TESObjectCELL::ForEachReference<...>

template <class F> struct ForEachReferenceFunc
{
    F& rFunc;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(apCell, rFunc); }
};

template <class T> struct NiTPrimitiveArray
{
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class TESDataHandler
{
public:
    char pad[0xf60];
    NiTPrimitiveArray<TESObjectCELL*> interiorCells; // +0xf60
    template <class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

template <class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    unsigned int uiCount = interiorCells.m_usSize;
    unsigned int i = 0;
    if (apStartInt)
    {
        for (; i < uiCount; i++)
        {
            if (apStartInt == interiorCells.m_pBase[i])
                break;
        }
    }
    for (; i < uiCount && result == BSContainer::kContinue; i++)
    {
        TESObjectCELL* pCell = interiorCells.m_pBase[i];
        if (pCell)
            result = arFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc> >(const ForEachReferenceFunc<CheckRefAgainstConditionsFunc>&, TESObjectCELL*);
}   // namespace ns_TESDataHandler_ForEachInteriorCell_FindRoadMarkersFunctor

// @f4 0x140755b60  shared/fileio/TES.h:739
namespace ns_TES_ForEachReference_FindRoadMarkersFunctor {
// src: PC_PDB_2019 0x140755b60


namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace {
struct FindRoadMarkersFunctor {};
}

template <class F>
struct ForEachReferenceFunc {
    const F* functor;
};

class TESObjectCELL {
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& functor);
};

class TESWorldSpace {
public:
    template <class F>
    BSContainer::ForEachResult ForEachCell(F& func, TESObjectCELL* startCell);
};

namespace detail {
template <class T>
struct ArrayView : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return (T*)data; }
    T* end() { return (T*)data + size; }
    bool empty() const { return size == 0; }
};
}

struct TESDataHandler {
    uint8_t pad_0000[0x758];
    detail::ArrayView<TESWorldSpace*> worldSpaces;
    uint8_t pad_0770[0xf60 - 0x770];
    TESObjectCELL** interiorCells;
    uint16_t interiorCellAlloc;
    uint16_t interiorCellCount;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

BSContainer::ForEachResult TES_ForEachReference_FindRoadMarkersFunctor(void* self, const FindRoadMarkersFunctor& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld) {
    TESDataHandler* dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    const ForEachReferenceFunc<FindRoadMarkersFunctor> func = { &arFunc };
    BSContainer::ForEachResult result = BSContainer::kContinue;

    if (!apStartWorld) {
        uint32_t count = dh->interiorCellCount;
        BSContainer::ForEachResult cellResult = BSContainer::kContinue;
        uint32_t idx = 0;
        if (apStartCell) {
            uint32_t i = 0;
            for (; i < count; ++i) {
                if (apStartCell == dh->interiorCells[i]) {
                    break;
                }
            }
            idx = i;
        }
        for (; idx < count; ++idx) {
            if (cellResult != BSContainer::kContinue) {
                break;
            }
            TESObjectCELL* cell = dh->interiorCells[idx];
            if (cell) {
                cellResult = cell->ForEachReference(arFunc);
            }
        }
        dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        if (cellResult != BSContainer::kContinue) {
            return cellResult;
        }
    }

    detail::ArrayView<TESWorldSpace*>& wsArr = dh->worldSpaces;
    TESWorldSpace** it = wsArr.empty() ? 0 : wsArr.begin();
    TESWorldSpace** end = wsArr.empty() ? 0 : wsArr.end();
    for (; it != end; ++it) {
        TESWorldSpace* ws = *it;
        if (ws) {
            result = ws->ForEachCell(func, apStartCell);
            if (result == BSContainer::kStop) {
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachReference_FindRoadMarkersFunctor

// @f4 0x140755d60  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSNavmeshInfo_ctor_PrecomputedNavmeshInfoPath {
class BSNavmeshInfo;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSNavmeshInfo*>: a BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>.
class BSNavmeshInfoPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshInfoPtrScrapArray* BSNavmeshInfoPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BSNavmeshInfo*));
    return this;
}
}   // namespace ns_BSScrapArray_BSNavmeshInfo_ctor_PrecomputedNavmeshInfoPath

// @f4 0x140755dd0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_PrecomputedNavmeshInfoPath {
class BSNavmeshInfo;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
class BSNavmeshInfoPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshInfoPtrScrapBSTArray* BSNavmeshInfoPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BSNavmeshInfo*));
    return this;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_PrecomputedNavmeshInfoPath

// @f4 0x140755e40  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_PrecomputedNavmeshInfoPath {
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

void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_PrecomputedNavmeshInfoPath(void* apArg1)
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
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_PrecomputedNavmeshInfoPath

// @f4 0x140755eb0  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:57
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" Cls* FindRoadMarkersFunctor_ctor(Cls* self, void* arg)
{
    self->unk00 = arg;
    self->unk08 = nullptr;
    BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    void* rax = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    uint8_t* p = static_cast<uint8_t*>(rax);
    void* rcx = *reinterpret_cast<void**>(p + 0x8a0);
    if (rcx != nullptr && *(static_cast<uint8_t*>(rcx) + 0x1a) == 0x24) {
        self->unk08 = rcx;
    } else {
        self->unk08 = nullptr;
    }
    return self;
}

// @f4 0x140755f50
namespace ns_BSScrapArray_BSNavmeshInfo_dtor_PrecomputedNavmeshInfoPath {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSNavmeshInfo_dtor_PrecomputedNavmeshInfoPath();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSNavmeshInfoPtrArrayScrap::BSScrapArray_BSNavmeshInfo_dtor_PrecomputedNavmeshInfoPath()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSNavmeshInfo_dtor_PrecomputedNavmeshInfoPath

// @f4 0x140755f80  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_PrecomputedNavmeshInfoPath {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_PrecomputedNavmeshInfoPath(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_PrecomputedNavmeshInfoPath

// @f4 0x140756130  shared/fileio/TES.h:583
namespace ns_TES_WorldspaceForEachCellFunctor_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

unsigned int TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(unsigned __int64, unsigned __int64, unsigned __int64);

void TES_WorldspaceForEachCellFunctor_operator_call(Object* apThis, unsigned __int64 apForm)
{
	unsigned int r0 = TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(apForm, apThis->u0, apThis->u8);
	unsigned __int64 v0 = r0;
	apThis->u10 = (unsigned int)v0;
}
}   // namespace ns_TES_WorldspaceForEachCellFunctor_operator_call

// @f4 0x140756160  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:66
#pragma push_macro("LocalBSTObjectArenaScrapAlloc")
#pragma push_macro("LocalBSTObjectArena")
namespace ns_FindRoadMarkersFunctor_operator_call {
// addr: 0x140756160
// src: Fallout FindRoadMarkersFunctor::operator() (PC_PDB_2019 0x140756160)
// FindRoadMarkersFunctor::operator() (anonymous namespace)
// Adds a reference to the marker arena when its road matches and it is not already present.
// Shared/Pathfinding/NavMeshInfo/PrecomputedNavmeshInfoPath.cpp

class TESObjectREFR;
#define LocalBSTObjectArenaScrapAlloc BSTObjectArenaScrapAlloc
struct LocalBSTObjectArenaScrapAlloc {
};

struct RefHdr {
    char pad[0xE0];
    void* pRoad;
};

struct ArenaIter {
    TESObjectREFR** pPos;
    char* pPage;

    ArenaIter() {}
    ArenaIter(const ArenaIter& o) : pPos(o.pPos), pPage(o.pPage) {}
    ArenaIter(TESObjectREFR** apPos, char* apPage) : pPos(apPos), pPage(apPage) {}
};

struct Functor;

#define LocalBSTObjectArena BSTObjectArena
template <class T, class Alloc, int PageSize>
class LocalBSTObjectArena {
    friend struct Functor;
public:
    char pad00[8];
    char* pPage;
    char pad10[8];
    char* pBase;
    char pad20[8];
    TESObjectREFR** pEnd;
    TESObjectREFR** pCur;

    TESObjectREFR** Fix(TESObjectREFR** p) const
    {
        if (pBase && (char*)p >= pBase + 0x100) {
            TESObjectREFR** n = *(TESObjectREFR***)(pBase + 0x100);
            if (n)
                p = n;
        }
        return p;
    }

    static bool Find(const LocalBSTObjectArena* self, const ArenaIter& first, TESObjectREFR* apRef, unsigned int& aIdx)
    {
        TESObjectREFR** end = self->Fix(self->pEnd);
        ArenaIter it(first);
        while (it.pPos != end) {
            if (*it.pPos == apRef)
                return true;
            char* lim = it.pPage + 0x100;
            ++it.pPos;
            ++aIdx;
            if ((char*)it.pPos >= lim) {
                it.pPage = *(char**)lim;
                if (it.pPage)
                    it.pPos = (TESObjectREFR**)it.pPage;
            }
        }
        return false;
    }

    ArenaIter Begin() const
    {
        return pCur == pEnd ? ArenaIter(Fix(pEnd), 0) : ArenaIter(pPage ? pCur : 0, pPage);
    }

private:
    void* Reserve();
};

typedef LocalBSTObjectArena<const TESObjectREFR*, LocalBSTObjectArenaScrapAlloc, 32> Arena;

struct Functor {
    Arena* pArena;
    void* pRoad;

    int FindRoadMarkersFunctor_operator_call(TESObjectREFR* apRef);
};

int Functor::FindRoadMarkersFunctor_operator_call(TESObjectREFR* apReference)
{
    void* road = ((RefHdr*)apReference)->pRoad;
    if (road && road == pRoad) {
        Arena* a = pArena;
        unsigned int idx = 0;
        bool found = Arena::Find(a, a->Begin(), apReference, idx);
        if (!found || idx == 0xFFFFFFFF) {
            TESObjectREFR** slot = (TESObjectREFR**)a->Reserve();
            if (slot)
                *slot = apReference;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindRoadMarkersFunctor_operator_call
#pragma pop_macro("LocalBSTObjectArenaScrapAlloc")
#pragma pop_macro("LocalBSTObjectArena")

// @f4 0x140756260  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_PrecomputedNavmeshInfoPath(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}

// @f4 0x1407562c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_PrecomputedNavmeshInfoPath {
void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_PrecomputedNavmeshInfoPath(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_PrecomputedNavmeshInfoPath

// @f4 0x1407562f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_AddUninitialized_PrecomputedNavmeshInfoPath {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_AddUninitialized_PrecomputedNavmeshInfoPath

// @f4 0x140756330  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin_PrecomputedNavmeshInfoPath {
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
Cursor* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin_PrecomputedNavmeshInfoPath(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin_PrecomputedNavmeshInfoPath

// @f4 0x1407563a0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear_PrecomputedNavmeshInfoPath {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear_PrecomputedNavmeshInfoPath(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear_PrecomputedNavmeshInfoPath

// @f4 0x1407564f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront_PrecomputedNavmeshInfoPath {
// BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront_PrecomputedNavmeshInfoPath

// @f4 0x1407565c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialReserve_PrecomputedNavmeshInfoPath {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialReserve_PrecomputedNavmeshInfoPath(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialReserve_PrecomputedNavmeshInfoPath(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialReserve_PrecomputedNavmeshInfoPath

// @f4 0x140756640  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_RemoveHeadPage_PrecomputedNavmeshInfoPath(NodeQueue* queue, bool release)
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
	if (release)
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

// @f4 0x1407566c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath(BlockPool* pool)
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
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath

// @f4 0x140756750  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_PrecomputedNavmeshInfoPath {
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
Cursor* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_PrecomputedNavmeshInfoPath(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_PrecomputedNavmeshInfoPath

// @f4 0x142a64d30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PrecomputedNavmeshInfoPath[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PrecomputedNavmeshInfoPath()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PrecomputedNavmeshInfoPath, 0);
}
