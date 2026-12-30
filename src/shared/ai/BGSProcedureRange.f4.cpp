// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include <string.h>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "shared/IPackageData.h"
#include "shared/BGSPackageDataList.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "AITimeStamp.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSTSingletonSDM.h"
#include "NiAVObject.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/TESPackage.h"
#include "types/ObjectListIterInterface.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/RangeFollowerInfo.h"
#include "types/RangeLeaderInfo.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"

// @f4 0x140015080  shared/ai/BGSProcedureRange.cpp:689
namespace ns_BGSProcedureRange_UpdateLeader {


class TESFileArray;
class TESObjectREFR
{
public:
    void* formVtable;
    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint32_t uiInGameFormFlags;
    uint8_t ucFormType;
    BSHandleRefObject handleRef;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }

    static TESObjectREFR* FromHandleRef(BSHandleRefObject* apObject)
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(apObject) - 0x20);
    }
};

template <typename T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }

    operator T*() const { return m_pObject; }
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(0) {}
};

template <typename T, typename HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleType
{
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the global handle table: age and in-use bits plus the object's handle-reference base.
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <typename T, typename Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
{
    const uint32_t uiValue = arHandle.m_uiHandle;
    if (uiValue == 0)
    {
        arSmartPointer = 0;
        return false;
    }

    const uint32_t uiIndex = uiValue & 0x1fffff;
    const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    arSmartPointer = rEntry.pObject ? T::FromHandleRef(rEntry.pObject) : 0;
    if ((rEntry.uiBits & 0x4000000) != 0 && (rEntry.uiBits & 0x3e00000) == (uiValue & 0x3e00000) &&
        (static_cast<uint32_t>(arSmartPointer.m_pObject->handleRef.m_uiRefCount) >> 11) == uiIndex)
    {
        return true;
    }
    arSmartPointer = 0;
    return false;
}

extern TESObjectREFR* pPlayer_2;

struct BGSProcessParams
{
    Actor* pActor;
    TESPackage* pPackage;
    void* pPackageData;
};

class IProcedureTreeExecState
{
public:
    uint8_t execStateData[0xf8];
    NiPointer<TESObjectREFR> spLeader;
};

struct BGSProcessContext
{
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct PackageTargetContext
{
    Actor* pActor;
    TESPackage* pPackage;

    PackageTargetContext(Actor* apActor, TESPackage* apPackage) : pActor(apActor), pPackage(apPackage) {}
};


class BGSPackageDataTarget
{
public:
    virtual ~BGSPackageDataTarget();
};

class BGSPackageDataTargetSelector : public BGSPackageDataTarget, public IPackageData
{
public:
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual ObjectRefHandle GetTargetHandle(const PackageTargetContext& arContext) const;
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual bool HasNextTarget() const;
    virtual void NextTarget() const;
};

class ParameterArray
{
public:
    void* pData;
};

// BGSProcedureBase::ParameterArray::GetParam
IPackageData* BGSProcedureBase_ParameterArray_GetParam_2(const ParameterArray* apArray, uint32_t auiIndex, void* apPackageData);

class BGSProcedureRange
{
public:
    void* vtable;
    ParameterArray kParams;

    void UpdateLeader(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140015080
void BGSProcedureRange::UpdateLeader(BGSProcessContext& arContext) const
{
    NiPointer<TESObjectREFR> spleaderRef;
    Actor* pActor = arContext.rParams.pActor;
    BGSPackageDataTargetSelector* pSelector =
        static_cast<BGSPackageDataTargetSelector*>(BGSProcedureBase_ParameterArray_GetParam_2(&kParams, 11, arContext.rParams.pPackageData));
    if (pSelector)
    {
        PackageTargetContext targContext(pActor, arContext.rParams.pPackage);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pSelector->GetTargetHandle(targContext), spleaderRef);
        while (!spleaderRef && pSelector->HasNextTarget())
        {
            pSelector->NextTarget();
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pSelector->GetTargetHandle(targContext), spleaderRef);
        }
    }
    else
    {
        spleaderRef = pPlayer_2;
    }
    arContext.rExecState.spLeader = spleaderRef;
}
}   // namespace ns_BGSProcedureRange_UpdateLeader

// @f4 0x140017730  shared/ai/BGSProcedureRange.cpp:1475
namespace ns_BGSProcedureRange_GetFollowTarget {

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  const unsigned *Raw() const { return &this->iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern ObjectHandle hPlayer_2;

struct SmartPtr;
bool ResolveHandle(const unsigned *, SmartPtr &) throw();
struct SmartPtr {
  TESObjectREFR *p;
  SmartPtr() throw() : p(0) {}
  ~SmartPtr() throw() {
    if (p)
      p->DecRefCount();
  }
  void Set(TESObjectREFR *value) throw() {
    TESObjectREFR *old = p;
    if (old != value) {
      if (value)
        value->IncRefCount();
      p = value;
      if (old)
        old->DecRefCount();
    }
  }
};

inline bool ResolveHandle(const unsigned *ahHandle, SmartPtr &out) throw() {
  if (*ahHandle) {
    unsigned index = *ahHandle & 0x1fffff;
    unsigned age = *ahHandle & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<TESObjectREFR *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.p->m_uiRefCount >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.p != 0;
}

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *apPtr) throw();
};
static __forceinline ObjectHandle GetHandle(TESObjectREFR *apRef) throw() {
  if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0) {
    ObjectHandle h;
    h.iBits = BSUntypedPointerHandle_21_5_hNull;
    return h;
  }
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor *actor, TESPackage *package) : actor(actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget() throw();
  virtual void NextTarget() throw();
};
class TargetData : public IAITarget, public IPackageData {};

struct BGSProcessParams {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  void *state;
  BGSPackageDataList &Data() const { return *package->PackageData; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};

class BGSProcedureRange : public BGSProcedureBase {
public:
  virtual ObjectHandle GetFollowTarget(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x140017730
ObjectHandle BGSProcedureRange::GetFollowTarget(BGSProcessContext &arContext) const {
  ObjectHandle result;
  SmartPtr spleaderRef;
  TargetData *pTarget =
      static_cast<TargetData *>(Parameters.GetParam(11, arContext.Data()));
  if (pTarget) {
    TargetContext targContext(arContext.package->actor, arContext.package->package);
    ResolveHandle(pTarget->GetTarget(targContext).Raw(), spleaderRef);
    while (!spleaderRef.p && pTarget->HasNextTarget()) {
      pTarget->NextTarget();
      ResolveHandle(pTarget->GetTarget(targContext).Raw(), spleaderRef);
    }
    result = GetHandle(spleaderRef.p);
  } else {
    result = hPlayer_2;
  }
  return result;
}
}   // namespace ns_BGSProcedureRange_GetFollowTarget

// @f4 0x140019930  shared/ai/BGSProcedureRange.cpp:2247
namespace ns_RangeLeaderInfo_SaveGame {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};



// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (RangeLeaderInfo, 0x20 bytes)
class RangeLeaderInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    AITimeStamp fExpiration;                        // 00
    BSTArray<BSPointerHandle<Actor> > FollowersA;   // 08
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x140019930
void RangeLeaderInfo::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    // Save when the leader information expires.
    fExpiration.SaveGame(apSaveGameBuffer);
    // Save the number of followers.
    // Q14: the count is read behind a test of the array's address; reading FollowersA.GetSize() directly compiles
    // to different code (no test, a shorter function).
    const BSTArray<BSPointerHandle<Actor> >* pFollowers = &FollowersA;
    uint32_t uiCount = pFollowers ? FollowersA.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    // Save each follower as the form ID of the actor its handle refers to; the reference is dropped after each one.
    for (uint32_t i = 0; i < uiCount; ++i) {
        // Q14: the element is bound to a reference first; handing the indexed element straight to the lookup
        // compiles to different code (the handle is read before the pointer is cleared, not after).
        const BSPointerHandle<Actor>& rFollower = (*pFollowers)[i];
        BSScopedHandleRef<Actor> spref(LookupActorByHandle(rFollower));
        apSaveGameBuffer->SaveFormID(spref, 0);
    }
}
}   // namespace ns_RangeLeaderInfo_SaveGame

// @f4 0x140019f20  shared/ai/BGSProcedureRange.cpp:2333
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSRangeFormationsSingleton_Update {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

class TESFormBase {
public:
    virtual ~TESFormBase();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
};

class Actor : public TESFormBase, public BSHandleRefObject {
};



template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index) {
            handle.handle = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}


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

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }

    iterator end() { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    void clear()
    {
        if (this->data)
            this->size = 0;
    }

    iterator erase(const iterator& arIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(arIt.pEntry - static_cast<T*>(this->data));
        if (this->size == 1)
            clear();
        else {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        if (!this->size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + uiIndex);
    }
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

    E* entry;
    E* last;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }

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
    void GetAt(const iterator& aIter, K& aKey, V& aValue) const
    {
        if (aIter.entry) {
            aKey = aIter.entry->first;
            aValue = aIter.entry->second;
        }
    }

    __forceinline void RemoveAt(iterator& it)
    {
        Entry* entry = it.entry;
        Entry* next = entry;
        if (entry) {
            Entry* victim = entry->next;
            if (victim) {
                if (victim == sentinel) {
                    Entry* home = entries + (Hash(entry->first) & (size - 1));
                    if (home != entry) {
                        while (home->next != entry)
                            home = home->next;
                        home->next = sentinel;
                    }
                    victim = entry;
                    next = entry + 1;
                } else {
                    entry->first = victim->first;
                    entry->second = victim->second;
                    entry->next = victim->next;
                    if (victim < entry)
                        next = entry + 1;
                }
                victim->next = 0;
                ++free;
            }
            while (!IsValidEntry(next, it.last))
                ++next;
        }
        it.entry = next;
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

extern float AITimer_fTimer;   // the AI clock's current time

class AITimeStamp {
public:
    float GetTimeLeft() const { return fTime - AITimer_fTimer; }

    float fTime;
};


class RangeLeaderInfo {
public:
    friend class BGSRangeFormationsSingleton;

public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

private:
    void Regroup(BSPointerHandle<Actor> ahLeader);

public:
    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

class BGSRangeFormationsSingleton;

struct UpdateFollowersFunctor {
    BGSRangeFormationsSingleton* pthis;
    bool& bremoveLeader;
    bool& bremovedAny;

    BSContainer::ForEachResult BGSProcedureRange_lambda_53988c36_operator_call(BSPointerHandle<Actor>& ahFollower, bool& abRemove) const;
};

class BGSRangeFormationsSingleton {
public:
    void Update();

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*> LeaderInfoMap;
};

// src: PC_PDB_2019 0x140019f20
void BGSRangeFormationsSingleton::Update()
{
    BSAutoWriteLock lock(MapsLock);

    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*>::iterator itL = LeaderInfoMap.begin();
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*>::iterator& iter = itL;   // Q14: the walk goes through a reference
    while (iter != LeaderInfoMap.end()) {
        BSPointerHandle<Actor> hleader;
        RangeLeaderInfo* pleader = 0;
        LeaderInfoMap.GetAt(iter, hleader, pleader);
        bool bremoveLeader = false;
        bool bremovedAny = false;
        if (pleader) {
            {
                NiPointer<Actor> spleader;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hleader, spleader);
                bremoveLeader = !spleader || spleader->IsDisabled() || spleader->IsDeleted() || !(pleader->fExpiration.GetTimeLeft() > 0.0f);

                BSTArray<BSPointerHandle<Actor> >& rfollowers = pleader->FollowersA;
                UpdateFollowersFunctor functor = { this, bremoveLeader, bremovedAny };
                BSTArray<BSPointerHandle<Actor> >::iterator it = rfollowers.begin();
                BSContainer::ForEachResult result = BSContainer::kContinue;
                BSTArray<BSPointerHandle<Actor> >::iterator& iterF = it;   // Q14: the walk goes through a reference
                while (iterF != rfollowers.end() && result == BSContainer::kContinue) {
                    bool bremove = false;
                    result = functor.BGSProcedureRange_lambda_53988c36_operator_call(*iterF, bremove);
                    if (bremove)
                        iterF = rfollowers.erase(iterF);
                    else
                        ++iterF;
                }
            }
            if (bremoveLeader) {
                delete pleader;
                LeaderInfoMap.RemoveAt(iter);
                continue;
            }
            if (bremovedAny)
                pleader->Regroup(hleader);
        }
        ++iter;
    }
}
}   // namespace ns_BGSRangeFormationsSingleton_Update
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14001a300  shared/ai/BGSProcedureRange.cpp:2270
namespace ns_BGSRangeFormationsSingleton_QFollowerInfo {
// addr: 0x14001a300
// src: public symbol PC_PDB_2019 0x14001a300
// BGSRangeFormationsSingleton::QFollowerInfo(ahFollower)

class Actor_14001a300;

template <int ID, int Version>
class BSUntypedPointerHandle_14001a300 {
public:
    uint32_t m_value;
};

class BSReadWriteLock_14001a300;

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_14001a300* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_14001a300* self);
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed);

class BSReadWriteLock_14001a300 {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }

    uint32_t m_lock;
    uint32_t m_readerCount;
    uint32_t m_writerThreadId;
};


struct BSTScatterTableEntry_14001a300 {
    uint32_t key;
    uint32_t pad04;
    RangeFollowerInfo* value;
    BSTScatterTableEntry_14001a300* next;
};

struct BSTHashMap_14001a300 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t unk10;
    uint32_t unk14;
    BSTScatterTableEntry_14001a300* sentinel;
    uint32_t unk20;
    uint32_t unk24;
    BSTScatterTableEntry_14001a300* entries;

    BSTScatterTableEntry_14001a300* Find(uint32_t hash, const uint32_t& key) const {
        BSTScatterTableEntry_14001a300* result = nullptr;
        if (entries) {
            BSTScatterTableEntry_14001a300* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

class BSAutoReadLock_14001a300 {
public:
    BSAutoReadLock_14001a300(BSReadWriteLock_14001a300* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_14001a300() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_14001a300* lock;
};

class BGSRangeFormationsSingleton {
public:
    RangeFollowerInfo* BGSRangeFormationsSingleton_QFollowerInfo(BSUntypedPointerHandle_14001a300<21, 5>& ahFollower);

private:
    uint32_t m_base;
    BSReadWriteLock_14001a300 MapsLock;
    BSTHashMap_14001a300 FollowerInfoMap;
    BSTHashMap_14001a300 LeaderInfoMap;
};

RangeFollowerInfo* BGSRangeFormationsSingleton::BGSRangeFormationsSingleton_QFollowerInfo(BSUntypedPointerHandle_14001a300<21, 5>& ahFollower)
{
    BSAutoReadLock_14001a300 guard(&MapsLock);
    uint32_t crc;
    RangeFollowerInfo* result = nullptr;
    BSCRC32_GenerateCRC_2(crc, ahFollower.m_value, 0);
    BSTScatterTableEntry_14001a300* entry = FollowerInfoMap.Find(crc, ahFollower.m_value);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSRangeFormationsSingleton_QFollowerInfo

// @f4 0x14001a5d0  shared/ai/BGSProcedureRange.cpp:2318
namespace ns_BGSRangeFormationsSingleton_RemoveFollower {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    unsigned int uiHandle;   // name is a guess
};



// src: PC_PDB_2019 (class RangeFollowerInfo, 20 bytes)
class RangeFollowerInfo
{
public:
    static void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey.uiHandle, 0);
        return uiCRC;
    }
};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;
    struct AlwaysMatchFunctor {};

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey, F& afMatch);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

    // Name is a guess: the entry that holds akKey, or null.
    entry_type* Find(unsigned int auiHash, const typename Traits::key_type& akKey) const
    {
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    // Name is a guess: removes the entry that holds akKey.
    bool RemoveAt(const typename Traits::key_type& akKey)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return BSTScatterTableKernel<Traits>::ConditionalRemoveAt(pTable, uiHash, akKey, kMatch);
    }

    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    unsigned long long uiUnknown00;   // meaning unknown
    typename Table<K, V>::type kTable;   // name is a guess
};




template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower);

private:
    BSReadWriteLock MapsLock;   // +04
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;   // +10
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;   // +40
};

// src: PC_PDB_2019 0x14001a5d0
void BGSRangeFormationsSingleton::RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6d), false, 0, 0);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(MapsLock);
    BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*>::type& kMap = FollowerInfoMap.kTable;
    BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*, BSTScatterTableDefaultKVStorage>* pEntry =
        kMap.Find(kMap(ahFollower), ahFollower);
    if (pEntry && pEntry->value)
        delete pEntry->value;
    kMap.RemoveAt(ahFollower);
}
}   // namespace ns_BGSRangeFormationsSingleton_RemoveFollower

// @f4 0x14001a930  shared/ai/BGSProcedureRange.cpp:2421
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSRangeFormationsSingleton_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;   // the null handle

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
    static BSPointerHandle Make(T* object)
    {
        if (object && object->BSHandleRefObject::GetRefCount() == 0)
            return BSPointerHandle();
        return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
    }
    BSPointerHandle(T* object)
    {
        BSPointerHandle created = Make(object);
        this->handle = created.handle;
    }

    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }

    bool SetSize(uint32_t auiSize);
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

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                lastFree = (lastFree - 1) & (size - 1);
                Entry* entry = &table[lastFree];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14001e370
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

        Entry* fresh = GetNewEntry(table);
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

// TESForm::GetFormByNumericID (not in the shared TESForm)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& arFormID);
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTime;
};

class RangeFollowerInfo {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    RangeFollowerInfo() : iGroup(0), fRelativeRowSpacing(0.0f), fAbsoluteRowSpacing(0.0f), fNormalizedSideOffset(1.0f) {}

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

class RangeLeaderInfo {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};


class BGSRangeFormationsSingleton {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;
};

inline BSPointerHandle<Actor> LoadActorHandle(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uiformID = 0;
    apLoadGameBuffer->LoadFormID(uiformID);
    return BSPointerHandle<Actor>(dynamic_cast<Actor*>(TESForm_GetFormByNumericID(uiformID)));
}

// src: PC_PDB_2019 0x14001a930
// Reads the formation data of every follower and leader from a save.
void BGSRangeFormationsSingleton::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    AutoMemContext kContext(0x6d);
    unsigned int uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uicount; ++i) {
        RangeFollowerInfo* pinfo = new RangeFollowerInfo;
        BSPointerHandle<Actor> hactor = LoadActorHandle(apLoadGameBuffer);
        pinfo->fExpiration.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&pinfo->iGroup, sizeof(pinfo->iGroup), sizeof(pinfo->iGroup));
        apLoadGameBuffer->LoadDataEndian(&pinfo->fRelativeRowSpacing, sizeof(pinfo->fRelativeRowSpacing), sizeof(pinfo->fRelativeRowSpacing));
        apLoadGameBuffer->LoadDataEndian(&pinfo->fAbsoluteRowSpacing, sizeof(pinfo->fAbsoluteRowSpacing), sizeof(pinfo->fAbsoluteRowSpacing));
        apLoadGameBuffer->LoadDataEndian(&pinfo->fNormalizedSideOffset, sizeof(pinfo->fNormalizedSideOffset), sizeof(pinfo->fNormalizedSideOffset));
        FollowerInfoMap.SetAt(hactor, pinfo);
    }

    uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uicount; ++i) {
        RangeLeaderInfo* pinfo = new RangeLeaderInfo;
        BSPointerHandle<Actor> hactor = LoadActorHandle(apLoadGameBuffer);
        pinfo->fExpiration.LoadGame(apLoadGameBuffer);
        unsigned int uifollowers = apLoadGameBuffer->LoadVariableSizedValue();
        pinfo->FollowersA.SetSize(uifollowers);
        for (unsigned int j = 0; j < uifollowers; ++j)
        {
            BSPointerHandle<Actor>& rhandle = pinfo->FollowersA[j];
            unsigned int uiformID = 0;
            apLoadGameBuffer->LoadFormID(uiformID);
            rhandle = BSPointerHandle<Actor>(dynamic_cast<Actor*>(TESForm_GetFormByNumericID(uiformID)));
        }
        LeaderInfoMap.SetAt(hactor, pinfo);
    }
}
}   // namespace ns_BGSRangeFormationsSingleton_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14001af00  shared/ai/BGSProcedureRange.cpp:2281
namespace ns_BGSRangeFormationsSingleton_GetOrCreateFollowerInfo {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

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
                } while (entry && entry != sentinel);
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

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14001e370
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

class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;
};

class RangeFollowerInfo {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    RangeFollowerInfo() : iGroup(0), fRelativeRowSpacing(0.0f), fAbsoluteRowSpacing(0.0f), fNormalizedSideOffset(1.0f) {}

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};



class BGSRangeFormationsSingleton {
public:
    RangeFollowerInfo& GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower);

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;
};

// src: PC_PDB_2019 0x14001af00
// Returns the formation data of a follower, creating it (with default spacing) the first time.
RangeFollowerInfo& BGSRangeFormationsSingleton::GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower)
{
    AutoMemContext kContext(0x6d);
    RangeFollowerInfo* pinfo = 0;
    FollowerInfoMap.GetAt(ahFollower, pinfo);
    if (!pinfo) {
        pinfo = new RangeFollowerInfo;
        FollowerInfoMap.SetAt(ahFollower, pinfo);
    }
    return *pinfo;
}
}   // namespace ns_BGSRangeFormationsSingleton_GetOrCreateFollowerInfo

// @f4 0x14001b430  shared/ai/BGSProcedureRange.cpp:240
#pragma push_macro("g_vectorfConstants")
namespace ns_TestLOS {
// g_vectorfConstants: the shared map binds the name at 0x143828460, but the table starts at 0x143828450 (brief, kit 2026-11-27.2)
#define g_vectorfConstants g_vectorfConstants_2

// Havok query types: layouts as in the verified CalculateLOSInternal (0x1410b8e40)
class hknpBodyId {
public:
  unsigned m_serialAndIndex;
  hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<unsigned __int64> m_shapeUserData;
    void reset() {
      m_bodyId = hknpBodyId();
      m_shapeKey = ~0u;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
// vtables bound by address: ??_7hknpClosestHitCollector@@6B@ and ??_7hkBaseObject@@6B@
extern const void *hknpClosestHitCollector_vftable[], *hkBaseObject_vftable[];
struct hknpCollisionQueryCollector {
  const void **vftable;
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector(const void **table)
      : vftable(table), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
struct hknpClosestHitCollector : hknpCollisionQueryCollector {
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  hknpClosestHitCollector() : hknpCollisionQueryCollector(hknpClosestHitCollector_vftable), m_hasHit(false) {}
  ~hknpClosestHitCollector() { vftable = hkBaseObject_vftable; }
};
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData()
      : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true),
        AllowFailedPicks(true), bPickFailed(false) {}
  void SetStartEnd(const NiPoint3 &, const NiPoint3 &);
};

class TES {
public:
  NiAVObject *Pick(bhkPickData &);
};
extern TES *tes_2;
// TESObjectREFR::FindReferenceFor3D (static; the kit header has no methods)
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *apAVObjectIn);


// collision filter word: layer in the low bits, collision group in the high 16
class CFilter {
public:
  unsigned int uiFilter;
  unsigned short QCollisionGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
};

namespace {

// src: PC_PDB_2019 0x14001b430
bool TestLOS(const NiPoint3 &arStart, const NiPoint3 &arEnd, const CFilter &arCollisionFilter) {
  bhkPickData kpickRes;
  hknpClosestHitCollector kcollector;
  kpickRes.pnpCollector = &kcollector;
  kpickRes.eCollectorType = 1;
  kpickRes.npCastQuery.m_filterData.m_collisionFilterInfo = (arCollisionFilter.QCollisionGroup() << 16) | 0x29;
  kpickRes.SetStartEnd(arStart, arEnd);
  NiAVObject *pPicked = tes_2->Pick(kpickRes);
  NiPointer<TESObjectREFR> spRef(TESObjectREFR_FindReferenceFor3D(pPicked));
  return pPicked == 0;
}

}  // namespace
}   // namespace ns_TestLOS
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14001d380  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BGSProcedureRange {
struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor(); }
  BSFixedString(const BSFixedString &other) { BSFixedString_ctor_2(other); }
  ~BSFixedString() { BSFixedString_dtor(); }
  BSFixedString &operator=(const BSFixedString &other) {
    BSFixedString_operator_assign(other);
    return *this;
  }
  const char *QString() const;
  void BSFixedString_ctor();
  void BSFixedString_ctor_2(const BSFixedString &);
  void BSFixedString_operator_assign(const BSFixedString &);
  void BSFixedString_dtor();
};
typedef Setting *Value;
struct TreeEntry {
  BSFixedString key;
  Value value;
  TreeEntry &operator=(const TreeEntry &other) {
    key = other.key;
    value = other.value;
    return *this;
  }
  TreeEntry() : key(), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[4];
  TreePage *children[5];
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
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_Setting(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_Setting(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_Setting(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_BGSProcedureRange(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
                   Promotion &arAccum, const BSFixedString &arKey,
                   const Value &arValue, InsertResult &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned count = apNode->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      const char *incoming = arKey.QString();
      if (incoming <= apNode->records[mid].key.QString())
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && apNode->records[last].key.entry == arKey.entry) {
      arPreviousValue.added = 0;
      if (!abRequireUnique) {
        apNode->records[last].value = arValue;
        return true;
      }
      return false;
    }
  }
  TreePage *child = apNode->children[last];
  Promotion accum;
  bool success;
  if (child) {
    success =
        BSTBTreePolicy_InsertEntry_BGSProcedureRange(tree, child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
  } else {
    Value incoming = arValue;
    accum.entry.key = arKey;
    accum.entry.value = incoming;
    aruiHeightModified = 1;
    success = true;
  }
  if (aruiHeightModified) {
    if (count < 4) {
      BSTBTreePolicy_ShiftRight_Setting(apNode, last, count);
      apNode->putEntry(last, accum);
      apNode->count = count + 1;
      aruiHeightModified = 0;
    } else {
      TreePage *right = BSTBTreePolicy_NewNode_Setting(tree);
      if (last < 2) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting(&arAccum, apNode, 1);
        unsigned move = 1 - last;
        if (move) {
          size_t bytes = move * sizeof(TreeEntry);
          memmove_s(apNode->records + last + 1, bytes, apNode->records + last,
                    bytes);
          bytes = move * sizeof(TreePage *);
          memmove_s(apNode->children + 2 + last, bytes, apNode->children + 1 + last,
                    bytes);
        }
        apNode->putEntry(last, accum);
        memcpy_s(right->records, 2 * sizeof(TreeEntry), apNode->records + 2,
                 2 * sizeof(TreeEntry));
        memcpy_s(right->children + 1, 2 * sizeof(TreePage *),
                 apNode->children + 3, 2 * sizeof(TreePage *));
      } else {
        unsigned distance = last - 2;
        if (distance) {
          BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting(&arAccum, apNode, 2);
          BSTBTreePolicy_MoveToNode_Setting(right, 0, apNode, 3, distance - 1);
          right->putEntry(distance - 1, accum);
          index = distance;
        } else
          arAccum = accum;
        if (index < 2)
          BSTBTreePolicy_MoveToNode_Setting(right, index, apNode, 2 + index, 2 - index);
      }
      apNode->count = 2;
      right->count = 2;
      right->children[0] = arAccum.right;
      arAccum.right = right;
    }
    success = true;
  }
  return success;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSProcedureRange

// @f4 0x14001d750  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor {
class BSFixedString;
extern BSFixedString* BSFixedString_ctor(BSFixedString*);
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& key) { BSFixedString_ctor_2(this, key); }
    ~BSFixedString() { BSFixedString_dtor(this); }
};

struct SettingMapEntry {
    BSFixedString key;
    Setting* value;
    SettingMapEntry() : value(0) {}
};
extern bool BSTBTreePolicy_InsertEntry_BGSProcedureRange(void *self, void * apNode, unsigned int & aruiHeightModified, void * arAccum, class BSFixedString const & arKey, class Setting * const & arValue, void * arPreviousValue, bool abRequireUnique);
extern void * BSTObjectArenaHeapAlloc_Allocate(BSTObjectArenaHeapAlloc const *self, unsigned int auiSize);
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                       BSTObjectArenaHeapAlloc, 128, false> SettingTree;
template <>
class BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                     BSTObjectArenaHeapAlloc, 128, false> : public BSTObjectArenaHeapAlloc {
    typedef SettingMapEntry Entry;
    struct Node;
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
        void SetFromAccum(unsigned auiIndex, const EntryAccum& arAccum) {
            new (keys + auiIndex) Entry(arAccum.entry);
            children[auiIndex + 1] = arAccum.right;
        }
    };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    Node* NewNode() {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaHeapAlloc_Allocate(this, 128));
            uiAllocatedSize += 4;
        }
        root->children[0] = 0;
        root->size = 0;
        return root;
    }
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14001d750
bool SettingTree::InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    Node *oldRoot = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry_BGSProcedureRange(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node* root = NewNode();
        ++root->size;
        root->children[0] = oldRoot;
        root->SetFromAccum(0, accum);
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor

// @f4 0x140023f30  shared/extradata/ExtraDataList.h:864
#pragma push_macro("ENGINE_LOCKS_H")
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8





typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

// ExtraDataList (2019 PC symbols): BSIntrusiveRefCounted at +0, BaseExtraList at +8, BSReadWriteLock at +0x20.

class ExtraDataList {
public:
    bool HasExtra(uint8_t acType) const;
    bool RemoveExtra(uint8_t acType);

    uint32_t refCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140023f30
bool ExtraDataList::HasExtra(uint8_t acType) const
{
    BSAutoReadLock lock(ExtraRWLock);
    return ExtraData.HasExtra(acType);
}
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140023f90  shared/tesforms/world/TESObjectREFR.h:699
namespace ns_TESObjectREFR_HasInteraction {


struct ExtraDataList {
    uint64_t refCount;
    BaseExtraList baseExtraList;
    BSReadWriteLock extraRWLock;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
extern bool BaseExtraList_HasExtra(BaseExtraList* list, uint8_t type);

struct BSAutoReadLock {
    BSReadWriteLock* lock;

    BSAutoReadLock(BSReadWriteLock* a_lock) : lock(a_lock) {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* extraList;

    // src: reasoned (acquires ExtraDataList read lock and checks BaseExtraList presence bitfield for type 0xA9)
    bool HasExtraDataA9();
};

bool TESObjectREFR::HasExtraDataA9() {
    ExtraDataList* list = this->extraList;
    BSAutoReadLock lock(&list->extraRWLock);
    return BaseExtraList_HasExtra(&list->baseExtraList, 0xA9);
}
}   // namespace ns_TESObjectREFR_HasInteraction

// @f4 0x140024ef0  bsmain/Setting.h:934
namespace ns_SettingCollectionList_Setting_ReadSettings {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Item;

struct ListNode
{
    Item* item;
    ListNode* next;
};

class Collection
{
public:
    virtual void v0();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Validate(Item* item);

    bool SettingCollectionList_Setting_ReadSettings();

    char pad08[0x110 - 0x8];
    void* items;                // 0x110
    ListNode list;    // 0x118
};

bool Collection::SettingCollectionList_Setting_ReadSettings()
{
    ScopedMemoryContext scope(0x63);
    bool result = items != 0;
    if (result)
    {
        ListNode* node = &list;
        while (node)
        {
            if (node->item)
                result &= Validate(node->item);
            node = node->next;
        }
    }
    return result;
}
}   // namespace ns_SettingCollectionList_Setting_ReadSettings

// @f4 0x1400263f0  bscore/bstbtree.h:188
namespace ns_BSTBTreePolicy_Node_SetFromAccum_Setting {
// Stand-in for the engine string type: the function uses its copy constructor.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);

private:
    const char* m_data;
};

// One 16-byte array slot: string + pointer.
struct Slot
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
};

// Source element: string + two pointers.
struct Element
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
    void* field10;      // +0x10
};

// Container: 16-byte slots at +0, parallel pointer array at +0x40
// (addressed one past the index, as in the original).
struct LocalContainer
{
    Slot slots[4]; // +0x00..+0x3f
    void* parallel[5];       // +0x40
};

void BSTBTreePolicy_Node_SetFromAccum_Setting(LocalContainer* self, unsigned int auiIndex,
                   const Element* arAccum)
{
    if (&self->slots[auiIndex] != 0)
    {
        Slot* slot = &self->slots[auiIndex];
        new (&slot->name) BSFixedString(arAccum->name);
        slot->field08 = arAccum->field08;
    }

    self->parallel[auiIndex + 1] = arAccum->field10;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_Setting

// @f4 0x1429a0d90  shared/ai/BGSProcedureRange.cpp:498
namespace ns_init_bUseNavmeshRaycastRange {
// src: PC_PDB_2019 0x1429a0d90: bUseNavmeshRaycastRange. One definition, two functions: its dynamic initializer 0x1429a0d90 and its atexit
// destructor 0x142b51dc0.
SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);
}   // namespace ns_init_bUseNavmeshRaycastRange

// @f4 0x142b51dc0
// src: PC_PDB_2019 0x1429a0d90: bUseNavmeshRaycastRange. One definition, two functions: its dynamic initializer 0x1429a0d90 and its atexit
// destructor 0x142b51dc0.
SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);
