// Functions of game/ai/combat/CombatManager in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <new>
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NiTFlags.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "ActorState.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/CombatTarget.h"
#include "types/CombatBlackboard.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSSaveGameBuffer.h"

// @f4 0x1410840e0  game/ai/combat/CombatManager.cpp:82
namespace ns_CombatManager_ctor {
// src: PC_PDB_2019 0x1410840e0

class CombatGroup;
class CombatBlackboard;

class BSReadWriteLock {
public:
    BSReadWriteLock();
    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

template <class T>
class NiTPrimitiveArray {
public:
    NiTPrimitiveArray() : usMaxSize(0), usSize(0), usESize(0), usGrowBy(1) { pBase = 0; }
    virtual ~NiTPrimitiveArray() {}
    T* pBase;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

struct AITimeStamp {
    AITimeStamp() : fTime(-3.402823466e+38F) {}
    float fTime;
};

struct AITimer {
    AITimer() : fStart(-3.402823466e+38F), fTarget(-3.402823466e+38F) {}
    float fStart;
    float fTarget;
};

class CombatBehaviorTreeManager {
public:
    void Init();
};


class CombatManager;

// BSTSingletonSDM<CombatManager,...>::pinstanceS (data symbol not bound in the kit)
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;

template <class T, class B>
struct BSTSingletonSDM {
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_CombatManager = static_cast<T*>(this); }
    bool bUnknown00;  // one-byte slot ahead of the derived members
};
struct BSTSingletonSDMOpStaticBuffer {};

class CombatUtilities {
public:
    static void Init();
};
namespace CombatMathUtilities { void Init(); }

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatManager();
    void InitializeData();

    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    void* pLocalActorTargetingMap;
    CombatBlackboard* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    BSReadWriteLock LocalActorLock;
    AITimeStamp fCombatMusicStartedTimeStamp;
    AITimer CombatMusicStopTimer;
    AITimer CombatMusicUpdateTimer;
    unsigned int uiCombatantCount;
    unsigned int uiNextGroupID;
};

CombatManager::CombatManager()
{
    uiCombatantCount = 0;
    uiNextGroupID = 1;
    CombatUtilities::Init();
    CombatMathUtilities::Init();
    BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().Init();
    InitializeData();
}
}   // namespace ns_CombatManager_ctor

// @f4 0x141084610  game/ai/combat/CombatManager.cpp:148
namespace ns_CombatManager_Update {
struct Child;


struct CombatManager {
    char pad[0x10];
    Child** CombatGroups_m_pBase;
    char pad2[0x2];
    uint16_t CombatGroups_m_usSize;
    char pad3[0x30 - 0x1c];
    BSReadWriteLock CombatGroupLock;
    void Update(bool skip);
};

extern __declspec(thread) int etMemContextS;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern float appTimer_fDelta;

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
bool CombatGroup_IsEmpty(Child* child);
void CombatGroup_Update(Child* child);
float VATS_GetPlayerUpdateMult(void* object);
void PlayerCharacter_UpdatePlayerCombat(void* object, float value);
void CombatThreatMap_UpdateThreats(void* object);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

struct LockGuard {
    BSReadWriteLock* lock;
    LockGuard(BSReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(target);
    }
    ~LockGuard()
    {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

inline void ApplyScaled(void* target, void* source, float factor)
{
    PlayerCharacter_UpdatePlayerCombat(target, VATS_GetPlayerUpdateMult(source) * factor);
}

void CombatManager::Update(bool abTimeStopped)
{
    AllocationTagScope tag(0x71);
    if (!abTimeStopped) {
        LockGuard guard(&CombatGroupLock);
        for (uint32_t index = 0; index < CombatGroups_m_usSize; ++index) {
            Child* child = CombatGroups_m_pBase[index];
            if (child && !CombatGroup_IsEmpty(child)) {
                CombatGroup_Update(child);
            }
        }
        ApplyScaled(pPlayer_2, BSTSingletonSDMBase_pinstanceS_VATS, appTimer_fDelta);
        CombatThreatMap_UpdateThreats(BSTSingletonSDMBase_pinstanceS_CombatThreatMap);
    }
}
}   // namespace ns_CombatManager_Update

// @f4 0x141084ca0  game/ai/combat/CombatManager.cpp:406
namespace ns_CombatManager_AddGroupMember {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class Actor;
class CombatGroup;

class CombatController {
public:
    CombatController(Actor* apActor, CombatGroup* apGroup);

    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned char unknown0[0x40];
    CombatGroup* pCombatGroup;   // 0x40
    unsigned char unknown48[0x148];
};

class CombatGroup {
public:
    bool AddMember(Actor* apActor);
    static bool MergeGroups(CombatGroup* apGroup, CombatGroup* apOtherGroup);
};

class Actor {
public:
    unsigned char unknown0[0x328];
    CombatController* pCombatController;   // 0x328
};

class CombatManager {
public:
    bool AddGroupMember(Actor* apActor, CombatGroup* apGroup);
};

// src: PC_PDB_2019 0x141084ca0
// Puts an actor into a combat group: an actor already in combat has its group merged into apGroup, a new one gets a
// combat controller for the group (memory context 113).
bool CombatManager::AddGroupMember(Actor* apActor, CombatGroup* apGroup)
{
    MemoryContextScope kContext(113);
    bool bAdded = false;
    if (apActor->pCombatController)
    {
        CombatGroup* pOldGroup = apActor->pCombatController->pCombatGroup;
        if (pOldGroup == apGroup)
            bAdded = true;
        else if (CombatGroup::MergeGroups(apGroup, pOldGroup))
            bAdded = true;
    }
    else
    {
        if (apGroup->AddMember(apActor))
        {
            apActor->pCombatController = new CombatController(apActor, apGroup);
            bAdded = true;
        }
    }
    return bAdded;
}
}   // namespace ns_CombatManager_AddGroupMember

// @f4 0x141084e20  game/ai/combat/CombatManager.cpp:476
namespace ns_CombatManager_AddMemberToGroup {

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};


class CombatGroup
{
public:
    bool AddMember(Actor* apActor);
    bool IsMember(Actor* apActor) const;
};

class CombatManager
{
public:
    bool AddMemberToGroup(Actor& arActor, CombatGroup* apGroup);

    uint8_t pad00[8];
    void* vtblPad;                  // 0x08
    CombatGroup** groupData;        // 0x10
    uint16_t groupMax;              // 0x18
    uint16_t groupCount;            // 0x1a
    uint8_t pad1c[0x14];
    BSReadWriteLock CombatGroupLock; // 0x30
};

// src: PC_PDB_2019 0x141084e20
bool CombatManager::AddMemberToGroup(Actor& arActor, CombatGroup* apGroup)
{
    bool result = false;
    if (apGroup) {
        BSAutoWriteLock guard(&CombatGroupLock);
        for (unsigned i = 0; i < groupCount && !result; i++)
            result = groupData[i] == apGroup;
        if (result && !apGroup->IsMember(&arActor))
            result = apGroup->AddMember(&arActor);
    }
    return result;
}
}   // namespace ns_CombatManager_AddMemberToGroup

// @f4 0x141085af0  game/ai/combat/CombatManager.cpp:976
namespace ns_CombatManager_AddLocalActor {

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}


class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *lock) : pLock(lock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
  BSReadWriteLock *pLock;
};

extern void BSTScatterTableBase_Rehash_int64(void *);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);

struct ActorTargetTable {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  struct Iterator {
    Entry *pEntry;
    __forceinline bool IsValid() const { return pEntry != 0; }
    __forceinline __int64 GetValue() const { return pEntry->value; }
  };
  __forceinline Iterator Find(ActorHandle key) const {
    Iterator it;
    it.pEntry = FindEntry(key);
    return it;
  }
  __forceinline Entry *FindEntry(ActorHandle key) const {
    unsigned h;
    BSCRC32_GenerateCRC_2(h, key.value, 0);
    Entry *pResult = 0;
    if (entries) {
      Entry *p = entries + (static_cast<size_t>(h) & (capacity - 1));
      if (p && p->next) {
        do {
          if (p->key.value == key.value) {
            pResult = p;
            break;
          }
          p = p->next;
        } while (p && p != sentinel);
      }
    }
    return pResult;
  }
  __forceinline void SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value);
};
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(void *self, ActorTargetTable::Entry *apTable, unsigned auiHashValue,
                          const ActorHandle &aKey, const __int64 &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
__forceinline void ActorTargetTable::SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value) {
  unsigned uiCRC;
  BSCRC32_GenerateCRC_2(uiCRC, uiKey, 0);
  unsigned uiHash = uiCRC;
  NoOpPreviousValueFunctor noop;
  while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(this, entries, uiHash, key, value, noop))
    BSTScatterTableBase_Rehash_int64(this);
}

struct TargetMap {
  void *policy;
  ActorTargetTable table;
};

class CombatManager {
  void *singleton;
  char CombatGroups[0x18];
  TargetMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  BSReadWriteLock CombatGroupLock, LocalActorLock;

public:
  void AddLocalActor(Actor *apActor);
};

// src: PC_PDB_2019 0x141085af0
void CombatManager::AddLocalActor(Actor *apActor) {
  BSAutoWriteLock lock(&LocalActorLock);
  ActorHandle hactor = MakeHandle(apActor);
  unsigned uiKey = hactor.value;
  if (!pLocalActorTargetingMap->table.FindEntry(hactor)) {
    __int64 value = 0;
    pLocalActorTargetingMap->table.SetAt(hactor, uiKey, value);
  }
}
}   // namespace ns_CombatManager_AddLocalActor

// @f4 0x141085c30  game/ai/combat/CombatManager.cpp:988
namespace ns_CombatManager_RemoveLocalActor {
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

class HandleManager;
template <class T, class Handle>
class BSPointerHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object);
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle(T* object)
    {
        if (object && object->BSHandleRefObject::GetRefCount() == 0)
            this->handle = BSUntypedPointerHandle_21_5_hNull;
        else {
            BSPointerHandle created = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
            this->handle = created.handle;
        }
    }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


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

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
        BSCRC32::GenerateCRC(hash, key.handle, 0);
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    __forceinline bool RemoveAt(Entry* table, unsigned int hash, const Key& key)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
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

// @f4-second-body 0x141088210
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
public:
    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::RemoveAt(this->entries, hash, key);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CombatGroup;
class CombatBlackboard;

template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer;

template <class T, template <class> class Operation>
class BSTSingletonSDM {
    bool initialized;
};

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void RemoveLocalActor(Actor* apActor);

    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>* pLocalActorTargetingMap;
    CombatBlackboard* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    BSReadWriteLock LocalActorLock;
};

// src: PC_PDB_2019 0x141085c30
void CombatManager::RemoveLocalActor(Actor* apActor)
{
    BSAutoWriteLock lock(LocalActorLock);
    BSPointerHandle<Actor> hactor(apActor);
    pLocalActorTargetingMap->RemoveAt(hactor);
}
}   // namespace ns_CombatManager_RemoveLocalActor

// @f4 0x141085d30  game/ai/combat/CombatManager.cpp:999
namespace ns_CombatManager_TargetLocalActor {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (class Actor: the handle reference count of its BSHandleRefObject part at 0x28)
class Actor
{
public:
    unsigned int GetHandleRefCount() const { return uiRefCount; }

    char cData00[0x28];
    unsigned int uiRefCount;   // 0x28: the low 10 bits count handle references
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

// The handle of an actor; the invalid handle when the actor is being destroyed.
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && !(apActor->GetHandleRefCount() & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}


// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Size>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class F>
    __declspec(noalias) bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const mapped_type& arValue, F& arFunctor) throw();

    unsigned int uiPad00;
    unsigned int uiCapacity;      // 0x04
    unsigned int uiFree;          // 0x08
    unsigned int uiGood;          // 0x0c
    entry_type* pSentinel;        // 0x10
    char cAllocator18[0x08];
    entry_type* pEntries;         // 0x20
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // The entry of the key, or null.
    __forceinline entry_type* Find(const key_type akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey.uiBits, 0);
        entry_type* pFound = 0;
        if (this->pEntries)
        {
            entry_type* pEntry = &this->pEntries[uiCRC & (this->uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey.uiBits == akKey.uiBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to arValue; whether the key is in the table.
    __forceinline bool GetAt(const key_type& akKey, mapped_type& arValue) const
    {
        entry_type* pEntry = Find(akKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // Sets the key's value; grows the table until it fits.
    void SetAt(const key_type& akKey, const mapped_type& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey.uiBits, 0);
        const unsigned int uiHash = uiCRC;
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, akKey, arValue, kFunctor))
            Rehash();
    }

private:
    __declspec(noalias) void Rehash() throw();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor>, __int64, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor>, __int64, BSTScatterTableDefaultKVStorage> >, 8> >
    LocalActorTable;

// src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>: the scatter table at 0x08)
struct LocalActorTargetingMap
{
    char cData00[0x08];
    LocalActorTable kTable;   // 0x08
};

// src: PC_PDB_2019 (class CombatGroup)
class CombatGroup
{
public:
    unsigned int uiGroupID;    // 0x00
    unsigned int uiGroupNum;   // 0x04
};

// src: PC_PDB_2019 (class CombatManager)
class CombatManager
{
public:
    void TargetLocalActor(Actor* apActor, CombatGroup* apGroup);

    char cData00[0x20];
    LocalActorTargetingMap* pLocalActorTargetingMap;   // 0x20
    char cData28[0x38 - 0x28];
    BSReadWriteLock LocalActorLock;                    // 0x38
};

// Marks a local actor as a target of a combat group (one bit per group number).
// src: PC_PDB_2019 0x141085d30
void CombatManager::TargetLocalActor(Actor* apActor, CombatGroup* apGroup)
{
    BSAutoWriteLock kLock(&LocalActorLock);
    const BSPointerHandle<Actor> hactor = GetActorHandle(apActor);
    __int64 itargetingBitfield;
    if (!pLocalActorTargetingMap->kTable.GetAt(hactor, itargetingBitfield))
        itargetingBitfield = 0;
    const __int64 iGroupBit = 1i64 << apGroup->uiGroupNum;
    if (!(itargetingBitfield & iGroupBit))
    {
        itargetingBitfield |= iGroupBit;
        pLocalActorTargetingMap->kTable.SetAt(hactor, itargetingBitfield);
    }
}
}   // namespace ns_CombatManager_TargetLocalActor

// @f4 0x141085eb0  game/ai/combat/CombatManager.cpp:1020
namespace ns_CombatManager_UntargetLocalActor {

class CombatGroup
{
public:
  unsigned int pad00;
  unsigned int uiGroupNum;   // 0x04
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}


class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *lock) : pLock(lock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
  BSReadWriteLock *pLock;
};

extern void BSTScatterTableBase_Rehash_int64(void *);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);

struct ActorTargetTable {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  struct Iterator {
    Entry *pEntry;
    __forceinline bool IsValid() const { return pEntry != 0; }
    __forceinline __int64 GetValue() const { return pEntry->value; }
  };
  __forceinline Iterator Find(ActorHandle key) const {
    Iterator it;
    it.pEntry = FindEntry(key);
    return it;
  }
  __forceinline Entry *FindEntry(ActorHandle key) const {
    unsigned h;
    BSCRC32_GenerateCRC_2(h, key.value, 0);
    Entry *pResult = 0;
    if (entries) {
      Entry *p = entries + (static_cast<size_t>(h) & (capacity - 1));
      if (p && p->next) {
        do {
          if (p->key.value == key.value) {
            pResult = p;
            break;
          }
          p = p->next;
        } while (p && p != sentinel);
      }
    }
    return pResult;
  }
  __forceinline bool Lookup(ActorHandle key, Entry *&rpFound) const {
    Entry *p = FindEntry(key);
    const bool result = p != 0;
    if (result)
      rpFound = p;
    return result;
  }
  __forceinline void SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value);
};
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(void *self, ActorTargetTable::Entry *apTable, unsigned auiHashValue,
                          const ActorHandle &aKey, const __int64 &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
__forceinline void ActorTargetTable::SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value) {
  unsigned uiCRC;
  BSCRC32_GenerateCRC_2(uiCRC, uiKey, 0);
  unsigned uiHash = uiCRC;
  NoOpPreviousValueFunctor noop;
  while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(this, entries, uiHash, key, value, noop))
    BSTScatterTableBase_Rehash_int64(this);
}

struct TargetMap {
  void *policy;
  ActorTargetTable table;
};

class CombatManager {
  void *singleton;
  char CombatGroups[0x18];
  TargetMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  BSReadWriteLock CombatGroupLock, LocalActorLock;

public:
  void UntargetLocalActor(Actor *apActor, CombatGroup *apGroup);
};

// src: PC_PDB_2019 0x141085eb0
void CombatManager::UntargetLocalActor(Actor *apActor, CombatGroup *apGroup) {
  BSAutoWriteLock lock(&LocalActorLock);
  ActorHandle hactor = MakeHandle(apActor);
  unsigned uiKey = hactor.value;
  ActorTargetTable::Entry *pFound;
  if (pLocalActorTargetingMap->table.Lookup(hactor, pFound)) {
    __int64 itargetingBitfield = pFound->value;
    __int64 iGroupBit = (__int64)1 << apGroup->uiGroupNum;
    if ((itargetingBitfield & iGroupBit) != 0) {
      itargetingBitfield &= ~iGroupBit;
      pLocalActorTargetingMap->table.SetAt(hactor, uiKey, itargetingBitfield);
    }
  }
}
}   // namespace ns_CombatManager_UntargetLocalActor

// @f4 0x141086030  game/ai/combat/CombatManager.cpp:1047
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatManager_FindLocalActorsInRadius {
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};






struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class TESBoundObject;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class CombatGroup;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual void UnknownVirtual6A0();
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual void UnknownVirtual6C8();
    virtual void UnknownVirtual6D0();
    virtual void UnknownVirtual6D8();
    virtual void UnknownVirtual6E0();
    virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0();
    virtual void UnknownVirtual6F8();
    virtual void UnknownVirtual700();
    virtual void UnknownVirtual708();
    virtual void UnknownVirtual710();
    virtual void UnknownVirtual718();
    virtual void UnknownVirtual720();
    virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void UnknownVirtual738();
    virtual void UnknownVirtual740();
    virtual void UnknownVirtual748();
    virtual void UnknownVirtual750();
    virtual void UnknownVirtual758();
    virtual void UnknownVirtual760();
    virtual void UnknownVirtual768();
    virtual void UnknownVirtual770();
    virtual void UnknownVirtual778();
    virtual void UnknownVirtual780();
    virtual void UnknownVirtual788();
    virtual CombatGroup* GetCombatGroup();
    virtual void SetCombatGroup(CombatGroup* apGroup);
    NiTFlags<unsigned int, Actor> m_uFlags;
};
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);

            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(const_cast<BSPointerHandle<T>&>(ahHandle), spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    static bool IsEmptySlot(const Entry* current, const Entry* last)
    {
        return current < last && !current->pNext;
    }

    struct ConstIterator
    {
        const Entry* pCurrent;
        const Entry* pEnd;

        void operator++()
        {
            do {
                ++pCurrent;
            } while (IsEmptySlot(pCurrent, pEnd));
        }

        bool operator!=(const ConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    };

    static bool IsValidSlot(const Entry* c, const Entry* l) { return c >= l || c->pNext != 0; }
    ConstIterator begin() const
    {
        const Entry* current = 0;
        const Entry* last = 0;
        if (pTable) {
            last = pTable + uiSize;
            current = pTable;
            while (!IsValidSlot(current, last))
                ++current;
        }
        ConstIterator it = {current, last};
        return it;
    }

    ConstIterator end() const
    {
        const Entry* last = pTable ? pTable + uiSize : 0;
        ConstIterator it = {last, last};
        return it;
    }

    uint64_t uiUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;
    Entry* pTable;
};



class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
};

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
};

class CombatManager
{
public:
    unsigned int FindLocalActorsInRadius(NiPoint3 aLocation, float afRadius, float afTime, Actor* apAttackingActor,
        unsigned int* apOutNumSelf, unsigned int* apOutNumGroupMembers, unsigned int* apOutNumTargets,
        unsigned int* apOutNumNonTargets);

    uint64_t uiUnknown00;
    void* pCombatGroups;
    void* pUnknown10;
    void* pUnknown18;
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>* pLocalActorTargetingMap;
    CombatBlackboard* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    BSReadWriteLock LocalActorLock;
};

// src: PC_PDB_2019 0x141086030
unsigned int CombatManager::FindLocalActorsInRadius(NiPoint3 aLocation, float afRadius, float afTime,
    Actor* apAttackingActor, unsigned int* apOutNumSelf, unsigned int* apOutNumGroupMembers,
    unsigned int* apOutNumTargets, unsigned int* apOutNumNonTargets)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(LocalActorLock);
    unsigned int uiCount = 0;
    unsigned int uiNumSelf = 0;
    unsigned int uiNumGroupMembers = 0;
    unsigned int uiNumTargets = 0;
    unsigned int uiNumNonTargets = 0;
    CombatGroup* pGroup = apAttackingActor->GetCombatGroup();
    __int64 iGroupMask = 0;
    if (pGroup)
        iGroupMask = 1i64 << pGroup->uiGroupNum;
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>::ConstIterator it = pLocalActorTargetingMap->begin();
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>::ConstIterator* pIt = &it;
    while (it != pLocalActorTargetingMap->end()) {
        BSPointerHandle<Actor> hActor;
        hActor.uiHandle = 0;
        __int64 iTargetMask = 0;
        if (it.pCurrent) {
            hActor = it.pCurrent->key;
            iTargetMask = it.pCurrent->value;
        }
        CombatHandlePtr<Actor> spactor((BSPointerHandle<Actor>)hActor);
        if (spactor && !spactor->IsDead(false) && !(static_cast<unsigned char>(spactor->iFormFlags >> 11) & 1) && !(static_cast<unsigned char>(spactor->iFormFlags >> 5) & 1)) {
            NiPoint3 actorLoc;
            CombatUtilities::CalculateAnticipatedLocation(spactor, afTime, actorLoc);
            NiPoint3 diff = aLocation - actorLoc;
            if (!(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z >= afRadius * afRadius)) {
                ++uiCount;
                if (spactor == apAttackingActor)
                    ++uiNumSelf;
                else if ((it.pEnd ? spactor->GetCombatGroup() : spactor->GetCombatGroup()) == pGroup)
                    ++uiNumGroupMembers;
                else if (iGroupMask & iTargetMask)
                    ++uiNumTargets;
                else
                    ++uiNumNonTargets;
            }
        }
        ++*pIt;
    }
    if (apOutNumSelf)
        *apOutNumSelf = uiNumSelf;
    if (apOutNumGroupMembers)
        *apOutNumGroupMembers = uiNumGroupMembers;
    if (apOutNumTargets)
        *apOutNumTargets = uiNumTargets;
    if (apOutNumNonTargets)
        *apOutNumNonTargets = uiNumNonTargets;
    return uiCount;
}
}   // namespace ns_CombatManager_FindLocalActorsInRadius
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141086350  game/ai/combat/CombatManager.cpp:1283
namespace ns_CombatManager_SaveGame {
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern uint8_t BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase;
struct PathingSmartPointerMaps;
extern __declspec(thread) PathingSmartPointerMaps *PathingStreamScrapMaps_pInstance;
extern __declspec(thread) int64_t CombatObjectSaveLoadManager_pInstance;
void CombatPositionMap_SaveGame(uint8_t *, uint8_t *);
void BSTScatterTableBase_dtor_uint64_CombatObjectBase(uint8_t *);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(uint8_t *);
void BGSSaveGameBuffer_SaveVariableSizedValue(uint8_t *, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(uint8_t *, uint32_t, uint32_t);
void BGSSaveGameBuffer_ExpandBuffer(uint8_t *, uint32_t);
void BSTArray_dtor_IMovementPlayIdleResult(uint8_t *);
void AITimer_SaveGame(uint8_t *, uint8_t *);
void AITimeStamp_SaveGame(uint8_t *, uint8_t *);
void CombatBlackboard_SaveGame(uint8_t *, uint8_t *);
void CombatGroup_SaveGame(uint8_t *, uint8_t *);
class BGSSaveGameBuffer;
uint8_t BSTScatterTableBase_ForEachImpl_int64(int64_t, BGSSaveGameBuffer * * *);
void CombatThreatMap_SaveGame(uint8_t *, uint8_t *);
uint64_t BSTArrayBase_ctor(uint8_t *);
void BSTArrayBase_dtor(uint8_t *);
void BSScrapArrayAllocator_Deallocate(uint8_t *);
void BSPathingSolution_dtor(uint8_t *);

struct BSPathingRequest {
    virtual void Delete(uint32_t);
    long refCount;
};

struct ArrayBase {
    uint32_t uiSize;
    ArrayBase() { BSTArrayBase_ctor((uint8_t *)this); }
    ~ArrayBase() { BSTArrayBase_dtor((uint8_t *)this); }
};

struct ScrapAlloc {
    void *pHeap;
    uint8_t *pData;
    uint32_t uiCapacity;
    ScrapAlloc() : pHeap(0), pData(0), uiCapacity(0) {}
};

struct Tuple1 { void *key; BSPathingRequest *val; };
struct PathingSolution { long refCount; };
__forceinline void DeleteSolution(PathingSolution *o)
{
    BSPathingSolution_dtor((uint8_t *)o);
    MemoryManager::Instance().Deallocate(o, false);
}
struct Tuple2 { void *key; PathingSolution *val; };

struct Array1 {
    ScrapAlloc alloc;
    ArrayBase base;
    ~Array1() {
        if (alloc.pData) {
            uint32_t n = base.uiSize;
            {
                Tuple1 *p = (Tuple1 *)alloc.pData;
                for (uint32_t i = 0; i < n; ++i) {
                    BSPathingRequest *o = p[i].val;
                    if (o && _InterlockedDecrement(&o->refCount) == 0) {
                        o->Delete(1);
                    }
                }
            }
            BSScrapArrayAllocator_Deallocate((uint8_t *)&alloc);
            base.uiSize = 0;
        }
    }
};

struct Array2 {
    ScrapAlloc alloc;
    ArrayBase base;
    __forceinline ~Array2() {
        if (alloc.pData) {
            uint32_t n = base.uiSize;
            {
                Tuple2 *p = (Tuple2 *)alloc.pData;
                for (uint32_t i = 0; i < n; ++i) {
                    PathingSolution *o = p[i].val;
                    if (o && _InterlockedDecrement(&o->refCount) == 0) {
                        DeleteSolution(o);
                    }
                }
            }
            BSScrapArrayAllocator_Deallocate((uint8_t *)&alloc);
            base.uiSize = 0;
        }
    }
};

struct Array3 {
    ScrapAlloc alloc;
    uint32_t uiSize;
    Array3() { BSTArrayBase_ctor((uint8_t *)&uiSize); }
    ~Array3() { BSTArray_dtor_IMovementPlayIdleResult((uint8_t *)this); }
};

struct PathingSmartPointerMaps {
    Array1 a1;
    Array2 a2;
    Array3 a3;
    PathingSmartPointerMaps() { PathingStreamScrapMaps_pInstance = this; }
    __forceinline ~PathingSmartPointerMaps() { PathingStreamScrapMaps_pInstance = 0; }
};

struct ScatterTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void *pSentinel;
    uint64_t pad18;
    void *pEntries;
    ScatterTable() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(&BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase), pEntries(0) {}
    ~ScatterTable() { BSTScatterTableBase_dtor_uint64_CombatObjectBase((uint8_t *)this); }
};

struct CombatObjectSaveManager {
    uint64_t pad0;
    ScatterTable table;
    CombatObjectSaveManager() { CombatObjectSaveLoadManager_pInstance = (int64_t)this; }
    ~CombatObjectSaveManager() { CombatObjectSaveLoadManager_pInstance = 0; }
};

static inline void SaveU32(uint8_t *buf, const uint32_t &v)
{
    uint32_t np = *(uint32_t *)(buf + 0x14) + 4;
    if (np > *(uint32_t *)(buf + 0x10)) {
        BGSSaveGameBuffer_ExpandBuffer(buf, np);
    }
    *(uint32_t *)(*(uint8_t **)(buf + 8) + *(uint32_t *)(buf + 0x14)) = v;
    *(uint32_t *)(buf + 0x14) = np;
}

static inline void SaveP(uint8_t *buf, const void *p, uint32_t n)
{
    uint32_t np = *(uint32_t *)(buf + 0x14) + n;
    if (np > *(uint32_t *)(buf + 0x10)) {
        BGSSaveGameBuffer_ExpandBuffer(buf, np);
    }
    if (n == 4) {
        *(uint32_t *)(*(uint8_t **)(buf + 8) + *(uint32_t *)(buf + 0x14)) = *(const uint32_t *)p;
    } else {
        memcpy(*(uint8_t **)(buf + 8) + *(uint32_t *)(buf + 0x14), p, n);
    }
    *(uint32_t *)(buf + 0x14) = np;
}


class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

    void ExpandBuffer(uint32_t size);

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};
// src: reasoned layout (CombatGroup: the two dwords CombatManager::SaveGame writes before CombatGroup::SaveGame)
class CombatGroup
{
public:
    unsigned int uiGroupType;   // 00
    unsigned int uiGroupID;     // 04
};

// src: PC_PDB_2019 (NiTPrimitiveArray<CombatGroup*>)
struct CombatGroupArray
{
    void* pVtbl;                    // 00
    CombatGroup** m_pBase;          // 08
    unsigned short m_usMaxSize;     // 10
    unsigned short m_usSize;        // 12
    unsigned short m_usESize;       // 14
    unsigned short m_usGrowBy;      // 16
};

// src: PC_PDB_2019 (BSTHashMap<ActorHandle,__int64>: 8-byte header, then the scatter table)
struct LocalActorTargetingMap
{
    uint64_t uiHeader;              // 00
    uint32_t uiPad08;               // 08
    uint32_t uiCapacity;            // 0c
    uint32_t uiFree;                // 10
};

// src: PC_PDB_2019 (CombatManager, 0x60 bytes)
class CombatManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint64_t uiSingletonPad;                            // 00
    CombatGroupArray CombatGroups;                      // 08
    LocalActorTargetingMap* pLocalActorTargetingMap;    // 20
    uint8_t* pCombatBlackboard;                         // 28
    uint64_t CombatGroupLock;                           // 30
    uint64_t LocalActorLock;                            // 38
    uint32_t fCombatMusicStartedTimeStamp;              // 40
    uint32_t CombatMusicStopTimer[2];                   // 44
    uint32_t CombatMusicUpdateTimer[2];                 // 4c
    unsigned int uiCombatantCount;                      // 54
    unsigned int uiNextGroupID;                         // 58
};

// src: PC_PDB_2019 0x141086350
void CombatManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    PathingSmartPointerMaps pathingSmartPointerMaps;
    CombatObjectSaveManager combatObjectSaveManager;

    uint32_t uiGroupID = uiNextGroupID;
    SaveU32((uint8_t *)apSaveGameBuffer, uiGroupID);
    uint32_t igroupNum = 0;
    uint32_t start = BGSSaveGameBuffer_StartVariableSizedValue((uint8_t *)apSaveGameBuffer);
    for (uint32_t i = 0; i < CombatGroups.m_usSize; i++) {
        CombatGroup *group = CombatGroups.m_pBase[i];
        if (group) {
            uint32_t igroupID = group->uiGroupID;
            apSaveGameBuffer->Write(igroupID);
            uint32_t v = group->uiGroupType;
            apSaveGameBuffer->Write(v);
            CombatGroup_SaveGame((uint8_t *)group, (uint8_t *)apSaveGameBuffer);
            igroupNum++;
        }
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2((uint8_t *)apSaveGameBuffer, igroupNum, start);
    CombatThreatMap_SaveGame(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, (uint8_t *)apSaveGameBuffer);
    CombatPositionMap_SaveGame(BSTSingletonSDMBase_pinstanceS_CombatPositionMap, (uint8_t *)apSaveGameBuffer);
    BGSSaveGameBuffer_SaveVariableSizedValue_2((uint8_t *)apSaveGameBuffer, 0, BGSSaveGameBuffer_StartVariableSizedValue((uint8_t *)apSaveGameBuffer));
    LocalActorTargetingMap *map = pLocalActorTargetingMap;
    BGSSaveGameBuffer_SaveVariableSizedValue((uint8_t *)apSaveGameBuffer, map->uiCapacity - map->uiFree);
    {
        BGSSaveGameBuffer **cap = &apSaveGameBuffer;
        BSTScatterTableBase_ForEachImpl_int64((int64_t)&pLocalActorTargetingMap->uiPad08, &cap);
    }
    CombatBlackboard_SaveGame(pCombatBlackboard, (uint8_t *)apSaveGameBuffer);
    AITimeStamp_SaveGame((uint8_t *)&fCombatMusicStartedTimeStamp, (uint8_t *)apSaveGameBuffer);
    AITimer_SaveGame((uint8_t *)CombatMusicStopTimer, (uint8_t *)apSaveGameBuffer);
    AITimer_SaveGame((uint8_t *)CombatMusicUpdateTimer, (uint8_t *)apSaveGameBuffer);
}
}   // namespace ns_CombatManager_SaveGame

// @f4 0x141086c80  game/ai/combat/CombatManager.cpp:1402
namespace ns_CombatManager_FinishLoadGame {

class CombatGroup;

template <class T>
class NiPointer;

class BSPointerHandle {
public:
    uint32_t handle;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& handle, NiPointer<Actor>& actor);
void CombatGroup_FinishLoadGame(CombatGroup* group, BGSLoadGameBuffer* buffer);



template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    ~NiPointer() {
        raw = ptr;
        if (raw) {
            raw->DecRefCount();
        }
    }
    T* ptr;
    T* raw;
};

struct CombatGroupMember {
    BSPointerHandle handle;
    uint8_t rest[20];
};

class CombatGroup {
    uint8_t beforeMembers[0x20];
public:
    CombatGroupMember* members;
    uint8_t gap[8];
    uint32_t memberCount;
};

class CombatManager {
    uint8_t beforeGroups[0x10];
public:
    CombatGroup** groupData;
    uint8_t gap[2];
    uint16_t groupCount;
    uint8_t afterCount[0x38];
    uint32_t uiCombatantCount;

    // src: PC_PDB_2019 0x141086c80
    void FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141086c80
void CombatManager::FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    uiCombatantCount = 0;

    for (uint32_t i = 0; i < groupCount; ++i) {
        CombatGroup* group = groupData[i];
        if (group) {
            CombatGroup_FinishLoadGame(group, apLoadGameBuffer);
            uiCombatantCount += group->memberCount;
        }
    }

    for (uint32_t j = 0; j < groupCount; ++j) {
        CombatGroup* group = groupData[j];
        if (!group) {
            continue;
        }
        for (uint32_t k = 0; k < group->memberCount; ++k) {
            BSPointerHandle handle;
            handle.handle = group->members[k].handle.handle;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, NiPointer<Actor>());
        }
    }
}
}   // namespace ns_CombatManager_FinishLoadGame

// @f4 0x141086e90  game/ai/combat/CombatManager.cpp:282

template<class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class CombatGroup {
public:
    unsigned int uiGroupID;
};

template<class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* pData;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

class CombatManager {
public:
    unsigned __int64 singletonState;
    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    void* pLocalActorTargetingMap;
    CombatBlackboard* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    CombatGroup* GetCombatGroup(unsigned int auiGroupID);
};

// src: PC_PDB_2019 0x141086e90
CombatGroup* CombatManager::GetCombatGroup(unsigned int auiGroupID) {
    BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> guard(CombatGroupLock);
    for (unsigned int index = 0; index < CombatGroups.usSize; ++index) {
        CombatGroup* group = CombatGroups.pData[index];
        if (group && group->uiGroupID == auiGroupID) {
            return group;
        }
    }
    return 0;
}

// @f4 0x141086ff0  game/ai/combat/CombatManager.cpp:316
namespace ns_CombatManager_SplitPlayerCombatGroup {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};



template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class TESBoundObject;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

class BGSInventoryList;

class bhkNonSupportContactEvent;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class CombatGroup;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual void UnknownVirtual6A0();
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual void UnknownVirtual6C8();
    virtual void UnknownVirtual6D0();
    virtual void UnknownVirtual6D8();
    virtual void UnknownVirtual6E0();
    virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0();
    virtual void UnknownVirtual6F8();
    virtual void UnknownVirtual700();
    virtual void UnknownVirtual708();
    virtual void UnknownVirtual710();
    virtual void UnknownVirtual718();
    virtual void UnknownVirtual720();
    virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void UnknownVirtual738();
    virtual void UnknownVirtual740();
    virtual void UnknownVirtual748();
    virtual void UnknownVirtual750();
    virtual void UnknownVirtual758();
    virtual void UnknownVirtual760();
    virtual void UnknownVirtual768();
    virtual void UnknownVirtual770();
    virtual void UnknownVirtual778();
    virtual void UnknownVirtual780();
    virtual void UnknownVirtual788();
    virtual CombatGroup* GetCombatGroup();
    virtual void SetCombatGroup(CombatGroup* apGroup);
    NiTFlags<unsigned int, Actor> m_uFlags;
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatMember
{
public:
    BSPointerHandle<Actor> hActor;
    float fUnknown04; // meaning unknown
    float fUnknown08; // meaning unknown
    uint32_t uiUnknown0C; // meaning unknown
    NiPointer<NiRefObject> spUnknown10; // meaning unknown
};

class CombatGroup
{
public:
    void RemoveMember(Actor*);
    bool AddMember(Actor*);
    bool AddTarget(Actor*);
    void CopyTargets(CombatGroup*);

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();
    CombatGroup* SplitPlayerCombatGroup(Actor* apMember);
};

extern Actor* pPlayer_2;

// src: PC_PDB_2019 0x141086ff0
CombatGroup* CombatManager::SplitPlayerCombatGroup(Actor* apMember)
{
    CombatGroup* pGroup = pPlayer_2->GetCombatGroup();
    pGroup->RemoveMember(apMember);
    if (pGroup->MemberArray.size > 1)
    {
        CombatGroup* pOldGroup = pGroup;
        pOldGroup->RemoveMember(pPlayer_2);
        pGroup = CreateCombatGroup();
        pGroup->AddMember(pPlayer_2);
        pPlayer_2->SetCombatGroup(pGroup);
        pGroup->CopyTargets(pOldGroup);
        for (unsigned int i = 0; i < pOldGroup->MemberArray.size; ++i)
        {
            CombatHandlePtr<Actor> spmember(pOldGroup->MemberArray[i].hActor);
            if (spmember && (static_cast<unsigned char>(spmember->m_uFlags.Flags >> 26) & 1) && pGroup->AddMember(spmember))
            {
                pOldGroup->RemoveMember(spmember);
                spmember->SetCombatGroup(pGroup);
                --i;
            }
        }
    }
    pGroup->AddTarget(apMember);
    CombatGroup* pResult = CreateCombatGroup();
    pResult->AddMember(apMember);
    return pResult;
}
}   // namespace ns_CombatManager_SplitPlayerCombatGroup

// @f4 0x141087360  game/ai/combat/CombatManager.cpp:253
namespace ns_CombatUpdateJob {
// src: PC_PDB_2019 0x141087360
// CombatUpdateJob


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The smart pointer the handle manager fills
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The handle and the smart pointer never alias
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& a_handle, NiPointer<T>& a_ptr);
};

// The actor resolved from the handle
struct ActorSlot
{
    NiPointer<Actor> sp;
    unsigned int unused008[2];
};

void CombatUpdateJob(void* apData)
{
    // The job's argument carries the actor handle's bits
    ActorHandle handle;
    handle.iBits = (unsigned int)(unsigned __int64)apData;
    ActorSlot slot;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, slot.sp);
    NiPointer<Actor>& spactor = slot.sp;
    if (spactor._ptr)
    {
        // Actor::UpdateCombat
        (*reinterpret_cast<void (**)(Actor*)>(*reinterpret_cast<void***>(spactor._ptr) + 0xff))(spactor._ptr);
    }
}
}   // namespace ns_CombatUpdateJob

// @f4 0x141087600  game/ai/combat/CombatManager.cpp:1328
namespace ns_CombatManager_lambda_a850e8a2_operator_call {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    // Saves the form ID of the handle's object.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID<T,H>)
    template <class T, class H>
    void SaveFormID(BSPointerHandle<T, H> ahHandle, unsigned int auiFlags)
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        SaveFormID(spObject, auiFlags);
    }
};

// The captures of the lambda: the save-game buffer, by reference.
struct Unknown_Lambda {
    // Saves the actor of one targeting entry.
    BSContainer::ForEachResult CombatManager_lambda_a850e8a2_operator_call(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hactor, uint32_t itargetingBitfield) const;

    BGSSaveGameBuffer*& rpBuffer;
};

// src: PC_PDB_2019 0x141087600 (a lambda's operator())
BSContainer::ForEachResult Unknown_Lambda::CombatManager_lambda_a850e8a2_operator_call(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hactor, uint32_t itargetingBitfield) const
{
    rpBuffer->SaveFormID(hactor, 0);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_CombatManager_lambda_a850e8a2_operator_call

// @f4 0x141087a10  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_1024_CombatHandlePtr {
// src: PC_PDB_2019 0x141087a10



// A counted reference plus the raw pointer it was taken from.  src: PC_PDB_2019 (layout)
template <class T>
class CombatHandlePtr {
public:
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.uiAllocSize; }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0)
    {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x141087a10
template <>
template <>
unsigned int BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Add<CombatHandlePtr<Actor> >(CombatHandlePtr<Actor> aP0)
{
    unsigned int uiCapacity = QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(NiPointer<Actor>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<CombatHandlePtr<Actor> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_1024_CombatHandlePtr

// @f4 0x141087e30  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_int64 {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = 0; }
    NiPointer& operator=(NiPointer&& arOther)
    {
        if (this != &arOther)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = arOther.m_pObject;
            arOther.m_pObject = 0;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The CombatManager lambda that saves the form id of each actor in the table (inlined into ForEachImpl).
struct SaveActorFormIDs
{
    void operator()(const ActorHandle& arHandle, __int64) const
    {
        ActorHandle kHandle = arHandle;
        BGSSaveGameBuffer* pBuffer = *ppBuffer;
        NiPointer<Actor> spActor;
        // Q14: the smart pointer is fetched into an inner temporary and moved out, so the actor stays in a register
        // across SaveFormID (the game never reloads it) and the moved-from temporary dies before the call.
        {
            NiPointer<Actor> spTemp;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(kHandle, spTemp);
            spActor = static_cast<NiPointer<Actor>&&>(spTemp);
        }
        pBuffer->SaveFormID(spActor, 0);
    }

    BGSSaveGameBuffer** ppBuffer;  // 0x00
};

// Actor handle -> value, kept as a scatter table.
class ActorHandleTable
{
public:
    struct Entry
    {
        ActorHandle kKey;    // 0x00
        __int64 iValue;      // 0x08
        Entry* pNext;        // 0x10
    };

    void BSTScatterTableBase_ForEachImpl_int64(const SaveActorFormIDs& aFunctor) const;

    unsigned int uiUnk00;     // 0x00
    unsigned int uiCapacity;  // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiLastFree;  // 0x0C
    Entry* pSentinel;         // 0x10
    unsigned __int64 uiUnk18; // 0x18
    Entry* pEntries;          // 0x20
};

// src: PC_PDB_2019 0x141087e30
void ActorHandleTable::BSTScatterTableBase_ForEachImpl_int64(const SaveActorFormIDs& aFunctor) const
{
    const Entry* pEntry = 0;
    const Entry* pEnd = 0;
    if (pEntries)
    {
        pEntry = pEntries;
        pEnd = pEntries + uiCapacity;
        while (true)
        {
            const bool bSkip = pEntry < pEnd && !pEntry->pNext;
            if (!bSkip)
                break;
            ++pEntry;
        }
    }
    const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
    for (; pEntry != pStop; )
    {
        aFunctor(pEntry->kKey, pEntry->iValue);
        do
            ++pEntry;
        while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_int64

// @f4 0x142aba580  game/ai/combat/CombatManager.cpp:78
namespace ns_init_bDebugCombat {
// src: PC_PDB_2019 0x142aba580: bDebugCombat. One definition, two functions: its dynamic initializer 0x142aba580 and its atexit
// destructor 0x142beab90.
SettingT<INISettingCollection> bDebugCombat("bDebugCombat:Combat", false);
}   // namespace ns_init_bDebugCombat

// @f4 0x142aba5e0  game/ai/combat/CombatManager.cpp:79
namespace ns_init_bDebugCombatThreading {
// src: PC_PDB_2019 0x142aba5e0: bDebugCombatThreading. One definition, two functions: its dynamic initializer 0x142aba5e0 and its atexit
// destructor 0x142beabd0.
SettingT<INISettingCollection> bDebugCombatThreading("bDebugCombatThreading:Combat", false);
}   // namespace ns_init_bDebugCombatThreading

// @f4 0x142beab90
namespace ns_atexit_bDebugCombat {
// src: PC_PDB_2019 0x142aba580: bDebugCombat. One definition, two functions: its dynamic initializer 0x142aba580 and its atexit
// destructor 0x142beab90.
SettingT<INISettingCollection> bDebugCombat("bDebugCombat:Combat", false);
}   // namespace ns_atexit_bDebugCombat

// @f4 0x142beabd0
// src: PC_PDB_2019 0x142aba5e0: bDebugCombatThreading. One definition, two functions: its dynamic initializer 0x142aba5e0 and its atexit
// destructor 0x142beabd0.
SettingT<INISettingCollection> bDebugCombatThreading("bDebugCombatThreading:Combat", false);
