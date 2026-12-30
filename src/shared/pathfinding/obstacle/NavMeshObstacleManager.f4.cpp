// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/TESChildCell.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/BGSKeyword.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshReferenceObstacleArray.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSTaskJobber.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "types/TBO_InstanceData.h"

// @f4 0x140757450  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:472
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_OnDoorOpen {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

// @f4-second-body 0x14021ed80
template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

// @f4-second-body 0x140760bc0
template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool HasKey(const typename Kernel::Key& key) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key) != 0;
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool HasKey(const K& key) const { return table.HasKey(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESBoundObject : public TESForm {
};

class TESObjectDOOR : public TESBoundObject {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unka0;
    uint64_t pSwapForm;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t pData;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t pKeywordsA;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t pTerminal;
    uint64_t unk100;
    uint64_t AltOpenText_StringData_pData;
    uint64_t AltCloseText_StringData_pData;
    uint64_t pOpenSound;
    uint64_t pCloseSound;
    uint64_t pLoopSound;
    uint8_t cFlags;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
};

class OBJ_REFR {
public:
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm {
public:
    unsigned int GetFormID() const { return iFormID; }
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
};


class NavMeshObstacleManager {
public:
    void OnDoorOpen(TESObjectREFR* apDoorRef);
    void OnDoorClose(TESObjectREFR* apDoorRef);
    void AddObstacleForReference(TESObjectREFR* apReference);
    void RemoveObstacleForReference(TESObjectREFR* apReference);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t FormIDMap_pTerminator;
    uint64_t unk28;
    uint64_t FormIDMap_pTable;
    uint64_t QueuedRefsToAddA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t QueuedRefsToRemoveA_pBuffer;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t ObstaclesUpdateA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t ObstaclesToAddToUpdateA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t ObstaclesToRemoveFromUpdateA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t ColObjToObstacleMap_pTerminator;
    uint64_t unkd0;
    uint64_t ColObjToObstacleMap_pTable;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t RemoveSignalSet_pTerminator;
    uint64_t unk100;
    uint64_t RemoveSignalSet_pTable;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t LostCollisionObjectSet_pTerminator;
    uint64_t unk130;
    uint64_t LostCollisionObjectSet_pTable;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedClosedDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedOpenDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

extern BSReadWriteLock UpdateLock;

// src: PC_PDB_2019 0x140757450
void NavMeshObstacleManager::OnDoorOpen(TESObjectREFR* apDoorRef)
{
    AutoMemContext context(0x4b);
    BSAutoWriteLock lock(UpdateLock);

    unsigned int id = apDoorRef->GetFormID();
    TESBoundObject* object = apDoorRef->GetObjectReference();
    if (object->cFormType == 0x20) {
        if (!(static_cast<TESObjectDOOR*>(object)->cFlags & 0x10))
            AddObstacleForReference(apDoorRef);
        if (!ClosedDoorMap.HasKey(id))
            RemoveFirstEqualFast(QueuedClosedDoorA, apDoorRef);
        if (!OpenDoorMap.HasKey(id))
            AddUnique(QueuedOpenDoorA, id);
    }
}
}   // namespace ns_NavMeshObstacleManager_OnDoorOpen
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407575b0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:506
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_OnDoorClose {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

// @f4-second-body 0x14021ef30
template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

// @f4-second-body 0x140760a80
template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool HasKey(const typename Kernel::Key& key) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key) != 0;
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool HasKey(const K& key) const { return table.HasKey(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESBoundObject : public TESForm {
};

class TESObjectDOOR : public TESBoundObject {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unka0;
    uint64_t pSwapForm;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t pData;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t pKeywordsA;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t pTerminal;
    uint64_t unk100;
    uint64_t AltOpenText_StringData_pData;
    uint64_t AltCloseText_StringData_pData;
    uint64_t pOpenSound;
    uint64_t pCloseSound;
    uint64_t pLoopSound;
    uint8_t cFlags;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
};

class OBJ_REFR {
public:
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm {
public:
    unsigned int GetFormID() const { return iFormID; }
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
};


class NavMeshObstacleManager {
public:
    void OnDoorOpen(TESObjectREFR* apDoorRef);
    void OnDoorClose(TESObjectREFR* apDoorRef);
    void AddObstacleForReference(TESObjectREFR* apReference);
    void RemoveObstacleForReference(TESObjectREFR* apReference);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t FormIDMap_pTerminator;
    uint64_t unk28;
    uint64_t FormIDMap_pTable;
    uint64_t QueuedRefsToAddA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t QueuedRefsToRemoveA_pBuffer;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t ObstaclesUpdateA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t ObstaclesToAddToUpdateA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t ObstaclesToRemoveFromUpdateA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t ColObjToObstacleMap_pTerminator;
    uint64_t unkd0;
    uint64_t ColObjToObstacleMap_pTable;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t RemoveSignalSet_pTerminator;
    uint64_t unk100;
    uint64_t RemoveSignalSet_pTable;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t LostCollisionObjectSet_pTerminator;
    uint64_t unk130;
    uint64_t LostCollisionObjectSet_pTable;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedClosedDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedOpenDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

extern BSReadWriteLock UpdateLock;

// src: PC_PDB_2019 0x1407575b0
void NavMeshObstacleManager::OnDoorClose(TESObjectREFR* apDoorRef)
{
    AutoMemContext context(0x4b);
    BSAutoWriteLock lock(UpdateLock);

    unsigned int id = apDoorRef->GetFormID();
    TESBoundObject* object = apDoorRef->GetObjectReference();
    if (object->cFormType == 0x20) {
        if (!(static_cast<TESObjectDOOR*>(object)->cFlags & 0x10))
            RemoveObstacleForReference(apDoorRef);
        if (!OpenDoorMap.HasKey(id))
            RemoveFirstEqualFast(QueuedOpenDoorA, id);
        if (!ClosedDoorMap.HasKey(id))
            AddUnique(QueuedClosedDoorA, apDoorRef);
    }
}
}   // namespace ns_NavMeshObstacleManager_OnDoorClose
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140757d30  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1245
namespace ns_NavMeshObstacleManager_Update {
class BSPathManager;
class NavMeshObstacleManager;
class BSPathManager {
public:
    static BSPathManager * QInstance();
    void RequestPause();
    bool QPaused();
    void Resume();
};
class NavMeshObstacleManager {
public:
    void Update();
private:
    void ProcessLostCollisionObjects();
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessActivatedObstacles();
    void ProcessDeactivatedObstacles();
    void ProcessAllObstacles();
    void ProcessAllClosedDoors();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    unsigned int GetBackgroundTaskCount();
    unsigned int GetProcessedTaskCount();
};

extern uint8_t UpdateLock;
extern float appTimer_fDelta;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140757d30
void NavMeshObstacleManager::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v5;
    uint32_t v6;

    MemoryContextScope ctx0(0x4b);
    ((BSReadWriteLock *)((uint8_t *)&UpdateLock))->LockForWrite();
    *(float *)(self + 0x2b0) = *(float *)(self + 0x2b0) - appTimer_fDelta;
    switch (*(int *)(self + 0x2a8)) {
    case 3:
        if (self[0x2ac] != 0) {
            ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
            self[0x2ac] = 0;
        }
        break;
    case 2:
        if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
            v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
            if (v5 != v6) break;
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            if (!((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) break;
            ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
            ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
        } else {
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() == 0) {
                *(uint32_t *)(self + 0x2a8) = 3;
            }
        }
        break;
    case 1:
        if (((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) {
            ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
                ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
                ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            }
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
            *(uint32_t *)(self + 0x2a8) = 0;
            *(uint32_t *)(self + 0x2b0) = 0x3f000000;
        }
        break;
    case 0:
        ((NavMeshObstacleManager *)(self))->ProcessLostCollisionObjects();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedReferences();
        ((NavMeshObstacleManager *)(self))->ProcessNewReferences();
        ((NavMeshObstacleManager *)(self))->ProcessOpenDoors();
        ((NavMeshObstacleManager *)(self))->ProcessClosedDoors();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedDoors();
        if (self[1] != 0) {
            ((NavMeshObstacleManager *)(self))->ProcessAllObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessAllClosedDoors();
            self[1] = 0;
        } else {
            ((NavMeshObstacleManager *)(self))->ProcessDeactivatedObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessActivatedObstacles();
        }
        ((NavMeshObstacleManager *)(self))->ProcessMovingReferences();
        v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
        v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
        if ((int)(*(uint32_t *)(self + 0x24c) - *(uint32_t *)(self + 0x250)) != 0) {
            if (v6 != 0) goto chk;
            goto ready;
        } else {
            if (v6 == 0) break;
        }
    chk:
        if (v6 != v5) break;
    ready:
        if (0.0f >= *(float *)(self + 0x2b0)) {
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            *(uint32_t *)(self + 0x2a8) = 1;
        }
        break;
    }
    ((BSReadWriteLock *)((uint8_t *)&UpdateLock))->UnlockWrite();
}
}   // namespace ns_NavMeshObstacleManager_Update

// @f4 0x1407582c0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2334
namespace ns_NavMeshObstacleManager_PrintDebugText {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other)
    {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    typedef V ValueType;

    bool IsEmpty() const { return !next; }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }
    E& operator*() const { return *entry; }

    E* entry;
    E* last;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    iterator begin() const { return iterator(entries, size); }
    iterator end() const { return iterator(entries ? entries + size : 0); }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

enum DEBUGTEXT_LOCATION {
};

class IDebugText {
public:
    virtual ~IDebugText();
    virtual void Reset();
    virtual void SkipLine(DEBUGTEXT_LOCATION aeLocation, int aiCount);
    virtual void Unk03();
    virtual void Unk04();
    virtual void VAPrintX();
    virtual void Print(DEBUGTEXT_LOCATION aeLocation, int aiColor, const char* apFormat, ...);
};

class ObstacleTaskData {
public:
    void PrintDebugText(DEBUGTEXT_LOCATION aeLocation, IDebugText* apText);
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    uint64_t pColObj_m_pObject;
    uint64_t spCoverData_m_pObject;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t iLastUpdateTime;
    unsigned int uiFormID;
};

class BSNavmeshObstacleUndoData : public NiRefObject {
public:
    int eType;
    NiPointer<BSNavmeshObstacleData> spObstacle;
};

class BSNavmesh : public NiRefObject {
public:
    uint64_t Vertices_pBuffer;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t Triangles_pBuffer;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t ExtraEdgeInfo_pBuffer;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t DoorPortals_pBuffer;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t ClosedDoors_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t CoverArray_pBuffer;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t CoverMap_pTerminator;
    uint64_t unk0C0;
    uint64_t CoverMap_pTable;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t MeshGrid_GridData;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> ObstacleUndoA;
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            delete this;
    }
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray : public BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator> {
public:
    NiPointer<NavMesh> GetNavMesh(uint32_t auiIndex)
    {
        BSAutoReadLock lock(NavMeshArray_ArrayAccessLock);
        NavMesh* pNavMesh = auiIndex >= size ? 0 : (*this)[auiIndex].m_pObject;
        return NiPointer<NavMesh>(pNavMesh);
    }
};

class TESObjectCELL;

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& arX, int& arY) const;
    NavMeshArray* GetNavMeshArray();
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t cCellFlags;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t cCellState;
    uint8_t bAutoWaterLoaded;
    uint8_t bCellDetached;
    uint8_t unk47;
    uint64_t spExtraList_pPtr;
    uint64_t pCellDataInterior;
    uint64_t pCellLand;
    uint64_t unk060;
    uint64_t pNavMeshes;
    uint64_t ReferencesA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t spAutoWater_pPtr;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t WaterSet_pTerminator;
    uint64_t unk0B0;
    uint64_t WaterSet_pTable;
    uint64_t unk0C0;
    TESWorldSpace* pWorldSpace;
};

class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* tes_2;


namespace {
struct DebugTextPrinterFunctor {
    DebugTextPrinterFunctor(IDebugText* apText) : pText(apText) {}
    BSContainer::ForEachResult DebugTextPrinterFunctor_operator_call_NiPointer(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> aspArray);

    IDebugText* pText;
};
}

class NavMeshObstacleManager {
public:
    void PrintDebugText(IDebugText* apText);

    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    uint64_t QueuedRefsToAddA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t QueuedRefsToRemoveA_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t ObstaclesUpdateA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t ObstaclesToAddToUpdateA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t ObstaclesToRemoveFromUpdateA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t ColObjToObstacleMap_pTerminator;
    uint64_t unk0D0;
    uint64_t ColObjToObstacleMap_pTable;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t RemoveSignalSet_pTerminator;
    uint64_t unk100;
    uint64_t RemoveSignalSet_pTable;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t LostCollisionObjectSet_pTerminator;
    uint64_t unk130;
    uint64_t LostCollisionObjectSet_pTable;
    uint64_t QueuedClosedDoorA_pBuffer;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t QueuedOpenDoorA_pBuffer;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t QueuedRemovedDoorA_pBuffer;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t OpenDoorMap_pTerminator;
    uint64_t unk1A8;
    uint64_t OpenDoorMap_pTable;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t ClosedDoorMap_pTerminator;
    uint64_t unk1D8;
    uint64_t ClosedDoorMap_pTable;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t ObstacleTaskletJobber_pJobListAddingHeads;
    uint64_t ObstacleTaskletJobber_ppJobListAddingTails;
    uint64_t ObstacleTaskletJobber_pYieldingTaskHead;
    uint64_t ObstacleTaskletJobber_ppYieldingTaskTail;
    uint64_t unk220;
    uint64_t ObstacleTaskletJobber_uiAddedCount;
    uint64_t unk230;
    uint64_t unk238;
    BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable> CurrentNavMeshTaskMap;
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> BackgroundTasks;
};

// src: PC_PDB_2019 0x1407582c0
void NavMeshObstacleManager::PrintDebugText(IDebugText* apText)
{
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(0), 1, "Background Tasks:");
    for (uint32_t i = 0; i < BackgroundTasks.size; ++i)
        BackgroundTasks[i]->PrintDebugText(static_cast<DEBUGTEXT_LOCATION>(0), apText);
    apText->SkipLine(static_cast<DEBUGTEXT_LOCATION>(0), 3);
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(0), 1, "Next Batch:");
    DebugTextPrinterFunctor ftor(apText);
    for (BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable>::iterator it = CurrentNavMeshTaskMap.begin(), itEnd = CurrentNavMeshTaskMap.end(); it != itEnd; ++it)
        it->second->PrintDebugText(static_cast<DEBUGTEXT_LOCATION>(0), apText);
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "Current Navmeshes:");
    if (tes_2->GetCurrentCell()) {
        int cellx;
        int celly;
        tes_2->GetCurrentCell()->GetDataXandY(cellx, celly);
        TESObjectCELL* pCurrentCell = tes_2->GetCurrentCell();
        if (!pCurrentCell->IsInterior() && pCurrentCell->pWorldSpace) {
            TESWorldSpace* pWorldSpace = pCurrentCell->pWorldSpace;
            for (int x = cellx - 1; x <= cellx + 1; ++x) {
                for (int y = celly - 1; y <= celly + 1; ++y) {
                    TESObjectCELL* pCell = pWorldSpace->GetCellFromKey((static_cast<short>(x) << 16) | static_cast<unsigned short>(y));
                    if (pCell) {
                        NavMeshArray* pNavMeshes = pCell->GetNavMeshArray();
                        if (pNavMeshes) {
                            for (uint32_t i = 0; i < pNavMeshes->size; ++i) {
                                NiPointer<NavMesh> spNavMesh = pNavMeshes->GetNavMesh(i);
                                apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "Navmesh %08x:", spNavMesh->iFormID);
                                for (uint32_t j = 0; j < spNavMesh->ObstacleUndoA.size; ++j) {
                                    NiPointer<BSNavmeshObstacleUndoData> spUndo = spNavMesh->ObstacleUndoA[j];
                                    switch (spUndo->eType) {
                                    case 1:
                                        apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "\tObstacle %08x (ACTIVE)", spUndo->spObstacle ? spUndo->spObstacle->uiFormID : -1);
                                        break;
                                    case 2:
                                        apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "\tObstacle %08x (UNDONE)", spUndo->spObstacle ? spUndo->spObstacle->uiFormID : -1);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(1), 3, "Current Obstacles:");
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable>::iterator it = FormIDMap.begin(), itEnd = FormIDMap.end(); it != itEnd && result == BSContainer::kContinue; ++it)
        result = ftor.DebugTextPrinterFunctor_operator_call_NiPointer(it->first, it->second);
}
}   // namespace ns_NavMeshObstacleManager_PrintDebugText

// @f4 0x140758740  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1874
namespace ns_NavMeshObstacleManager_AddProcessedTask {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

struct SafeSleep {
    unsigned spins;
    SafeSleep() : spins(0) {}
    void Wait() {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class ObstacleTaskData;
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
};

class NavMeshObstacleManager {
public:
    char obstacleState[648];
    BSTArray<ObstacleTaskData*> ProcessedTasks;
    BSSpinLock ProcessedTaskLock;
    void AddProcessedTask(ObstacleTaskData* apTaskData);
};

// src: PC_PDB_2019 0x140758740
void NavMeshObstacleManager::AddProcessedTask(ObstacleTaskData* apTaskData)
{
    MemoryContextScope context(0x4b);
    unsigned thread = GetCurrentThreadId();
    long* count = reinterpret_cast<long*>(const_cast<uint32_t*>(&ProcessedTaskLock.lockCount));
    if (ProcessedTaskLock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        SafeSleep backoff;
        while (_InterlockedCompareExchange(count, 1, 0)) {
            backoff.Wait();
        }
        ProcessedTaskLock.owningThread = thread;
        _mm_mfence();
    }
    ProcessedTasks.Add(apTaskData);
    ProcessedTaskLock.Unlock();
}
}   // namespace ns_NavMeshObstacleManager_AddProcessedTask

// @f4 0x140758d10  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:822
namespace ns_NavMeshObstacleManager_AddObstacleToUpdateList {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class bhkNPCollisionObject;

class CollisionObjectArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;
};

extern BSSpinLock AddObstaclesLock;    // AddObstaclesLock

class NavMeshObstacleManager
{
public:
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);

    char pad00[0x80];
    CollisionObjectArray ObstaclesToAddToUpdateA;     // 0x80
};

// src: PC_PDB_2019 0x140758d10
void NavMeshObstacleManager::AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj)
{
    ScopedMemoryContext context(0x4b);
    AddObstaclesLock.Lock();
    CollisionObjectArray* array = &ObstaclesToAddToUpdateA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        const bhkNPCollisionObject** slot = (const bhkNPCollisionObject**)array->data + index;
        if (slot)
            *slot = apColObj;
    }
    AddObstaclesLock.Unlock();
}
}   // namespace ns_NavMeshObstacleManager_AddObstacleToUpdateList

// @f4 0x140758df0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:836
namespace ns_NavMeshObstacleManager_RemoveObstacleFromUpdateList {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class bhkNPCollisionObject;

class CollisionObjectArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;
};

extern BSSpinLock RemoveObstaclesLock;    // RemoveObstaclesLock

class NavMeshObstacleManager
{
public:
    void RemoveObstacleFromUpdateList(const bhkNPCollisionObject* apColObj);

    char pad00[0x98];
    CollisionObjectArray ObstaclesToRemoveFromUpdateA;     // 0x98
};

// src: PC_PDB_2019 0x140758df0
void NavMeshObstacleManager::RemoveObstacleFromUpdateList(const bhkNPCollisionObject* apColObj)
{
    ScopedMemoryContext context(0x4b);
    RemoveObstaclesLock.Lock();
    CollisionObjectArray* array = &ObstaclesToRemoveFromUpdateA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        const bhkNPCollisionObject** slot = (const bhkNPCollisionObject**)array->data + index;
        if (slot)
            *slot = apColObj;
    }
    RemoveObstaclesLock.Unlock();
}
}   // namespace ns_NavMeshObstacleManager_RemoveObstacleFromUpdateList

// @f4 0x140758ed0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:851
namespace ns_NavMeshObstacleManager_OnLostCollisionObject {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

class BSCriticalSection {
public:
    void Lock() { EnterCriticalSection(&criticalSection); }
    void Unlock() { LeaveCriticalSection(&criticalSection); }

    CRITICAL_SECTION criticalSection;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }
    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140761080
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    __forceinline void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};


extern BSCriticalSection LostCollisionSetLock;

class NavMeshObstacleManager {
private:
    void OnLostCollisionObject(const bhkNPCollisionObject* apColObj);

public:
    uint64_t unk000[34];
    BSTSet<const bhkNPCollisionObject*, BSTScatterTableDefaultHashPolicy> LostCollisionObjectSet;
};

// src: PC_PDB_2019 0x140758ed0
void NavMeshObstacleManager::OnLostCollisionObject(const bhkNPCollisionObject* apColObj)
{
    AutoMemContext context(0x4b);
    BSAutoLock<BSCriticalSection> lock(LostCollisionSetLock);
    LostCollisionObjectSet.Insert(apColObj);
}
}   // namespace ns_NavMeshObstacleManager_OnLostCollisionObject

// @f4 0x140759170  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1646
namespace ns_NavMeshObstacleManager_ProcessNewReferences {

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& rhs) const { return current != rhs.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator At(uint32_t i) {
        // Q14: handle the empty array first rather than using a conditional pointer expression.
        if (size == 0)
            return iterator(nullptr);
        return iterator(static_cast<T*>(this->data) + i);
    }
    iterator begin() { return At(0); }
    iterator end() { return At(size); }
    iterator RemoveFast(iterator it) {
        T* items = static_cast<T*>(this->data);
        uint32_t index = static_cast<uint32_t>(it.current - items);
        uint32_t remaining = size - index - 1;
        uint32_t count = remaining < 1 ? remaining : 1;
        MoveItems(items, index, size - count, count, sizeof(T));
        --size;
        return At(index);
    }
};

class NavMeshObstacleManager {
    bool singletonStorage;
    bool bUpdateAllObstacles;
    __declspec(align(8)) uint8_t FormIDMap[48];
    BSTArray<TESObjectREFR*> QueuedRefsToAddA;
    void ProcessNewReferences();
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x14075de00 (ProcessNewReferences lambda)
BSContainer::ForEachResult NavMeshObstacleManager_lambda_700f89ad_operator_call(NavMeshObstacleManager* const*, TESObjectREFR*&, bool&);

// src: PC_PDB_2019 0x140759170
void NavMeshObstacleManager::ProcessNewReferences()
{
    NavMeshObstacleManager* manager = this;
    // Q14: initialize the iterator before the loop result.
    BSTArray<TESObjectREFR*>::iterator it = QueuedRefsToAddA.begin();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != QueuedRefsToAddA.end() && result == BSContainer::kContinue) {
        bool remove = false;
        result = NavMeshObstacleManager_lambda_700f89ad_operator_call(&manager, *it, remove);
        if (remove)
            it = QueuedRefsToAddA.RemoveFast(it);
        else
            ++it;
    }
}
}   // namespace ns_NavMeshObstacleManager_ProcessNewReferences

// @f4 0x140759280  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1691
namespace ns_NavMeshObstacleManager_ProcessRemovedReferences {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }


private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshObstacleData : public NiRefObject {
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};


class NavMeshObstacleManager {
public:
    void ProcessRemovedReferences();

private:
    void ReallyRemoveObstaclesForReference(unsigned int auiFormID);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
};

// src: PC_PDB_2019 0x140759280
void NavMeshObstacleManager::ProcessRemovedReferences()
{
    unsigned int* it = QueuedRefsToRemoveA.begin();
    unsigned int* itEnd = QueuedRefsToRemoveA.end();
    unsigned int*& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        unsigned int uiFormID = *iter;
        NiPointer<BSNavmeshReferenceObstacleArray> spArray;
        if (FormIDMap.GetAt(uiFormID, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it2 = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator itEnd2 = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& iter2 = it2;   // Q14: the walk goes through a reference
            for (; iter2 != itEnd2; ++iter2)
                RemoveFirstEqualFast(ObstaclesUpdateA, *iter2);
        }
        ReallyRemoveObstaclesForReference(uiFormID);
    }
    QueuedRefsToRemoveA.Clear();
}
}   // namespace ns_NavMeshObstacleManager_ProcessRemovedReferences

// @f4 0x1407594e0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1748
namespace ns_NavMeshObstacleManager_ProcessActivatedObstacles {
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() { long count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
template<class T> struct NiPointer {
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer& rhs) : ptr(rhs.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
        ptr = rhs.ptr;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void Set(T *next) {
        if (ptr != next) {
            T *old = ptr;
            ptr = next;
            if (next) _InterlockedIncrement(&next->refCount);
            if (old) old->DecRefCount();
        }
    }
};
typedef NiPointer<BSNavmeshObstacleData> ObstaclePtr;
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
struct ObstacleMap {
    struct Entry { const bhkNPCollisionObject *key; ObstaclePtr value; Entry *next; };
    char policy[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    bool GetAt(const bhkNPCollisionObject *const &key, ObstaclePtr &out) {
        unsigned crc;
        BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<size_t>(key), 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool success = found != 0;
        if (success) out.Set(found->value.ptr);
        return success;
    }
};
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapFunctor {
    const void **vtable;
    BSTArrayHeapAllocator *allocator;
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    void AddUnique(const T& item) {
        unsigned index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if ((*this)[i].ptr == item.ptr) index = i;
        if (index == -1) {
            HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
            index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != -1)
                new (&(*this)[index]) T(item);
        }
    }
};
extern BSSpinLock AddObstaclesLock;
class NavMeshObstacleManager {
    char managerData[0x68];
    BSTArray<ObstaclePtr> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*> ObstaclesToAddToUpdateA, ObstaclesToRemoveFromUpdateA;
    ObstacleMap ColObjToObstacleMap;
    void ProcessActivatedObstacles();
};
// src: PC_PDB_2019 0x1407594e0
void NavMeshObstacleManager::ProcessActivatedObstacles()
{
    BSAutoLock<BSSpinLock> lock(AddObstaclesLock);
    unsigned count = ObstaclesToAddToUpdateA.size;
    for (unsigned i = 0; i < count; ++i) {
        ObstaclePtr spObstacle;
        if (ColObjToObstacleMap.GetAt(ObstaclesToAddToUpdateA[i], spObstacle))
            ObstaclesUpdateA.AddUnique(spObstacle);
    }
    if (ObstaclesToAddToUpdateA.data)
        ObstaclesToAddToUpdateA.size = 0;
}
}   // namespace ns_NavMeshObstacleManager_ProcessActivatedObstacles

// @f4 0x1407596e0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1767
namespace ns_NavMeshObstacleManager_ProcessDeactivatedObstacles {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}


class BSNavmeshObstacleData : public NiRefObject
{
public:
    bool CheckMoved() const;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }

    // Destroys the entries and fills their place with the ones from the end.
    void RemoveFast(uint32_t auiIndex, uint32_t auiNum)
    {
        uint32_t uiAfter = size - auiIndex - auiNum;
        uint32_t uiCount = uiAfter < auiNum ? uiAfter : auiNum;
        DestructItems(auiIndex, auiNum);
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        size -= auiNum;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};


// Index of the first entry from auiStart on that the functor accepts, or -1.
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t auiStart, const Functor& arFunctor)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    for (uint32_t i = auiStart; i < arArray.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray.GetData()[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

extern BSSpinLock RemoveObstaclesLock;   // RemoveObstaclesLock

class NavMeshObstacleManager
{
private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& spObstacle);
    void ProcessDeactivatedObstacles();

public:
    uint8_t uiUnknown00;   // meaning unknown (the BSTSingletonSDM base)
    bool bUpdateAllObstacles;
    BSTHashMap<uint32_t, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<uint32_t, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData> > ColObjToObstacleMap;
};

// src: PC_PDB_2019 0x1407596e0
void NavMeshObstacleManager::ProcessDeactivatedObstacles()
{
    RemoveObstaclesLock.Lock();
    const uint32_t uiCount = ObstaclesToRemoveFromUpdateA.size;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        const bhkNPCollisionObject* pCollisionObject = ObstaclesToRemoveFromUpdateA.GetData()[i];
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (ColObjToObstacleMap.GetAtImpl(pCollisionObject, spObstacle))
        {
            if (spObstacle->CheckMoved())
                UpdateObstacle(spObstacle);
            uint32_t uiIndex = Find(ObstaclesUpdateA, spObstacle, 0,
                ArrayEqualFunctor<NiPointer<BSNavmeshObstacleData>, NiPointer<BSNavmeshObstacleData> >());
            if (uiIndex != 0xFFFFFFFF)
                ObstaclesUpdateA.RemoveFast(uiIndex, 1);
        }
    }
    ObstaclesToRemoveFromUpdateA.Clear(false);
    RemoveObstaclesLock.Unlock();
}
}   // namespace ns_NavMeshObstacleManager_ProcessDeactivatedObstacles

// @f4 0x140759930  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1794
namespace ns_NavMeshObstacleManager_ProcessAllObstacles {
class BSNavmeshObstacleData : public NiRefObject {
};


template <class T>
class BSTArray {
public:
    T& operator[](uint32_t i) { return data[i]; }
    uint32_t GetSize() const { return size; }

    T* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData> > ObstacleA;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return !next; }
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apEntry, E* apLast) : entry(apEntry), last(apLast) {}

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static bool IsValidEntry(const Entry* e, const Entry* l) { return e >= l || !e->IsEmpty(); }
    iterator begin() const
    {
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            entry = entries;
            last = entries + size;
            while (!IsValidEntry(entry, last))
                ++entry;
        }
        return iterator(entry, last);
    }
    iterator end() const { Entry* e = entries ? entries + size : 0; return iterator(e, e); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};


class NavMeshObstacleManager {
public:
    void ProcessAllObstacles();

private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& apObstacle);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
};

// src: PC_PDB_2019 0x140759930
void NavMeshObstacleManager::ProcessAllObstacles()
{
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator itEnd = FormIDMap.end();
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator it = FormIDMap.begin();
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        FormIDMap.GetAt(iter, spArray);
        BSTArray<NiPointer<BSNavmeshObstacleData> >& obstacles = spArray->ObstacleA;
        for (uint32_t i = 0; i < obstacles.GetSize(); ++i)
            UpdateObstacle(obstacles[i]);
    }
}
}   // namespace ns_NavMeshObstacleManager_ProcessAllObstacles

// @f4 0x140759c60  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1834
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_QueueTasks {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class ObstacleTaskData;
// The folded cleanup call receives the key and value addresses of this task map.
extern void BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData(const uint32_t &key, ObstacleTaskData *const &value);

class ObstacleTaskData {
public:
  virtual ~ObstacleTaskData();
  virtual void Release();
};

extern bool bBackgroundNavmeshUpdate_uValue_str;

class ObstacleTaskArray : public BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> {
public:
  __forceinline void Push(ObstacleTaskData *task) {
    uint32_t allocSize = capacity;
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                                      allocSize, sizeof(task));
    if (index != 0xffffffff)
      new (&static_cast<ObstacleTaskData **>(data)[index]) ObstacleTaskData *(task);
  }
};

struct TaskEntry {
  uint32_t key;
  ObstacleTaskData *value;
  TaskEntry *next;
};

struct TaskIterator {
  TaskEntry *cur;
  TaskEntry *limit;
};
static __forceinline void Advance(TaskEntry **cursor, TaskEntry *limit) {
  TaskEntry *&cur = *cursor;
  do {
    ++cur;
  } while (cur < limit && !cur->next);
}
class TaskTable {
public:
  __forceinline TaskIterator Begin() const {
    TaskIterator iter = {0, 0};
    if (entries) {
      iter.limit = entries + capacity;
      iter.cur = entries;
      bool found = false;
      while (!found && iter.cur < iter.limit) {
        if (iter.cur->next)
          found = true;
        else
          ++iter.cur;
      }
    }
    return iter;
  }

  __forceinline TaskIterator End() const {
    TaskEntry *end = entries ? entries + capacity : 0;
    TaskIterator iter = {end, end};
    return iter;
  }

  __forceinline void Clear() {
    if (entries) {
      TaskEntry *entry = entries;
      uint32_t remaining = capacity;
      while (remaining) {
        --remaining;
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else {
      capacity = 0;
    }
    freeList = capacity;
    freeCount = capacity;
  }

  char tablePolicies[12];
  uint32_t capacity;
  uint32_t freeList;
  uint32_t freeCount;
  void *sentinel;
  void *allocator;
  TaskEntry *entries;
};

static __forceinline void Acquire(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&lock.lockCount));
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(count, 1, 0))
      backoff.Wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}

class NavMeshObstacleManager
    : public BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer> {
private:
  bool PushTask(ObstacleTaskData *apTaskData);
  void QueueTasks();

  bool bUpdateAllObstacles;
  char obstacleState[0x1e8 - 2];
  BSTaskJobber ObstacleTaskletJobber;
  TaskTable CurrentNavMeshTaskMap;
  ObstacleTaskArray BackgroundTasks;
  BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> ProcessedTasks;
  BSSpinLock ProcessedTaskLock;
};

// src: PC_PDB_2019 0x140759c60
void NavMeshObstacleManager::QueueTasks() {
  TaskIterator end = CurrentNavMeshTaskMap.End();
  ObstacleTaskData *task = 0;
  TaskIterator begin = CurrentNavMeshTaskMap.Begin();
  TaskIterator iter = {begin.cur, begin.limit};
  while (iter.cur != end.cur) {
    if (iter.cur)
      task = iter.cur->value;
    if (bBackgroundNavmeshUpdate_uValue_str) {
      PushTask(task);
    } else {
      Acquire(ProcessedTaskLock);
      BackgroundTasks.Push(task);
      ProcessedTaskLock.Unlock();
      task->Release();
    }
    Advance(&iter.cur, iter.limit);
  }
  ObstacleTaskletJobber.Flush();
  CurrentNavMeshTaskMap.Clear();
}
}   // namespace ns_NavMeshObstacleManager_QueueTasks
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14075a480  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1948
namespace ns_NavMeshObstacleManager_ProcessRemovedDoors {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14075ee30
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


class BSNavmeshObstacleData : public NiRefObject {
public:
    uint64_t pColObj_m_pObject;
    uint64_t spCoverData_m_pObject;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t iLastUpdateTime;
    uint64_t unk118;
    uint64_t unk120;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class NavMeshObstacleManager {
public:
    void ProcessRemovedDoors();

private:
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);

public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t FormIDMap_pTerminator;
    uint64_t unk028;
    uint64_t FormIDMap_pTable;
    uint64_t QueuedRefsToAddA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t QueuedRefsToRemoveA_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t ObstaclesUpdateA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t ObstaclesToAddToUpdateA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t ObstaclesToRemoveFromUpdateA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t ColObjToObstacleMap_pTerminator;
    uint64_t unk0D0;
    uint64_t ColObjToObstacleMap_pTable;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t RemoveSignalSet_pTerminator;
    uint64_t unk100;
    uint64_t RemoveSignalSet_pTable;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t LostCollisionObjectSet_pTerminator;
    uint64_t unk130;
    uint64_t LostCollisionObjectSet_pTable;
    uint64_t QueuedClosedDoorA_pBuffer;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t QueuedOpenDoorA_pBuffer;
    uint64_t unk160;
    uint64_t unk168;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

// src: PC_PDB_2019 0x14075a480
void NavMeshObstacleManager::ProcessRemovedDoors()
{
    unsigned int* it = QueuedRemovedDoorA.begin();
    unsigned int* itEnd = QueuedRemovedDoorA.end();
    unsigned int*& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        unsigned int doorId = *iter;
        NiPointer<BSNavmeshReferenceObstacleArray> spArray;
        if (ClosedDoorMap.GetAt(doorId, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it2 = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator itEnd2 = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& iter2 = it2;   // Q14: the walk goes through a reference
            for (; iter2 != itEnd2; ++iter2) {
                NiPointer<BSNavmeshObstacleData> obst = *iter2;
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator it3 = obst->NavmeshInfoA.ibegin();
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator itEnd3 = obst->NavmeshInfoA.iend();
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator& iter3 = it3;   // Q14: the walk goes through a reference
                for (; iter3 != itEnd3; ++iter3)
                    GetTaskForNavMesh(*iter3)->AddOperation(obst, static_cast<OBSTACLE_TASK_TYPE>(0x40));
            }
            ClosedDoorMap.RemoveAt(doorId);
        } else {
            OpenDoorMap.RemoveAt(doorId);
        }
    }
    QueuedRemovedDoorA.Clear();
}
}   // namespace ns_NavMeshObstacleManager_ProcessRemovedDoors

// @f4 0x14075aac0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:737
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_UpdateObstaclesForReference {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (this->data) {
            DestroyItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    void clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Free()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A operator-(const NiPoint3A& other) const
    {
        NiPoint3A result;
        result.m128 = _mm_sub_ps(m128, other.m128);
        return result;
    }

    union {
        __m128 m128;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

class BSNavmesh : public NiRefObject {
public:
    BSNavmeshInfo* QNavmeshInfo();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            delete this;
    }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
};

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

class hknpBodyIdBaseDiscriminant;



class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* GetCollisionObject() const { return pCollisionObject; }

    const bhkNPCollisionObject* pCollisionObject;
    uint64_t spCoverData_m_pObject;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    NiPoint3A kMin;
    NiPoint3A kMax;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t iLastUpdateTime;
    unsigned int uiFormID;
    float fScale;
    bool bLarge;
    uint8_t bExterior;
    bool bActive;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    BSNavmeshReferenceObstacleArray();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    unsigned int uiFormID;
    float fScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};


class TESObjectREFR : public TESForm {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDynamic(bool abCheck);

    float GetScale() const;
    unsigned int GetFormID() const { return iFormID; }
};

extern float fObstacleManagerMinHeightS_uValue_str;
extern float fObstacleManagerMinWidthS_uValue_str;

void GetNavMeshListForObstacle(const NiPointer<BSNavmeshObstacleData>& aspObstacle, BSScrapArray<NiPointer<NavMesh> >& arNavmeshes);

class NavMeshObstacleManager {
public:
    static bool AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class Allocator>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abFlag, BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arObstacleA);

private:
    void UpdateObstaclesForReference(unsigned int aiRefID, TESObjectREFR* apRef);
    void RemoveActivationListener(const bhkNPCollisionObject* apColObj);
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);
    void AddActivationListener(const bhkNPCollisionObject* apColObj);
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ColObjToObstacleMap;
};

extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

// @f4-second-body 0x140758910
inline bool NavMeshObstacleManager::AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    arspOUTObstacleArray->ObstacleA.clear();
    if (!apRef || !apRef->Get3D())
        return false;
    unsigned int uiFormID = apRef->iFormID;
    float fScale = apRef->GetScale();
    arspOUTObstacleArray->uiFormID = uiFormID;
    arspOUTObstacleArray->fScale = fScale;
    GatherObstaclesForReference<BSTArrayHeapAllocator>(apRef, false, arspOUTObstacleArray->ObstacleA);
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& obstacles = arspOUTObstacleArray->ObstacleA;
    for (NiPointer<BSNavmeshObstacleData>* it = obstacles.begin(), *itEnd = obstacles.end(); it != itEnd; ++it) {
        (*it)->uiFormID = uiFormID;
        (*it)->fScale = fScale;
        if ((*it)->bActive)
            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->AddObstacleToUpdateList((*it)->pCollisionObject);
    }
    return true;
}

// src: PC_PDB_2019 0x14075aac0
void NavMeshObstacleManager::UpdateObstaclesForReference(unsigned int aiRefID, TESObjectREFR* apRef)
{
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    if (FormIDMap.GetAt(aiRefID, spArray)) {
        for (uint32_t i = 0; i < spArray->ObstacleA.size; ++i) {
            NiPointer<BSNavmeshObstacleData>& spObstacle = spArray->ObstacleA[i];
            if (spObstacle->bLarge) {
                for (uint32_t j = 0; j < spObstacle->NavmeshInfoA.size; ++j) {
                    BSNavmeshInfo* pInfo = spObstacle->NavmeshInfoA[j];
                    GetTaskForNavMesh(pInfo)->AddOperation(spObstacle, static_cast<OBSTACLE_TASK_TYPE>(0x21));
                }
                spObstacle->NavmeshInfoA.Free();
            }
            RemoveActivationListener(spObstacle->GetCollisionObject());
            ColObjToObstacleMap.RemoveAt(spObstacle->GetCollisionObject());
            RemoveFirstEqualFast(ObstaclesUpdateA, spObstacle);
        }
        AddObstaclesForReference(apRef, spArray);
        for (uint32_t i = 0; i < spArray->ObstacleA.size; ++i) {
            NiPointer<BSNavmeshObstacleData>& spObstacle = spArray->ObstacleA[i];
            float fHeight = fObstacleManagerMinHeightS_uValue_str;
            float fWidth = fObstacleManagerMinWidthS_uValue_str;
            NiPoint3A kSize = spObstacle->kMax - spObstacle->kMin;
            spObstacle->bLarge = kSize.z >= fHeight * 2.0f || (kSize.z >= fHeight && (kSize.x >= fWidth || kSize.y >= fWidth));
            if (spObstacle->bLarge) {
                BSScrapArray<NiPointer<NavMesh> > navmeshes;
                GetNavMeshListForObstacle(spObstacle, navmeshes);
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator it = navmeshes.ibegin();
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator itEnd = navmeshes.iend();
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator& iter = it;   // Q14: the walk goes through a reference
                for (; iter != itEnd; ++iter) {
                    NiPointer<NavMesh> spNavmesh = *iter;
                    GetTaskForNavMesh(spNavmesh->QNavmeshInfo())->AddOperation(spObstacle, static_cast<OBSTACLE_TASK_TYPE>(0x11));
                    AddUnique(spObstacle->NavmeshInfoA, spNavmesh->QNavmeshInfo());
                }
            }
            AddActivationListener(spObstacle->GetCollisionObject());
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_UpdateObstaclesForReference
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14075b050  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2188
namespace ns_NavMeshObstacleManager_GetTaskForNavMesh {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140760d40
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo {
public:
    unsigned int GetID() const { return NavMeshID; }

    unsigned int NavMeshID;
};

class ObstacleTaskData {
public:
    ObstacleTaskData(BSNavmeshInfo* apInfo);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint64_t unk00;
    uint64_t pNext;
    uint64_t pOwner;
    BSNavmeshInfo* pInfo;
    uint64_t spSrcMesh_pPtr;
    uint64_t spNewNavMesh_pPtr;
    uint64_t Operations_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
};

class NavMeshObstacleManager {
private:
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavMesh);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t FormIDMap_pTerminator;
    uint64_t unk028;
    uint64_t FormIDMap_pTable;
    uint64_t QueuedRefsToAddA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t QueuedRefsToRemoveA_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t ObstaclesUpdateA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t ObstaclesToAddToUpdateA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t ObstaclesToRemoveFromUpdateA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t ColObjToObstacleMap_pTerminator;
    uint64_t unk0D0;
    uint64_t ColObjToObstacleMap_pTable;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t RemoveSignalSet_pTerminator;
    uint64_t unk100;
    uint64_t RemoveSignalSet_pTable;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t LostCollisionObjectSet_pTerminator;
    uint64_t unk130;
    uint64_t LostCollisionObjectSet_pTable;
    uint64_t QueuedClosedDoorA_pBuffer;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t QueuedOpenDoorA_pBuffer;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t QueuedRemovedDoorA_pBuffer;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t OpenDoorMap_pTerminator;
    uint64_t unk1A8;
    uint64_t OpenDoorMap_pTable;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t ClosedDoorMap_pTerminator;
    uint64_t unk1D8;
    uint64_t ClosedDoorMap_pTable;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t ObstacleTaskletJobber_pJobListAddingHeads;
    uint64_t ObstacleTaskletJobber_ppJobListAddingTails;
    uint64_t ObstacleTaskletJobber_pYieldingTaskHead;
    uint64_t ObstacleTaskletJobber_ppYieldingTaskTail;
    uint64_t unk220;
    uint64_t ObstacleTaskletJobber_uiAddedCount;
    uint64_t unk230;
    uint64_t unk238;
    BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable> TaskMap;
};

// src: PC_PDB_2019 0x14075b050
ObstacleTaskData* NavMeshObstacleManager::GetTaskForNavMesh(BSNavmeshInfo* apNavMesh)
{
    ObstacleTaskData* ptask;
    if (!TaskMap.GetAt(apNavMesh->GetID(), ptask)) {
        ptask = new ObstacleTaskData(apNavMesh);
        TaskMap.SetAt(apNavMesh->GetID(), ptask);
    }
    return ptask;
}
}   // namespace ns_NavMeshObstacleManager_GetTaskForNavMesh

// @f4 0x14075b320  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:572
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_ReallyAddObstaclesForReference {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (this->data) {
            DestroyItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    void clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            this->data[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Free()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140760eb0
// @f4-second-body 0x1407611b0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A operator-(const NiPoint3A& other) const
    {
        NiPoint3A result;
        result.m128 = _mm_sub_ps(m128, other.m128);
        return result;
    }

    union {
        __m128 m128;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

class BSNavmesh : public NiRefObject {
public:
    BSNavmeshInfo* QNavmeshInfo();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            delete this;
    }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
};

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

class hknpBodyIdBaseDiscriminant;


class hknpBody {
public:
        bool IsFlag3() const { return bFlag3 != 0; }

    uint64_t unk00[8];
    unsigned int unk40_0 : 3;
    unsigned int bFlag3 : 1;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* GetCollisionObject() const { return pCollisionObject; }

    const bhkNPCollisionObject* pCollisionObject;
    uint64_t spCoverData_m_pObject;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    NiPoint3A kMin;
    NiPoint3A kMax;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t iLastUpdateTime;
    unsigned int uiFormID;
    float fScale;
    bool bLarge;
    uint8_t bExterior;
    bool bActive;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    BSNavmeshReferenceObstacleArray();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    unsigned int uiFormID;
    float fScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};


class TESObjectREFR : public TESForm {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDynamic(bool abCheck);

    float GetScale() const;
    unsigned int GetFormID() const { return iFormID; }
};

extern float fObstacleManagerMinHeightS_uValue_str;
extern float fObstacleManagerMinWidthS_uValue_str;

void GetNavMeshListForObstacle(const NiPointer<BSNavmeshObstacleData>& aspObstacle, BSScrapArray<NiPointer<NavMesh> >& arNavmeshes);

class NavMeshObstacleManager {
public:
    static bool AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class Allocator>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abFlag, BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arObstacleA);

private:
    void ReallyAddObstaclesForReference(TESObjectREFR* apRef);
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);
    void AddActivationListener(const bhkNPCollisionObject* apColObj);
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ColObjToObstacleMap;
};

extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

// @f4-second-body 0x140758910
inline bool NavMeshObstacleManager::AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    arspOUTObstacleArray->ObstacleA.clear();
    if (!apRef || !apRef->Get3D())
        return false;
    unsigned int uiFormID = apRef->iFormID;
    float fScale = apRef->GetScale();
    arspOUTObstacleArray->uiFormID = uiFormID;
    arspOUTObstacleArray->fScale = fScale;
    GatherObstaclesForReference<BSTArrayHeapAllocator>(apRef, false, arspOUTObstacleArray->ObstacleA);
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& obstacles = arspOUTObstacleArray->ObstacleA;
    for (NiPointer<BSNavmeshObstacleData>* it = obstacles.begin(), *itEnd = obstacles.end(); it != itEnd; ++it) {
        (*it)->uiFormID = uiFormID;
        (*it)->fScale = fScale;
        if ((*it)->bActive)
            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->AddObstacleToUpdateList((*it)->pCollisionObject);
    }
    return true;
}

// src: PC_PDB_2019 0x14075b320
void NavMeshObstacleManager::ReallyAddObstaclesForReference(TESObjectREFR* apRef)
{
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    if (!FormIDMap.GetAt(apRef->GetFormID(), spArray)) {
        spArray = new BSNavmeshReferenceObstacleArray;
        AddObstaclesForReference(apRef, spArray);
        FormIDMap.SetAt(apRef->GetFormID(), spArray);
    }
    for (uint32_t i = 0; i < spArray->ObstacleA.size; ++i) {
        NiPointer<BSNavmeshObstacleData> spObstacle = spArray->ObstacleA[i];
        ColObjToObstacleMap.SetAt(spObstacle->GetCollisionObject(), spObstacle);
        AddActivationListener(spObstacle->GetCollisionObject());
        if (spObstacle->GetCollisionObject()->GetBodyId().isValid() ? spObstacle->GetCollisionObject()->GetBody()->IsFlag3() : false)
            AddObstacleToUpdateList(spObstacle->GetCollisionObject());
        float fHeight = fObstacleManagerMinHeightS_uValue_str;
        float fWidth = fObstacleManagerMinWidthS_uValue_str;
        NiPoint3A kSize = spObstacle->kMax - spObstacle->kMin;
        spObstacle->bLarge = kSize.z >= fHeight * 2.0f || (kSize.z >= fHeight && (kSize.x >= fWidth || kSize.y >= fWidth));
        if (spObstacle->bLarge) {
            BSScrapArray<NiPointer<NavMesh> > navmeshes;
            GetNavMeshListForObstacle(spObstacle, navmeshes);
            BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator it = navmeshes.ibegin();
            BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator itEnd = navmeshes.iend();
            BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator& iter = it;   // Q14: the walk goes through a reference
            for (; iter != itEnd; ++iter) {
                NiPointer<NavMesh> spNavmesh = *iter;
                GetTaskForNavMesh(spNavmesh->QNavmeshInfo())->AddOperation(spObstacle, static_cast<OBSTACLE_TASK_TYPE>(0x10));
                AddUnique(spObstacle->NavmeshInfoA, spNavmesh->QNavmeshInfo());
            }
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_ReallyAddObstaclesForReference
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14075b8a0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:640
namespace ns_NavMeshObstacleManager_ReallyRemoveObstaclesForReference {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* begin() { if (!size) return 0; return this->data; }
    T* end() { if (!size) return 0; return this->data + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Free()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};


template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14075ee30
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* GetCollisionObject() const { return pCollisionObject; }

    const bhkNPCollisionObject* pCollisionObject;
    uint64_t spCoverData_m_pObject;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t iLastUpdateTime;
    uint64_t unk118;
    uint64_t unk120;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};


class NavMeshObstacleManager {
public:
private:
    void ReallyRemoveObstaclesForReference(unsigned int aiFormID);
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ColObjToObstacleMap;
};

// src: PC_PDB_2019 0x14075b8a0
void NavMeshObstacleManager::ReallyRemoveObstaclesForReference(unsigned int aiFormID)
{
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    if (FormIDMap.GetAt(aiFormID, spArray)) {
        FormIDMap.RemoveAt(aiFormID);
        for (uint32_t i = 0; i < spArray->ObstacleA.size; ++i) {
            NiPointer<BSNavmeshObstacleData>& spObstacle = spArray->ObstacleA[i];
            ColObjToObstacleMap.RemoveAt(spObstacle->GetCollisionObject());
            RemoveFirstEqualFast(ObstaclesUpdateA, spObstacle);
            if (spObstacle->NavmeshInfoA.size) {
                for (uint32_t j = 0; j < spObstacle->NavmeshInfoA.size; ++j)
                    GetTaskForNavMesh(spObstacle->NavmeshInfoA[j])->AddOperation(spObstacle, static_cast<OBSTACLE_TASK_TYPE>(0x20));
                spObstacle->NavmeshInfoA.Free();
            }
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_ReallyRemoveObstaclesForReference

// @f4 0x14075bb10  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:864
namespace ns_NavMeshObstacleManager_AddActivationListener {


struct hknpEventType
{
    enum Enum
    {
        BODY_DEACTIVATED = 11
    };
};

class NavMeshObstacleManager;

// stand-in for hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> (only the member used here)
struct hknpEventSignal
{
public:
    struct Slot;

    // hkSignal2<..>::subscribe<NavMeshObstacleManager, void (NavMeshObstacleManager::*)(const hknpEventHandlerInput&, const hknpEvent&)>
    Slot* hkSignal2_subscribe_hknpEventHandlerInput_NavMeshObstacleManager(NavMeshObstacleManager* apInstance, void (NavMeshObstacleManager::*apMethod)(const hknpEventHandlerInput&, const hknpEvent&), const char* apName);
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum aeType, hknpBodyId aBodyId);
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld : public hknpWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    hknpBSWorld* GetWorld() const;   // bhkNPCollisionObject::AccessWorld
    hknpBodyId GetBodyId() const;

    unsigned char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 20
    unsigned int uiSystemBodyIdx;           // 28
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }
    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140761080
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    __forceinline void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

// stand-ins for BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer> (two empty bases: the
// game passes the member-function pointer as a 16-byte multiple-inheritance pointer)
struct BSTSingletonSDMBase
{
};

struct BSTSingletonSDMOpStaticBuffer
{
};

class NavMeshObstacleManager : public BSTSingletonSDMBase, public BSTSingletonSDMOpStaticBuffer
{
public:
    void AddActivationListener(const bhkNPCollisionObject* apColObj);

private:
    void onBodyDeactivatedEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);

public:
    unsigned char pad001[0xd8];
    BSTSet<const bhkNPCollisionObject*, BSTScatterTableDefaultHashPolicy> RemoveSignalSet;   // E0
};

typedef char CheckRemoveSignalSet[offsetof(NavMeshObstacleManager, RemoveSignalSet) == 0xe0 ? 1 : -1];

// src: PC_PDB_2019 0x14075bb10
void NavMeshObstacleManager::AddActivationListener(const bhkNPCollisionObject* apColObj)
{
    const bhkNPCollisionObject* pColObj = apColObj;
    bhkWorldLock lock(pColObj->GetWorld(), bhkWorldLock::kWrite);
    hknpBSWorld* pWorld = pColObj->spSystem->accessWorld();
    if (pWorld)
    {
        hknpEventSignal& signal = pWorld->getEventSignal(hknpEventType::BODY_DEACTIVATED, pColObj->GetBodyId());
        signal.hkSignal2_subscribe_hknpEventHandlerInput_NavMeshObstacleManager(this, &NavMeshObstacleManager::onBodyDeactivatedEvent, "NavMeshObstacleManager");
        RemoveSignalSet.Insert(apColObj);
    }
}
}   // namespace ns_NavMeshObstacleManager_AddActivationListener

// @f4 0x14075d6b0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:232
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GetNavMeshListForObstacle {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    T* begin()
    {
        T* p = static_cast<T*>(this->data);
        if (!size)
            p = 0;
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRefCount(); }
    template <class T>
    static __forceinline void Release(T* object) { object->DecRefCount(); }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (apObject)
            Manager::Acquire(apObject);
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh : public NiRefObject {
public:
    bool GetBounds(NiPoint3& arMin, NiPoint3& arMax) const;
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            delete this;
    }
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> {
public:
    uint32_t GetSize() const { return size; }
    __forceinline BSTSmartPointer<NavMesh> GetNavMesh(uint32_t auiIndex)
    {
        BSAutoReadLock lock(NavMeshArray_ArrayAccessLock);
        NavMesh* pNavMesh = auiIndex >= size ? 0 : (*this)[auiIndex].pPtr;
        return BSTSmartPointer<NavMesh>(pNavMesh);
    }
};

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    uint64_t unk010[0x1a];
    NiPoint3 kBoundsMin;
    uint32_t unk0ec;
    NiPoint3 kBoundsMax;
};


class BSPathing {
public:
    bool DoAABBsOverlap(const NiPoint3& arMinA, const NiPoint3& arMaxA, const NiPoint3& arMinB, const NiPoint3& arMaxB) const;
};

extern BSPathing* BSTSingletonSDMBase_pinstanceS_Pathing;

void GetCellListForObstacle(const NiPointer<BSNavmeshObstacleData>& apData, BSScrapArray<TESObjectCELL*>& arCells);

// src: PC_PDB_2019 0x14075d6b0
bool GetNavMeshListForObstacle(const NiPointer<BSNavmeshObstacleData>& apData, BSScrapArray<BSTSmartPointer<NavMesh> >& arReturnNavMeshArray)
{
    BSScrapArray<TESObjectCELL*> cells;
    GetCellListForObstacle(apData, cells);
    for (TESObjectCELL** it = cells.begin(), ** itEnd = cells.end(); it != itEnd; ++it) {
        // Q14: the loop walks the list through a reference to its position
        TESObjectCELL**& iter = it;
        NavMeshArray* pNavMeshArray = (*iter)->GetNavMeshArray();
        if (pNavMeshArray) {
            for (uint32_t i = 0; i < pNavMeshArray->GetSize(); ++i) {
                BSTSmartPointer<NavMesh> spNavMesh = pNavMeshArray->GetNavMesh(i);
                NiPoint3 navmeshMax;
                NiPoint3 navmeshMin;
                if (spNavMesh->GetBounds(navmeshMin, navmeshMax) && !spNavMesh->IsDeleted()) {
                    navmeshMax.z += 128.0f;
                    if (BSTSingletonSDMBase_pinstanceS_Pathing->DoAABBsOverlap(navmeshMin, navmeshMax, apData->kBoundsMin, apData->kBoundsMax))
                        arReturnNavMeshArray.Add(spNavMesh);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_GetNavMeshListForObstacle
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14075de00  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1650
namespace ns_NavMeshObstacleManager_lambda_700f89ad_operator_call {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue,
};
}

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                object->IncRef();
            pPtr = object;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }

    T* pPtr;
};



class hknpBody {
public:
    bool IsAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    uint64_t unk00[13];
    unsigned int m_motionId_m_value;
    unsigned int m_broadPhaseId;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class BSNavmeshObstacleData {
public:
    BSNavmeshObstacleData();
    virtual ~BSNavmeshObstacleData();

    uint64_t unk08;
    bhkNPCollisionObject* pCollisionObject;
    uint64_t unk18[33];
    uint16_t unk120;
    bool bAlwaysCut;
    uint8_t unk123;
    uint32_t unk124;
    uint64_t unk128[4];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDynamic(bool abCheck);

    uint64_t unk20[6];
    IKeywordFormBase keywords;
};

extern "C" bool TESForm_IsCreated(const TESForm* apForm);
struct CollisionVisitor;
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(NiAVObject* apRoot, const CollisionVisitor& arFunctor);

extern "C" BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern "C" BGSKeyword* InteractionUtils_GetCutNavmeshWhenLandedKeyword();

class NiRefObject {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct AddObstaclesFunctor;

class NavMeshObstacleManager {
    friend struct AddObstaclesFunctor;

public:
    virtual ~NavMeshObstacleManager();

private:
    void UpdateObstaclesForReference(unsigned int auiFormID, TESObjectREFR* apRef);
    void ReallyAddObstaclesForReference(TESObjectREFR* apRef);

    BSTHashMap<unsigned int, BSTSmartPointer<NiRefObject>, BSTDefaultScatterTable> RefMap;
};

struct CollisionVisitor {
    CollisionVisitor(BSNavmeshObstacleData& arData) : tempData(arData) {}

    BSNavmeshObstacleData& tempData;
};

struct AddObstaclesFunctor {
    BSContainer::ForEachResult NavMeshObstacleManager_lambda_700f89ad_operator_call(TESObjectREFR* const& pref, bool& abRemove) const;

    NavMeshObstacleManager* pManager;
};

// src: PC_PDB_2019 0x14075de00
BSContainer::ForEachResult AddObstaclesFunctor::NavMeshObstacleManager_lambda_700f89ad_operator_call(TESObjectREFR* const& pref, bool& abRemove) const
{
    BSTSmartPointer<NiRefObject> spData;
    unsigned int uiformID = pref->iFormID;
    if (pManager->RefMap.GetAt(uiformID, spData)) {
        pManager->UpdateObstaclesForReference(pref->iFormID, pref);
        abRemove = true;
    } else if (pref->Get3D()) {
        BSNavmeshObstacleData tempData;
        if (pref->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0)
            || (!pref->IsDynamic(false) && pref->keywords.HasKeyword(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0)))
            tempData.bAlwaysCut = true;
        else {
            tempData.bAlwaysCut = false;
            tempData.bAlwaysCut = TESForm_IsCreated(pref) && !pref->IsDynamic(false);
        }
        NiAVObject* p3D = pref->Get3D();
        BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(p3D, CollisionVisitor(tempData));
        bool bAdd = false;
        if (!tempData.pCollisionObject) {
            if (tempData.bAlwaysCut)
                goto add;
        } else {
            if (tempData.pCollisionObject->GetBodyId().isValid())
                bAdd = tempData.pCollisionObject->GetBody()->IsAddedToWorld();
            if (bAdd || tempData.bAlwaysCut) {
add:
                pManager->ReallyAddObstaclesForReference(pref);
                abRemove = true;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_NavMeshObstacleManager_lambda_700f89ad_operator_call

// @f4 0x14075e0a0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1914
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_lambda_3e7442e0_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (this->data) {
            DestroyItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    void clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            this->data[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Free()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

// @f4-second-body 0x140760eb0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};



class BSNavmesh : public NiRefObject {
public:
    BSNavmeshInfo* QNavmeshInfo();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            delete this;
    }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (this->data) {
            this->DestroyItems(static_cast<T*>(this->data), this->size);
            this->size = 0;
        }
    }
};

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}





class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* GetCollisionObject() const { return pCollisionObject; }

    const bhkNPCollisionObject* pCollisionObject;
    uint64_t spCoverData_m_pObject;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    NiPoint3A kMin;
    NiPoint3A kMax;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t iLastUpdateTime;
    unsigned int uiFormID;
    float fScale;
    bool bLarge;
    uint8_t bExterior;
    bool bActive;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

void* AllocateDefaultAlignedBytes(size_t size);

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    BSNavmeshReferenceObstacleArray();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    unsigned int uiFormID;
    float fScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};


class TESObjectCELL {
public:
    uint8_t GetCellState() const { return cCellState; }

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDynamic(bool abCheck);

    float GetScale() const;
    unsigned int GetFormID() const { return iFormID; }
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint64_t unk020[0x13];
    TESObjectCELL* pParentCell;
};

bool GetNavMeshListForObstacle(const NiPointer<BSNavmeshObstacleData>& aspObstacle, BSScrapArray<NiPointer<NavMesh> >& arNavmeshes);

class NavMeshObstacleManager {
public:
    static bool AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class Allocator>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abFlag, BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arObstacleA);

private:
    void UpdateObstaclesForReference(unsigned int aiRefID, TESObjectREFR* apRef);
    void RemoveActivationListener(const bhkNPCollisionObject* apColObj);
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);
    void AddActivationListener(const bhkNPCollisionObject* apColObj);
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);
    friend struct ClosedDoorFunctor;

public:

    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ColObjToObstacleMap;
    uint64_t RemoveSignalSet[6];
    uint64_t LostCollisionObjectSet[6];
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedClosedDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedOpenDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

// @f4-second-body 0x140758910
inline bool NavMeshObstacleManager::AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    arspOUTObstacleArray->ObstacleA.clear();
    if (!apRef || !apRef->Get3D())
        return false;
    unsigned int uiFormID = apRef->iFormID;
    float fScale = apRef->GetScale();
    arspOUTObstacleArray->uiFormID = uiFormID;
    arspOUTObstacleArray->fScale = fScale;
    GatherObstaclesForReference<BSTArrayHeapAllocator>(apRef, false, arspOUTObstacleArray->ObstacleA);
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& obstacles = arspOUTObstacleArray->ObstacleA;
    for (NiPointer<BSNavmeshObstacleData>* it = obstacles.begin(), *itEnd = obstacles.end(); it != itEnd; ++it) {
        (*it)->uiFormID = uiFormID;
        (*it)->fScale = fScale;
        if ((*it)->bActive)
            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->AddObstacleToUpdateList((*it)->pCollisionObject);
    }
    return true;
}

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct ClosedDoorFunctor {
    BSContainer::ForEachResult NavMeshObstacleManager_lambda_3e7442e0_operator_call(TESObjectREFR* const& pdoor, bool& abRemove);

    NavMeshObstacleManager* pManager;
};

// src: PC_PDB_2019 0x14075e0a0
BSContainer::ForEachResult ClosedDoorFunctor::NavMeshObstacleManager_lambda_3e7442e0_operator_call(TESObjectREFR* const& pdoor, bool& abRemove)
{
    if (pdoor && pdoor->Get3D() && pdoor->GetParentCell() && pdoor->GetParentCell()->GetCellState() == 8) {
        NiPointer<BSNavmeshReferenceObstacleArray> spArray(new BSNavmeshReferenceObstacleArray);
        if (NavMeshObstacleManager::AddObstaclesForReference(pdoor, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator obstIt = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator obstEnd = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& obstIter = obstIt;   // Q14: the walk goes through a reference
            for (; obstIter != obstEnd; ++obstIter) {
                NiPointer<BSNavmeshObstacleData> obst = *obstIter;
                BSScrapArray<NiPointer<NavMesh> > navmeshes;
                GetNavMeshListForObstacle(obst, navmeshes);
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator it = navmeshes.ibegin();
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator itEnd = navmeshes.iend();
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator& iter = it;   // Q14: the walk goes through a reference
                for (; iter != itEnd; ++iter) {
                    pManager->GetTaskForNavMesh((*iter)->QNavmeshInfo())->AddOperation(obst, static_cast<OBSTACLE_TASK_TYPE>(0x30));
                    AddUnique(obst->NavmeshInfoA, (*iter)->QNavmeshInfo());
                }
            }
            pManager->OpenDoorMap.RemoveAt(pdoor->GetFormID());
            pManager->ClosedDoorMap.SetAt(pdoor->GetFormID(), spArray);
        }
        abRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_NavMeshObstacleManager_lambda_3e7442e0_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140762710  bspathfinding/BSNavmeshObstacleData.h:148
namespace ns_BSNavmeshReferenceObstacleArray_dtor {
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// The member destroyed by BSNavmeshReferenceObstacleArray's destructor.  src: reasoned
struct BSNavmeshReferenceObstacleArrayMember {
    void* data;
};

// destructor of the member
void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(BSNavmeshReferenceObstacleArrayMember* member);

// src: RTTI (BSNavmeshReferenceObstacleArray)
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    virtual ~BSNavmeshReferenceObstacleArray();
    uint8_t unk10[0x8];
    BSNavmeshReferenceObstacleArrayMember member;
};

// src: RTTI (BSNavmeshReferenceObstacleArray vtable, then NiRefObject's)
BSNavmeshReferenceObstacleArray::~BSNavmeshReferenceObstacleArray()
{
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(&member);
}
}   // namespace ns_BSNavmeshReferenceObstacleArray_dtor

// @f4 0x140762db0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2309
namespace ns_DebugTextPrinterFunctor_operator_call_NiPointer {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }
    uint32_t GetSize() const { return size; }
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}




class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;   // Pathing::pinstanceS

struct NavMeshEntry {
    uint32_t uiNavMeshID;
};

struct ObstacleData {
    char pad00[0x128];
    BSTArray<NavMeshEntry*> NavMeshArray;   // 0x128
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    char pad10[0x18 - 0x10];
    BSTArray<ObstacleData*> ObstacleArray;   // 0x18
};

class IDebugText {
public:
    virtual void v00();
    virtual void Reset();
    virtual void SkipLine();
    virtual void v03();
    virtual void v04();
    virtual void VAPrintX();
    virtual void Print(int a, int b, const char* format, ...);   // slot 0x30/8
};

namespace BSContainer {
enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

class DebugTextPrinterFunctor {
public:
    BSContainer::ForEachResult DebugTextPrinterFunctor_operator_call_NiPointer(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray);
    IDebugText* pPrinter;
};

// src: PC_PDB_2019 0x140762db0  `anonymous namespace'::DebugTextPrinterFunctor::operator()
BSContainer::ForEachResult DebugTextPrinterFunctor::DebugTextPrinterFunctor_operator_call_NiPointer(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray)
{
    TESForm* pform = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(auiFormID);
    if (pform)
        pPrinter->Print(1, 3, "Reference: %s(%08x)", pform->GetFormEditorID(), pform->GetFormID());
    for (uint32_t i = 0; i < arspArray->ObstacleArray.GetSize(); ++i) {
        for (uint32_t j = 0; j < arspArray->ObstacleArray[i]->NavMeshArray.GetSize(); ++j)
            pPrinter->Print(1, 3, "Navmesh %08x", arspArray->ObstacleArray[i]->NavMeshArray[j]->uiNavMeshID);
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_DebugTextPrinterFunctor_operator_call_NiPointer

// @f4 0x142a64e40  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:100
namespace ns_init_bBackgroundNavmeshUpdate {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace ns_init_bBackgroundNavmeshUpdate

// @f4 0x142a64ea0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:103
namespace ns_init_bCutDoors {
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);
}   // namespace ns_init_bCutDoors

// @f4 0x142bbdd30
namespace ns_atexit_bBackgroundNavmeshUpdate {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace ns_atexit_bBackgroundNavmeshUpdate

// @f4 0x142bbdd70
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);

// @f4 0x142bbde30
// src: PC_PDB_2019 0x142a65020: fObstacleUpdateDeltaWhenMoving. One definition, two functions: its dynamic initializer 0x142a65020 and its atexit
// destructor 0x142bbde30.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);

// @f4 0x142bbde70
// src: PC_PDB_2019 0x142a65090: fObstacleUpdateDeltaWhenUnknown. One definition, two functions: its dynamic initializer 0x142a65090 and its atexit
// destructor 0x142bbde70.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
