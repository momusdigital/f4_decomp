// Functions of shared/ai/BGSProcedurePursue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/IProcedureTreeExecState.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "shared/IAIWorldLocation.h"
#include "types/TESPackage.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/BGSProcessParams.h"

// @f4 0x1406f22e0  shared/ai/BGSProcedurePursue.cpp:105
namespace ns_BGSProcedurePursue_InitExecState {

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;


struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package) : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget();
  virtual void NextTarget();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

extern float fFollowSlowdownZoneWidth_uValue_str;
extern float fFollowMatchSpeedZoneWidth_uValue_str;
class BGSProcedurePursueExecState {
public:
  void *vtable;
  ObjectHandle hTarget;
  char pad0c[0x18 - 0x0c];
  const IAIWorldLocation *pTargetLocation;
  const IAIWorldLocation *pLocation;
  char pad28[0x5c - 0x28];
  float fFloat5c;
  float fFloat60;
  char pad64[0x69 - 0x64];
  bool bFlag69;
  bool bFlag6a;
  bool bFlag6b;
};

struct BGSProcessParams {
  Actor *rProcessingActor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedurePursueExecState *state;
  BGSPackageDataList &Data() const { return *package->PackageData; }
  void SetNodeFailed();
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *AllocateLocation(BGSProcessContext &, unsigned, const IAIWorldLocation *&) const;
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.GetParam(index, context.Data());
    return pParam ? pParam->Boolean() : false;
  }
};

class BGSProcedurePursue : public BGSProcedureBase {
public:
  char pad[0x38 - 0x20];
  virtual void InitExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406f22e0
void BGSProcedurePursue::InitExecState(BGSProcessContext &arContext) const {
  BGSProcedurePursueExecState *pState = arContext.state;
  Actor &rProcessingActor = *arContext.package->rProcessingActor;
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(pState->hTarget, sptarget);
  if (!sptarget) {
    TargetData *pTarget = static_cast<TargetData *>(Parameters.GetParam(0, arContext.Data()));
    if (pTarget) {
      TargetContext targContext(rProcessingActor, arContext.package->package);
      ObjectHandle htarget = pTarget->GetTarget(targContext);
      RefrHandles::GetSmartPointer(htarget, sptarget);
      while (!sptarget && pTarget->HasNextTarget()) {
        pTarget->NextTarget();
        RefrHandles::GetSmartPointer(pTarget->GetTarget(targContext), sptarget);
      }
      if (sptarget) {
        pState->hTarget = htarget;
        AllocateLocation(arContext, 1, pState->pLocation);
        AllocateLocation(arContext, 2, pState->pTargetLocation);
        pState->bFlag6b = GetBool(arContext, 3);
        pState->fFloat5c = fFollowSlowdownZoneWidth_uValue_str;
        pState->fFloat60 = fFollowMatchSpeedZoneWidth_uValue_str;
        pState->bFlag69 = false;
        pState->bFlag6a = true;
      } else
        arContext.SetNodeFailed();
    } else
      arContext.SetNodeFailed();
  }
}
}   // namespace ns_BGSProcedurePursue_InitExecState

// @f4 0x1406f2500  shared/ai/BGSProcedurePursue.cpp:205
namespace ns_BGSProcedurePursue_Process {
class TESFile;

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

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    // Looks the object up by handle; a stale handle is cleared. The pointer comes back holding one reference.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BGSProcessContext; 0x18 bytes)
class BGSProcessContext
{
public:
    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureFollowExecState: its IProcedureTreeExecState base is at 0)
// src: reasoned name (hTarget: the handle of the reference that is followed)
class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    // src: PC_PDB_2019 0x1406db4f0
    void Process(BGSProcessContext& arContext, bool abForce);

    BSPointerHandle<TESObjectREFR> hTarget;     // 08
};

// src: PC_PDB_2019 (BGSProcedureBase; the virtual functions in front of slot 12)
// src: reasoned name (the slots without a bound name are numbered)
class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void Load(TESFile* apFile);                                     // 04
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual IProcedureTreeExecState* CreateExecState() const;               // 08
    virtual void InitExecState(BGSProcessContext& arContext) const;         // 09
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void Process(BGSProcessContext& arContext) const;              // 12
};

// src: PC_PDB_2019 (BGSProcedurePursue; its BGSProcedureTyped base is folded into BGSProcedureBase)
class BGSProcedurePursue : public BGSProcedureBase
{
public:
    // src: PC_PDB_2019 0x1406f2240
    virtual IProcedureTreeExecState* CreateExecState() const;
    // src: PC_PDB_2019 0x1406f22e0
    virtual void InitExecState(BGSProcessContext& arContext) const;
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406f2500
void BGSProcedurePursue::Process(BGSProcessContext& arContext) const
{
    BGSProcedureFollowExecState& rState = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);

    // Find the reference that is pursued.
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rState.hTarget, sptarget);

    // Q14: the follow step is written once per branch, each with a holder that is tested before the call; one call
    // behind 'if (!sptarget) { set up again; look up again; }' keeps a second null test before the release, and
    // a branch whose holder is not tested gives the same second test or moves the exec state to another register.
    if (sptarget) {
        // The target is known: follow it.
        BSScopedHandleRef<TESObjectREFR> sphold(sptarget);
        if (sphold)
            rState.Process(arContext, false);
    } else {
        // No target yet: set the exec state up again and follow the target it finds.
        InitExecState(arContext);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rState.hTarget, sptarget);
        BSScopedHandleRef<TESObjectREFR> sphold(sptarget);
        if (sphold)
            rState.Process(arContext, false);
    }
}
}   // namespace ns_BGSProcedurePursue_Process

// @f4 0x1406f2e70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedurePursue_IProcedure_Create {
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

class BGSProcedurePursue : public BGSProcedureBase
{
public:
    virtual ~BGSProcedurePursue();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedurePursue_IProcedure_Create()
{
    return new BGSProcedurePursue();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePursue_IProcedure_Create
