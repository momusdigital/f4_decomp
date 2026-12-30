// Functions of shared/ai/BGSProcedureDialogueActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "shared/BGSTypedItem.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IBSTCreator.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "Actor.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "shared/BSPathingRequest.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSProcedureDialogueExecState.h"
#include "types/CustomActorPackageData.h"
#include "types/BGSLocation.h"
#include "types/BGSTopicSubtypeUnion.h"

// @f4 0x1406c9800  shared/ai/BGSProcedureDialogueActivate.cpp:184
namespace ns_BGSProcedureDialogueActivate_Process {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = rEntry.spPointer.m_pObject;
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

extern int Actor_GetProcessLevel(const Actor *self);

class IAIWorldLocation {
public:
  struct Methods {
    void *slots[19];
    bool (*IsValid)(const IAIWorldLocation *);
  } *methods;
  bool IsValid() const { return methods->IsValid(this); }
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius);
};

class BGSProcessContext;
class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState {
public:
  const IAIWorldLocation *pLocation;
  char pad10[0x10];
  ObjectHandle hactorToSpeakTo;
  ObjectHandle GetActorToSpeakTo() const { return hactorToSpeakTo; }

protected:
  friend class BGSProcedureDialogueActivate;
  void ProcessLow(BGSProcessContext &arContext);
  void ProcessHigh(BGSProcessContext &arContext);
};

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  IProcedureTreeExecState *pExecState;
  void SetNodeFailed();
  Actor *GetActor() const { return pData->pActor; }
};

class BGSProcedureDialogueActivate {
public:
  struct Methods {
    void *slots[9];
    void (*Setup)(const BGSProcedureDialogueActivate *, BGSProcessContext &);
  } *methods;
  void Setup(BGSProcessContext &arContext) const { methods->Setup(this, arContext); }
  void Process(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406c9800
void BGSProcedureDialogueActivate::Process(BGSProcessContext &arContext) const {
  if (!arContext.GetActor()->pCurrentProcess)
    return;
  BGSProcedureDialogueActivateExecState *pExecState =
      static_cast<BGSProcedureDialogueActivateExecState *>(arContext.pExecState);
  NiPointer<TESObjectREFR> spactorToSpeakTo;
  RefrHandles::GetSmartPointer(pExecState->GetActorToSpeakTo(), spactorToSpeakTo);
  if (!spactorToSpeakTo) {
    Setup(arContext);
    RefrHandles::GetSmartPointer(pExecState->GetActorToSpeakTo(), spactorToSpeakTo);
    if (!spactorToSpeakTo) {
      arContext.SetNodeFailed();
      return;
    }
  }
  if ((!pExecState->pLocation || !pExecState->pLocation->IsValid()) && spactorToSpeakTo) {
    MemoryContext memContext(0x70);
    NiPointer<TESObjectREFR> refPtr(spactorToSpeakTo);
    pExecState->pLocation = BGSAIWorldLocationRefRadius::Allocate(refPtr, 128.0f);
  }
  switch (Actor_GetProcessLevel(arContext.GetActor())) {
  case 0:
  case 1:
    pExecState->ProcessHigh(arContext);
    break;
  case 2:
  case 3:
    pExecState->ProcessLow(arContext);
    break;
  }
}
}   // namespace ns_BGSProcedureDialogueActivate_Process

// @f4 0x1406c9b60  shared/ai/BGSProcedureDialogueActivate.cpp:655
namespace ns_BGSProcedureDialogueActivateExecState_Init {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& arSrc) { this->uiHandle = arSrc.uiHandle; }
};







// One slot of the global reference handle table (names are guesses).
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

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;   // name is a guess
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation
{
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& aspRef, float afRadius);
};

extern float real_43000000;

class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<Actor> ahActorToSpeakTo, bool abHeadTrackTarget);

    const IAIWorldLocation* pWaitLocation;               // +0x08
    const IAIWorldLocation* pTargetTriggerLocation;      // +0x10
    BSTSmartPointer<BSPathingRequest> spPathRequest;     // +0x18
    BSPointerHandle<Actor> hActorToSpeakTo;              // +0x20
    float fEventWaitTimer;                               // +0x24
    uint64_t uiUnknown28;                                // +0x28 BGSTopicSubtypeUnion TopicSelection (layout unknown)
    BGSProcedureDialogueExecState* pDialogueExecState;   // +0x30
    bool bHeadTrackTarget;                               // +0x38
    bool bSceneRequested;                                // +0x39
    bool bScenePlaying;                                  // +0x3A
};

// src: PC_PDB_2019 0x1406c9b60
void BGSProcedureDialogueActivateExecState::Init(BSPointerHandle<Actor> ahActorToSpeakTo, bool abHeadTrackTarget)
{
    hActorToSpeakTo = ahActorToSpeakTo;
    bHeadTrackTarget = abHeadTrackTarget;
    pDialogueExecState = 0;
    pWaitLocation = 0;

    NiPointer<Actor> spactorToSpeakTo;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActorToSpeakTo, spactorToSpeakTo);
    if (spactorToSpeakTo)
    {
        MemoryContextScope kContext(0x70);
        NiPointer<TESObjectREFR> refPtr(spactorToSpeakTo);
        pWaitLocation = BGSAIWorldLocationRefRadius::Allocate(refPtr, real_43000000);
    }
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_Init

// @f4 0x1406c9cb0  shared/ai/BGSProcedureDialogueActivate.cpp:787
namespace ns_BGSProcedureDialogueActivateExecState_RecycleChildren {
class TESPackage
{
public:
    uint64_t field00;
    uint64_t SourceFiles_pArray;
    uint64_t field10;
    uint64_t field18;
    uint32_t flags;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class Actor
{
public:
    TESPackage* GetCurrentPackage() const;
    void EndInterruptPackage(bool force);

    uint64_t field00;
    uint64_t SourceFiles_pArray;
    uint64_t field10;
    uint64_t field18;
    BSHandleRefObject refObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject != 0)
            pObject->refObject.DecRefCount();
    }

    NiPointer& operator=(T* obj)
    {
        if (pObject != obj)
        {
            if (obj != 0)
                obj->refObject.IncRefCount();
            T* prev = pObject;
            pObject = obj;
            if (prev != 0)
                prev->refObject.DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <int Bits, int GenBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

struct HandleTableEntry
{
    uint32_t flags;
    uint32_t padding;
    BSHandleRefObject* object;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& outPtr)
    {
        uint32_t raw = handle.handle.handle;
        if (raw != 0)
        {
            uint32_t index = raw & 0x1FFFFFu;
            uint32_t age = raw & 0x3E00000u;
            HandleTableEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            T* candidate = entry.object ? reinterpret_cast<T*>(reinterpret_cast<char*>(entry.object) - 0x20) : 0;
            outPtr = candidate;
            if ((entry.flags & 0x4000000u) == 0 || (entry.flags & 0x3E00000u) != age ||
                ((static_cast<uint32_t>(outPtr.pObject->refObject.uiRefCount) >> 11) != index))
            {
                handle.handle.handle = 0;
                outPtr = 0;
            }
        }
        else
        {
            outPtr = 0;
        }
        return outPtr.pObject != 0;
    }
};

class IAIWorldLocation
{
public:
    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual void VSlot02() {}
    virtual void VSlot03() {}
    virtual void VSlot04() {}
    virtual void VSlot05() {}
    virtual void VSlot06() {}
    virtual void VSlot07() {}
    virtual void VSlot08() {}
    virtual void VSlot09() {}
    virtual void VSlot10() {}
    virtual void VSlot11() {}
    virtual void VSlot12() {}
    virtual void VSlot13() {}
    virtual void VSlot14() {}
    virtual void VSlot15() {}
    virtual void VSlot16() {}
    virtual void VSlot17() {}
    virtual void VSlot18() {}
    virtual void VSlot19() {}
    virtual void VSlot20() {}
    virtual void VSlot21() {}
    virtual void VSlot22() {}
    virtual const BSFixedString& GetTypeName() const = 0;
};

class IProcedureTreeExecState
{
public:
    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual void VSlot02() {}
    virtual void VSlot03() {}
    virtual void VSlot04() {}
    virtual const BSFixedString& GetTypeName() const = 0;
};

class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
    virtual void Destroy(const T* obj) const = 0;
};


template <class Key, class Creator, int Size, template <class> class Singleton>
class BSTFactoryManager
{
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> WorldLocationFactoryManager;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactoryManager;

IBSTCreator<IAIWorldLocation>* BSTFactoryManager_GetFactory_IAIWorldLocation(WorldLocationFactoryManager* mgr, const BSFixedString& key);
IBSTCreator<IProcedureTreeExecState>* BSTFactoryManager_GetFactory_IProcedureTreeExecState(ExecStateFactoryManager* mgr, const BSFixedString& key);

static inline void RecycleWorldLocation(const IAIWorldLocation* location)
{
    if (location != 0)
    {
        const BSFixedString& typeName = location->GetTypeName();
        IBSTCreator<IAIWorldLocation>* creator = BSTFactoryManager_GetFactory_IAIWorldLocation(&BSTSingletonImplicit<WorldLocationFactoryManager>::QInstance(), typeName);
        if (creator != 0)
            creator->Destroy(location);
    }
}

static inline void RecycleExecState(const IProcedureTreeExecState* state)
{
    if (state != 0)
    {
        const BSFixedString& typeName = state->GetTypeName();
        IBSTCreator<IProcedureTreeExecState>* creator = BSTFactoryManager_GetFactory_IProcedureTreeExecState(&BSTSingletonImplicit<ExecStateFactoryManager>::QInstance(), typeName);
        if (creator != 0)
            creator->Destroy(state);
    }
}

class BSPathingRequest;
class BGSProcedureDialogueActivateExecState
{
public:
    virtual ~BGSProcedureDialogueActivateExecState() {}
    virtual void VSlot01() {}
    virtual void RecycleChildren();

    const IAIWorldLocation* pWaitLocation;
    const IAIWorldLocation* pTargetTriggerLocation;
    BSPathingRequest* spPathRequest;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorToSpeakTo;
    float fEventWaitTimer;
    uint64_t TopicSelection;
    BGSProcedureDialogueExecState* pDialogueExecState;
    bool bHeadTrackTarget;
    bool bSceneRequested;
    bool bScenePlaying;
};

// src: PC_PDB_2019 0x1406c9cb0
void BGSProcedureDialogueActivateExecState::RecycleChildren()
{
    NiPointer<Actor> spactorToSpeakTo;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorToSpeakTo, spactorToSpeakTo);
    if (spactorToSpeakTo.pObject != 0)
    {
        TESPackage* package = spactorToSpeakTo.pObject->GetCurrentPackage();
        if (package != 0 && ((static_cast<uint8_t>(package->flags >> 5)) & 1) != 0)
        {
            spactorToSpeakTo.pObject->EndInterruptPackage(false);
        }
    }

    RecycleWorldLocation(pWaitLocation);
    RecycleWorldLocation(pTargetTriggerLocation);
    RecycleExecState(pDialogueExecState);

    pWaitLocation = 0;
    pTargetTriggerLocation = 0;
    pDialogueExecState = 0;
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_RecycleChildren

// @f4 0x1406ca0c0  shared/ai/BGSProcedureDialogueActivate.cpp:727
namespace ns_BGSProcedureDialogueActivateExecState_LoadGame {
class BGSProcedureDialogueExecState;

// src: PC_PDB_2019 (BSFixedString, 8 bytes: pData); constructor and destructor are out of line
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

// src: PC_PDB_2019 (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);
}

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
    template <class T, class H> bool LoadFormID(BSPointerHandle<T, H>& arHandle);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

// BGSLoadGameBuffer::LoadStringA (pdb name); not bound in the symbol map
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);

// src: PC_PDB_2019 (CustomActorPackageData)

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    // src: reasoned (slot 25, between SaveGame (24) and InitLoadGame (26) in BGSAIWorldLocationPrimitive; unnamed in the symbol map)
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: RTTI (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);
};

// type name of BGSProcedureDialogueExecState (the factory key it registers under); not bound in the symbol map
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureDialogueExecState;

// src: PC_PDB_2019 (BGSProcedureDialogueExecState)
class BGSProcedureDialogueExecState : public BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState>
{
};


// Fixed-capacity hash map of creators keyed by type name.
template <class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)akKey.pData, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key.pData == akKey.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template <class K, class C, int N, template <class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long uiRefCount;   // 08
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class R> class BSTSmartPointer;

// src: PC_PDB_2019 (BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>)
template <>
class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSPathingRequest* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther)
    {
        BSPathingRequest* pNew = aOther.pPtr;
        BSPathingRequest* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    BSPathingRequest* pPtr;
};

// src: PC_PDB_2019 (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    // src: reasoned (slot 13, the target of Trait<BSTSmartPointer<BSPathingRequest> >::Read)
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest);
};

// src: PC_PDB_2019 (PathingStreamLoadGame)
class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (BSPathingStream::Trait<T>)
namespace BSPathingStream
{
    template <class T> struct Trait;

    template <>
    struct Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >
    {
        // @f4-second-body 0x140024db0
        static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arValue)
        {
            return arStream.DoReadPathingRequest(arValue);
        }
    };
}

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint64_t uiValue;   // meaning unknown
};

// src: PC_PDB_2019 (BGSProcedureDialogueActivateExecState)
class BGSProcedureDialogueActivateExecState : public BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWaitLocation;                                          // 08
    const IAIWorldLocation* pTargetTriggerLocation;                                 // 10
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 18
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorToSpeakTo;          // 20
    float fEventWaitTimer;                                                          // 24
    BGSTopicSubtypeUnion TopicSelection;                                            // 28
    BGSProcedureDialogueExecState* pDialogueExecState;                              // 30
    bool bHeadTrackTarget;                                                          // 38
    bool bSceneRequested;                                                           // 39
    bool bScenePlaying;                                                             // 3a
};

// src: PC_PDB_2019 0x1406ca0c0
void BGSProcedureDialogueActivateExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> LocationFactory;
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactory;

    bool bhasWaitLocation = false;
    bool bhasTargetTriggerLocation = false;
    bool bhasDialogueExecState = false;

    apLoadGameBuffer->LoadDataEndian(&bhasWaitLocation, 1, 1);
    if (bhasWaitLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, string);
        IAIWorldLocation* pLocation = 0;
        const IBSTCreator<IAIWorldLocation>* pCreator;
        if (LocationFactory::QInstance().creators.GetAt(string, pCreator) && pCreator)
            pLocation = pCreator->Create();
        pLocation->LoadGame(apLoadGameBuffer);
        pWaitLocation = pLocation;
    }

    apLoadGameBuffer->LoadDataEndian(&bhasTargetTriggerLocation, 1, 1);
    if (bhasTargetTriggerLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, string);
        IAIWorldLocation* pLocation = 0;
        const IBSTCreator<IAIWorldLocation>* pCreator;
        if (LocationFactory::QInstance().creators.GetAt(string, pCreator) && pCreator)
            pLocation = pCreator->Create();
        pLocation->LoadGame(apLoadGameBuffer);
        pTargetTriggerLocation = pLocation;
    }

    apLoadGameBuffer->LoadFormID(hActorToSpeakTo);
    TopicSelection.LoadGame(apLoadGameBuffer);
    pDialogueExecState = 0;

    apLoadGameBuffer->LoadDataEndian(&bhasDialogueExecState, 1, 1);
    if (bhasDialogueExecState) {
        IProcedureTreeExecState* pExecState = 0;
        const IBSTCreator<IProcedureTreeExecState>* pCreator;
        if (ExecStateFactory::QInstance().creators.GetAt(BGSTypedItem_TypeName_BGSProcedureDialogueExecState, pCreator) && pCreator)
            pExecState = pCreator->Create();
        pDialogueExecState = static_cast<BGSProcedureDialogueExecState*>(pExecState);
        pDialogueExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }

    apLoadGameBuffer->LoadDataEndian(&bHeadTrackTarget, 1, 1);

    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
    BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >::Read(stream, sprequest);
    spPathRequest = sprequest;
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_LoadGame

// @f4 0x1406cadd0  shared/ai/BGSProcedureDialogueActivate.cpp:582
namespace ns_BGSProcedureDialogueActivateExecState_ProcessLow {
// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESFile;

// The base of every form; the virtual functions before +0x7b0 are not named here.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    virtual void Unk460();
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
    virtual void Unk508();
    virtual void Unk510();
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
    virtual void Unk598();
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    // Actor override at vtable +0x7b0.
    virtual void EndDialogue();

    bool IsDeleted() const { return (uint8_t)(iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (uint8_t)(iFormFlags >> 11) & 1; }

    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

class BSPathingAvoidNodeArray;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x1403f8a30
    BGSLocation* GetCurrentLocation() const;
};

// src: PC_PDB_2019 Actor (only the members used here)
class Actor : public TESObjectREFR {
public:
    uint8_t unk030[0x2d0];
    AIProcess* currentProcess;  // +0x300

    // Actor::IsPathingComplete.  src: PC_PDB_2019 0x140daf7c0
    bool IsPathingComplete();
    // src: PC_PDB_2019 0x140dae490
    bool SetPathfindingGoal(TESObjectREFR* apTarget, float afGoalRadius, BSPathingAvoidNodeArray* apAvoidNodes);
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 NiPointer<T>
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<T,Manager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x140023740 (Actor)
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A place an actor can be at.  src: PC_PDB_2019 IAIWorldLocation
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    // Whether the reference is at this location.
    virtual bool IsRefAt(const TESObjectREFR* apRef) const;
};

// src: PC_PDB_2019 BGSProcessParams
class BGSProcessParams {
public:
    Actor* pActor;
};

// src: PC_PDB_2019 BGSProcessContext
class BGSProcessContext {
public:
    // src: PC_PDB_2019 0x1407170e0
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// A story manager event for an actor talking to another.  src: PC_PDB_2019 BGSDialogueEvent
class BGSDialogueEvent {
public:
    // src: PC_PDB_2019 0x1407e72e0
    BGSDialogueEvent(BGSLocation* apLocation, TESObjectREFR* apActor1, TESObjectREFR* apActor2);

    uint32_t iLocation;
    uint32_t iActor1;
    uint32_t iActor2;
};

// BGSDialogueEvent's registered story event index (static member).
extern uint32_t BGSDialogueEvent_uiIndex;

// src: PC_PDB_2019 BGSStoryEventManager
class BGSStoryEventManager {
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(BGSDialogueEvent_uiIndex, &arEvent); }

protected:
    // src: PC_PDB_2019 0x1407ed840
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};


// The player.
extern Actor* pPlayer_2;


// src: PC_PDB_2019 BGSProcedureDialogueActivateExecState
class BGSProcedureDialogueActivateExecState : public BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    const IAIWorldLocation* pWaitLocation;
    const IAIWorldLocation* pTargetTriggerLocation;
    BSPathingRequest* spPathRequest;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorToSpeakTo;
    float fEventWaitTimer;
    BGSTopicSubtypeUnion TopicSelection;
    BGSProcedureDialogueExecState* pDialogueExecState;
    bool bHeadTrackTarget;
    bool bSceneRequested;
    bool bScenePlaying;

protected:
    void ProcessLow(BGSProcessContext& arContext);
};

// src: PC_PDB_2019 0x1406cadd0
void BGSProcedureDialogueActivateExecState::ProcessLow(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.rParams.pActor;
    NiPointer<Actor> sptargetActor;
    if (pActor->currentProcess) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorToSpeakTo, sptargetActor);
        if (sptargetActor) {
            if (!sptargetActor->IsDeleted() && !sptargetActor->IsDisabled()) {
                if (pWaitLocation && pWaitLocation->IsRefAt(pActor)) {
                    if (sptargetActor != pPlayer_2) {
                        BGSDialogueEvent actordialogueevent(pActor->GetCurrentLocation(), pActor, sptargetActor);
                        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(actordialogueevent);
                    }
                } else if (pActor->IsPathingComplete()) {
                    pActor->SetPathfindingGoal(sptargetActor, -1.0f, nullptr);
                }
            }
            sptargetActor->EndDialogue();
        }
    }
    arContext.SetNodeSucceeded();
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_ProcessLow

// @f4 0x1406cb840  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureDialogueActivate_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureDialogueActivate : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureDialogueActivate();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureDialogueActivate_IProcedure_Create()
{
    return new BGSProcedureDialogueActivate();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureDialogueActivate_IProcedure_Create
