// Functions of shared/animation/BGSFootIkRaycastInterfaceDB in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashNode.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/Member40_Object.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefCounted.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "TESObjectREFR.h"
#include "shared/CFilter.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterEntry.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/BSIFootIkRaycastInterfaceDB.h"
#include "types/CachedRaycastData.h"
#include "types/BGSFootIkRaycastInterfaceDB.h"
#include "enums/BSContainer.h"

// @f4 0x140807640  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSFootIkRaycastInterfaceDB_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSFootIkRaycastInterfaceDB_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_lambda_3917b636_operator_call

// @f4 0x140807690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSFootIkRaycastInterfaceDB_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSFootIkRaycastInterfaceDB_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_lambda_4b841932_operator_call

// @f4 0x1408076e0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:159
namespace ns_BGSFootIkRaycastInterfaceDB_ctor {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a4);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);

extern "C" uint8_t BSIFootIkRaycastInterfaceDB_vftable[];
extern "C" uint8_t BGSFootIkRaycastInterfaceDB_vftable[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
extern "C" uint8_t BSTScatterTableKernel_deadbeef_hkbCharacter[];
extern "C" uint32_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct BGSFootIkRaycastInterfaceDB {
    void* vtable;
    uint8_t unk08[0x14];
    uint32_t CharacterCastM_uiSize;
    uint32_t CharacterCastM_uiFree;
    uint32_t CharacterCastM_uiLastFree;
    void* CharacterCastM_pTerminator;
    uint8_t unk30[8];
    void* CharacterCastM_pTable;
    uint8_t unk40[0x10];
    uint8_t unk50[0x10];
};

extern "C" BGSFootIkRaycastInterfaceDB* BGSFootIkRaycastInterfaceDB_ctor(BGSFootIkRaycastInterfaceDB* self)
{
    self->vtable = BSIFootIkRaycastInterfaceDB_vftable;
    void* p = &self->unk08;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = nullptr;
    }
    self->vtable = BGSFootIkRaycastInterfaceDB_vftable;
    uint32_t ebx = 1;
    int ecx = 0x1f;
    do {
        uint32_t eax = static_cast<uint32_t>(ecx);
        --ecx;
        if (eax == 0) {
            break;
        }
        ebx += ebx;
    } while (ebx < 0x32);
    self->CharacterCastM_uiSize = ebx;
    self->CharacterCastM_uiFree = ebx;
    self->CharacterCastM_pTerminator = BSTScatterTableKernel_deadbeef_hkbCharacter;
    self->CharacterCastM_uiLastFree = ebx;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint64_t size = static_cast<uint64_t>(ebx) * 3 * 8;
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    self->CharacterCastM_pTable = mem;
    if (mem != nullptr) {
        uint32_t count = self->CharacterCastM_uiSize;
        if (count != 0) {
            uint8_t* q = reinterpret_cast<uint8_t*>(mem) + 0x10;
            do {
                *reinterpret_cast<void**>(q) = nullptr;
                q += 0x18;
                --count;
            } while (count != 0);
        }
    }
    BSTArrayHeapAllocator_ctor(&self->unk40);
    BSTArrayBase_ctor(&self->unk50);
    BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize(&self->unk40, 0x32);
    return self;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ctor

// @f4 0x1408077f0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:199
namespace ns_BGSFootIkRaycastInterfaceDB_RegisterFootIKData {
struct RecursiveLock
{
    volatile long owner;
    volatile long depth;

    void Leave() throw()
    {
        const long previous = depth;
        if (previous - 1 == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct BSAnimationGraphManager
{
    virtual ~BSAnimationGraphManager() throw();
    long uiRefCount;
};

struct ObjectPtr
{
    BSAnimationGraphManager* object;

    ObjectPtr() throw() : object(0) {}

    void Release() throw()
    {
        BSAnimationGraphManager* current = object;
        if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
        {
            delete current;
        }
    }
};

struct Provider
{
    typedef bool (*GetObject)(Provider*, ObjectPtr&);
    const void* const* operations;


};

struct TESObjectREFR
{
    Provider& GetProvider() throw()
    {
        const size_t providerOffset = 0x48;
        return *reinterpret_cast<Provider*>(reinterpret_cast<char*>(this) + providerOffset);
    }
};

struct TargetList;
struct VisitContext
{
    TargetList* targets;
    TESObjectREFR* request;
};

struct BGSFootIkRaycastInterfaceDB
{
    TargetList* Targets() throw()
    {
        const size_t targetsOffset = 0x10;
        return reinterpret_cast<TargetList*>(reinterpret_cast<char*>(this) + targetsOffset);
    }

    void BGSFootIkRaycastInterfaceDB_RegisterFootIKData(TESObjectREFR& request);
};

extern RecursiveLock CachedCharacterMapLockS;
void BSSpinLock_Lock(RecursiveLock* lock, uint32_t spinCount) throw();
void BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor(BSAnimationGraphManager* object, VisitContext* const& context) throw();

void BGSFootIkRaycastInterfaceDB::BGSFootIkRaycastInterfaceDB_RegisterFootIKData(TESObjectREFR& request)
{
    BSSpinLock_Lock(&CachedCharacterMapLockS, 0);
    Provider& provider = request.GetProvider();
    const void* const* operations = provider.operations;
    ObjectPtr resolved;
    if (reinterpret_cast<Provider::GetObject>(operations[4])(&provider, resolved))
    {
        BSAnimationGraphManager* object = resolved.object;
        VisitContext footIKRegisterFunctor = { Targets(), &request };
        VisitContext* hkbgraphVisitor = &footIKRegisterFunctor;
        BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor(object, hkbgraphVisitor);
    }
    resolved.Release();
    CachedCharacterMapLockS.Leave();
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_RegisterFootIKData

// @f4 0x1408078c0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:242
namespace ns_BGSFootIkRaycastInterfaceDB_ReleaseFootIKData {
extern BSSpinLock CachedCharacterMapLockS;

void BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor(void* arg, void* context);

struct Pair {
    void* first;
    void* second;
};

void BGSFootIkRaycastInterfaceDB_ReleaseFootIKData(uint8_t* target, void** source)
{
    CachedCharacterMapLockS.Lock(0);

    if (*source != 0)
    {
        Pair footIKReleaseFunctor;
        footIKReleaseFunctor.first = target + 0x10;
        footIKReleaseFunctor.second = target + 0x40;
        void* context = &footIKReleaseFunctor;
        BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor(*source, &context);
    }

    CachedCharacterMapLockS.Unlock();
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ReleaseFootIKData

// @f4 0x140807950  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:145

extern void* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB;
extern void* BSIFootIkRaycastInterfaceDB_pInstanceS;

void* BGSFootIkRaycastInterfaceDB_ctor(void* aManager);

void BGSFootIkRaycastInterfaceDB::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = BGSFootIkRaycastInterfaceDB_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB);
    }
    BSIFootIkRaycastInterfaceDB_pInstanceS = BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
}


// @f4 0x140807990  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:152
namespace ns_BGSFootIkRaycastInterfaceDB_KillSDM {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct BGSFootIkRaycastInterfaceDB {
    virtual ~BGSFootIkRaycastInterfaceDB();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;  // the cached result
extern void* BSIFootIkRaycastInterfaceDB_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BGSFootIkRaycastInterfaceDB_KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
    BSIFootIkRaycastInterfaceDB_pInstanceS = 0;
    if (result) {
        reinterpret_cast<BGSFootIkRaycastInterfaceDB*>(result)->~BGSFootIkRaycastInterfaceDB();
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = 0;
    }
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_KillSDM

// @f4 0x1408079d0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:564
namespace ns_BGSFootIkRaycastInterfaceDB_ExtractFootIKGraphVar {
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor(void* self, void* arg);

extern "C" uint32_t CachedCharacterMapLockS;
extern "C" volatile long CachedCharacterMapLockS_uiLockCount;


extern "C" void BGSFootIkRaycastInterfaceDB_ExtractFootIKGraphVar(BGSFootIkRaycastInterfaceDB* self, TESObjectREFR& holder)
{
    BSSpinLock_Lock(&CachedCharacterMapLockS, 0);

    void* result = nullptr;
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(&holder) + 0x48);
    bool ok = reinterpret_cast<bool(*)(void*, void**)>(vtbl[4])(reinterpret_cast<uint8_t*>(&holder) + 0x48, &result);
    if (ok) {
        uint8_t* ctx = reinterpret_cast<uint8_t*>(self) + 0x10;
        void* p1 = ctx;
        void* p2 = reinterpret_cast<uint8_t*>(self) + 0x40;
        void* p3 = &holder;
        void* extractFootIKGraphVarFunctor[3];
        extractFootIKGraphVarFunctor[0] = p1;
        extractFootIKGraphVarFunctor[1] = p2;
        extractFootIKGraphVarFunctor[2] = p3;
        void* hkbgraphVisitor = extractFootIKGraphVarFunctor;
        BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor(result, &hkbgraphVisitor);
    }

    void* rc = result;
    if (rc != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(rc);
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            delete reinterpret_cast<IAnimationGraphManagerHolder*>(rc);
        }
    }

    long count = CachedCharacterMapLockS_uiLockCount;
    if (count - 1 == 0) {
        CachedCharacterMapLockS = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&CachedCharacterMapLockS_uiLockCount, 0, count);
    } else {
        _InterlockedDecrement(&CachedCharacterMapLockS_uiLockCount);
    }
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ExtractFootIKGraphVar

// @f4 0x140807ba0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:629
namespace ns_BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults {
struct Entry
{
    uint8_t pad00[0x1d];
    uint8_t skip;       // 0x1d
    uint8_t pad1e;
    uint8_t pending;    // 0x1f
    uint8_t pad20[8];
};

struct BGSFootIkRaycastInterfaceDB
{
    uint8_t pad00[0x40];
    Entry* CachedRaycastA_pBuffer;  // 0x40
    uint32_t CachedRaycastA_iAllocSize;
    uint32_t pad4c;
    uint32_t CachedRaycastA_iSize;          // 0x50

    Entry* begin() { return CachedRaycastA_iSize == 0 ? 0 : CachedRaycastA_pBuffer; }
    Entry* end() { return CachedRaycastA_iSize == 0 ? 0 : CachedRaycastA_pBuffer + CachedRaycastA_iSize; }
    void ResetFootIKCastResults();
};

void BGSFootIkRaycastInterfaceDB::ResetFootIKCastResults()
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        if (!it->skip)
            it->pending = 0;
    }
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults

// @f4 0x140807bf0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:641
namespace ns_BGSFootIkRaycastInterfaceDB_GetCastResults {
// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned from the handle comparison
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle();

    Handle handle; // src: reasoned from the handle comparison
};

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;


// src: PC_PDB_2019 0x14080a750, 0x14080a780
class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    ObjectRefHandle refr;
    float hitFraction; // src: reasoned from the castRay output parameters
    NiPoint3 hitNormal;
    bool castPending;
    bool graphCastResults;
    bool hasCastResults;
    bool hit;
    uint64_t unknownCastData;
};

static_assert(sizeof(CachedRaycastData) == 40, "Cached raycast entry size");

// src: PC_PDB_2019 0x140809610
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class hkbCharacter;
struct BSTDefaultScatterTable;

// src: PC_PDB_2019 0x140807bf0
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: modding community, scatter table layout
template <class Key, class Value, class ScatterTable>
class BSTHashMap
{
    struct Entry
    {
        BSTTuple<Key, Value> item;
        Entry* next;
    };

    uint64_t unknownTableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const Entry* endSentinel;
    uint64_t unknownAllocatorState;
    Entry* entries;
};


// src: PC_PDB_2019 0x140807bf0
class BGSFootIkRaycastInterfaceDB
    : public BSIFootIkRaycastInterfaceDB,
      public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const;

private:
    BSTHashMap<const hkbCharacter*, BSTTuple<ObjectRefHandle, int>, BSTDefaultScatterTable> CharacterCastM;
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> CachedRaycastA;
};

static_assert(sizeof(BGSFootIkRaycastInterfaceDB) == 88, "Foot IK raycast database size");

// src: PC_PDB_2019 0x140807bf0
bool BGSFootIkRaycastInterfaceDB::GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const
{
    bool found = false;
    for (uint32_t index = 0; index < CachedRaycastA.size && !found; ++index)
    {
        if (!CachedRaycastA[index].graphCastResults)
        {
            const ObjectRefHandle cachedRefr = CachedRaycastA[index].refr;
            if (cachedRefr.handle.value == arRefr.GetHandle().handle.value)
            {
                arbHit = CachedRaycastA[index].hit;
                found = true;
            }
        }
    }
    return found;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_GetCastResults

// @f4 0x140807ca0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:473
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_BGSFootIkRaycastInterfaceDB_RequestImpl {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class hkbCharacter;
class bhkWorld;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern BSSpinLock CachedCharacterMapLockS;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;


class CachedRaycastData : public hkbSpatialQueryInterface {
public:
    ObjectRefHandle hRefr;
    bhkWorld* pWorld;
    unsigned uiGroup;
    bool bUseWorldRaycast, bFree, bGraphSynced, bGraphCastResults, bGraphFootIKEnable;

    void Reset() {
        bUseWorldRaycast = true;
        bFree = false;
        hRefr = BSUntypedPointerHandle_21_5_hNull;
        bhkWorld*& world = pWorld;
        world = 0;
        uiGroup = 0;
    }
};

typedef BSTArray<CachedRaycastData, BSTArrayHeapAllocator> RaycastArray;
extern bool BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize(RaycastArray* self, unsigned aiNewSize);
// ExtractCastInfo takes the address of a distinct four-byte copy of the handle.
extern void CachedRaycastData_ExtractCastInfo(CachedRaycastData* self, const ObjectRefHandle& ahRefr);

namespace BSCRC32 {
    void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple& operator=(const BSTTuple& rhs) {
        if (&rhs != this) {
            first = rhs.first;
            second = rhs.second;
        }
        return *this;
    }
};
typedef BSTTuple<ObjectRefHandle, int> RaycastIndex;
typedef const hkbCharacter* CharacterKey;

struct CharacterCastTable {
    struct Entry {
        CharacterKey key;
        RaycastIndex value;
        Entry* next;

        void Construct(const CharacterKey& aKey, const RaycastIndex& aValue, Entry* link) {
            key = aKey;
            RaycastIndex& target = value;
            target.first = aValue.first;
            target.second = aValue.second;
            next = link;
        }
    };
    struct NoOpPreviousValueFunctor {};
    unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;

    bool BSTScatterTableKernel_SetAt_hkbCharacter(Entry* apTable, unsigned auiHashValue, const CharacterKey& aKey,
                       const RaycastIndex& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
    void BSTScatterTableBase_Rehash_hkbCharacter();

    static unsigned Hash(CharacterKey key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }

    __forceinline bool GetAt(const CharacterKey& key, RaycastIndex& value) const {
        unsigned hash = Hash(key);
        Entry* found = 0;
        if (pEntries) {
            Entry* entry = pEntries + (hash & (uiCapacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        bool present = found != 0;
        if (present)
            value = found->value;
        return present;
    }

    __forceinline void SetAt(const CharacterKey& key, const RaycastIndex& value) {
        NoOpPreviousValueFunctor handler;
        unsigned hash = Hash(key);
        while (!BSTScatterTableKernel_SetAt_hkbCharacter(pEntries, hash, key, value, handler))
            BSTScatterTableBase_Rehash_hkbCharacter();
    }
};

extern CharacterCastTable::Entry* BSTScatterTableKernel_GetNewEntry_hkbCharacter(CharacterCastTable* self, CharacterCastTable::Entry* apTable);

// @f4-second-body 0x140808dc0
bool CharacterCastTable::BSTScatterTableKernel_SetAt_hkbCharacter(Entry* apTable, unsigned auiHashValue, const CharacterKey& aKey,
                                        const RaycastIndex& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        Entry* bucket = apTable + (auiHashValue & (uiCapacity - 1));
        if (!bucket->next) {
            bucket->Construct(aKey, aValue, pSentinel);
            --uiFreeCount;
            inserted = true;
        } else {
            Entry* entry = bucket;
            do {
                if (entry->key == aKey) {
                    entry->value = aValue;
                    inserted = true;
                    break;
                }
                entry = entry->next;
            } while (entry != pSentinel);
            if (!inserted) {
                Entry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbCharacter(this, apTable);
                if (freeEntry) {
                    unsigned hash = Hash(bucket->key);
                    Entry* parent = apTable + (hash & (uiCapacity - 1));
                    if (bucket == parent) {
                        freeEntry->Construct(aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (parent->next != bucket)
                            parent = parent->next;
                        memcpy_s(freeEntry, sizeof(Entry), bucket, sizeof(Entry));
                        parent->next = freeEntry;
                        bucket->Construct(aKey, aValue, pSentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

struct CharacterCastMap {
    void* hashPolicy;
    CharacterCastTable table;
};

class BGSFootIkRaycastInterfaceDB : public BSIFootIkRaycastInterfaceDB,
                                  public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer> {
    CharacterCastMap CharacterCastM;
    RaycastArray CachedRaycastA;

    CachedRaycastData& Cached(unsigned index) {
        return static_cast<CachedRaycastData*>(CachedRaycastA.data)[index];
    }
    virtual hkbSpatialQueryInterface* RequestImpl(const hkbCharacter* apCharacterC);
};

// src: PC_PDB_2019 0x140807ca0
hkbSpatialQueryInterface* BGSFootIkRaycastInterfaceDB::RequestImpl(const hkbCharacter* apCharacterC) {
    CachedCharacterMapLockS.Lock();
    RaycastIndex refrAndCastInterfIdx;
    hkbSpatialQueryInterface* result = 0;
    if (CharacterCastM.table.GetAt(apCharacterC, refrAndCastInterfIdx)) {
        if (refrAndCastInterfIdx.second != -1) {
            result = &Cached(refrAndCastInterfIdx.second);
        } else {
            unsigned index = 0;
            bool found = false;
            for (unsigned i = 0; i < CachedRaycastA.size && !found; ++i) {
                if (Cached(i).bFree) {
                    found = true;
                    index = i;
                }
            }
            if (!found) {
                index = CachedRaycastA.size;
                BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize(&CachedRaycastA, index + 50);
            }
            Cached(index).Reset();
            CachedRaycastData_ExtractCastInfo(&Cached(index), ObjectRefHandle(refrAndCastInterfIdx.first));
            refrAndCastInterfIdx.second = index;
            CharacterCastM.table.SetAt(apCharacterC, refrAndCastInterfIdx);
            result = &Cached(index);
        }
    }
    CachedCharacterMapLockS.Unlock();
    return result;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_RequestImpl
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140807f00  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:521
extern float real_3f800000;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSFootIkRaycastInterfaceDB_GetPhysicsToAnimConversionImpl()
{
    return real_3f800000;
}

// @f4 0x140808250  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:280
namespace ns_CachedRaycastData_castRay_uint {
class CachedRaycastData;

class CachedRaycastData
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

unsigned __int64 CachedRaycastData_castRay(CachedRaycastData* apThis, unsigned __int64 auiArg1, unsigned __int64 arFromWS, unsigned __int64 arToWS, void*, unsigned __int64 arHitFractionOut, unsigned __int64 arNormalWSOut)
{
	apThis->V2(auiArg1, arFromWS, arToWS, arHitFractionOut, arNormalWSOut);
	return auiArg1;
}
}   // namespace ns_CachedRaycastData_castRay_uint

// @f4 0x1408084a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSFootIkRaycastInterfaceDB_lambda_206cf857_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSFootIkRaycastInterfaceDB_lambda_206cf857_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_lambda_206cf857_operator_call

// @f4 0x140808520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSFootIkRaycastInterfaceDB_lambda_439b5e83_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSFootIkRaycastInterfaceDB_lambda_439b5e83_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_lambda_439b5e83_operator_call

// @f4 0x1408085b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSFootIkRaycastInterfaceDB_lambda_0f24e8bd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSFootIkRaycastInterfaceDB_lambda_0f24e8bd_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSFootIkRaycastInterfaceDB_lambda_0f24e8bd_operator_call

// @f4 0x140808600  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSFootIkRaycastInterfaceDB_lambda_0f24e8bd_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140808680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSFootIkRaycastInterfaceDB_lambda_0341bdb5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSFootIkRaycastInterfaceDB_lambda_0341bdb5_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_lambda_0341bdb5_operator_call

// @f4 0x1408086a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSFootIkRaycastInterfaceDB_lambda_0341bdb5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSFootIkRaycastInterfaceDB_lambda_0341bdb5_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_lambda_0341bdb5_helper_func_cdecl

// @f4 0x1408086d0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hkbCharacter_BGSFootIkRaycastInterfaceDB: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hkbCharacter_BGSFootIkRaycastInterfaceDB(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1408086f0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_hkbCharacter_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_hkbCharacter_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_hkbCharacter_BSIntToType

// @f4 0x140808710  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter {
// One slot of the table's entry array; free slots have a null next.
struct Entry {
    const void* key;
    uint32_t valueLow;
    uint32_t valueHigh;
    Entry* next;
};

// The two-word value stored in a slot.
struct Value {
    uint32_t low;
    uint32_t high;
};

// A hash table over an array of entries.
struct Table {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry* end;
};

// Removes the entry for the key from the slot array and reports its value.
bool BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter(Table* table, Entry* apTable, uint32_t auiHashValue, const void** arKey, Value** arFunctor)
{
    bool found = false;
    if (apTable)
    {
        uint64_t index = (table->slotCount - 1) & auiHashValue;
        Entry* entry = &apTable[index];
        if (entry->next)
        {
            const void* wanted = *arKey;
            Entry* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    const Value* stored = (const Value*)&entry->valueLow;
                    Value* target = *arFunctor;
                    if (stored != target)
                    {
                        target->low = stored->low;
                        target->high = stored->high;
                    }
                    found = true;
                    Entry* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), moved, sizeof(Entry));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter

// @f4 0x140808800  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ExtractFootIKGraphVarFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ExtractFootIKGraphVarFunctor_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ExtractFootIKGraphVarFunctor

// @f4 0x140808920  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int QueryFootIKGraphVarFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = QueryFootIKGraphVarFunctor_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_QueryFootIKGraphVarFunctor

// @f4 0x140808a40  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int RegisterFootIKDataFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = RegisterFootIKDataFunctor_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RegisterFootIKDataFunctor

// @f4 0x140808b60  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ReleaseFootIKDataFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ReleaseFootIKDataFunctor_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ReleaseFootIKDataFunctor

// @f4 0x140808c80  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB {
struct PairValue {
    uint32_t first;
    uint32_t second;
};

struct HashEntry {
    uint64_t key;
    PairValue value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, PairValue* aValue)
{
    HashEntry* base = apTable;
    HashEntry* found = 0;
    if (base) {
        HashEntry* e = base + (size_t(auiHashValue) & (table->capacity - 1));
        if (e && e->next) {
            uint64_t wanted = *aKey;
            do {
                if (e->key == wanted) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        const PairValue* src = &found->value;
        if (src != aValue) {
            aValue->first = src->first;
            aValue->second = src->second;
        }
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB

// @f4 0x140808d00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_hkbCharacter {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_hkbCharacter(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_hkbCharacter

// @f4 0x140808f50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB {
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC(uint64_t data)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, data, 0);
    return crc;
}

struct Entry;

// BSTScatterTable keyed by a 64-bit value.
class ScatterTable
{
public:
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB(const uint64_t* key, void* first, void* second);

    bool BSTScatterTableKernel_SetAt_hkbCharacter(Entry* entries, uint32_t hash, const uint64_t* key, void* first, void* second);
    void BSTScatterTableBase_Rehash_hkbCharacter();       // grows the table

    char pad00[0x20];
    Entry* entries;   // 0x20
};

// Inserts the key, growing the table until the insert succeeds.
void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB(const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = CalculateCRC(*aKey);
    while (!BSTScatterTableKernel_SetAt_hkbCharacter(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_hkbCharacter();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB

// @f4 0x140808fe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ctor

// @f4 0x140809020  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_ctor_hkbCharacter {
void BSTScatterTableBase_ctor_hkbCharacter(void* apThis);

void* BSTDefaultScatterTable_ctor_hkbCharacter(void* apThis)
{
	BSTScatterTableBase_ctor_hkbCharacter(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_hkbCharacter

// @f4 0x140809040  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_ctor_hkbCharacter {
void BSTScatterTableBase_ctor_hkbCharacter(void*);

void* BSTHashMap_ctor_hkbCharacter(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_hkbCharacter(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_hkbCharacter

// @f4 0x140809060  bscore/bsthashmap.h:153
void BSTScatterTableBase_ctor_hkbCharacter(void*);

void* BSTHashMapBase_ctor_hkbCharacter(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_hkbCharacter(ptr);
    return apArg1;
}

// @f4 0x140809080  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_hkbCharacter {
void BSTScatterTableBase_ctor_hkbCharacter(void* apThis);

void* BSTScatterTable_ctor_hkbCharacter(void* apThis)
{
	BSTScatterTableBase_ctor_hkbCharacter(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_hkbCharacter

// @f4 0x1408090a0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_hkbCharacter {
extern char BSTScatterTableKernel_deadbeef_hkbCharacter;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_hkbCharacter(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_hkbCharacter;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_hkbCharacter

// @f4 0x1408093b0  bshavok/bhkWorld.h:694
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkPickData_ctor_hkVector4f {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end) {

        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start,delta,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void setOriginDirection(const hkVector4f& start, const hkVector4f& direction, const hkSimdFloat32& fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction,fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short,0xffff,struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short,0xffff,struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter=0; m_levelOfDetail=0; }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0; m_hitResult = 0;
        m_position.setZero(); m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset(); m_hitBodyInfo.reset();
    }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo);
};

// src: PC_PDB_2019 0x1408093b0
bhkPickData::bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo) : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom, arTo);
    }
}   // namespace ns_bhkPickData_ctor_hkVector4f
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140809610  bscore/BSTArray.inl:155
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor {
// src: reasoned name. A 0x28-byte polymorphic item stored in place in the array.
class CachedRaycastData {
public:
    virtual ~CachedRaycastData();

    char unk08[0x20];  // 08
};

// A BSTArray of 0x28-byte polymorphic items on the engine heap.
struct InPlaceItemArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray of in-place polymorphic items, one instance of the template, written out
// as a free function). Destroys every item in place, frees the block, then runs the base destructors.
void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor(InPlaceItemArray28* array)
{
    CachedRaycastData* items = static_cast<CachedRaycastData*>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            items->~CachedRaycastData();
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor

// @f4 0x1408096e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_hkbCharacter {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_hkbCharacter(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_hkbCharacter(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_hkbCharacter(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
    }
    table->nextFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_hkbCharacter

// @f4 0x140809810
namespace ns_BGSFootIkRaycastInterfaceDB_dtor {
struct BGSFootIkRaycastInterfaceDB;

struct Member18_Object
{
	char data[0x28];
};

struct BGSFootIkRaycastInterfaceDB
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	Member40_Object k40;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
extern void* BSIFootIkRaycastInterfaceDB_vftable[];
void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_hkbCharacter(void*);

void BGSFootIkRaycastInterfaceDB_dtor(BGSFootIkRaycastInterfaceDB* apThis)
{
	BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor(&apThis->k40);
	BSTScatterTableBase_dtor_hkbCharacter(&apThis->k18);
	BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = 0;
	apThis->pVtable = BSIFootIkRaycastInterfaceDB_vftable;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_dtor

// @f4 0x1408098b0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:58
namespace ns_CachedRaycastData_operator_delete {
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
void CachedRaycastData_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_CachedRaycastData_operator_delete

// @f4 0x1408098f0  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.h:22
namespace ns_hkaRaycastInterface_operator_delete {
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
void hkaRaycastInterface_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hkaRaycastInterface_operator_delete

// @f4 0x140809930  Havok/behavior/utilities/physics/interface/hkbSpatialQueryInterface.h:33
namespace ns_hkbSpatialQueryInterface_operator_delete {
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
void hkbSpatialQueryInterface_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hkbSpatialQueryInterface_operator_delete

// @f4 0x1408099f0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ExtractFootIKGraphVarFunctor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int ExtractFootIKGraphVarFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ExtractFootIKGraphVarFunctor(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = ExtractFootIKGraphVarFunctor_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ExtractFootIKGraphVarFunctor

// @f4 0x140809a50  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_QueryFootIKGraphVarFunctor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int QueryFootIKGraphVarFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_QueryFootIKGraphVarFunctor(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = QueryFootIKGraphVarFunctor_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_QueryFootIKGraphVarFunctor

// @f4 0x140809ab0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_RegisterFootIKDataFunctor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int RegisterFootIKDataFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_RegisterFootIKDataFunctor(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = RegisterFootIKDataFunctor_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_RegisterFootIKDataFunctor

// @f4 0x140809b10  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ReleaseFootIKDataFunctor {
struct Context;
struct TargetObject;

// Interned engine string (one pointer into the string pool); equal strings share the pointer.
struct FixedString
{
    const char* data;

    bool operator==(const FixedString& other) const { return data == other.data; }
};

extern FixedString BShkbAnimationGraph_GraphTypeName;

const FixedString* BShkbAnimationGraph_GetGraphTypeImpl(TargetObject* object);
int ReleaseFootIKDataFunctor_operator_call(Context* context, TargetObject* object);

// Runs the check only for objects carrying the matching name; anything else passes.
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ReleaseFootIKDataFunctor(Context** context, TargetObject** aspGraph)
{
    int result = 1;
    if (*aspGraph && *BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph) == BShkbAnimationGraph_GraphTypeName)
        result = ReleaseFootIKDataFunctor_operator_call(*context, *aspGraph);
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ReleaseFootIKDataFunctor

// @f4 0x140809b90  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:536
namespace ns_ExtractFootIKGraphVarFunctor_operator_call {
// (anonymous namespace)::ExtractFootIKGraphVarFunctor::operator() (0x140809b90): copies a graph's foot IK variables
// into the cast interface slot filed for its character.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRhs)
    {
        if (&arRhs != this)
        {
            first = arRhs.first;
            second = arRhs.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <unsigned int IndexBits, unsigned int AgeCountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void V80();
    virtual void V88();
    virtual void V90();
    virtual void V98();
    virtual void VA0();
    virtual bool GetGraphVariableImplBool(const BSFixedString& arVariable, bool& arbValue) const;  // a8
};

class TESObjectREFR
{
public:
    char cPad00[0x48];
    IAnimationGraphManagerHolder AnimGraphHolder;   // 48
};

class hkbCharacter
{
public:
    char cPad00[0x10];
};

class BShkbAnimationGraph
{
public:
    char cPad000[0x1c8];
    hkbCharacter CharacterInstance;     // 1c8
    char cPad1d8[0x3c9 - 0x1d8];
    bool bFootIKEnabled;                // 3c9
};

// One reference's foot IK cast interface.
struct FootIKCastInterface
{
    char cPad00[0x1e];
    void SetGraphVars(bool abFootIKEnabled, bool abLegCastResults, bool abIsSynced)
    {
        bFootIKEnabledInGraph = abFootIKEnabled;
        bLegCastResults = abLegCastResults;
        bIsSynced = abIsSynced;
    }

    bool bFootIKEnabledInGraph; // 1e
    bool bLegCastResults;       // 1f
    bool bIsSynced;             // 20
    char cPad21[0x7];
};

template <class T>
class CastInterfaceArray
{
public:
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    T* pData;
};

// the graph variables read
extern const BSFixedString IsSyncedNameSC;
extern const BSFixedString FootIKEnabledNameSC;
extern const BSFixedString LegCastResultsSC;

namespace
{
    // Copies each graph's foot IK variables into the reference's cast interface.
    class ExtractFootIKGraphVarFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arhkbGraph);

        BSTHashMap<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR>, int> >* pFootIKData;  // 00
        CastInterfaceArray<FootIKCastInterface>* pCastInterfaces;                                    // 08
        TESObjectREFR* pRef;                                                                         // 10
    };
}

// src: PC_PDB_2019 0x140809b90
BSContainer::ForEachResult ExtractFootIKGraphVarFunctor::operator()(BShkbAnimationGraph& arhkbGraph)
{
    BSTTuple<BSPointerHandle<TESObjectREFR>, int> refrAndCastInterfIdx;
    if (pFootIKData->GetValue(&arhkbGraph.CharacterInstance, refrAndCastInterfIdx) && refrAndCastInterfIdx.second != -1)
    {
        bool bfootIKEnabledInGraph = false;
        bool blegCastResults = false;
        bool bisSynced = false;
        pRef->AnimGraphHolder.GetGraphVariableImplBool(IsSyncedNameSC, bfootIKEnabledInGraph);
        if (arhkbGraph.bFootIKEnabled)
            pRef->AnimGraphHolder.GetGraphVariableImplBool(FootIKEnabledNameSC, blegCastResults);
        pRef->AnimGraphHolder.GetGraphVariableImplBool(LegCastResultsSC, bisSynced);
        (*pCastInterfaces)[refrAndCastInterfIdx.second].SetGraphVars(bfootIKEnabledInGraph, blegCastResults, bisSynced);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_ExtractFootIKGraphVarFunctor_operator_call

// @f4 0x140809ce0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:589
namespace ns_QueryFootIKGraphVarFunctor_operator_call {
class BShkbAnimationGraph {
public:
	char pad[0x1c8];
	int characterInstance;
};

// BSCRC32::GenerateCRC  // src: PC_PDB_2019 0x141b10830
void BSCRC32_GenerateCRC_uint64(unsigned int& out, unsigned __int64 key, unsigned int init);

struct GraphVarValue {
	int tag;
	unsigned int index;
	GraphVarValue& operator=(const GraphVarValue& other)
	{
		if (&other != this)
			index = other.index;
		return *this;
	}
};

struct GraphVarEntry {
	unsigned __int64 key;
	GraphVarValue value;
	GraphVarEntry* next;
};

struct GraphVarMap {
	char p0[0xc];
	unsigned int size;
	char p1[8];
	GraphVarEntry* sentinel;
	char p2[8];
	GraphVarEntry* table;
	bool get(unsigned int hash, unsigned __int64 key, GraphVarValue& out)
	{
		GraphVarEntry* found = 0;
		if (table) {
			GraphVarEntry* e = &table[hash & (size - 1)];
			if (e && e->next) {
				do {
					if (e->key == key) {
						found = e;
						break;
					}
					e = e->next;
				} while (e && e != sentinel);
			}
		}
		bool hit = found != 0;
		if (hit)
			out = found->value;
		return hit;
	}
};

struct RaycastInterface {
	char p[0x1e];
	unsigned char a, b, c;
	char q[7];
};

struct RaycastInterfaceArray { RaycastInterface* data; };

struct QueryFootIKGraphVarFunctor {
	GraphVarMap& map;
	RaycastInterfaceArray* array;
	unsigned char& outA;
	unsigned char& outC;
	unsigned char& outB;
	int operator()(BShkbAnimationGraph& graph);
};

// src: PC_PDB_2019 0x140809ce0  (anonymous namespace QueryFootIKGraphVarFunctor::operator())
int QueryFootIKGraphVarFunctor::operator()(BShkbAnimationGraph& graph)
{
	GraphVarMap& table = map;
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)&graph.characterInstance, 0);
	GraphVarValue refrAndCastInterfIdx;
	if (table.get(hash, (unsigned __int64)&graph.characterInstance, refrAndCastInterfIdx)) {
		unsigned int idx = refrAndCastInterfIdx.index;
		if (idx != 0xFFFFFFFFu) {
			unsigned char& dstC = outC;
			unsigned char& dstB = outB;
			RaycastInterface* r = &array->data[idx];
			outA = r->a;
			dstB = r->b;
			dstC = r->c;
		}
	}
	return 1;
}
}   // namespace ns_QueryFootIKGraphVarFunctor_operator_call

// @f4 0x140809dc0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:173
namespace ns_RegisterFootIKDataFunctor_operator_call {
// (anonymous namespace)::RegisterFootIKDataFunctor::operator() (0x140809dc0): files a graph's character under the
// reference that owns it, unless it is filed already.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <unsigned int IndexBits, unsigned int AgeCountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class hkbCharacter
{
public:
    char cPad00[0x10];
};

class BShkbAnimationGraph
{
public:
    char cPad000[0x1c8];
    hkbCharacter Character;     // 1c8
};

namespace
{
    // Files each graph's character with its owner's handle, for the foot IK update.
    class RegisterFootIKDataFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arhkbGraph);

        BSTHashMap<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR>, int> >* pFootIKData;    // 00
        TESObjectREFR* pOwner;                                                                          // 08
    };
}

// src: PC_PDB_2019 0x140809dc0
BSContainer::ForEachResult RegisterFootIKDataFunctor::operator()(BShkbAnimationGraph& arhkbGraph)
{
    const hkbCharacter* pCharacter = &arhkbGraph.Character;
    BSTTuple<BSPointerHandle<TESObjectREFR>, int> kData;
    if (!pFootIKData->GetValue(pCharacter, kData))
    {
        kData.first = pOwner->GetHandle();
        kData.second = -1;
        pFootIKData->SetAt(pCharacter, kData);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_RegisterFootIKDataFunctor_operator_call

// @f4 0x140809f00  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:220
namespace ns_ReleaseFootIKDataFunctor_operator_call {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

struct AudioGraph
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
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
    uint64_t hashKey;
};

struct RefAndCast
{
    uint32_t unk00;
    uint32_t refrAndCastInterfIdx;

    RefAndCast& operator=(const RefAndCast& other)
    {
        if (&other != this)
        {
            unk00 = other.unk00;
            refrAndCastInterfIdx = other.refrAndCastInterfIdx;
        }
        return *this;
    }
};

struct FootIKNode
{
    void* key;
    RefAndCast pair;
    FootIKNode* next;
};

struct FootIKManager
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t bucketCount;
    uint32_t elementCount;
    uint32_t unk14;
    FootIKNode* sentinel;
    uint64_t unk20;
    FootIKNode* buckets;
};

struct CastInterfElement
{
    uint64_t unk00;
    uint32_t field08;
    uint32_t unk0c;
    uint64_t field10;
    uint32_t field18;
    uint8_t field1c;
    uint8_t field1d;
    uint16_t unk1e;
    uint64_t unk20;
};

struct CastInterfArray
{
    CastInterfElement* elements;
};

struct FootIKState
{
    FootIKManager* manager;
    CastInterfArray* array;
};

// src: PC_PDB_2019 0x140809f00
int ReleaseFootIKDataFunctor_operator_call(FootIKState* self, AudioGraph* graph)
{
    FootIKManager* manager = self->manager;
    uint64_t key = (uint64_t)&graph->hashKey;
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64((&(crc)), key, 0);

    FootIKNode* buckets = manager->buckets;
    if (buckets == 0)
        return BSContainer::Continue;

    uint32_t index = (manager->bucketCount - 1) & crc;
    FootIKNode* node = &buckets[index];
    if (node->next == 0)
        return BSContainer::Continue;

    FootIKNode* previous = 0;
    do
    {
        if (node->key == (void*)key)
            goto found;
        previous = node;
        node = node->next;
    } while (node != manager->sentinel);
    return BSContainer::Continue;

found:
    {
        RefAndCast savedPair;
        savedPair = node->pair;
        uint32_t refrAndCastInterfIdx = savedPair.refrAndCastInterfIdx;

        FootIKNode* next = node->next;
        if (next == manager->sentinel)
        {
            if (previous != 0)
                previous->next = manager->sentinel;
            node->next = 0;
        }
        else
        {
            node->next = 0;
            memcpy_s(node, sizeof(FootIKNode), next, sizeof(FootIKNode));
            next->next = 0;
        }
        ++manager->elementCount;

        if (refrAndCastInterfIdx == 0xFFFFFFFF)
            return BSContainer::Continue;

        CastInterfElement* element = &self->array->elements[refrAndCastInterfIdx];
        element->field1c = 1;
        element->field1d = 1;
        uint32_t interfId = BSUntypedPointerHandle_21_5_hNull;
        (&element->field08)[0] = interfId;
        element->field10 = 0;
        element->field18 = 0;
    }

    return BSContainer::Continue;
}
}   // namespace ns_ReleaseFootIKDataFunctor_operator_call

// @f4 0x14080a010
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbCharacter {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_hkbCharacter(OwnedObject* object, uint32_t flags)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbCharacter

// @f4 0x14080a060
namespace ns_BGSFootIkRaycastInterfaceDB_scalar_deleting_dtor {
struct BGSFootIkRaycastInterfaceDB;

struct BGSFootIkRaycastInterfaceDB
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    unsigned char m40; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSIFootIkRaycastInterfaceDB_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
void* BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor(void*, int);
void* BSTScatterTableBase_dtor_hkbCharacter(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSFootIkRaycastInterfaceDB_scalar_deleting_dtor(BGSFootIkRaycastInterfaceDB* apArg1, int apArg2)
{
    BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor(&apArg1->m40, apArg2);
    BSTScatterTableBase_dtor_hkbCharacter(&apArg1->m18);
    BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = 0;
    apArg1->m0 = BSIFootIkRaycastInterfaceDB_vftable;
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
}   // namespace ns_BGSFootIkRaycastInterfaceDB_scalar_deleting_dtor

// @f4 0x14080a0e0
namespace ns_BSIFootIkRaycastInterfaceDB_scalar_deleting_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint8_t* heap, uint32_t* state);
void MemoryManager_Deallocate(uint8_t* heap, void* block, bool flag);

class BSIFootIkRaycastInterfaceDB {
public:
    virtual ~BSIFootIkRaycastInterfaceDB() {}

    static void operator delete(void* block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

void* BSIFootIkRaycastInterfaceDB_scalar_deleting_dtor(BSIFootIkRaycastInterfaceDB* self, uint8_t flags) {
    self->BSIFootIkRaycastInterfaceDB::~BSIFootIkRaycastInterfaceDB();
    if (flags & 1) {
        BSIFootIkRaycastInterfaceDB::operator delete(self);
    }
    return self;
}
}   // namespace ns_BSIFootIkRaycastInterfaceDB_scalar_deleting_dtor

// @f4 0x14080a130
namespace ns_CachedRaycastData_scalar_deleting_dtor {
extern const void* const hkaRaycastInterface_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CachedRaycastData; REASONED destroys the object and conditionally releases its storage.
void* DeleteCachedRaycastData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkaRaycastInterface_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_CachedRaycastData_scalar_deleting_dtor

// @f4 0x14080a170
namespace ns_hkaRaycastInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkaRaycastInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkaRaycastInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkaRaycastInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkaRaycastInterface_scalar_deleting_dtor

// @f4 0x14080a1b0
namespace ns_hkbSpatialQueryInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkaRaycastInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbSpatialQueryInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkaRaycastInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkbSpatialQueryInterface_scalar_deleting_dtor

// @f4 0x14080a1f0
namespace ns_hknpBSFootIKCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSFootIKCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace ns_hknpBSFootIKCollector_scalar_deleting_dtor

// @f4 0x14080a230  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbCharacter {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_hkbCharacter(uint64_t self,uint32_t auiCount)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)auiCount * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbCharacter

// @f4 0x14080a280  bscore/BSTArray.inl:1188
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)*self;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
        value1 = value1 + 5;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}

// @f4 0x14080a2f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ConstructDefaultItems {
extern uint8_t CachedRaycastData_vftable[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ConstructDefaultItems(int64_t *self,uint64_t aiStartIndex,uint32_t aiCount)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)(*self + (aiStartIndex & 0xffffffff) * 0x28);
  if (aiCount != 0) {
    value2 = (uint64_t)aiCount;
    do {
      if (value1 != (uint64_t *)0x0) {
        *value1 = reinterpret_cast<uint64_t>(CachedRaycastData_vftable);
        *(uint32_t *)(value1 + 1) = BSUntypedPointerHandle_21_5_hNull;
        value1[2] = 0;
        *(uint32_t *)(value1 + 3) = 0;
        *(uint32_t *)((int64_t)value1 + 0x1c) = 0x101;
        *(uint8_t *)(value1 + 4) = 0;
      }
      value1 = value1 + 5;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14080a340  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_hkbCharacter(uint64_t *apEntry,uint64_t apNext,uint64_t *aKey,uint32_t *aValue)
{
  if (apEntry != (uint64_t *)0x0) {
    *apEntry = *aKey;
    *(uint32_t *)(apEntry + 1) = *aValue;
    *(uint32_t *)((int64_t)apEntry + 0xc) = aValue[1];
    apEntry[2] = apNext;
  }
  return;
}

// @f4 0x14080a360  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB[];
void BGSFootIkRaycastInterfaceDB_ctor(void*);

void BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_Create()
{
    BGSFootIkRaycastInterfaceDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_Create

// @f4 0x14080a370  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbCharacter {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_hkbCharacter(void* apArg1, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbCharacter

// @f4 0x14080a3d0  bscore/BSTArray.inl:1452
struct Element
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Owner
{
    Element* elements;
};

void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Element* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}

// @f4 0x14080a410  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_hkbCharacter {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_hkbCharacter(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_hkbCharacter

// @f4 0x14080a470  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2

// @f4 0x14080a4d0  bscore/BSTScatterTable.h:1133
extern void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSCRC32_GenerateCRC_uint64(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_hkbCharacter(int64_t self,uint64_t *aKey,uint64_t aValue)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC_uint64((uint64_t)(buffer8), (uint64_t)(*aKey), (uint64_t)(0));
  BSTScatterTableKernel_GetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB((uint64_t)(self), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(aKey), (uint64_t)(aValue));
  return;
}

// @f4 0x14080a540  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_hkbCharacter {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_hkbCharacter(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_hkbCharacter(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_hkbCharacter

// @f4 0x14080a5b0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_hkbCharacter_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_hkbCharacter_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hkbCharacter_Hash

// @f4 0x14080a620  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSFootIkRaycastInterfaceDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
void* BGSFootIkRaycastInterfaceDB_ctor(void*);

void BSTSingletonSDM_InitSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = BGSFootIkRaycastInterfaceDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a650  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSFootIkRaycastInterfaceDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
void* BGSFootIkRaycastInterfaceDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = BGSFootIkRaycastInterfaceDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a6a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSFootIkRaycastInterfaceDB {
struct BGSFootIkRaycastInterfaceDB;

struct BGSFootIkRaycastInterfaceDB
{
    virtual void vf0(int);
};

extern BGSFootIkRaycastInterfaceDB* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;

void BSTSingletonSDM_KillSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB != 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB->vf0(0);
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a6d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSFootIkRaycastInterfaceDB {
struct BGSFootIkRaycastInterfaceDB;

struct BGSFootIkRaycastInterfaceDB
{
    virtual void vf0(int);
};

extern BGSFootIkRaycastInterfaceDB* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;

void BSTSingletonSDMBase_KillSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB != 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB->vf0(0);
        BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a700  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbCharacter {
class hkbCharacter;

struct hkbCharacter
{
    static void BSTScatterTableKernel_NoOpFunctor_hkbCharacter(const hkbCharacter* const& __formal, const void* __formal2);
};

void hkbCharacter::BSTScatterTableKernel_NoOpFunctor_hkbCharacter(const hkbCharacter* const&, const void*)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbCharacter

// @f4 0x14080a710  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_QBuffer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB[];

void* BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_QBuffer()
{
    return BSTSingletonSDMOpStaticBuffer_cBuffer_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_QBuffer

// @f4 0x14080a720  bsanimation/BShkbAnimationGraph.h:180
struct BShkbAnimationGraph;

struct BShkbAnimationGraph
{
    uint8_t pad0[0x3c9];
    unsigned char bFootIKEnabled; // +0x3c9
    int QFootIKEnabled();
};


int BShkbAnimationGraph::QFootIKEnabled()
{
    return bFootIKEnabled;
}

// @f4 0x14080a730  shared/tesforms/character/TESRace.h:507
struct UnkObject {
    uint8_t unk000[0x1a0];
    uint32_t flags;
};

bool TESRace_QFootIKUseWorldRaycasts(UnkObject* obj)
{
    return (obj->flags >> 17) & 1;
}

// @f4 0x14080a740  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:80
namespace ns_CachedRaycastData_QFree {
struct CachedRaycastData
{
    char pad[29];
    unsigned char bFree;
    unsigned char QFree();
};

unsigned char CachedRaycastData::QFree()
{
    return bFree;
}
}   // namespace ns_CachedRaycastData_QFree

// @f4 0x14080a750  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:86

bool CachedRaycastData::QGraphCastResults() const
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x1f);
}

// @f4 0x14080a760  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_hkbCharacter {
// src: PC_PDB_2019 0x14080a760  BSTScatterTableEntry::QKey
struct hkbCharacter;

struct BSTScatterTableEntry
{
    virtual const hkbCharacter* const& QKey() const;
};

const hkbCharacter* const& BSTScatterTableEntry::QKey() const
{
    return *(const hkbCharacter* const*)this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_hkbCharacter

// @f4 0x14080a770  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_hkbCharacter {
// src: PC_PDB_2019 0x14080a770  BSTScatterTableEntry::QKey
struct hkbCharacter;

struct BSTScatterTableEntry
{
    virtual hkbCharacter* const& QKey() const;
};

hkbCharacter* const& BSTScatterTableEntry::QKey() const
{
    return *(hkbCharacter* const*)this;
}
}   // namespace ns_BSTScatterTableEntry_QKey_hkbCharacter

// @f4 0x14080a780  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:90
namespace ns_CachedRaycastData_QRefr {
class bhkWorld;

// Handle to an object in the handle table: 21 index bits, 5 age bits.
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};


class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefr() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    bhkWorld*    pWorld;
    unsigned int uiGroup;
    bool         bUseWorldRaycast;
    bool         bFree;
    bool         bGraphSynced;
    bool         bGraphCastResults;
    bool         bGraphFootIKEnable;
};

// src: PC_PDB_2019 0x14080a780
// Returns the handle of the reference the raycast data belongs to.
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CachedRaycastData::QRefr() const
{
    return hRefr;
}
}   // namespace ns_CachedRaycastData_QRefr

// @f4 0x14080a790  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_hkbCharacter {
extern unsigned char BSTScatterTableKernel_deadbeef_hkbCharacter[];

void* BSTScatterTableKernel_QTerminatorAddr_hkbCharacter()
{
    return BSTScatterTableKernel_deadbeef_hkbCharacter;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_hkbCharacter

// @f4 0x14080a7a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_hkbCharacter {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableDefaultKVStorage_QValue_hkbCharacter(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_hkbCharacter

// @f4 0x14080a7b0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_hkbCharacter {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableEntry_QValue_hkbCharacter(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_hkbCharacter

// @f4 0x14080a7c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_hkbCharacter {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class hkbCharacter;

// src: PC_PDB_2019

// src: PC_PDB_2019
template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};


// src: PC_PDB_2019
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const hkbCharacter*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x14080a7c0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_hkbCharacter

// @f4 0x14080a8d0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_hkbCharacter {
// addr: 0x14080a8d0
// src: PC_PDB_2019 0x14080a8d0
// src: public symbol name, PC_PDB_2019 0x14080a8d0

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);


struct ExtractValueFunctor {
    void* value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter(ScatterTable* table, void* entries, uint32_t hash, void** key, ExtractValueFunctor* functor);

struct HashMap {
    void** vtable;
    ScatterTable table;
};

// Removes the entry for the given key from the map.
void BSTHashMapBase_RemoveAt_hkbCharacter(HashMap* map, void** aKey, void* value)
{
    ScatterTable* table = &map->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    ExtractValueFunctor functor;
    functor.value = value;
    BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter(table, table->entries, hash, aKey, &functor);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_hkbCharacter

// @f4 0x14080a930  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_hkbCharacter {
void BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_hkbCharacter(void* object, void* apTable, void* auiHashValue, void* aKey, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter(object, apTable, auiHashValue, aKey, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_hkbCharacter

// @f4 0x14080a960  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_hkbCharacter {
extern void BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSCRC32_GenerateCRC_uint64(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_RemoveAtImpl_hkbCharacter(int64_t self,uint64_t *aKey,uint64_t aValue)
{
  uint32_t buffer8 [2];
  uint64_t home18;

  BSCRC32_GenerateCRC_uint64((uint64_t)(buffer8), (uint64_t)(*aKey), (uint64_t)(0));
  home18 = aValue;
  BSTScatterTableKernel_ConditionalRemoveAt_hkbCharacter((uint64_t)(self), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(aKey), (uint64_t)(&home18));
  return;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_hkbCharacter

// @f4 0x14080aa10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2 {

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hkbCharacter(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x14080aa10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbCharacter(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2

// @f4 0x14080ab60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_hkbCharacter(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_hkbCharacter();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2(const uint64_t& aKey, const uint64_t& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_hkbCharacter(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_hkbCharacter();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_hkbCharacter_BSTTuple_BGSFootIkRaycastInterfaceDB_2

// @f4 0x14080ac10  bscore/BSTArray.inl:380
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x14080ac10


// The engine's dynamic array: the heap block of BSTArrayHeapAllocator, the element count of BSTArrayBase.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t aiStart, uint32_t aiCount);
    void DestructItems(uint32_t aiStart, uint32_t aiCount);
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t aiCount, uint32_t aiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t aiMinCount, uint32_t aiFrontCount,
                   uint32_t aiShiftCount, uint32_t aiBackCount, uint32_t aiItemSize);

// src: PC_PDB_2019 0x14080ac10
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bOK = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            if (size)
            {
                T* pItem = static_cast<T*>(data);
                size_t uiCount = size;
                do
                {
                    pItem->~T();
                    ++pItem;
                } while (--uiCount);
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bOK = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bOK = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
            else
                bOK = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bOK)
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
    }
    if (bOK)
        size = aiNewSize;
    return bOK;
}

template bool BSTArray<CachedRaycastData, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize

// @f4 0x14080ad50  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:292
namespace ns_hknpBSFootIKCollector_addHit {
// src: PC_PDB_2019 0x14080ad50
// Shared/Animation/BGSFootIkRaycastInterfaceDB.cpp: the foot IK ray collector keeps the closest hit, but
// skips bodies flagged 0x10 in the world's body array.


// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    char m_pad[0x40];
    uint32_t m_flags;               // 0x40
    char m_pad2[0x4c];
};


// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char m_pad[0x20];
    hkArray<hknpBody> m_bodies;                         // 0x020
    char m_pad2[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 (bhkWorld, reduced)
class bhkWorld
{
public:
    char m_pad[0x60];
    hknpWorld* m_pWorld;            // 0x60
};

// src: PC_PDB_2019 (hknpCollisionResult::BodyInfo)
struct BodyInfo
{
    hknpBodyId m_bodyId;
    char m_pad[0x14];
};

// src: PC_PDB_2019 (hknpCollisionResult, reduced)
struct hknpCollisionResult
{
    char m_pad[0x28];
    BodyInfo m_queryBodyInfo;    // 0x28
    BodyInfo m_hitBodyInfo;      // 0x40
};

// src: PC_PDB_2019 (hknpClosestHitCollector, reduced)
class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual void hasHit();
    virtual void addHit(const hknpCollisionResult& arHit);

    char m_pad[0x88];
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::hknpBSFootIKCollector)
    class hknpBSFootIKCollector : public hknpClosestHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& arHit);

        bhkWorld* pWorld;           // 0x90
    };

    void hknpBSFootIKCollector::addHit(const hknpCollisionResult& arHit)
    {
        const hknpBody& body = pWorld->m_pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);
        if ((body.m_flags & 0x10) == 0)
        {
            hknpClosestHitCollector::addHit(arHit);
        }
    }
}
}   // namespace ns_hknpBSFootIKCollector_addHit

// @f4 0x14080ae20  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:103
// Does nothing (an empty override or callback).
void CachedRaycastData_getNearbyRigidBodies()
{
}

// @f4 0x14080ae30  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:105
// Does nothing (an empty override or callback).
void CachedRaycastData_lock()
{
}

// @f4 0x14080ae40  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:106
// Does nothing (an empty override or callback).
void CachedRaycastData_unlock()
{
}

// @f4 0x142a6c320  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c350  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSFootIkRaycastInterfaceDB(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6c360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c390  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:46
extern uint32_t CachedCharacterMapLockS_uiLockCount;

void init_CachedCharacterMapLockS()
{
    CachedCharacterMapLockS_uiLockCount = 0;
}

// @f4 0x142a6c3a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSFootIkRaycastInterfaceDB {
extern float DEG_1_BGSFootIkRaycastInterfaceDB;
extern float DEG_15_BGSFootIkRaycastInterfaceDB;

// Derives one global setting from another at startup.
void init_DEG_15_BGSFootIkRaycastInterfaceDB()
{
    DEG_15_BGSFootIkRaycastInterfaceDB = DEG_1_BGSFootIkRaycastInterfaceDB * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c3c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSFootIkRaycastInterfaceDB {
extern float DEG_TO_RAD_BGSFootIkRaycastInterfaceDB;
extern float DEG_1_BGSFootIkRaycastInterfaceDB;

void init_DEG_1_BGSFootIkRaycastInterfaceDB()
{
    DEG_1_BGSFootIkRaycastInterfaceDB = DEG_TO_RAD_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_DEG_1_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c3e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB, 0);
}

// @f4 0x142a6c3f0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:42
namespace ns_init_FootIKEnabledNameSC {
struct BSFixedString;
extern BSFixedString FootIKEnabledNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FootIKEnabledNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "FootIKEnable" string and schedules its release.  src: STRING "FootIKEnable"
int init_FootIKEnabledNameSC()
{
    BSFixedString_ctor_char(&FootIKEnabledNameSC, "FootIKEnable");
    return atexit_atonexit(atexit_FootIKEnabledNameSC);
}
}   // namespace ns_init_FootIKEnabledNameSC

// @f4 0x142a6c420  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:41
namespace ns_init_IsSyncedNameSC {
struct BSFixedString;
extern BSFixedString IsSyncedNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_IsSyncedNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "bIsSynced" string and schedules its release.  src: STRING "bIsSynced"
int init_IsSyncedNameSC()
{
    BSFixedString_ctor_char(&IsSyncedNameSC, "bIsSynced");
    return atexit_atonexit(atexit_IsSyncedNameSC);
}
}   // namespace ns_init_IsSyncedNameSC

// @f4 0x142a6c450  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:43
namespace ns_init_LegCastResultsSC {
struct BSFixedString;
extern BSFixedString LegCastResultsSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_LegCastResultsSC();
int atexit_atonexit(void (*function)());

// Builds the global "bLegCastResults" string and schedules its release.  src: STRING "bLegCastResults"
int init_LegCastResultsSC()
{
    BSFixedString_ctor_char(&LegCastResultsSC, "bLegCastResults");
    return atexit_atonexit(atexit_LegCastResultsSC);
}
}   // namespace ns_init_LegCastResultsSC

// @f4 0x142a6c480  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB {
extern float fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
extern float fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB()
{
    fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB = 1.0f / fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c4a0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSFootIkRaycastInterfaceDB;
extern float fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB()
{
    fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB = DEG_15_BGSFootIkRaycastInterfaceDB;
}

// @f4 0x142a6c4c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSFootIkRaycastInterfaceDB {
extern float DEG_1_BGSFootIkRaycastInterfaceDB;
extern float fSmallAngleS_BGSFootIkRaycastInterfaceDB;

void init_Movement_Constants_fSmallAngleS_BGSFootIkRaycastInterfaceDB()
{
    fSmallAngleS_BGSFootIkRaycastInterfaceDB = DEG_1_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c4e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB {
extern float DEG_1_BGSFootIkRaycastInterfaceDB;
extern float fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB;

void init_Movement_Constants_fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB()
{
    fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB = DEG_1_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c500  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB {
extern float fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vBS2HkScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB;
extern float vBS2HkScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB()
{
    vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB = fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
    vBS2HkScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB = fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
    vBS2HkScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB = fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c530  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB {
extern float fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vHk2BSScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB;
extern float vHk2BSScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB()
{
    vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB = fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
    vHk2BSScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB = fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
    vHk2BSScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB = fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc2790
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB {
// Object whose reference count is kept in the low ten bits of a flags word.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    NiRefObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Releases the global table's slots at exit, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB()
{
    int i = 0x1fffff;
    TableSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc27f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc2800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc2810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc2820
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FootIKEnabledNameSC;
void BSFixedString_dtor(void *object);

void atexit_FootIKEnabledNameSC() { BSFixedString_dtor(&FootIKEnabledNameSC); }

// @f4 0x142bc2830
namespace ns_atexit_IsSyncedNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsSyncedNameSC;
void BSFixedString_dtor(void *object);

void atexit_IsSyncedNameSC() { BSFixedString_dtor(&IsSyncedNameSC); }
}   // namespace ns_atexit_IsSyncedNameSC

// @f4 0x142bc2840
namespace ns_atexit_LegCastResultsSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LegCastResultsSC;
void BSFixedString_dtor(void *object);

void atexit_LegCastResultsSC() { BSFixedString_dtor(&LegCastResultsSC); }
}   // namespace ns_atexit_LegCastResultsSC
