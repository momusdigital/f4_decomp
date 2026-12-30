// Functions of shared/ai/BGSProcedureActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingRequest.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/IAIWorldLocation.h"
#include "shared/BGSPackageDataList.h"
#include "BSPointerHandle.h"
#include "shared/BGSTypedItem.h"
#include "BSTEventSource.h"
#include "types/BGSKeyword.h"
#include "AIProcess.h"
#include "types/BGSDeferredPathHelper.h"
#include "types/AIWorldLocationContext.h"
#include "NiAVObject.h"
#include "ENUM_FORM_ID.h"
#include "types/IAITarget.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/TBO_InstanceData.h"

// @f4 0x1406c3e30  shared/ai/BGSProcedureActivate.cpp:1432
namespace ns_BGSProcedureActivateExecState_RecycleChildren {
// src: PC_PDB_2019 0x1406c3e30

extern "C" {
    __declspec(thread) extern uint32_t Macros_BSMeshCombinerComputeShader;
    __declspec(thread) extern uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer;
}

class MemoryManager {
    friend class BGSProcedureActivateExecState;
protected:
    static void UpdateInitState(char* mgr, uint32_t* state);
public:
    void Deallocate(void* ptr, bool aligned);
};

class IAIWorldLocation {
public:
    virtual void v00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual const uint64_t& QType(); // +0xb8
};


template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager {
public:
    void* Find(const uint64_t& key);
};


class BGSProcedureActivateExecState_Factory {
public:
    virtual void v00();
    virtual void Create();
    virtual void Destroy(IAIWorldLocation* loc);
};

extern void AttachReference_UnregisterSink(void* p);
extern void TESObjectREFR_Events_UnregisterForFurniture(void* p);
extern BGSProcedureActivateExecState_Factory* BSTFactoryManager_GetFactory_IAIWorldLocation(void* mgr, const uint64_t& key);

class BGSProcedureActivateExecState {
public:
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint8_t unk18[0x18];
    uint64_t pActivateItem; // +0x30
    uint64_t pActivateObject; // +0x38
    IAIWorldLocation* pLocation; // +0x40
    uint64_t spRequest_pPtr; // +0x48
    void* pCompletionInfo;    // +0x50
    uint8_t unk58[0x0c];
    uint8_t bFailedPathingToFurniture;  // +0x64

    virtual void RecycleChildren();
};

struct ScopedMemCtx {
    uint32_t prev;
    ScopedMemCtx(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~ScopedMemCtx() { etMemContextS = prev; }
};

void BGSProcedureActivateExecState::RecycleChildren()
{
    AttachReference_UnregisterSink(this ? &unk08 : 0);
    TESObjectREFR_Events_UnregisterForFurniture(this ? &unk10 : 0);
    {
        ScopedMemCtx memCtx(0x70);
        void* p = pCompletionInfo;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    IAIWorldLocation* loc = pLocation;
    pActivateItem = 0;
    pActivateObject = 0;
    pCompletionInfo = 0;
    if (loc) {
        const uint64_t& key = loc->QType();
        typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> FactoryMgrT;
        BGSProcedureActivateExecState_Factory* fac = BSTFactoryManager_GetFactory_IAIWorldLocation(&BSTSingletonImplicit<FactoryMgrT>::QInstance(), key);
        if (fac) {
            fac->Destroy(loc);
        }
    }
    pLocation = 0;
    bFailedPathingToFurniture = 0;
}
}   // namespace ns_BGSProcedureActivateExecState_RecycleChildren

// @f4 0x1406c62d0  shared/ai/BGSProcedureActivate.cpp:409
namespace ns_BGSProcedureActivateExecState_ProcessLow {
class TESBoundObject;
class BSPathingAvoidNodeArray;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};



// Q14: the invalid handle value has no name in the symbol map
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle;

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer);
};

class BSTEventSinkStub30 { public: virtual ~BSTEventSinkStub30(); };
class IAnimationGraphManagerHolderStub { public: virtual ~IAnimationGraphManagerHolderStub(); };
class IStub40 { public: virtual ~IStub40(); };
class IStub48 { public: virtual ~IStub48(); };
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkStub30, public IAnimationGraphManagerHolderStub, public IStub40, public IStub48, public IKeywordFormBase {
public:
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual bool unk600(bool abArg);

    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);
    unsigned int SetFirstFreeMarkerUsed(Actor& arActor, bool abUsed);
    bool IsFurniture() const;
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    char unk58[0xe0 - 0x58];
    TESBoundObject* pObjectReference;   // e0
};


class Actor : public TESObjectREFR {
public:
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648();
    virtual void unk650();
    virtual void unk658();
    virtual void unk660();
    virtual void unk668(TESObjectREFR* apFurniture, unsigned int auiMarker);

    bool SetPathfindingGoal(TESObjectREFR* apTarget, float afRadius, BSPathingAvoidNodeArray* apAvoid);
    void GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest>& arRequest);   // GetCurrentPathingSolution
    bool IsPathingComplete() const;   // IsPathingComplete
    int GetProcessLevel() const;   // GetProcessLevel

    char unkE8[0x300 - 0xe8];
    AIProcess* currentProcess;   // 300
};

class PlayerCharacter : public Actor {
public:
    bool IsSleepingorResting();
    void InterruptSleep();

    char unk308[0xdfc - 0x308];
    unsigned char cSleepFlags;   // dfc
};

// Q14: the player singleton has no name in the symbol map
extern PlayerCharacter* pPlayer_2;
// Q14: the default pathing radius
extern const float real_bf800000;

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abInstant);
void SwitchFromPowerArmorStart(Actor& arActor);

}

// PowerArmor::GetPipboyLightOverrideKeyword
BGSKeyword* PowerArmor_GetFurnitureKeyword();

// `anonymous namespace'::ShouldExitPowerArmor
bool ShouldExitPowerArmor(Actor& arActor, ObjectRefHandle aTarget);

class TESQuest;
struct BGSProcessParams {
    Actor* pActor;       // 00
    TESQuest* pPackage;      // 08
};

struct TargetContext {
    TargetContext(Actor* apActor, void* apPackage) : pActor(apActor), pPackage(apPackage) {}

    Actor* pActor;       // 00
    void* pPackage;      // 08
};


class BGSProcessContext {
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    virtual ObjectRefHandle GetTargetRef(const TargetContext& arContext) const;
    virtual TESBoundObject* GetTargetObject(const TargetContext& arContext) const;
    virtual int GetTargetType() const;
    virtual void IsValidTarget();
    virtual bool CanFindNewTarget() const;
    virtual void FindNewTarget();
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual bool IsActorAtLocation(Actor* apActor) const;
};

static __forceinline ObjectRefHandle GetTarget(const IAITarget* apTarget, const TargetContext& arContext)
{
    if (apTarget)
        return apTarget->GetTargetRef(arContext);
    return ObjectRefHandle();
}


class BGSProcedureActivateExecState {
public:
    void ProcessLow(BGSProcessContext& arContext);
protected:
    void SetLocationFromTarget(BGSProcessContext& arContext);
public:

    void* vtbl00;                                   // 00
    void* vtbl08;                                   // 08
    void* vtbl10;                                   // 10
    BGSDeferredPathHelper DeferredPathHelper;       // 18
    IAITarget* pActivateItem;                       // 30
    TESBoundObject* pActivateObject;                // 38
    const IAIWorldLocation* pLocation;              // 40
    BSTSmartPointer<BSPathingRequest> spRequest;    // 48
    void* pCompletionInfo;                          // 50
    int iNumToActivate;                             // 58
    float fActivateAnimTimer;                       // 5c
    bool bActivateAnim;                             // 60
    bool bLocationIsExactForFurniture;              // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;          // 62
    bool bWalkingEnterFailed;                       // 63
    bool bFailedPathingToFurniture;                 // 64
};

// src: PC_PDB_2019 0x1406c62d0
void BGSProcedureActivateExecState::ProcessLow(BGSProcessContext& arContext)
{
    bool bDone = false;
    bool bFindNewTarget = false;
    bool bFailed = false;
    Actor* pActor = arContext.rParams.pActor;
    AIProcess* pProcess = pActor->currentProcess;
    if (iNumToActivate > 0) {
        if (pProcess) {
            TargetContext targContext(pActor, arContext.rParams.pPackage);
            ObjectRefHandle htarget = pActivateItem ? ObjectRefHandle(pActivateItem->GetTargetRef(targContext)) : ObjectRefHandle();
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptarget);
            if (sptarget) {
                if (ShouldExitPowerArmor(*pActor, htarget)) {
                    PowerArmor::SwitchFromPowerArmorStart(*pActor);
                    iNumToActivate = 0;
                } else if (pLocation->IsActorAtLocation(pActor)) {
                    bool bInventory = sptarget->pObjectReference != pActivateObject;
                    int iCount = bInventory ? sptarget->GetInventoryObjectCount(pActivateObject) : 1;
                    int iNum = iNumToActivate;
                    if (iCount < iNum)
                        iNum = iCount;
                    bool bCanActivate = sptarget->unk600(false);
                    Actor* pTargetActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
                    if (pTargetActor) {
                        if (pActor == pTargetActor && pActivateItem->GetTargetType() == 0) {
                            int iLeft = iNumToActivate - iNum;
                            iNumToActivate = iLeft < 0 ? 0 : iLeft;
                            pProcess->SetTargetActivated(true);
                            if (iNumToActivate > 0)
                                bFindNewTarget = true;
                            else
                                bDone = true;
                        } else if (sptarget == pPlayer_2 && pPlayer_2->IsSleepingorResting() && !(pPlayer_2->cSleepFlags & 8)) {
                            pPlayer_2->InterruptSleep();
                        } else if (bInventory) {
                            if (bCanActivate) {
                                sptarget->ActivateRef(pActor, pActivateObject, iNum, false, false, false);
                                iNumToActivate -= iNum;
                            }
                        } else if (sptarget != pPlayer_2) {
                            bFindNewTarget = true;
                        }
                    } else {
                        if (sptarget->IsFurniture()) {
                            if (pActor->GetProcessLevel() <= 1) {
                                unsigned int uiMarker = sptarget->SetFirstFreeMarkerUsed(*pActor, true);
                                if (uiMarker != 0xffffffff)
                                    pActor->unk668(sptarget, uiMarker);
                            } else if (!PowerArmor::QActorInPowerArmor(*pActor) && !sptarget->IsDisabled()) {
                                BGSKeyword* pKeyword = PowerArmor_GetFurnitureKeyword();
                                if ((sptarget)->HasKeyword(pKeyword, 0))
                                    PowerArmor::SwitchToPowerArmor(*pActor, sptarget, false);
                            }
                        } else {
                            sptarget->ActivateRef(pActor, pActivateObject, iNum, false, false, false);
                        }
                        iNumToActivate -= iNum;
                        if (pActor->currentProcess)
                            pActor->currentProcess->SetTargetActivated(true);
                        if (iNumToActivate > 0)
                            bFindNewTarget = true;
                        else
                            bDone = true;
                    }
                } else if (pActor->IsPathingComplete()) {
                    if (!pActor->SetPathfindingGoal(sptarget, real_bf800000, 0))
                        bFindNewTarget = true;
                    pActor->GetCurrentPathingRequest(spRequest);
                }
            } else {
                bFailed = true;
            }
        } else {
            bFailed = true;
        }
        if (!bDone && bFindNewTarget) {
            if (pActivateItem && pActivateItem->CanFindNewTarget()) {
                TargetContext targContext2(pActor, arContext.rParams.pPackage);
                pActivateItem->FindNewTarget();
                pActivateObject = pActivateItem->GetTargetObject(targContext2);
                SetLocationFromTarget(arContext);
            } else {
                arContext.SetNodeFailed();
            }
        }
    } else {
        bDone = true;
    }
    if (bDone)
        arContext.SetNodeSucceeded();
    else if (bFailed)
        arContext.SetNodeFailed();
}
}   // namespace ns_BGSProcedureActivateExecState_ProcessLow

// @f4 0x1406c66b0  shared/ai/BGSProcedureActivate.cpp:1360
namespace ns_BGSProcedureActivateExecState_SetLocationFromTarget {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};



template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};


class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual void IsRefAt();
  virtual void GetOrientation();
  virtual void GetLocationCoord();
  virtual void GetParentCell();
  virtual void GetWorldSpace();
  virtual void GetOuterBoundRadius();
  virtual void GetRadius();
  virtual void IsMobile();
  virtual void GetPathingShouldOrientAtEnd();
  virtual void GetPreferSoftPathing();
  virtual void GetPathingOrientAtEndTolerance();
  virtual void GetWorldLocation();
  virtual void IsSpherical();
  virtual void GetAsRef();
  virtual void IsValid();
  virtual void IsAirborne();
  virtual void GetHeight();
  virtual void SetRadius();
  virtual const BSFixedString &GetFactoryName() const;
};

template <class T> struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual T *Create() const;
  virtual void Destroy(T *apObject) const;
};

class BSTSingletonImplicit;
template <class K, class V, int N, class S> class BSTFactoryManager {
public:
  const V *GetFactory(const K &arName);
};
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16,
                          BSTSingletonImplicit>
    LocationFactoryManager;
extern LocationFactoryManager &BSTSingletonImplicit_QInstance_IAIWorldLocation();

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius,
           float afHeight);
};

class TESQuest;
struct BGSProcessParams {
  void *p0;
  void *p1;
  BGSProcessParams(void *a0, void *a1) : p0(a0), p1(a1) {}
};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
};

class IAITarget {
public:
  virtual ~IAITarget();
  virtual void AllocateLocation();
  virtual void GetAsPackageLocation();
  virtual void IsRefAtLocation();
  virtual BSPointerHandle<TESObjectREFR>
  GetTargetRef(const BGSProcessParams &arContext) const;
  virtual void GetObjectA();
  virtual void GetAcquireType();
  virtual void IsValidTarget();
  virtual bool HasNextTarget() const;
  virtual void NextTarget();
};

class TESBoundObject;
extern float fAIActivateReach_uValue_str;
extern float fAIActivateHeight_uValue_str;

class BSPathingRequest;
class BGSProcedureActivateExecState : public IProcedureTreeExecState {
public:
  char pad8[0x28];
  IAITarget *pActivateItem;
  TESBoundObject *pActivateObject;
  const IAIWorldLocation *pLocation;
  BSPathingRequest* spRequest;
  void *pCompletionInfo;
  int iNumToActivate;
  float fActivateAnimTimer;
  bool bActivateAnim;
  bool bLocationIsExactForFurniture;
  bool bCheckedIfCanMaintainSpeedAtGoal;
  bool bWalkingEnterFailed;
  bool bFailedPathingToFurniture;

protected:
  void SetLocationFromTarget(BGSProcessContext &arContext);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

// src: PC_PDB_2019 0x1406c66b0
void BGSProcedureActivateExecState::SetLocationFromTarget(
    BGSProcessContext &arContext) {
  MemoryContext memContext(0x70);
  BGSProcessParams context(arContext.pData->p0, arContext.pData->p1);
  BSPointerHandle<TESObjectREFR> htarget =
      pActivateItem->GetTargetRef(context);
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(htarget, sptarget);
  while (!sptarget && pActivateItem->HasNextTarget()) {
    pActivateItem->NextTarget();
    htarget = pActivateItem->GetTargetRef(context);
    RefrHandles::GetSmartPointer(htarget, sptarget);
  }
  if (sptarget) {
    float fRadius = sptarget->GetRadius();
    float fLocRadius = fAIActivateReach_uValue_str + fRadius;
    float fLocHeight = fAIActivateHeight_uValue_str + fRadius;
    const IAIWorldLocation *pOld = pLocation;
    if (pOld) {
      const IBSTCreator<IAIWorldLocation> *pFactory =
          BSTSingletonImplicit_QInstance_IAIWorldLocation().GetFactory(
              pOld->GetFactoryName());
      if (pFactory)
        pFactory->Destroy(const_cast<IAIWorldLocation *>(pOld));
    }
    pLocation = BGSAIWorldLocationRefRadius::Allocate(sptarget, fLocRadius,
                                                      fLocHeight);
    bLocationIsExactForFurniture = false;
  }
}
}   // namespace ns_BGSProcedureActivateExecState_SetLocationFromTarget

// @f4 0x1406c6880  shared/ai/BGSProcedureActivate.cpp:1392
namespace ns_BGSProcedureActivateExecState_AdvanceToNextTargetOrSetProcedureComplete {
class TESBoundObject;
class TESQuest;
class Actor;

extern __declspec(thread) uint32_t etMemContextS;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle
{
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class AIProcess
{
public:
    void SetTarget(Actor* actor, ObjectRefHandle target);
    void ClearActionHeadTrackTarget(Actor* actor, bool clearImmediately);
};

class Actor
{
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    char actorData[0x300];
    AIProcess* pCurrentProcess;
};

class BGSProcessParams
{
public:
    Actor& rActor;
    TESQuest* pQuest;
    BGSPackageDataList& rPackageData;
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class AITargetContext
{
public:
    Actor& rActor;
    TESQuest* pQuest;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual void ReleaseLocation(const IAIWorldLocation*) const = 0;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData
{
public:
    virtual ObjectRefHandle GetRef(AITargetContext&) const = 0;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const = 0;
    virtual int GetTargetType() const = 0;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const = 0;
    virtual bool HasNext() const = 0;
    virtual void Next() = 0;
};

class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
protected:
    void AdvanceToNextTargetOrSetProcedureComplete(BGSProcessContext& context);
    void SetLocationFromTarget(BGSProcessContext& context);

private:
    char procedureState[0x30 - sizeof(IProcedureTreeExecState)];
    IAITarget* pTarget;
    TESBoundObject* pTargetObject;
    const IAIWorldLocation* pLocation;
    char activationState[0x10];
    int remainingCount;
    int activationCount;
    bool bActivationPending;
};

// src: PC_PDB_2019 0x1406c6880
void BGSProcedureActivateExecState::AdvanceToNextTargetOrSetProcedureComplete(BGSProcessContext& arContext)
{
    ScopedMemoryContext memoryContext(0x70);
    const bool needsMoreActivations = remainingCount > 0;
    Actor& actor = arContext.rParams.rActor;
    AIProcess* process = actor.GetCurrentProcess();
    if (needsMoreActivations && pTarget->HasNext()) {
        TESQuest* quest = arContext.rParams.pQuest;
        AITargetContext targContext = { actor, quest };
        pTarget->Next();
        pTargetObject = pTarget->GetObjectA(targContext);
        process->SetTarget(&actor, pTarget->GetRef(targContext));
        SetLocationFromTarget(arContext);
    } else {
        bActivationPending = false;
        process->ClearActionHeadTrackTarget(&actor, true);
        process->SetTarget(&actor, BSUntypedPointerHandle_21_5_hNull);
        if (needsMoreActivations)
            arContext.SetNodeFailed();
        else
            arContext.SetNodeSucceeded();
    }
}
}   // namespace ns_BGSProcedureActivateExecState_AdvanceToNextTargetOrSetProcedureComplete

// @f4 0x1406c69b0  shared/ai/BGSProcedureActivate.cpp:149
#pragma push_macro("V1")
#pragma push_macro("V16")
#pragma push_macro("V4")
namespace ns_BGSProcedureActivateExecState_ProcessEvent_AttachReference {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->DecRef();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};


class TESBoundObject {
public:
  virtual ~TESBoundObject() throw();
  char pad08[0x12];
  unsigned char formType;
};

#define V1(n) virtual void n() throw();
#define V4(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3)
#define V16(n) V4(n##0) V4(n##1) V4(n##2) V4(n##3)

class TESForm {
public:
  virtual ~TESForm() throw();
  V16(a0) V16(a1) V16(a2) V16(a3) V16(a4) V16(a5) V16(a6) V16(a7)
  V4(b0) V4(b1) V1(c0) V1(c1) V1(c2)
  virtual NiAVObject *GetCurrent3D() const throw();
  char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  TESBoundObject *baseObject;
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
  bool ActivateRef(TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount,
                   bool abDefaultProcessingOnly, bool abFromScript, bool abLooping) throw();
};


class Actor : public TESObjectREFR {
public:
  char padE8[0x300 - 0xe8];
  AIProcess *currentProcess;
  void QueueAttachDogObject(ENUM_FORM_ID aeType, NiAVObject *apObject, TESBoundObject *apBound) throw();
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern __declspec(thread) unsigned int etMemContextS;
struct ScopedMemoryContext {
  unsigned int saved;
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};

extern void operator_delete_BGSAIWorldLocation(void *apPtr) throw();

enum BSEventNotifyControl { BSEVENT_CONTINUE, BSEVENT_STOP };
template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw();
  virtual BSEventNotifyControl ProcessEvent(const Event &arEvent, BSTEventSource<Event> *apSource) = 0;
};

struct TESFurnitureEvent;
namespace AttachReference {
struct Event {
  TESObjectREFR *pRef;
};
}
extern void AttachReference_UnregisterSink(BSTEventSink<AttachReference::Event> *apSink) throw();


class BSPathingRequest;
class BGSProcedureActivateExecState
    : public BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>,
      public BSTEventSink<AttachReference::Event>,
      public BSTEventSink<TESFurnitureEvent> {
public:
  struct ActivationCompletionInfo {
    ObjectRefHandle hActor;
    ObjectRefHandle hTarget;
    static void operator delete(void *p) throw() { operator_delete_BGSAIWorldLocation(p); }
  };
  char DeferredPathHelper[0x18];
  IAITarget* pActivateItem;
  TESBoundObject *pActivateObject;
  const IAIWorldLocation* pLocation;
  BSPathingRequest* spRequest;
  ActivationCompletionInfo *pCompletionInfo;
  int iNumToActivate;
  float fActivateAnimTimer;
  bool bActivateAnim;
  bool bLocationIsExactForFurniture;
  bool bCheckedIfCanMaintainSpeedAtGoal;
  bool bWalkingEnterFailed;
  bool bFailedPathingToFurniture;

protected:
  virtual BSEventNotifyControl ProcessEvent(const AttachReference::Event &arEvent,
                                            BSTEventSource<AttachReference::Event> *);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// src: PC_PDB_2019 0x1406c69b0
BSEventNotifyControl BGSProcedureActivateExecState::ProcessEvent(const AttachReference::Event &arEvent,
                                                                 BSTEventSource<AttachReference::Event> *) {
  if (pCompletionInfo) {
    NiPointer<TESObjectREFR> spactor;
    RefHandleManager::GetSmartPointer(pCompletionInfo->hActor, spactor);
    if (spactor == arEvent.pRef) {
      NiPointer<TESObjectREFR> spref;
      RefHandleManager::GetSmartPointer(pCompletionInfo->hTarget, spref);
      if (spref) {
        Actor *pActor = static_cast<Actor *>(spactor.ptr);
        AIProcess *pProcess = pActor->currentProcess;
        NiAVObject *p3D = spref->GetCurrent3D();
        int iCount = spref->baseObject == pActivateObject ? 1 : spref->GetInventoryObjectCount(pActivateObject);
        int iNum = iCount < iNumToActivate ? iCount : iNumToActivate;
        if (p3D)
          pActor->QueueAttachDogObject((ENUM_FORM_ID)spref->baseObject->formType, p3D, spref->baseObject);
        spref->ActivateRef(pActor, 0, 1, false, false, false);
        iNumToActivate -= iNum;
        if (pProcess)
          pProcess->SetTargetActivated(true);
        ScopedMemoryContext scope(0x70);
        delete pCompletionInfo;
        pCompletionInfo = 0;
        AttachReference_UnregisterSink(this);
      }
    }
  }
  return BSEVENT_CONTINUE;
}
}   // namespace ns_BGSProcedureActivateExecState_ProcessEvent_AttachReference
#pragma pop_macro("V1")
#pragma pop_macro("V16")
#pragma pop_macro("V4")

// @f4 0x1406c6b90  shared/ai/BGSProcedureActivate.cpp:190
namespace ns_BGSProcedureActivateExecState_ProcessEvent_TESFurnitureEvent {

// src: reasoned name (the memory context of the current thread; 0x70 is the context used here)
extern __declspec(thread) int32_t etMemContextS;

// src: reasoned name (switches the thread's memory context for its scope and restores the previous one)
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~ScopedMemoryContext() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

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
    // src: PC_PDB_2019 0x14000ab60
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

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

// src: PC_PDB_2019 (TESFurnitureEvent; 0x18 bytes)
struct TESFurnitureEvent
{
    // src: PC_PDB_2019 (TESFurnitureEvent::FurnitureEventType)
    enum FurnitureEventType
    {
        ENTER = 0,
        EXIT = 1
    };

    NiPointer<TESObjectREFR> hActor;            // 00
    NiPointer<TESObjectREFR> hTargetFurniture;  // 08
    FurnitureEventType eType;                   // 10
};


// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvt, BSTEventSource<Event>* apSource) = 0;
};

namespace AttachReference
{
    struct Event;
}

// src: PC_PDB_2019 0x140435e80 (TESObjectREFR_Events::UnregisterForFurniture, a name not bound to its address yet)
void TESObjectREFR_Events_UnregisterForFurniture(BSTEventSink<TESFurnitureEvent>* apSink);

// src: PC_PDB_2019 (BGSDeferredPathHelper; 0x18 bytes, its members are not used here)
class BSPathingRequest;

// src: PC_PDB_2019 (BGSProcedureActivateExecState; 0x68 bytes, the members up to the activation count)
class TESBoundObject;
class BGSProcedureActivateExecState : public IProcedureTreeExecState,
    public BSTEventSink<AttachReference::Event>,
    public BSTEventSink<TESFurnitureEvent>
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        BSPointerHandle<TESObjectREFR> hActor;      // 00
        BSPointerHandle<TESObjectREFR> hFurniture;  // 04
    };

protected:
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent& arEvt, BSTEventSource<TESFurnitureEvent>*);

public:
    BGSDeferredPathHelper DeferredPathHelper;       // 18
    IAITarget* pActivateItem;                            // 30  IAITarget*
    TESBoundObject* pActivateObject;                          // 38  TESBoundObject*
    const IAIWorldLocation* pLocation;                          // 40  const IAIWorldLocation*
    BSPathingRequest* spRequest;                                // 48  BSTSmartPointer<BSPathingRequest>
    ActivationCompletionInfo* pCompletionInfo;      // 50
    int32_t iNumToActivate;                         // 58
};

// src: PC_PDB_2019 0x1406c6b90
// When the actor of the activation enters the furniture it was sent to, the activation is complete: count it, stop
// listening for furniture events and free the completion record.
BSEventNotifyControl BGSProcedureActivateExecState::ProcessEvent(const TESFurnitureEvent& arEvt,
    BSTEventSource<TESFurnitureEvent>*)
{
    if (pCompletionInfo) {
        // Look the actor up and compare it with the one that used the furniture.
        // Q14: each lookup goes through an inline helper whose result is copied into the owning holder; one holder
        // with a destructor handed straight to GetSmartPointer reloads both pointers from the stack after the calls.
        BSScopedHandleRef<TESObjectREFR> spactor(LookupRefByHandle(pCompletionInfo->hActor));
        if (spactor == arEvt.hActor && arEvt.eType == TESFurnitureEvent::ENTER) {
            // The same for the furniture.
            BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(pCompletionInfo->hFurniture));
            if (sptarget == arEvt.hTargetFurniture) {
                --iNumToActivate;
                ScopedMemoryContext context(0x70);
                // Q14: the record is read into a local before the sink is unregistered; deleting the member after
                // the call reads it only then and keeps one saved register fewer.
                ActivationCompletionInfo* pInfo = pCompletionInfo;
                TESObjectREFR_Events_UnregisterForFurniture(this);
                pCompletionInfo = 0;
                delete pInfo;
            }
        }
    }
    return BSEVENT_CONTINUE;
}
}   // namespace ns_BGSProcedureActivateExecState_ProcessEvent_TESFurnitureEvent

// @f4 0x1406c7250  shared/ai/BGSProcedureActivate.cpp:386
namespace ns_ShouldExitPowerArmor {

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
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    bool operator==(const BSPointerHandle& arHandle) const { return m_handle.m_handle == arHandle.m_handle.m_handle; }

    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; bit 11 of the form flags marks a disabled form)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    // src: reasoned name (bit 11 of the form flags)
    bool IsDisabledForm() const { return ((uint8_t)(formFlags >> 11) & 1) != 0; }

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (IKeywordFormBase)
// src: modding-community layout (HasKeyword in virtual slot 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    IKeywordFormBase keywordFormBase;       // 50  IKeywordFormBase
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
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
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);   // src: PC_PDB_2019 0x1409cc980
}

// src: PC_PDB_2019 0x1401e29d0 (PowerArmor::GetPipboyLightOverrideKeyword, a name not bound to its address yet)
BGSKeyword* PowerArmor_GetFurnitureKeyword();

namespace
{

// src: PC_PDB_2019 0x1406c7250
bool ShouldExitPowerArmor(Actor& arActor, BSPointerHandle<TESObjectREFR> ahTarget)
{
    // Only an actor in power armor has any to leave.
    if (PowerArmor::QActorInPowerArmor(arActor)) {
        // Find the target reference.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor handed straight to the lookup compiles to different code.
        NiPointer<TESObjectREFR> splookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTarget, splookup);
        BSScopedHandleRef<TESObjectREFR> sptarget(splookup);

        // A target that is gone, or the actor itself, ends the power armor use.
        if (!sptarget || arActor.GetHandle() == ahTarget)
            return true;
        // So does a disabled target that carries the Pip-Boy light override keyword.
        if (sptarget->keywordFormBase.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0) && sptarget->IsDisabledForm())
            return true;
        return false;
    }
    return false;
}

}
}   // namespace ns_ShouldExitPowerArmor

// @f4 0x1406c7cd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureActivate_IProcedure_Create {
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

class BGSProcedureActivate : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureActivate();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureActivate_IProcedure_Create()
{
    return new BGSProcedureActivate();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureActivate_IProcedure_Create
