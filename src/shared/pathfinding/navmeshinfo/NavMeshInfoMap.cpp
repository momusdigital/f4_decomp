// Functions of shared/pathfinding/navmeshinfo/NavMeshInfoMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "shared/ArrayCount.h"
#include "shared/DispatchView.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/HashTable.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTableEntry.h"
#include "shared/NavMeshInfo.h"
#include "Setting.h"
#include "types/BSNavmeshInfo.h"
#include "BSTArray_inst.h"
#include "types/ScrapHeap.h"
#include "types/PathingCell.h"
#include "types/BSPathingCell.h"
#include "enums/BSContainer.h"

// @f4 0x14074da80  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:98
namespace ns_NavMeshInfoMap_dtor {
extern uint8_t NavMeshInfoMap_vftable_TESForm[];
extern uint8_t NavMeshInfoMap_vftable_BSNavmeshInfoMap[];
extern void TESForm_dtor(uint64_t);
extern void NavMeshInfoMap_Clear(void);
extern void BSTScatterTableBase_dtor_NavMeshInfo(uint64_t);
extern void BSTScatterTableBase_dtor_uint64_BSNavmeshInfo(uint64_t);
extern void PrecomputedNavmeshInfoPathMap_dtor(uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSNavmeshInfoMap_dtor(uint64_t);

void NavMeshInfoMap_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(NavMeshInfoMap_vftable_TESForm);
  self[4] = reinterpret_cast<uint64_t>(NavMeshInfoMap_vftable_BSNavmeshInfoMap);
  NavMeshInfoMap_Clear();
  BSTScatterTableBase_dtor_uint64_BSNavmeshInfo((uint64_t)(self + 0x1a));
  BSTScatterTableBase_dtor_NavMeshInfo((uint64_t)(self + 0x14));
  if (self[0x10] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0x10));
    *(uint32_t *)(self + 0x12) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x12));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0x10));
  PrecomputedNavmeshInfoPathMap_dtor((uint64_t)(self + 6));
  BSNavmeshInfoMap_dtor((uint64_t)(self + 4));
  TESForm_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_NavMeshInfoMap_dtor

// @f4 0x14074df90  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:650
namespace ns_NavMeshInfoMap_SetAltered {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void NavMeshInfo_SetAltered(void* item, int flag);

struct Slot {
    uint64_t key;
    void* value;
    void* link;
};

struct LockGuard {
    explicit LockGuard(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    void Release() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct NavMeshInfoMap {
    uint8_t pad[0xa4];
    uint32_t InfoMap_uiSize;
    uint8_t pad2[0x18];
    Slot* InfoMap_pTable;
    uint8_t pad3[0x30];
    BSReadWriteLock lock;
};

void TESForm_SetAltered(NavMeshInfoMap* o, bool b);

inline bool IsEmpty(const Slot* cur, const Slot* end)
{
    return cur < end && cur->link == 0;
}

void NavMeshInfoMap_SetAltered(NavMeshInfoMap* self, bool abVal)
{
    TESForm_SetAltered(self, abVal);
    if (!abVal) {
        LockGuard guard(&self->lock);
        Slot* it = 0;
        Slot* end = 0;
        if (self->InfoMap_pTable) {
            it = self->InfoMap_pTable;
            end = self->InfoMap_pTable + self->InfoMap_uiSize;
            while (IsEmpty(it, end)) ++it;
        }
        void* pinfo;
        for (;;) {
            Slot* cur = self->InfoMap_pTable ? self->InfoMap_pTable + self->InfoMap_uiSize : 0;
            if (it == cur) break;
            if (it) pinfo = it->value;
            do ++it;
            while (IsEmpty(it, end));
            NavMeshInfo_SetAltered(pinfo, 0);
        }
        guard.Release();
    }
}
}   // namespace ns_NavMeshInfoMap_SetAltered

// @f4 0x14074ec50  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:108
namespace ns_NavMeshInfoMap_GetNavMeshInfoFixID {
class TESFile;

class NavMeshInfo : public BSNavmeshInfo {
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}


// Read lock held through a pointer (released only when set).
struct ReadLockScope {
    BSReadWriteLock* lock;
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID) = 0;

    void* unk08;
};

class PrecomputedNavmeshInfoPathMap {
public:
    virtual ~PrecomputedNavmeshInfoPathMap();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* InfoToIndexMap_pTerminator;
    void* unk38;
    void* InfoToIndexMap_pTable;
};

struct NavInfoEntry {
    uint32_t key;          // 0x00
    NavMeshInfo* value;    // 0x08
    NavInfoEntry* next;    // 0x10
};

struct NavInfoIterator {
    NavInfoEntry* entry;

    NavInfoIterator(NavInfoEntry* found) : entry(found) {}
};

// BSTHashMap<unsigned int, NavMeshInfo*> (scatter table).
struct NavInfoHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;        // 0x0C
    uint32_t free;            // 0x10
    uint32_t lastFree;        // 0x14
    NavInfoEntry* sentinel;   // 0x18
    uint64_t unk20;
    NavInfoEntry* entries;    // 0x28

    NavInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        NavInfoEntry* found = 0;
        if (entries) {
            NavInfoEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return NavInfoIterator(found);
    }
};

// BSTArray<BSNavmeshInfo*>.
struct NavmeshInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*> (scatter table).
struct CKNavmeshInfoHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;   // 0x0C
    uint32_t free;       // 0x10
    uint32_t lastFree;   // 0x14
    void* sentinel;      // 0x18
    uint64_t unk20;
    void* entries;       // 0x28
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap {
public:
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID);

    bool bUpdateAll;               // 0x78
    NavmeshInfoArray StaleNavmeshInfos;   // 0x80
    NavInfoHashMap InfoMap;        // 0x98
    CKNavmeshInfoHashMap CKNavMeshInfoMap;   // 0xC8
    BSReadWriteLock MapLock;       // 0xF8
    bool bInit;                    // 0x100
};

// src: PC_PDB_2019 0x14074ec50
// Looks up the navmesh info for an id from this form's file (the id is fixed up by the file's compile index).
BSNavmeshInfo* NavMeshInfoMap::GetNavMeshInfoFixID(unsigned int auiNavMeshID)
{
    ReadLockScope scope = { &MapLock };
    scope.lock->LockForRead();
    uint32_t iID = auiNavMeshID;
    TESForm::AddCompileIndex(iID, GetFile(-1));
    BSNavmeshInfo* result = 0;
    NavInfoIterator it = InfoMap.Find(iID);
    if (it.entry)
        result = it.entry->value;
    if (scope.lock)
        scope.lock->UnlockRead();
    return result;
}
}   // namespace ns_NavMeshInfoMap_GetNavMeshInfoFixID

// @f4 0x14074ed20  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:124
namespace ns_NavMeshInfoMap_GetNavmeshInfo {

struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockValue;
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

struct NavMeshInfoEntry {
    uint32_t key;
    NavMeshInfo* value;
    NavMeshInfoEntry* next;
};

struct NavMeshInfoIterator {
    NavMeshInfoEntry* entry;
    NavMeshInfoIterator(NavMeshInfoEntry* e) : entry(e) {}
};

struct NavMeshInfoTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    NavMeshInfoEntry* sentinel;
    uint64_t unk18;
    NavMeshInfoEntry* entries;

    NavMeshInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        NavMeshInfoEntry* found = 0;
        if (entries) {
            NavMeshInfoEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return NavMeshInfoIterator(found);
    }
};

struct ReadLockScope {
    BSReadWriteLock* lock;
};

struct NavMeshInfoMap {
    const void* const* vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t AllPaths_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t InfoToIndexMap_pTerminator;
    uint64_t unk68;
    uint64_t InfoToIndexMap_pTable;
    uint64_t unk78;
    NavMeshInfoTable infoMap;
    uint64_t unkA8;
    uint64_t InfoMap_pTerminator;
    uint64_t unkB8;
    uint64_t InfoMap_pTable;
    uint64_t unkC8;
    uint64_t unkD0;
    BSReadWriteLock lock;
    NavMeshInfo* GetNavmeshInfo(uint32_t formID);
};

// Looks up the navmesh info registered for a form id under the map's read lock.
NavMeshInfo* NavMeshInfoMap::GetNavmeshInfo(uint32_t auiNavMeshID)
{
    ReadLockScope scope = { &lock };
    scope.lock->BSReadWriteLock_LockForRead();
    NavMeshInfo* result = 0;
    NavMeshInfoIterator it = infoMap.Find(auiNavMeshID);
    if (it.entry)
        result = it.entry->value;
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace ns_NavMeshInfoMap_GetNavmeshInfo

// @f4 0x14074ede0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:138
namespace ns_NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo {
// Key-to-value map (contents opaque here).
struct HandleMap
{
    uint8_t data[0x58];
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
bool BSTScatterTableBase_GetAtImpl_NavMeshInfo(HandleMap* map, const uint32_t* key, void* result) throw();

// Holds a spin lock for the lifetime of the scope.
struct BSAutoLock
{
    BSSpinLock* lock;

    explicit BSAutoLock(BSSpinLock* lockToHold) : lock(lockToHold) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// Map guarded by a spin lock.
struct NavMeshInfoMap
{
    uint8_t pad00[0xa0];
    HandleMap map;      // 0xa0
    BSSpinLock lock;    // 0xf8

    bool NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo(uint32_t key, void* result);
};

// Looks up key under the lock.
bool NavMeshInfoMap::NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo(uint32_t auiNavMeshID, void* arOutNavMeshInfo)
{
    BSAutoLock locker(&lock);
    return BSTScatterTableBase_GetAtImpl_NavMeshInfo(&map, &auiNavMeshID, arOutNavMeshInfo);
}
}   // namespace ns_NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo

// @f4 0x14074fa40  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1848
namespace ns_NavMeshInfoMap_OnNavmeshDeleted {
// Handles the object returned by the sub-object's accessor.
// src: reasoned name
extern "C" void NavMeshInfoMap_RemoveNavMeshInfo(void* object, int32_t type);

// Adds a value to the set stored at 0x80.
// src: reasoned name
extern "C" void AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator(void* set, void** value);

// The embedded sub-object whose vtable lives at 0x20.
// src: reasoned name
class NavMeshInfoMap {
public:
    virtual void unknown00();
    virtual void GetFormComponentType();
    virtual void* Acquire(int32_t type);  // 0x10
};

// The owner: a sub-object at 0x20 and a collection at 0x80.
// src: reasoned name
struct Owner {
    uint8_t pad00[0x20];
    NavMeshInfoMap sub;      // 0x20
    uint8_t pad28[0x58];
    uint8_t set80[1];   // 0x80
};

// Acquires a value from the sub-object and registers it with the collection.
// src: reasoned name
void Owner_AcquireAndRegister(Owner* self, int32_t auiNavMeshID)
{
    void* value = self->sub.Acquire(auiNavMeshID);
    if (value != NULL) {
        NavMeshInfoMap_RemoveNavMeshInfo(self, auiNavMeshID);
        AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator(self->set80, &value);
    }
}
}   // namespace ns_NavMeshInfoMap_OnNavmeshDeleted

// @f4 0x140750930  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1298
namespace ns_NavMeshInfoMap_CheckAllNavmeshBoundingBoxes {
struct BSNavmeshInfo
{
    uint64_t unk00[9];
    class BSCompressedNavmeshBounds* pBounds;

    // Reasoned name: the exclusion predicate is constant in this build.
    bool SkipsBoundsCheck() const { return false; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class K, class V>
struct BSTHashMap
{
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    struct iterator
    {
        Entry* pCur;
        Entry* pEnd;

        iterator() : pCur(0), pEnd(0) {}

        bool operator!=(const iterator& other) const { return pCur != other.pCur; }

        iterator operator++(int)
        {
            iterator prior = *this;
            ++*this;
            return prior;
        }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
    };

    uint64_t unk00;
    uint32_t uiUnk08;
    uint32_t uiCapacity;
    uint64_t unk10[3];
    Entry* pEntries;

    void GetAt(const iterator& it, K& key, V& value) const
    {
        if (it.pCur) {
            key = it.pCur->key;
            value = it.pCur->value;
        }
    }
    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiCapacity;
            // Q14: the conditional keeps the end check at the head of the scan.
            while (it.pCur < it.pEnd ? !it.pCur->pNext : false)
                ++it.pCur;
        }
        return it;
    }

    iterator end() const
    {
        iterator it;
        it.pCur = pEntries ? pEntries + uiCapacity : 0;
        it.pEnd = it.pCur;
        return it;
    }
};

class NavMeshInfoMap
{
public:
    bool CheckAllNavmeshBoundingBoxes();

    uint64_t unk00[25];
    BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*> CKNavMeshInfoMap;
};

// src: PC_PDB_2019 0x140750930
bool NavMeshInfoMap::CheckAllNavmeshBoundingBoxes()
{
    bool bAllValid = true;
    for (BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*>::iterator it = CKNavMeshInfoMap.begin();
         it != CKNavMeshInfoMap.end();)
    {
        BSTArray<BSNavmeshInfo*>* pArray = 0;
        uint64_t key;
        CKNavMeshInfoMap.GetAt(it, key, pArray);
        it++;
        uint32_t uiCount = pArray->size;
        if (uiCount > 1)
        {
            uint32_t uiWithBounds = 0;
            bool bSkip = false;
            for (uint32_t i = 0; !bSkip && i < uiCount; ++i)
            {
                BSNavmeshInfo* pInfo = (*pArray)[i];
                bSkip = bSkip || pInfo->SkipsBoundsCheck();
                if (pInfo->pBounds != 0)
                {
                    ++uiWithBounds;
                }
            }
            if (!bSkip && uiWithBounds < uiCount - 1)
            {
                bAllValid = false;
            }
        }
    }
    return bAllValid;
}
}   // namespace ns_NavMeshInfoMap_CheckAllNavmeshBoundingBoxes

// @f4 0x140750a30  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1841
namespace ns_NavMeshInfoMap_ClearAllPrecomputedPathFlags {
class NavMeshInfoMap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char ClearPrecomputedPathFlag_vftable[];

uint64_t NavMeshInfoMap_ClearAllPrecomputedPathFlags(uint64_t self)
{
    uint64_t outputValue1;
    outputValue1 = reinterpret_cast<uintptr_t>(ClearPrecomputedPathFlag_vftable);
    const uint64_t callResult1 = reinterpret_cast<NavMeshInfoMap*>((self + 0x20))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_NavMeshInfoMap_ClearAllPrecomputedPathFlags

// @f4 0x140750a60  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1056
namespace ns_NavMeshInfoMap_FindNavMeshInfoForCell {
class NavMeshInfoMap;
struct TESWorldSpace;
struct NavMeshInfoArray;

// src: PDB 1.10.155
struct TESObjectCELL {
    char pad00[0x40];
    unsigned short sCellFlags;
    char pad42[0xC8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

extern "C" {
void TESObjectCELL_GetDataXandY(TESObjectCELL* apCell, int* apX, int* apY);  // TESObjectCELL::GetDataXandY
NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForCellKey(void* apMap, TESWorldSpace* apWorldSpace, unsigned int auiKey);  // NavMeshInfoMap::FindNavMeshInfoForCellKey
NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForInteriorCell(void* apMap, TESObjectCELL* apCell);  // NavMeshInfoMap::FindNavMeshInfoForInteriorCell
}

// NavMeshInfoMap::FindNavMeshInfoForCell  // src: PDB 1.10.155
extern "C" NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForCell(NavMeshInfoMap* apMap, TESObjectCELL* apCell)
{
    NavMeshInfoArray* pResult = nullptr;
    TESWorldSpace* pWorldSpace = nullptr;
    if (apCell != nullptr)
    {
        if ((apCell->sCellFlags & 1) != 0)
            pResult = NavMeshInfoMap_FindNavMeshInfoForInteriorCell(apMap, apCell);
        else
        {
            int ix;
            int iy;
            TESObjectCELL_GetDataXandY(apCell, &ix, &iy);
            unsigned int key = (unsigned int)(((short)ix << 16) | (unsigned short)iy);
            if ((apCell->sCellFlags & 1) == 0)
                pWorldSpace = apCell->pWorldSpace;
            pResult = NavMeshInfoMap_FindNavMeshInfoForCellKey(apMap, pWorldSpace, key);
        }
    }
    return pResult;
}
}   // namespace ns_NavMeshInfoMap_FindNavMeshInfoForCell

// @f4 0x140750b00  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1079
namespace ns_NavMeshInfoMap_FindNavMeshInfoForCellKey {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned __int64 aulData, unsigned int auiSeed) throw();
}

template <class T, class Allocator> class BSTArray;
class BSNavmeshInfo;
class TESWorldSpace;
typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoArray;


// src: PC_PDB_2019 (BSAutoReadLock: read-locks a non-null lock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock)
    {
        pLock->LockForRead();
    }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*>*>)
struct CellKeyNavmeshEntry
{
    unsigned __int64 key;          // 00
    NavmeshInfoArray* value;       // 08
    CellKeyNavmeshEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*>, reduced)
struct CellKeyNavmeshMap
{
    __forceinline CellKeyNavmeshEntry* find(unsigned __int64 aulKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulKey, 0);
        CellKeyNavmeshEntry* pResult = 0;
        if (pEntries)
        {
            CellKeyNavmeshEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aulKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned __int64 aulKey, NavmeshInfoArray*& arValue) const
    {
        CellKeyNavmeshEntry* pEntry = find(aulKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    char unk00[0x0c];
    unsigned int uiCapacity;           // 0c
    unsigned int uiFree;               // 10
    unsigned int uiLastFree;           // 14
    CellKeyNavmeshEntry* pSentinel;    // 18
    void* pAllocatorData;              // 20
    CellKeyNavmeshEntry* pEntries;     // 28
};

class TESWorldSpace
{
public:
    char unk00[0x14];
    unsigned int formID;  // 14
};

// src: PC_PDB_2019 (class NavMeshInfoMap, 264 bytes)
class NavMeshInfoMap
{
public:
    const NavmeshInfoArray* FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey);

    char unk00[0xc8];
    CellKeyNavmeshMap CKNavMeshInfoMap;  // c8
    BSReadWriteLock MapLock;             // f8
};

// src: PC_PDB_2019 0x140750b00
const NavmeshInfoArray* NavMeshInfoMap::FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey)
{
    BSAutoReadLock locker(&MapLock);
    NavmeshInfoArray* pResult = 0;
    if (apWorldSpace) {
        unsigned __int64 ulKey = ((unsigned __int64)apWorldSpace->formID << 32) | (unsigned int)aiCellKey;
        CKNavMeshInfoMap.GetAt(ulKey, pResult);
    }
    return pResult;
}
}   // namespace ns_NavMeshInfoMap_FindNavMeshInfoForCellKey

// @f4 0x140750bd0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1098
namespace ns_NavMeshInfoMap_FindNavMeshInfoForInteriorCell {


class TESObjectCELL {
public:
    uint64_t vtable;
    uint64_t formFlags;
    uint32_t formTypePad;
    uint32_t formID;
};


namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct NavMeshInteriorCellEntry {
    uint64_t key;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* value;
    NavMeshInteriorCellEntry* next;
};

struct NavMeshInteriorCellMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    NavMeshInteriorCellEntry* pSentinel;
    uint64_t unk20;
    NavMeshInteriorCellEntry* pEntries;

    NavMeshInteriorCellEntry* FindBucket(uint64_t key, unsigned int hash) const {
        if (!pEntries) {
            return 0;
        }
        NavMeshInteriorCellEntry* entry = &pEntries[(uiSize - 1) & hash];
        if (!entry || !entry->next) {
            return 0;
        }
        NavMeshInteriorCellEntry* found = 0;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != pSentinel);
        return found;
    }
};

class NavMeshInfoMap {
public:
    uint64_t unk00[25];
    NavMeshInteriorCellMap CKNavMeshInfoMap;
    BSReadWriteLock MapLock;

    // src: PC_PDB_2019 0x140750bd0
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell);
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

// src: PC_PDB_2019 0x140750bd0
BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* NavMeshInfoMap::FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell)
{
    BSAutoReadLock autoLock;
    autoLock.Enter(MapLock);

    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* result = 0;
    if (apCell) {
        uint64_t key = apCell->formID;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        NavMeshInteriorCellEntry* found = CKNavMeshInfoMap.FindBucket(key, hash);
        if (found) {
            result = found->value;
        }
    }

    autoLock.Leave();
    return result;
}
}   // namespace ns_NavMeshInfoMap_FindNavMeshInfoForInteriorCell

// @f4 0x1407511c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshInfoMap_lambda_dbe78581_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshInfoMap_lambda_dbe78581_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshInfoMap_lambda_dbe78581_operator_call

// @f4 0x140751240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshInfoMap_lambda_03ce4f7b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshInfoMap_lambda_03ce4f7b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshInfoMap_lambda_03ce4f7b_operator_call

// @f4 0x1407512f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_a0bb5061_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshInfoMap_lambda_a0bb5061_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshInfoMap_lambda_a0bb5061_operator_call

// @f4 0x140751340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_a0bb5061_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshInfoMap_lambda_a0bb5061_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshInfoMap_lambda_a0bb5061_helper_func_cdecl

// @f4 0x1407513c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_dcb0157e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshInfoMap_lambda_dcb0157e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshInfoMap_lambda_dcb0157e_operator_call

// @f4 0x1407513e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_dcb0157e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool NavMeshInfoMap_lambda_dcb0157e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshInfoMap_lambda_dcb0157e_helper_func_cdecl

// @f4 0x140751470  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfo {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfo(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfo

// @f4 0x1407514d0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x140751580  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSNavmeshInfo_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            BSNavmeshInfo_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x140751650  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo

// @f4 0x140751720  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo

// @f4 0x140751920  bscore/bstarrayalg.h:197
int32_t Find_BSNavmeshInfo_ArrayEqualFunctor_BSScrapArrayAllocator_NavMeshInfoMap(const void* self, const uint64_t* val, uint32_t startIdx) {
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

// @f4 0x140751970  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSNavmeshInfo_ArrayEqualFunctor_BSTArray_NavMeshInfoMap(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1407519c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_NavMeshInfoMap {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_NavMeshInfoMap(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_NavMeshInfoMap

// @f4 0x140751a10  bscore/bstarrayalg.h:220
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshInfoMap(Resource* const& resource) const;
};

int32_t ResourceArray::Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshInfoMap(Resource* const& resource) const
{
    int32_t found = -1;
    for (uint32_t index = 0; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}

// @f4 0x140751a60  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_NavMeshInfoMap {
// BSTArray_ForEach_NavMeshInfoMap: destroys every item an array points to with BSNavmeshInfo_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void BSNavmeshInfo_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_NavMeshInfoMap(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BSNavmeshInfo_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_NavMeshInfoMap

// @f4 0x140751af0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_NavMeshInfoMap {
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

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_NavMeshInfoMap(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_NavMeshInfoMap(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_NavMeshInfoMap

// @f4 0x140751b60  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_NavMeshInfoMap(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x140751bd0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NavMeshInfo {
// Releases one tracked element and, when requested, frees the element array.
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void MemoryManager_Deallocate(void* a1, void* a2, uint32_t a3);

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

struct TrackedElement {
    uint32_t field00;
    uint32_t field04;
    void* field08;
    void* field10;
};

struct ElementContainer {
    uint32_t field00;
    uint32_t count;
    uint32_t field08;
    uint32_t field0c;
    uint64_t field10;
    uint64_t field18;
    TrackedElement* elements;
};

void BSTScatterTableBase_KillTable_NavMeshInfo(ElementContainer* self, void (*aFunctor)(TrackedElement*, void*), bool abFreeMemory)
{
    TrackedElement* elements = self->elements;
    if (elements) {
        uint32_t remaining = self->count;
        if (remaining) {
            TrackedElement* element = elements;
            do {
                --remaining;
                if (!element->field10) {
                    ++element;
                    continue;
                }
                aFunctor(element, &element->field08);
                element->field10 = 0;
                ++element;
            } while (remaining);
        }
        if (abFreeMemory) {
            TrackedElement* block = self->elements;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t count = self->count;
    self->field08 = count;
    self->field0c = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NavMeshInfo

// @f4 0x140751c90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_BSNavmeshInfo {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint64_BSNavmeshInfo(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_BSNavmeshInfo

// @f4 0x140751d50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_NavMeshInfo(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NavMeshInfo(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor

// @f4 0x140751ec0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_BSNavmeshInfo(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_BSNavmeshInfo(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor

// @f4 0x140752030  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NavMeshInfo_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_NavMeshInfo(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_NavMeshInfo_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_NavMeshInfo(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NavMeshInfo_BSTScatterTableKernel

// @f4 0x1407520c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel {
struct ScatterTableEntry;

struct BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel_Table {
    uint8_t base[0x20];
    ScatterTableEntry* entries;
};

struct BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel_Hash* result, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel_Table* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, const uint64_t* extra);
void BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo(BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel_Table* table);

// Hashes the key and inserts it into the scatter table, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel(BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel_Table* table, const uint64_t* aKey, const uint64_t* aValue, const uint64_t* arPreviousValue)
{
    BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel_Hash result;
    BSCRC32_GenerateCRC_uint64(&result, *aKey, 0);
    uint32_t hash = result.value;
    while (!BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableKernel

// @f4 0x140752160  bscore/BSScrapArray.inl:48
void BSTArray_ctor_BSNavmeshInfo_uint(void*);

void* BSScrapArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor(void* apArg1)
{
    BSTArray_ctor_BSNavmeshInfo_uint(apArg1);
    return apArg1;
}

// @f4 0x140752180  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSNavmeshInfo_ctor_NavMeshInfoMap {
void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_uint(void* apThis);

void* BSScrapArray_BSNavmeshInfo_ctor_uint(void* apThis)
{
	BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_uint(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSNavmeshInfo_ctor_NavMeshInfoMap

// @f4 0x1407521a0  bscore/BSScrapArray.inl:48
void BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_uint(void* apThis);

void* BSScrapArray_NavMeshInfo_ctor_uint(void* apThis)
{
	BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_uint(apThis);
	return apThis;
}

// @f4 0x1407521c0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NavMeshInfo_ctor_NavMeshInfoMap {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NavMeshInfo_ctor_NavMeshInfoMap();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NavMeshInfo_ctor_NavMeshInfoMap()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NavMeshInfo_ctor_NavMeshInfoMap

// @f4 0x1407521f0  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_unsigned_int64_ctor {
void BSTArray_unsigned_int64_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_unsigned_int64_ctor(void* apThis)
{
	BSTArray_unsigned_int64_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_unsigned_int64_ctor

// @f4 0x140752210  bscore/BSTArray.inl:72
namespace ns_BSTArray_ctor_BSNavmeshInfo_BSScrapArrayAllocator {
// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(NULL), data(NULL), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* array);
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
class ScrapPointerArray {
public:
    ScrapPointerArray(uint32_t capacity, uint32_t count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// Reserve room for at least `capacity` pointers and start with `count` of them.
ScrapPointerArray::ScrapPointerArray(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(void*)) && aiInitialSize != 0)
    {
        base.size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_ctor_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x1407522a0  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_NavMeshInfoMap {
class ScrapHeap;
struct BSScrapArrayAllocator
{
    ScrapHeap* heap;
    void* entries;
    uint32_t capacity;

    BSScrapArrayAllocator() : heap(0), entries(0), capacity(0) {}
};

struct ArrayAllocatorFunctor
{
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(ArrayCount* count);
bool BSTArrayBase_InitialReserve(ArrayCount* count, ArrayAllocatorFunctor* allocator, uint32_t capacity, uint32_t elementSize);

struct ScrapPointerArray : BSScrapArrayAllocator
{
    ArrayCount count;

    ScrapPointerArray* BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_uint(uint32_t capacity, uint32_t size);
};

extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

ScrapPointerArray* ScrapPointerArray::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_uint(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this->BSScrapArrayAllocator::BSScrapArrayAllocator();
    BSTArrayBase_ctor(&count);
    ArrayAllocatorFunctor allocator;
    allocator.dispatch = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    count.size = 0;
    allocator.allocator = this;
    if (BSTArrayBase_InitialReserve(&count, &allocator, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(void*)) && aiInitialSize)
    {
        count.size = aiInitialSize;
    }
    return this;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_NavMeshInfoMap

// @f4 0x140752330  bscore/BSTArray.inl:72
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_uint {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* Construct(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::Construct(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 8) && aiInitialSize != 0) {
        base.size = aiInitialSize;
    }
    return this;
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_uint

// @f4 0x1407523c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_NavMeshInfoMap {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_NavMeshInfoMap();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_NavMeshInfoMap()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_ctor_NavMeshInfoMap

// @f4 0x1407523f0  bscore/BSTArray.inl:72
namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_unsigned_int64_BSScrapArrayAllocator_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_unsigned_int64_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 8) && aiInitialSize != 0) {
        base.size = aiInitialSize;
    }
    return this;
}
}   // namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_ctor

// @f4 0x140752750
namespace ns_BSScrapArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArrayScrap::BSScrapArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor

// @f4 0x140752780
namespace ns_BSScrapArray_BSNavmeshInfo_dtor_NavMeshInfoMap {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSNavmeshInfo_dtor_NavMeshInfoMap();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSNavmeshInfoPtrArrayScrap::BSScrapArray_BSNavmeshInfo_dtor_NavMeshInfoMap()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSNavmeshInfo_dtor_NavMeshInfoMap

// @f4 0x1407527b0
namespace ns_BSScrapArray_NavMeshInfo_dtor {
struct NavMeshInfo;  // NavMeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NavMeshInfo*, BSScrapArrayAllocator>
struct NavMeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NavMeshInfo_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NavMeshInfoPtrArrayScrap::BSScrapArray_NavMeshInfo_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NavMeshInfo_dtor

// @f4 0x1407527e0
namespace ns_BSScrapArray_unsigned_int64_dtor {
struct UInt64;  // unsigned___int64
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<unsigned___int64, BSScrapArrayAllocator>
struct UInt64ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_unsigned_int64_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UInt64ArrayScrap::BSScrapArray_unsigned_int64_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_unsigned_int64_dtor

// @f4 0x140752810  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSNavmeshInfo_BSScrapArrayAllocator {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSNavmeshInfo_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSNavmeshInfo_BSScrapArrayAllocator()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140752840  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_NavMeshInfoMap {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_NavMeshInfoMap();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_NavMeshInfoMap()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_NavMeshInfoMap

// @f4 0x140752870  bscore/BSTArray.inl:155
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_NavMeshInfo_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_dtor

// @f4 0x1407528a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_unsigned_int64_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_unsigned_int64_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_dtor

// @f4 0x140752970  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NavMeshInfo {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_NavMeshInfo(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_NavMeshInfo(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NavMeshInfo(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_NavMeshInfo

// @f4 0x140752a30  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_BSNavmeshInfo {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTArray_BSNavmeshInfo(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint64_BSNavmeshInfo(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSTArray_BSNavmeshInfo(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_BSNavmeshInfo

// @f4 0x140752d60  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BSNavmeshInfo_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_BSNavmeshInfo_operator_call(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BSNavmeshInfo_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BSNavmeshInfo_operator_call

// @f4 0x140752df0
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap

// @f4 0x140752e70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NavMeshInfo {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_NavMeshInfo(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NavMeshInfo

// @f4 0x140752ec0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSNavmeshInfo {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSNavmeshInfo(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSNavmeshInfo

// @f4 0x140752f10
namespace ns_BSNavmeshInfo_scalar_deleting_dtor {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSNavmeshInfo_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* BSNavmeshInfo_scalar_deleting_dtor(ManagedObject* object, uint32_t deleteFlags)
{
    BSNavmeshInfo_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSNavmeshInfo_scalar_deleting_dtor

// @f4 0x140752f70
namespace ns_ClearPrecomputedPathFlag_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSNavmeshInfoMap_IVisitor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ClearPrecomputedPathFlag_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSNavmeshInfoMap_IVisitor_vftable;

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
}   // namespace ns_ClearPrecomputedPathFlag_scalar_deleting_dtor

// @f4 0x140752fc0
namespace ns_BSNavmeshInfoMap_IVisitor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSNavmeshInfoMap_IVisitor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSNavmeshInfoMap_IVisitor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSNavmeshInfoMap_IVisitor_vftable;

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
}   // namespace ns_BSNavmeshInfoMap_IVisitor_scalar_deleting_dtor

// @f4 0x140753010
namespace ns_NavMeshInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMeshInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshInfo_dtor(apArg1, apArg2);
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
}   // namespace ns_NavMeshInfo_scalar_deleting_dtor

// @f4 0x140753070
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMeshInfoMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshInfoMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshInfoMap_dtor(apArg1, apArg2);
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

// @f4 0x1407530d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSNavmeshInfo_BSScrapArrayAllocator {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_BSNavmeshInfo_BSScrapArrayAllocator(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140753130  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_NavMeshInfoMap {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_NavMeshInfoMap(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_NavMeshInfoMap

// @f4 0x140753190  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfoMap {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfoMap(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfoMap

// @f4 0x1407531f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_Add {

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    NavMeshInfo** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<NavMeshInfo *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct NavMeshInfoScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<NavMeshInfo *, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_NavMeshInfo_BSScrapArrayAllocator_Add(NavMeshInfoScrapArray* array, NavMeshInfo* const* aValue)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &array->allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        NavMeshInfo** dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            *dest = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_Add

// @f4 0x140753250  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_unsigned_int64_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_Add

// @f4 0x1407532b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSNavmeshInfo_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSNavmeshInfo_BSScrapArrayAllocator();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSNavmeshInfo_BSScrapArrayAllocator()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x1407532f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_AddUninitialized_NavMeshInfoMap {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_AddUninitialized_NavMeshInfoMap

// @f4 0x140753330  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_AddUninitialized_NavMeshInfoMap {
struct BSNavmeshInfo;  // BSNavmeshInfo

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_AddUninitialized_NavMeshInfoMap

// @f4 0x140753370  bscore/BSTArray.inl:731
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_AddUninitialized {
struct NavMeshInfo;  // NavMeshInfo
class ScrapHeap;

// BSTArray<NavMeshInfo*, BSScrapArrayAllocator>
struct NavMeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshInfo*));
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1407533b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_AddUninitialized {
struct UInt64;  // unsigned___int64
class ScrapHeap;

// BSTArray<unsigned___int64, BSScrapArrayAllocator>
struct UInt64ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UInt64ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(unsigned___int64) */);
}
}   // namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1407533f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NavMeshInfo {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NavMeshInfo(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NavMeshInfo

// @f4 0x140753440  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSNavmeshInfo {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTArray_BSNavmeshInfo(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSNavmeshInfo

// @f4 0x140753590  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSNavmeshInfo_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSNavmeshInfo_BSScrapArrayAllocator(bool enable);
};

void NiCamera::BSTArray_Clear_BSNavmeshInfo_BSScrapArrayAllocator(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x1407535c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_NavMeshInfoMap {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_NavMeshInfoMap(bool enable);
};

void NiCamera::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_NavMeshInfoMap(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_NavMeshInfoMap

// @f4 0x1407535f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_NavMeshInfo_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_NavMeshInfo_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_Clear

// @f4 0x140753620  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_unsigned_int64_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_unsigned_int64_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_Clear

// @f4 0x140753740  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NavMeshInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NavMeshInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NavMeshInfo

// @f4 0x140753780  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSNavmeshInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSNavmeshInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSNavmeshInfo

// @f4 0x140753960  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_NavMeshInfoMap_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_NavMeshInfoMap_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_NavMeshInfoMap_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshInfoMap_2

// @f4 0x1407539c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_NavMeshInfoMap_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_NavMeshInfoMap_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_NavMeshInfoMap_2

// @f4 0x140753a40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NavMeshInfo {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_NavMeshInfo(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NavMeshInfo

// @f4 0x140753af0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_BSNavmeshInfo {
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

bool BSTScatterTableBase_GetAtImpl_BSTArray_BSNavmeshInfo(HashTable *table, const void **aKey, uint64_t *aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_BSNavmeshInfo

// @f4 0x140753ba0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:73
uint64_t PathingCell_GetInteriorCell(uint64_t);

uint32_t GetKeyForNavMeshInfo(uint64_t apNavMeshInfo)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apNavMeshInfo + 0x50);
    const uint64_t callResult1 = PathingCell_GetInteriorCell(value1);
    if (callResult1 != 0) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x14);
        return value3;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(apNavMeshInfo + 0x50);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
    return value4;
}

// @f4 0x140753bd0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NavMeshInfo {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_NavMeshInfo(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NavMeshInfo

// @f4 0x140753c30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_BSNavmeshInfo {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BSTArray_BSNavmeshInfo(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_BSNavmeshInfo

// @f4 0x140753da0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSNavmeshInfo {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BSNavmeshInfo(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BSNavmeshInfo

// @f4 0x140753de0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialReserve_NavMeshInfoMap {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialReserve_NavMeshInfoMap(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialReserve_NavMeshInfoMap

// @f4 0x140753e20  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_NavMeshInfo_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_NavMeshInfo_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_InitialReserve

// @f4 0x140753e60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_unsigned_int64_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_unsigned_int64_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_InitialReserve

// @f4 0x140753ea0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_BSNavmeshInfo {
class ScrapHeap;

// src: PDB 1.10.155
struct BSTArrayAllocatorFunctor_BSScrapArrayAllocator
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, BSTArrayAllocatorFunctor_BSScrapArrayAllocator* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_NavmeshInfoArray_BSScrapArrayAllocator
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool BSTArray_InitialSetup_BSNavmeshInfo(BSTArray_NavmeshInfoArray_BSScrapArrayAllocator* this_, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    BSTArrayBase* base = &this_->base;
    unsigned int initialSize = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    BSTArrayAllocatorFunctor_BSScrapArrayAllocator arFunctor;
    arFunctor.pAllocator = &this_->allocator;
    base->size = 0;
    arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

    bool result = BSTArrayBase_InitialReserve(base, &arFunctor, aiInitialSize, 8);
    if (result && initialSize != 0)
        base->size = initialSize;
    return result;
}
}   // namespace ns_BSTArray_InitialSetup_BSNavmeshInfo

// @f4 0x140753f00  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialSetup {
struct ScrapHeap;

bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// BSScrapArray<T*>.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialSetup(uint32_t capacity, uint32_t count);
};

// Empties the array and allocates room for at least count pointers; then takes count as the size.
void ScrapPointerArray::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    if (BSTArrayBase_InitialReserve(this, allocator, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(void*)) && aiInitialSize)
        size = aiInitialSize;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InitialSetup

// @f4 0x140753f60  bscore/BSTArray.inl:1495
namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_NavMeshInfo_BSScrapArrayAllocator_InitialSetup

// @f4 0x140753fc0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_unsigned_int64_BSScrapArrayAllocator_InitialSetup

// @f4 0x140754060  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x140754090  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NavMeshInfo()
{
}

// @f4 0x1407540a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_BSNavmeshInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTArray_BSNavmeshInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_BSNavmeshInfo

// @f4 0x1407540b0  bspathfinding/BSNavmeshInfo.h:284
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* BSNavmeshInfo_QCell(Word50Holder* object)
{
    return &object->unk50;
}

// @f4 0x1407540c0  shared/pathfinding/navmeshinfo/NavMeshInfo.h:112
namespace ns_NavMeshInfo_QCell {
struct NavMeshInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pConnectedDoorsA;
    uint64_t pAdjacentMeshesA;
    uint64_t AdjacentDynamicMeshesA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pNavMesh;
    uint64_t pBounds;
    BSPathingCell* spCell;
    void* QCell();
};

void* NavMeshInfo::QCell() {
    return spCell;
}
}   // namespace ns_NavMeshInfo_QCell

// @f4 0x1407540d0  shared/pathfinding/pathing/PathingCellInfo.h:56
namespace ns_PathingCellInfo_QCellKey {
// An object with a 32-bit field at 0x04; the words above it are not read here.
struct PathingCellInfo
{
    uint32_t WorldSpaceID;
    uint32_t iCellKey;   // 0x04
    uint32_t QCellKey();
};

// Reads the object's 32-bit field at 0x04.
uint32_t PathingCellInfo::QCellKey()
{
    return iCellKey;
}
}   // namespace ns_PathingCellInfo_QCellKey

// @f4 0x1407540e0  bspathfinding/BSNavmeshInfo.h:144
struct BSNavmeshInfo_QConnectedDoor_Entry
{
    uint64_t data;
};

// Reasoned: the entry at a 16-bit index (entries at 0x10).
struct BSNavmeshInfo_QConnectedDoor_Table
{
    BSNavmeshInfo_QConnectedDoor_Entry* BSNavmeshInfo_QConnectedDoor(uint16_t index);

    uint8_t              unk00[0x10];
    BSNavmeshInfo_QConnectedDoor_Entry* entries; // 0x10
};

BSNavmeshInfo_QConnectedDoor_Entry* BSNavmeshInfo_QConnectedDoor_Table::BSNavmeshInfo_QConnectedDoor(uint16_t index)
{
    return &entries[index];
}

// @f4 0x1407540f0  bspathfinding/BSNavmeshInfo.h:178
namespace ns_BSNavmeshInfo_QHasPrecomputedPaths {
struct BSNavmeshInfo
{
    uint32_t BSNavmeshInfo_QHasPrecomputedPaths() const;

    uint8_t unk00[0x5A];
    uint8_t unkBits : 6; // 0x5A
    uint8_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t BSNavmeshInfo::BSNavmeshInfo_QHasPrecomputedPaths() const
{
    return flag;
}
}   // namespace ns_BSNavmeshInfo_QHasPrecomputedPaths

// @f4 0x140754100  bscore/BSTScatterTable.h:1615
// Returns the object it was given.
void* BSTScatterTableDefaultKVStorage_unsigned_int_NavMeshInfo_QKey(void* self)
{
    return self;
}

// @f4 0x140754110  bscore/BSTScatterTable.h:1615
// Returns the object it was given.
void* BSTScatterTableDefaultKVStorage_QKey_BSNavmeshInfo(void* self)
{
    return self;
}

// @f4 0x140754120  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_NavMeshInfo {
// Returns the object it was given.
void* BSTScatterTableEntry_QKey_NavMeshInfo(void* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_NavMeshInfo

// @f4 0x140754130  bscore/BSTScatterTable.h:77
// Returns the object it was given.
void* BSTScatterTableEntry_QKey_BSTArray_BSNavmeshInfo(void* self)
{
    return self;
}

// @f4 0x140754140  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_NavMeshInfo(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x140754150  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSTArray_BSNavmeshInfo(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x140754160  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_NavMeshInfo {
// Stand-in for the pair of counters whose difference is reported.
struct CounterPair
{
    uint32_t unk00;                 // 0x00
    int32_t unk04;                  // 0x04
    int32_t unk08;                  // 0x08
};

// Returns the difference between the two counters.
int32_t BSTScatterTableBase_QSizeImpl_NavMeshInfo(const CounterPair* self)
{
    return self->unk04 - self->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_NavMeshInfo

// @f4 0x140754170  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSTArray_BSNavmeshInfo {
// Stand-in for the pair of counters whose difference is reported.
struct CounterPair
{
    uint32_t unk00;                 // 0x00
    int32_t unk04;                  // 0x04
    int32_t unk08;                  // 0x08
};

// Returns the difference between the two counters.
int32_t BSTScatterTableBase_QSizeImpl_BSNavmeshInfo(const CounterPair* self)
{
    return self->unk04 - self->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSTArray_BSNavmeshInfo

// @f4 0x140754180  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_NavMeshInfo[];

void* BSTScatterTableKernel_QTerminatorAddr_NavMeshInfo()
{
    return BSTScatterTableKernel_deadbeef_NavMeshInfo;
}

// @f4 0x140754190  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTArray_BSNavmeshInfo {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSTArray_BSNavmeshInfo[];

void* BSTScatterTableKernel_QTerminatorAddr_BSTArray_BSNavmeshInfo()
{
    return BSTScatterTableKernel_deadbeef_BSTArray_BSNavmeshInfo;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTArray_BSNavmeshInfo

// @f4 0x1407541a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_NavMeshInfo_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_NavMeshInfo_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_NavMeshInfo_QValue

// @f4 0x1407541b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSNavmeshInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSNavmeshInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSNavmeshInfo

// @f4 0x1407541c0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_NavMeshInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_NavMeshInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_NavMeshInfo

// @f4 0x1407541d0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSTArray_BSNavmeshInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSTArray_BSNavmeshInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSTArray_BSNavmeshInfo

// @f4 0x1407541e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NavMeshInfo {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_NavMeshInfo_BSTScatterTableHeapAllocator(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_NavMeshInfo();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_NavMeshInfo() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_NavMeshInfo_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NavMeshInfo

// @f4 0x1407542f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo

// @f4 0x140754400  bscore/BSTArray.inl:1040
void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140754460  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_NavMeshInfo_BSTScatterTableBase {
void BSTScatterTableBase_RemoveAtImpl_NavMeshInfo_Iterator(void*, void*);

void* BSTHashMapBase_RemoveAt_NavMeshInfo_BSTScatterTableBase(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_NavMeshInfo_Iterator(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_NavMeshInfo_BSTScatterTableBase

// @f4 0x140754480  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_NavMeshInfo {
// BSTHashMapBase_RemoveAt_uint_NavMeshInfo: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_NavMeshInfo(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_NavMeshInfo(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_NavMeshInfo

// @f4 0x1407544e0  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableBase {
void BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_Iterator(void*, void*);

void* BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableBase(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_Iterator(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableBase

// @f4 0x140754500  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTDefaultScatterTable {
// BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTDefaultScatterTable: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTDefaultScatterTable(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTDefaultScatterTable(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint64_BSTArray_BSNavmeshInfo_BSTDefaultScatterTable

// @f4 0x140754560  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_NavMeshInfo {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_NavMeshInfo(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_NavMeshInfo

// @f4 0x140754590  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSTArray_BSNavmeshInfo {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSTArray_BSNavmeshInfo(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSTArray_BSNavmeshInfo

// @f4 0x1407545c0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NavMeshInfo_Iterator {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* BSTScatterTableBase_RemoveAtImpl_NavMeshInfo_Iterator(HashTable* table, HashIterator* result, HashIterator* aWhere)
{
    HashEntry* entry = aWhere->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, aWhere->end))
            ++entry;
    }
    HashEntry* end = aWhere->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NavMeshInfo_Iterator

// @f4 0x1407546c0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NavMeshInfo_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_RemoveAtImpl_uint_NavMeshInfo: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint_NavMeshInfo(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint_NavMeshInfo(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_NavMeshInfo(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NavMeshInfo_BSTScatterTableHeapAllocator

// @f4 0x140754720  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_Iterator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry
{
    uint64_t key;
    void* value;
    Entry* next;
};

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->next == nullptr;
}

struct Iterator
{
    Entry* current;
    Entry* end;

    Iterator(Entry* currentEntry, Entry* endEntry) : current(currentEntry), end(endEntry) {}
};

struct ScatterTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    Iterator BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_Iterator(const Iterator& position);
};

Iterator ScatterTable::BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_Iterator(const Iterator& aWhere) // src: PC_PDB_2019 0x140754720
{
    Entry* current = aWhere.current;
    if (current)
    {
        Entry* successor = current->next;
        if (successor)
        {
            if (successor == chainEnd)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, current->key, 0);
                Entry* bucket = &entries[(capacity - 1) & hash];
                if (bucket != current)
                {
                    while (bucket->next != current)
                        bucket = bucket->next;
                    bucket->next = chainEnd;
                }
                successor = current;
                ++current;
            }
            else
            {
                current->key = successor->key;
                current->value = successor->value;
                current->next = successor->next;
                if (successor < current)
                    ++current;
            }
            successor->next = nullptr;
            ++freeCount;
        }

        while (IsEmpty(current, aWhere.end))
            ++current;
    }
    return Iterator(current, aWhere.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_Iterator

// @f4 0x140754820  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_BSNavmeshInfo(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator

// @f4 0x1407548c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_NavMeshInfoMap {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_NavMeshInfoMap(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_NavMeshInfoMap(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetAllocSize_NavMeshInfoMap

// @f4 0x140754920  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NavMeshInfo_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NavMeshInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NavMeshInfo_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NavMeshInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NavMeshInfo_BSTScatterTableHeapAllocator

// @f4 0x140754a70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_BSNavmeshInfo(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_BSNavmeshInfo(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator

// @f4 0x140754bc0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NavMeshInfo_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_NavMeshInfo(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_NavMeshInfo_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_NavMeshInfo(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NavMeshInfo_BSTScatterTableHeapAllocator

// @f4 0x140754c50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSTArray_BSNavmeshInfo_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTArray_BSNavmeshInfo(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSNavmeshInfo_BSTScatterTableHeapAllocator

// @f4 0x140754cf0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_NavMeshInfoMap {
struct Entry;

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool BSTArrayHeapAllocator_Allocate(EntryArray* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(EntryArray* array, uint32_t capacity, uint32_t size,
                   uint32_t start, uint32_t offset, uint32_t entrySize);

bool BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_NavMeshInfoMap(EntryArray* array, uint32_t aiNewSize)
{
    const uint32_t entrySize = sizeof(*array->entries);
    bool success = true;
    if (!aiNewSize)
    {
        if (array->entries)
        {
            array->size = aiNewSize;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (aiNewSize == size)
        {
            success = aiNewSize == size;
        }
        else if (aiNewSize > array->capacity)
        {
            if (!array->capacity)
            {
                success = BSTArrayHeapAllocator_Allocate(array, aiNewSize, entrySize);
            }
            else
            {
                success = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, size, 0, 0, entrySize);
            }
        }
    }
    if (success)
    {
        array->size = aiNewSize;
    }
    return success;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_NavMeshInfoMap

// @f4 0x142a64b90  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap);
}

// @f4 0x142a64bc0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshInfoMap()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a64bd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap

// @f4 0x142a64be0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap

// @f4 0x142a64bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap

// @f4 0x142a64c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap

// @f4 0x142a64c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap

// @f4 0x142a64c20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMeshInfoMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshInfoMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMeshInfoMap, 0);
}

// @f4 0x142a64c30  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:43


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFixNavmeshInfosOnLoadSC;   // INISetting "bFixNavmeshInfosOnLoad:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFixNavmeshInfosOnLoadSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFixNavmeshInfosOnLoad:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the key of the setting at bFixNavmeshInfosOnLoadSC)
void InitINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFixNavmeshInfosOnLoadSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFixNavmeshInfosOnLoadSC);
}

// @f4 0x142a64c90  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:44
namespace ns_init_bUseTaskletsToRecomputeBoundsSC {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseTaskletsToRecomputeBoundsSC;   // INISetting "bUseTaskletsToRecomputeBounds:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseTaskletsToRecomputeBoundsSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTaskletsToRecomputeBounds:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the key of the setting at bUseTaskletsToRecomputeBoundsSC)
void InitINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseTaskletsToRecomputeBoundsSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseTaskletsToRecomputeBoundsSC);
}
}   // namespace ns_init_bUseTaskletsToRecomputeBoundsSC

// @f4 0x142bbdb60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap

// @f4 0x142bbdbc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap

// @f4 0x142bbdbd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap

// @f4 0x142bbdbe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap

// @f4 0x142bbdbf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap

// @f4 0x142bbdc00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap

// @f4 0x142bbdc10
namespace ns_atexit_bFixNavmeshInfosOnLoadSC {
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

// The INI setting "bFixNavmeshInfosOnLoad:Pathfinding".
extern SettingT<INISettingCollection> bFixNavmeshInfosOnLoadSC;

// Exit-time destructor of the INI setting "bFixNavmeshInfosOnLoad:Pathfinding".  src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the setting's key)
void DestroyINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    bFixNavmeshInfosOnLoadSC.~SettingT();
}
}   // namespace ns_atexit_bFixNavmeshInfosOnLoadSC

// @f4 0x142bbdc50
namespace ns_atexit_bUseTaskletsToRecomputeBoundsSC {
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

// The INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".
extern SettingT<INISettingCollection> bUseTaskletsToRecomputeBoundsSC;

// Exit-time destructor of the INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".  src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the setting's key)
void DestroyINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    bUseTaskletsToRecomputeBoundsSC.~SettingT();
}
}   // namespace ns_atexit_bUseTaskletsToRecomputeBoundsSC
