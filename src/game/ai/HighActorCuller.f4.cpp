// Functions of game/ai/HighActorCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "MemoryManager.h"
#include "shared/NiFrustum.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "types/HighActorCuller.h"

// @f4 0x140e92c00  game/ai/HighActorCuller.cpp:39
namespace ns_HighActorCuller_dtor {
// Thread-local marker manipulated by the destructor.  // src: PDB 1.10.155
extern unsigned tls_index;
extern __declspec(thread) int etMemContextS;

// NiCullingProcess::~NiCullingProcess  // src: PDB 1.10.155
extern void NiCullingProcess_dtor(void* arThis);

// A refcounted render object: slot 1 of its vtable destroys it.  // src: PDB 1.10.155
struct NiRefObject {
    virtual void firstVirtual() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;  // +8
};

// Smart pointer holding one refcounted object.  // src: PDB 1.10.155
struct NiPointer {
    NiRefObject* m_pObject;  // +0

    ~NiPointer() {
        NiRefObject* old = m_pObject;
        if (old != nullptr) {
            long remaining = _InterlockedDecrement(&old->m_uiRefCount);
            if (remaining == 0)
                old->DeleteThis();
        }
    }

    void reset() {
        NiRefObject* old = m_pObject;
        if (old != nullptr) {
            m_pObject = nullptr;
            long remaining = _InterlockedDecrement(&old->m_uiRefCount);
            if (remaining == 0)
                old->DeleteThis();
        }
    }
};

// Saves and restores the thread-local tag around a scope.  // src: PDB 1.10.155
struct AllocationTagScope {
    int saved;

    AllocationTagScope(int tag) : saved(etMemContextS) {
        etMemContextS = tag;
    }

    ~AllocationTagScope() {
        etMemContextS = saved;
    }
};

// Base of the culler: owns the vtable and one pointer of state.  // src: PDB 1.10.155
struct MobIterOperator {
    virtual ~MobIterOperator() {}
    char mState[8];  // +8
};

// The embedded culler; its destructor lives in another unit.  // src: PDB 1.10.155
struct BSFadeNodeCuller {
    char mData[0x120];  // +0

    ~BSFadeNodeCuller() {
        NiCullingProcess_dtor(this);
    }
};

struct HighActorCuller : MobIterOperator {
    BSFadeNodeCuller mCuller;  // +0x10
    NiPointer spMBNode;   // +0x130
    NiPointer spMB;       // +0x138
    NiPointer spMBSphere; // +0x140

    ~HighActorCuller();
};

// HighActorCuller::~HighActorCuller  // src: PDB 1.10.155
HighActorCuller::~HighActorCuller()
{
    AllocationTagScope scope(109);
    spMBSphere.reset();
    spMB.reset();
    spMBNode.reset();
}
}   // namespace ns_HighActorCuller_dtor

// @f4 0x140e92d30  game/ai/HighActorCuller.cpp:52
namespace ns_HighActorCuller_Init {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned int, bool);
extern __declspec(thread) unsigned etMemContextS;

inline MemoryManager *getMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 0, false);
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  void operator=(T *next) {
    T *old = m_pObject;
    if (old != next) {
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (old)
        old->DecRefCount();
    }
  }
};
class BSMultiBoundShape : public NiRefObject {
  int kCullResult;
};
class BSMultiBoundSphere : public BSMultiBoundShape {
public:
  BSMultiBoundSphere();
  float Center[3], Radius;
};
class BSMultiBound : public NiRefObject {
public:
  BSMultiBound();
  unsigned long long cullingData;
  NiPointer<BSMultiBoundShape> spShape;
};
class BSMultiBoundNode : public NiRefObject {
public:
  BSMultiBoundNode();
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 16, true);
  }
  char sceneNodeData[304];
  NiPointer<BSMultiBound> spMultiBound;
  int CullingMode;
  float fLastAccumTime;
};
class NiCamera {
public:
  char sceneAndTransform[352];
  NiFrustum m_kViewFrustum;
};
class NiCullingProcess {
public:
  void SetFrustum(const NiFrustum &);
  char processState[24];
  const NiCamera *m_pkCamera;
  char planesAndFlags[256];
};
class BSFadeNodeCuller : public NiCullingProcess {};
class HighActorCuller {
public:
  char iteratorState[16];
  BSFadeNodeCuller Culler;
  NiPointer<BSMultiBoundNode> spMBNode;
  NiPointer<BSMultiBound> spMB;
  NiPointer<BSMultiBoundSphere> spMBSphere;
  void Init(NiCamera *apCamera);
};

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140e92d30
void HighActorCuller::Init(NiCamera *apCamera) {
  MemoryContext context(109);
  Culler.m_pkCamera = apCamera;
  Culler.SetFrustum(apCamera->m_kViewFrustum);
  spMBSphere = new BSMultiBoundSphere;
  spMB = new BSMultiBound;
  spMBNode = new BSMultiBoundNode;
  spMB.m_pObject->spShape = spMBSphere.m_pObject;
  spMBNode.m_pObject->spMultiBound = spMB.m_pObject;
}
}   // namespace ns_HighActorCuller_Init

// @f4 0x140e93480  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_HighActorCuller_lambda_264b3742_operator_call {

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: reasoned name (the enumerators: 1 lets the walk go on)
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x14000ab60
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


// src: PC_PDB_2019 (<lambda_264b37429086d0a338e9691c1c4c186c>, a lambda of Game/AI/HighActorCuller.cpp)
// src: reasoned name (the closure type; it holds the culler pointer it captured by reference)
struct HighActorCullerEditorDeadLambda
{
    HighActorCuller*& rpCuller;

    BSContainer::ForEachResult operator()(const uint32_t& aKey, BSPointerHandle<TESObjectREFR>& ahRef) const;
};

// src: PC_PDB_2019 0x140e93480
BSContainer::ForEachResult HighActorCullerEditorDeadLambda::operator()(const uint32_t&,
                                                                       BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor compiles to different code (the pointer is read from the stack, the saved registers trade roles).
    NiPointer<TESObjectREFR> spLookup;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spLookup);
    BSScopedHandleRef<TESObjectREFR> spref(spLookup);
    if (spref) {
        // Q14: the captured culler is read into a local before the actor test; read through the capture at the
        // call it is loaded after the dead test instead of before it.
        HighActorCuller*& rpCullerLocal = rpCuller;
        // An actor that was placed dead in the editor is handed to the culler.
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (pActor->GetEditorDead())
            rpCullerLocal->Operate(pActor);
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_HighActorCuller_lambda_264b3742_operator_call

// @f4 0x140e93520  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_264b3742 {

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: reasoned name (the enumerators: 1 lets the walk go on)
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x14000ab60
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


// src: PC_PDB_2019 (<lambda_264b37429086d0a338e9691c1c4c186c>, a lambda of Game/AI/HighActorCuller.cpp)
// src: reasoned name (the closure type; it holds the culler pointer it captured by reference)
struct lambda_264b37429086d0a338e9691c1c4c186c
{
    HighActorCuller*& rpCuller;

    BSContainer::ForEachResult operator()(const uint32_t&, BSPointerHandle<TESObjectREFR>& ahRef) const
    {
        // Look the reference up by its handle.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to a function of another size.
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spLookup);
        BSScopedHandleRef<TESObjectREFR> spref(spLookup);
        if (spref) {
            // Q14: the captured culler is read into a local before the actor test; read through the capture at
            // the call, the function comes out at another size.
            HighActorCuller*& rpCullerLocal = rpCuller;
            // An actor that was placed dead in the editor is handed to the culler.
            Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor->GetEditorDead())
                rpCullerLocal->Operate(pActor);
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 0, value 04, chain link 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KVStorage,HashPolicy,Allocator,8>)
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KVStorage> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const EntryType* operator->() const { return pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage> RefHandleEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<RefHandleEntry>, 8> > RefHandleTable;

// src: PC_PDB_2019 0x140e93520
// Calls the functor with the key and a copy of the handle of every used slot of the table.
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        RefHandle hValue = it->value;
        aFunctor(it->key, hValue);
    }
}

template void RefHandleTable::ForEachImpl<lambda_264b37429086d0a338e9691c1c4c186c>(
    const lambda_264b37429086d0a338e9691c1c4c186c& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_264b3742
