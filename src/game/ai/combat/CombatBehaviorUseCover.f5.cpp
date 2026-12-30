// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "AITimer.h"
#include <math.h>
#include "Actor.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "AITimeStamp.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <DirectXMath.h>
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "shared/HandleManager.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/CombatMember.h"
#include "shared/BGSSaveGameBuffer.h"
#include "ActorState.h"
#include "BSSpinLock.h"
#include "types/CombatState.h"
#include "types/CombatInventory.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSNavmeshInfo.h"
#include "types/CombatAutoSwapSpinlocks.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/BSPathingCell.h"
#include "enums/COVER_TYPE.h"

// @f4 0x1411bb7a0  game/ai/combat/CombatBehaviorUseCover.cpp:654
namespace ns_CombatBehaviorContextCover_ShouldMoveInCover {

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
    // Q14: the copy constructor is written out; with the implicit one the handle is copied through other
    // registers and the function comes out 3 bytes shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
// src: reasoned layout (the state flags at 134; bits 14 to 17 hold a state number)
class Actor : public TESObjectREFR
{
public:
    // src: reasoned name (the state number kept in bits 14 to 17 of the state flags)
    uint32_t GetStateNumber() const { return (uiStateFlags >> 14) & 0xf; }

    uint64_t unk110;                    // 110
    uint64_t pPostUpdateDispelList;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint32_t unk130;                    // 130
    uint32_t uiStateFlags;              // 134
};

// src: PC_PDB_2019 (NiPointer<T>)
// Q14: this stand-in has no destructor; the looked-up reference is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t ResourceMap_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t ResourceMap_pTable;                     // 28
    uint64_t ThreadArray_pBuffer;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t CurrentThreadStack_pBuffer;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t pDefaultThread;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t ContextPtr_pThread;                    // 128
    uint64_t unk130;                    // 130
    uint64_t pCurrentNode;                    // 138
    uint64_t pPreviousNode;                    // 140
    uint64_t unk148;                    // 148
    uint32_t uiFlags;                   // 150  state flags
    uint32_t uiThreadID;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatSharedObject)
// src: reasoned layout (the reference count at 08)
class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();

    uint32_t uiRefCount;                // 08
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior)
// src: reasoned layout (the suppressor's and the requester's handles at 1c and 20)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    // src: reasoned name (true when a suppressor has taken the behavior over)
    bool HasSuppressor() const
    {
        return hSuppressor.m_handle.m_handle &&
            uiRefCount >= (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle ? 1u : 2u);
    }

    float ThreatLocation[3];                // 10
    BSPointerHandle<Actor> hSuppressor;     // 1c
    BSPointerHandle<Actor> hRequester;      // 20
};

// src: reasoned name (the time the AI timers compare against)
extern float real_ff7fffff;


// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    float fTime;                // 00
};

class CombatCoverLocation;

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    bool ShouldMoveInCover() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411bb7a0
bool CombatBehaviorContextCover::ShouldMoveInCover() const
{
    // Look up the attacker of the combat controller this behavior runs for.
    CombatHandlePtrProxy<Actor> attacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    // Q14: a separate holder takes over the looked-up pointer; built from the proxy's NiPointer as a whole, the
    // pointer lands in rax instead of rdx and the function is 2 bytes longer.
    BSScopedHandleRef<Actor> spattacker(attacker.spObject.m_pObject);
    // Stay put while a suppressor provides covering fire.
    if (spSuppressiveFireBehavior && spSuppressiveFireBehavior->HasSuppressor())
        return false;
    // Stay put when the attack from cover was stamped at the current time.
    if (real_ff7fffff == fAttackedFromCoverTimeStamp.fTime)
        return false;
    // Stay put while the attacker is in state 4.
    if (attacker.GetPointer()->GetStateNumber() == 4)
        return false;
    return true;
}
}   // namespace ns_CombatBehaviorContextCover_ShouldMoveInCover

// @f4 0x1411be240  game/ai/combat/CombatBehaviorUseCover.cpp:1294
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorCoverFlank_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// Both actor calls receive the target actor first.
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern float Actor_GetAimHeading(const Actor *);
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
inline bool HasElapsed(const AITimer &timer) { return AITimer_fTimer - timer.fStartTime >= timer.fTargetTime; }
extern CombatBlackboardKey<AITimer> CoverFlankRestrictionTimerKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const;
};

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(const T &aFlags) : Flags(aFlags) {}
};
void *AllocateDefaultAlignedBytes(unsigned __int64 aSize);
class CombatObject : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  // Q14: A failed allocation skips construction.
  static void *operator new(size_t aSize) throw() { return AllocateDefaultAlignedBytes(aSize); }
};
class CombatGroup {
public:
  char groupState[0x20];
  BSTArray<CombatMember *, BSTArrayHeapAllocator> MemberArray;
  char targets[0x40];
  CombatBlackboard *pCombatBlackboard;
};
class CombatController {
public:
  char eventSource[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char controllerState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  CombatState *GetCombatState() const { return pCombatState; }
};
// The call passes the same three coordinates written by GetTargetLastKnownLocation.
extern bool CombatController_CheckMovement_NiPoint3(const CombatController *self, const NiPoint3 &arLocation, float afRadius);
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }

class CombatAIFormulas {
public:
  static void CalcCoverRanges(Actor *apActor, const NiPoint3 &arTargetLocation, CombatRange &arCoverRange);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};

class CombatCoverSearchData {
public:
  char searchData[0x78];
  CombatCoverSearchData(CombatController *apCombatController, CombatFlagsT<int> aFlags,
                        const CombatRange &arCoverRange, const CombatRange &arMaximumCoverRange);
  ~CombatCoverSearchData();
};
class CombatCoverSearch : public CombatObject {
public:
  char searchState[0x168];
  CombatCoverSearch(const CombatCoverSearchData &arSearchData);
};
class CombatCoverSearchResult : public CombatObject {
public:
  char resultState[0x10];
  CombatCoverSearchResult(CombatCoverSearch *apCoverSearch);
};
// Both assignments use the concrete search types constructed immediately before each call.
extern NiPointer<CombatCoverSearch> &NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath_2(NiPointer<CombatCoverSearch> *self,
                                                   CombatCoverSearch *apObject);
extern NiPointer<CombatCoverSearchResult> &NiPointer_CombatCoverSearchResult_operator_assign(NiPointer<CombatCoverSearchResult> *self,
                                                         CombatCoverSearchResult *apObject);

namespace CombatMathUtilities {
struct ShapeHeader {
  unsigned short usID;
  unsigned char eType;
  bool bFlag;
};
struct PlaneShape {
  ShapeHeader header;
  NiPoint3 normal;
  float fDistance;
  NiPoint3 point;
};
class GenericShape {
public:
  char shapeData[0xa0];
  template <class T> GenericShape(const T &arShape) {
    memcpy_s(shapeData, sizeof(shapeData), &arShape, sizeof(T));
  }
};
} // namespace CombatMathUtilities
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

class CombatPathingRequest {
public:
  void AddSearchArea(const CombatMathUtilities::GenericShape &arShape, unsigned short ausSearchAreaID,
                     bool abAddUnique);
};
class CombatPath : public CombatObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual CombatPathingRequest *GetPathingRequest();
};
// The assignment takes the path returned by CreateGenericPath and its return value is unused.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *self, CombatPath *apObject);
extern void CombatPath_SetSearchRadius(CombatPath *self, float afDistance);
extern void CombatPath_SetSearchDistance(CombatPath *self, float afDistance);

class CombatPathingGoalPolicyFindFlankCover {
public:
  CombatPathingGoalPolicyFindFlankCover(CombatCoverSearch *apCoverSearch, float afTargetHeading)
      : pRequest(0), spCoverSearch(apCoverSearch) {
    if (spCoverSearch)
      spCoverSearch->IncRefCount();
    fTargetHeading = afTargetHeading;
  }
  ~CombatPathingGoalPolicyFindFlankCover() {
    if (spCoverSearch) {
      long remaining = _InterlockedDecrement(reinterpret_cast<long *>(&spCoverSearch->m_uiRefCount));
      if (remaining == 0)
        spCoverSearch->DeleteThis();
    }
  }
  CombatPathingRequest *pRequest;
  // The last release reads the member again after decrementing its count.
  CombatCoverSearch *spCoverSearch;
  float fTargetHeading;
};
class CombatPathUtilities {
public:
  template <class Goal>
  static CombatPath *CreateGenericPath(Actor *apActor, const Goal &arGoalPolicy,
                                       CombatFlagsT<__int64> aParameters);
};

struct FindThreatenedMemberCountFunctor {
  FindThreatenedMemberCountFunctor(NiPointer<Actor> &arTarget, unsigned int &aruiCount)
      : rTarget(arTarget), ruiCount(aruiCount) {
    ruiCount = 0;
  }
  NiPointer<Actor> &rTarget;
  unsigned int &ruiCount;
};
extern void CombatGroup_ForEachActiveMemberT_lambda_8843e561(CombatGroup *self, FindThreatenedMemberCountFunctor &arFunctor, Actor *apExclude);

extern const float fCombatCoverFlankTargetAimCone_uValue_str, fCombatCoverFlankTargetAimConeOffset_uValue_str, fCombatCoverFlankTargetAimDelta_uValue_str, fCombatCoverFlankSearchRadius_uValue_str, fCombatCoverFlankSearchDistance_uValue_str;
extern const unsigned int iCombatCoverFlankMemberCount_uValue_str;
extern float DEG_1_CombatBehaviorUseCover, DEG_90_CombatBehaviorUseCover, NiPoint3_ZERO_z, TWOPI_CombatBehaviorUseCover;

class CombatBehaviorFindCover {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  char coverState[0x20];

protected:
  void QueuePath();
};
class CombatBehaviorCoverFlank : public CombatBehaviorFindCover {
public:
  void Enter();
};

// src: PC_PDB_2019 0x1411be240
void CombatBehaviorCoverFlank::Enter() {
  CombatController *pController = CurrentController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  pController = CurrentController();
  ActorRef sptarget(ActorSource(pController->spCachedTarget, ActorHandle(pController->hTarget)));
  NiPoint3 targetLocation;
  const NiPoint3A &attackerLocation = spattacker.actor->data.Location;
  if (Actor_IsPointInAimCone(sptarget.actor, attackerLocation, DEG_1_CombatBehaviorUseCover * fCombatCoverFlankTargetAimCone_uValue_str) &&
      CurrentController()->GetCombatState()->GetTargetLastKnownLocation(targetLocation)) {
    CombatGroup *pGroup = CurrentController()->pCombatGroup;
    if (pGroup->MemberArray.size > 1) {
      if (HasElapsed(pGroup->pCombatBlackboard->GetValue(CoverFlankRestrictionTimerKey))) {
        CombatRange coverRange, maximumCoverRange;
        CombatAIFormulas::CalcCoverRanges(spattacker.actor, targetLocation, coverRange);
        float fCoverMaxRange = coverRange.fMaxRange;
        float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.actor, targetLocation));
        float fMaxRange = CurrentController()->pCombatInventory->fMaxRange;
        fMaxRange = fMaxRange < fDistance ? fMaxRange : fDistance;
        fMaxRange = fMaxRange > fCoverMaxRange ? fMaxRange : fCoverMaxRange;
        maximumCoverRange.fMinRange = coverRange.fMinRange;
        maximumCoverRange.fMaxRange = fMaxRange;
        if (CombatController_CheckMovement_NiPoint3(CurrentController(), targetLocation, fMaxRange)) {
          unsigned int uithreatenedMemberCount;
          FindThreatenedMemberCountFunctor findThreatenedMemberCountFunctor(sptarget.held,
                                                                            uithreatenedMemberCount);
          CombatGroup_ForEachActiveMemberT_lambda_8843e561(pGroup, findThreatenedMemberCountFunctor, spattacker.actor);
          if (uithreatenedMemberCount + 1 >= iCombatCoverFlankMemberCount_uValue_str) {
            NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath_2(&spCoverSearch, new CombatCoverSearch(CombatCoverSearchData(
                                              CurrentController(), 0x201, coverRange, maximumCoverRange)));
            NiPointer_CombatCoverSearchResult_operator_assign(&spCoverSearchResult, new CombatCoverSearchResult(spCoverSearch));
            CombatPathingGoalPolicyFindFlankCover coverGoal(spCoverSearch, Actor_GetAimHeading(sptarget.actor));
            NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities::CreateGenericPath(spattacker.actor, coverGoal, 5));
            CombatPath_SetSearchRadius(spPath, fCombatCoverFlankSearchRadius_uValue_str);
            CombatPath_SetSearchDistance(spPath, fCombatCoverFlankSearchDistance_uValue_str);
            float fTargetHeading = Actor_GetAimHeading(sptarget.actor);
            // The vector subtraction reads and writes aligned points.
            __declspec(align(16)) NiPoint3A targetPoint(targetLocation);
            __declspec(align(16)) NiPoint3A targetVec = attackerLocation - targetPoint;
            float fDiff = targetVec.GetZAngleFromVector() - fTargetHeading;
            float fSign = 0.0f;
            if (fDiff != 0.0f) {
              fSign = 1.0f;
              if (fDiff < 0.0f) {
                if (fDiff > -3.14159274f) {
                  fDiff = -fDiff;
                  fSign = -1.0f;
                } else
                  fDiff += TWOPI_CombatBehaviorUseCover;
              } else if (fDiff > 3.14159274f) {
                fDiff = TWOPI_CombatBehaviorUseCover - fDiff;
                fSign = -1.0f;
              }
            }
            fDiff = fabsf(fDiff);
            if (fDiff > fCombatCoverFlankTargetAimDelta_uValue_str * DEG_1_CombatBehaviorUseCover) {
              CombatMathUtilities::PlaneShape plane;
              plane.normal.z = NiPoint3_ZERO_z;
              float fAngle = (fDiff - DEG_90_CombatBehaviorUseCover - fCombatCoverFlankTargetAimConeOffset_uValue_str * DEG_1_CombatBehaviorUseCover) * fSign + fTargetHeading;
              plane.header.usID = 0;
              plane.header.bFlag = false;
              plane.header.eType = CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;
              plane.normal.x = sinf(fAngle);
              plane.normal.y = cosf(fAngle);
              plane.fDistance = targetLocation.Dot(plane.normal);
              plane.point = targetLocation;
              CombatMathUtilities::GenericShape searchArea(plane);
              spPath->GetPathingRequest()->AddSearchArea(searchArea, 0, false);
            }
            QueuePath();
          }
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorCoverFlank_Enter
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1411be920  game/ai/combat/CombatBehaviorUseCover.cpp:1360
namespace ns_CombatBehaviorCoverRush_Enter {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRefCount();
  }
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr) {
      if (!_InterlockedDecrement(&ptr->refCount))
        ptr->DeleteThis();
    }
  }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer;
template <> class NiPointer<Actor> {
  typedef Actor T;

public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!out.ptr || !(entry.state & 0x4000000) ||
          (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatAimController : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void aimSlot5();
  virtual void aimSlot6();
  virtual void aimSlot7();
  virtual void aimSlot8();
  virtual void aimSlot9();
  virtual void aimSlot10();
  virtual void aimSlot11();
  virtual void aimSlot12();
  virtual void Update();
  virtual void ClearCombatController();
  virtual CombatAimController *Clone() const;
  char targetAndPriority[0x24];
  unsigned Flags;
};
class CombatInventory {
public:
  char itemsAndEquipment[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange, fActorExtents;
  char offensiveRanges[0x1c];
  float fDetectionRange;
};
class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char steering[0x10];
  unsigned hAttacker, hTarget;
  char controllerState[0x40];
  CombatAimController *pActiveAimController;
  char actorState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
extern bool CombatController_CheckMovement_NiPoint3(const CombatController *, const NiPoint3 &,
                          float) throw();
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool) throw();
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *) throw();

extern void CombatAIFormulas_CalcOptimalRanges(Actor *, const NiPoint3 &, CombatRange &) throw();
class CombatPathingRequest;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void GetPathRequest();
  virtual CombatPathingRequest *GetPathingRequest();
};

extern NiPoint3 NiPoint3_ZERO;
extern float AITimer_fTimer;
extern SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult;
extern SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance;
extern SettingT<GameSettingCollection> fCombatCoverRushSearchDistance;
extern SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime;
extern void *BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode[];
extern bool CombatState_GetTargetLastSuspectedLocation(CombatState const *, NiPoint3 &) throw();
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor const *, NiPoint3 const &) throw();
extern void CombatAimController_ClearAim(CombatAimController *) throw();
extern TESForm *TESObjectREFR_GetSpace(Actor const *) throw();
extern void CombatPath_SetSearchDistance(CombatPath *, float) throw();
extern void *NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *, CombatPath *) throw();

class CombatPathingRequest {
public:
  char searchParameters[0xba];
  unsigned short Flags;
};
struct NodeMap {
  char allocatorState[12];
  unsigned capacity, freeEntries, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  NodeMap()
      : capacity(0), freeEntries(0), freeIndex(0), sentinel(BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode),
        entries(0) {}
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicyFindAttackLocation {
public:
  CombatNavmeshSearch* pRequest;
  char searchState[0x20];
  NiPointer<CombatAimController> spAimController;
  CombatRange OptimalRange, MaximumRange;
  Actor *spAttacker, *spTarget;
  NiPoint3 LOSLocationOffset, GoalLocation;
  NodeMap nodes;
  CombatPathingGoalPolicyFindAttackLocation(CombatAimController *aim,
                                            const CombatRange &optimal,
                                            const CombatRange &maximum)
      : pRequest(0), spAimController(aim), OptimalRange(optimal),
        MaximumRange(maximum), spAttacker(0), spTarget(0),
        LOSLocationOffset(NiPoint3_ZERO), GoalLocation(NiPoint3_ZERO) {}
  __declspec(noalias) CombatPathingGoalPolicyFindAttackLocation(
      const CombatPathingGoalPolicyFindAttackLocation &) throw();
  __declspec(noalias) ~CombatPathingGoalPolicyFindAttackLocation() throw();
};
struct PathTarget {
  virtual ~PathTarget();
  long references;
};
struct PathReference {
  PathTarget *ptr;
  PathReference() : ptr(0) {}
  ~PathReference() {
    PathTarget *p = ptr;
    if (p && !_InterlockedDecrement(&p->references))
      delete p;
  }
};
struct CombatPathingSearchPolicy {
  CombatNavmeshSearch* pState;
  CombatPathingSearchPolicy() : pState(0) {}
};
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingSearchPolicyStandard()
      : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
  CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template <class Goal, class Search> class CombatPathRequestGeneric {
  PathReference spRequest;
  Goal GoalData;
  Search SearchData;

public:
  CombatPathRequestGeneric(const Goal &g, const Search &s)
      : GoalData(g), SearchData(s) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
                                 CombatPathingSearchPolicyStandard>
    PathRequest;
struct BGSWorldLocation {
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation(const NiPoint3 &p, TESForm *space)
      : Point(p), pSpace(space) {}
};
struct CombatPathDestinationLocation {
  BGSWorldLocation location;
  float radius;
  CombatPathDestinationLocation(const NiPoint3 &p, TESForm *s, float r)
      : location(p, s), radius(r) {}
};
template <class T> struct CombatFlagsT {
  T bits;
};
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation(Actor *, const PathRequest &,
                                 const CombatPathDestinationLocation &,
                                 CombatFlagsT<__int64>) throw();
class CombatSuppressiveFireBehavior;
class CombatBehaviorCoverRush {
public:
  NiPointer<CombatPath> spPath;
  CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
  struct {
    float fStartTime, fTargetTime;
  } CheckPathTimer;
  void Enter();
};

// src: PC_PDB_2019 0x1411be920
void CombatBehaviorCoverRush::Enter() {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));

  NiPoint3 targetLocation(NiPoint3_ZERO);
  controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  if (controller->pActiveAimController &&
      CombatState_GetTargetLastSuspectedLocation(controller->pCombatState, targetLocation)) {
    CombatRange optimalRange;
    CombatAIFormulas_CalcOptimalRanges(attacker, targetLocation, optimalRange);
    const CombatRange *pOptimalRange = &optimalRange;
    float limit =
        pOptimalRange->fMaxRange * fCombatCoverRushOptimalRangeMult.uValue.f;
    if (limit >= controller->pCombatInventory->fDetectionRange)
      limit = controller->pCombatInventory->fDetectionRange;
    float square = CombatUtilities_CalculateDistanceSquared_NiPoint3(attacker, targetLocation);
    if (square > limit * limit) {
      const float detection = controller->pCombatInventory->fDetectionRange;
      float high = controller->pCombatInventory->fMaxRange;
      if (high >= detection)
        high = detection;
      float distance = sqrtf(square);
      float approach = distance - fCombatCoverRushMinAdvanceDistance.uValue.f;
      if (approach <= high)
        high = approach < pOptimalRange->fMaxRange
                   ? pOptimalRange->fMaxRange
                   : approach;
      CombatRange maximumRange;
        if ((reinterpret_cast<unsigned __int64>(attacker) & 8) != 0) {
          if ((reinterpret_cast<unsigned __int64>(attacker) & 4) != 0) {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          } else {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          }
        } else {
          if ((reinterpret_cast<unsigned __int64>(attacker) & 4) != 0) {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          } else {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          }
        }
      if (CombatController_CheckMovement_NiPoint3(controller, targetLocation, high)) {
        NiPointer<CombatAimController> aim(
            controller->pActiveAimController->Clone());
        aim.ptr->Flags |= 2;
        CombatAimController_ClearAim(aim.ptr);
        CombatPathingGoalPolicyFindAttackLocation findAttackLocationGoal(
            aim.ptr, optimalRange, maximumRange);
        CombatPathDestinationLocation findAttackLocationDestination(
            targetLocation, TESObjectREFR_GetSpace(sptarget.actor),
            controller->pCombatInventory->fActorExtents);
        CombatFlagsT<__int64> parameters = {5};
        CombatPath *path =
            CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation(spattacker.actor,
                          PathRequest(findAttackLocationGoal,
                                      CombatPathingSearchPolicyStandard()),
                          findAttackLocationDestination, parameters);
        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, path);
        spPath.ptr->GetPathingRequest()->Flags |= 0x10;
        CombatPath_SetSearchDistance(spPath.ptr, distance - limit +
                                      fCombatCoverRushSearchDistance.uValue.f);
        spPath.ptr->Queue();
        float interval = fCombatCoverRushInitialUpdateTime.uValue.f;
        CheckPathTimer.fStartTime = AITimer_fTimer;
        CheckPathTimer.fTargetTime = interval;
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend(thread);
  }
}
}   // namespace ns_CombatBehaviorCoverRush_Enter

// @f4 0x1411bee00  game/ai/combat/CombatBehaviorUseCover.cpp:1405
namespace ns_CombatBehaviorCoverRush_Update {
// src: PC_PDB_2019 0x1411bee00
// CombatBehaviorCoverRush::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the rush out of cover: run the path, and react to the state it reports.  A failed
// path fails the behaviour thread; a path that found no cover stamps the cover search delay on the
// blackboard and aborts the thread.  While the path is still searching, the rush destination is
// offered to the cover context for suppressive fire, and the path is restarted whenever there is
// no destination to suppress or no behaviour to wait for.  Once the suppressive fire behaviour is
// ready the path is restarted as well, and on the check timer the rush is stopped when the
// attacker has come inside its optimal range of the target's last suspected location.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int m_uiRefCount;
};


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float AITimer_fTimer;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
    }

    bool CheckExpired() const
    {
        return AITimer_fTimer - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};


class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};


class IMovementState
{
public:
    virtual ~IMovementState();
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class BSPathingCell;

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();                 // 0x142488da0
    ~BSPathingLocation();                // 0x1424891c0

    NiPoint3 Location;                   // +0x00
    unsigned int unk00c;                 // +0x0c
    const BSNavmeshInfo* pNavMesh;       // +0x10
    const void* pNavMeshes;              // +0x18
    BSPathingCell* pCell;                // +0x20
    unsigned short usTriangle;           // +0x28
    unsigned char uiFlags;               // +0x2a
    unsigned char uiClientData;          // +0x2b
    unsigned int unk02c;                 // +0x2c

private:
    BSPathingLocation(const BSPathingLocation&);
    BSPathingLocation& operator=(const BSPathingLocation&);
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                                   // 0x1411d91a0
    virtual void Unk_008();
    virtual bool GetRushDestination(BSPathingLocation& arDestination) const;

    void Stop();                                                            // 0x1411d9300

    __forceinline bool QDestinationUnreachable() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                              // +0x10
    unsigned int eState;                             // +0x14
    unsigned int eLastState;                         // +0x18
    unsigned int eSpeed;                             // +0x1c
    AITimer RetryTimer;                              // +0x20
    AITimer WaitTimer;                               // +0x28
    NiPointer<CombatPathController> spPathController; // +0x30
    CombatFlagsT<int> Flags;                         // +0x38
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;                         // 0x1409b4fc0

    NiPoint3 ThreatLocation;                         // +0x10
    ActorHandle hSuppressor;                         // +0x1c
    ActorHandle hRequester;                          // +0x20
    AITimer WaitTimer;                               // +0x24
    unsigned int eType;                              // +0x2c
    CombatFlagsT<int> Flags;                         // +0x30
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;   // 0x14108d640
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
class CombatBlackboardMemberBase;

template <class T>
class CombatBlackboardKey
{
public:
    const CombatBlackboardMemberBase* pMember;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) void Set(const CombatBlackboardKey<T>& arKey,
                                const T& arValue);                     // 0x1409bb070
};

// The blackboard key the cover search delay is stamped under; the shared symbol map has no name
// for it, so it keeps its placeholder name.
extern const CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey;

class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0
    void Abort();                       // 0x1410c7e40

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of one step: the smart pointer that keeps a resolved actor alive,
// and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // The attacker for the length of one expression: the controller's cached pointer when it has
    // one, otherwise resolved from its handle, which the resolve's own reference is released at
    // once because the controller keeps the actor alive for the step either way.
    __forceinline static Actor* GetAttacker()
    {
        CombatActorPtr kAttacker;
        Actor* pHeldAttacker;
        Actor* pAttacker;
        const ActorHandle hController = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hController;
        kAttacker.spActor.m_pObject = 0;
        pHeldAttacker = 0;
        pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, kAttacker.spActor);
            pHeldAttacker = kAttacker.spActor.m_pObject;
            pAttacker = pHeldAttacker;
            kAttacker.pActor = pAttacker;
        }
        else
        {
            kAttacker.pActor = pAttacker;
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();

        return kAttacker.pActor;
    }
};

// bsmath/nimath.h
template <class T>
__forceinline T Square(T aValue)
{
    return aValue * aValue;
}

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x141241830
    static float CalcOptimalMaxRange(Actor& arActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 CombatBehaviorContextFindAttackLocation
// (game/ai/combat/combatbehaviorfindattacklocation.h)
class CombatBehaviorContextFindAttackLocation
{
public:
    static bool CheckTargetVisible();                 // 0x1411079c0
};

class CombatCoverLocation;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bc0d0
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// How long the rush waits between path checks, and how long it waits before searching for cover
// again once the path found none.
extern SettingT<GameSettingCollection> fCombatCoverRushUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime;

// src: PC_PDB_2019 CombatBehaviorCoverRush  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorCoverRush : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

protected:
    void StartPath();                                                   // 0x1411bf280

public:
    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer CheckPathTimer;                                             // +0x10
};

// src: PC_PDB_2019 0x1411bee00
void CombatBehaviorCoverRush::Update()
{
    spPath->Update();

    const CombatPath* const pPath = spPath.m_pObject;
    const unsigned int eState = pPath->eState;

    if (eState == 6)
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (eState == 5)
    {
        {
            AITimer kCoverSearchDelay;
            kCoverSearchDelay.Reset(fCombatCoverRushCoverSearchDelayTime.uValue.f);
            CombatBehaviorAccessors::GetCombatController()->pCombatBlackboard->Set(
                CoverSearchFailedTimerKey, kCoverSearchDelay);
        }
        CombatBehaviorThread::GetCurrentThread()->Abort();
    }
    else if (pPath->eLastState == 7 && eState != 1 && eState != 3 && eState != 7 && eState != 9)
    {
        BSPathingLocation rushDestination;
        const CombatPath* const pRushPath = spPath.m_pObject;

        if (pRushPath->QDestinationUnreachable() ||
            !pRushPath->GetRushDestination(rushDestination) ||
            !GetContext()->RequestSuppressiveFire(rushDestination.Location,
                                                 spSuppressiveFireBehavior) ||
            (spSuppressiveFireBehavior->Flags.Flags & 1) != 0)
        {
            StartPath();
        }
    }
    else if (eState == 8)
    {
        if (!spSuppressiveFireBehavior.m_pObject || spSuppressiveFireBehavior->CheckReady())
            StartPath();
    }
    else if (CheckPathTimer.CheckExpired())
    {
        NiPoint3 targetLocation;
        if (CombatBehaviorAccessors::GetCombatState()->GetTargetLastSuspectedLocation(
                targetLocation))
        {
            Actor* const pRangeAttacker = CombatBehaviorAccessors::GetAttacker();

            const float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(
                CombatBehaviorAccessors::GetAttacker(), targetLocation);

            if (fDistanceSquared <
                    Square(CombatAIFormulas::CalcOptimalMaxRange(*pRangeAttacker,
                                                                 targetLocation)) &&
                CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
            {
                spPath->Stop();
            }
        }

        CheckPathTimer.Reset(fCombatCoverRushUpdateTime.uValue.f);
    }
}
}   // namespace ns_CombatBehaviorCoverRush_Update

// @f4 0x1411bf540  game/ai/combat/CombatBehaviorUseCover.cpp:1507
namespace ns_CombatBehaviorCoverPairedRush_Update {
// src: PC_PDB_2019 0x1411bf540
// CombatBehaviorCoverPairedRush::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the paired rush out of cover: run the path, and react to the state it reports.  A
// failed path, or a target that changed, fails the behaviour thread; a path that found no cover
// stamps the cover search delay on both partners' blackboards under the partner lock and aborts
// the thread.  The path is restarted whenever the previous state was the searching one and the
// current one is none of the running states, and on the check timer the rush is stopped once the
// attacker has come inside its optimal range of the target's last suspected location.


// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int m_uiRefCount;
};


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};


// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float AITimer_fTimer;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
    }

    bool CheckExpired() const
    {
        return AITimer_fTimer - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};


class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};


class IMovementState
{
public:
    virtual ~IMovementState();
};


class CombatController;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pPendingUnregistersA_pBuffer;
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
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    CombatController* pCombatController;    // +0x328
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer, the overload that takes
// the handle by non-const reference, under the placeholder name the pack resolves by address.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// src: PC_PDB_2019 CombatHandlePtr<Actor>  (game/ai/combat/combatdefs.h)
// An object held for the length of one step: the smart pointer that keeps the resolved object
// alive, and the pointer to use.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() { }

    __forceinline void Set(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject = arHandle;
        spObject.m_pObject = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hObject, spObject);
        pObject = spObject.m_pObject;
    }

    __forceinline void Reset()
    {
        pObject = 0;
        spObject = 0;
    }

    NiPointer<T> spObject;      // +0x00
    T* pObject;                 // +0x08

private:
    CombatHandlePtr(const CombatHandlePtr&);
    CombatHandlePtr& operator=(const CombatHandlePtr&);
};



// src: PC_PDB_2019 AcquirePartnerLock  (game/ai/combat/combatsharedpath.inl)
// Both partners' combat locks, taken in a fixed order; the destructor releases whatever it holds.
class AcquirePartnerLock : public CombatAutoSwapSpinlocks
{
public:
    __forceinline AcquirePartnerLock(
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arActor,
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arPartner)
    {
        pSpinLock1 = 0;
        pSpinLock2 = 0;
        spActor.Set(arActor);
        spPartner.Set(arPartner);
    }

    __declspec(noalias) ~AcquirePartnerLock();                  // 0x1408631e0
    __declspec(noalias) bool Lock();                            // 0x140878bf0

    // Both actors resolved and still in combat, or nothing held at all.
    __forceinline bool Setup(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arActor,
                             const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arPartner)
    {
        spActor.Set(arActor);
        spPartner.Set(arPartner);

        if (!spActor.pObject || !spPartner.pObject ||
            !spActor.pObject->pCombatController || !spPartner.pObject->pCombatController)
        {
            spPartner.Reset();
            spActor.Reset();
            return false;
        }

        return true;
    }

    CombatHandlePtr<Actor> spActor;         // +0x10
    CombatHandlePtr<Actor> spPartner;       // +0x20

private:
    AcquirePartnerLock(const AcquirePartnerLock&);
    AcquirePartnerLock& operator=(const AcquirePartnerLock&);
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};


class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                                   // 0x1411d91a0
    virtual void Unk_008();
    virtual bool GetRushDestination(BSPathingLocation& arDestination) const;

    void Stop();                                                            // 0x1411d9300

    __forceinline bool QDestinationUnreachable() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                              // +0x10
    unsigned int eState;                             // +0x14
    unsigned int eLastState;                         // +0x18
    unsigned int eSpeed;                             // +0x1c
    AITimer RetryTimer;                              // +0x20
    AITimer WaitTimer;                               // +0x28
    NiPointer<CombatPathController> spPathController; // +0x30
    CombatFlagsT<int> Flags;                         // +0x38
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;                         // 0x1409b4fc0

    NiPoint3 ThreatLocation;                         // +0x10
    ActorHandle hSuppressor;                         // +0x1c
    ActorHandle hRequester;                          // +0x20
    AITimer WaitTimer;                               // +0x24
    unsigned int eType;                              // +0x2c
    CombatFlagsT<int> Flags;                         // +0x30
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;   // 0x14108d640
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
class CombatBlackboardMemberBase;

template <class T>
class CombatBlackboardKey
{
public:
    const CombatBlackboardMemberBase* pMember;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) void Set(const CombatBlackboardKey<T>& arKey,
                                const T& arValue);                     // 0x1409bb070
};

// The blackboard key the cover search delay is stamped under; the shared symbol map has no name
// for it, so it keeps its placeholder name.
extern const CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey;

class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0
    void Abort();                       // 0x1410c7e40

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of one step: the smart pointer that keeps a resolved actor alive,
// and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    static void CopyHandle(ActorHandle* apOut, const ActorHandle& arHandle)
    {
        apOut->iBits = arHandle.iBits;
    }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle()
    {
        ActorHandle hAttacker;
        CopyHandle(&hAttacker, GetCombatController()->hAttacker);
        return hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // The attacker for the length of one expression: the controller's cached pointer when it has
    // one, otherwise resolved from its handle, which the resolve's own reference is released at
    // once because the controller keeps the actor alive for the step either way.
    __forceinline static Actor* GetAttacker()
    {
        CombatActorPtr kAttacker;
        Actor* pHeldAttacker;
        Actor* pAttacker;
        const ActorHandle hController = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hController;
        kAttacker.spActor.m_pObject = 0;
        pHeldAttacker = 0;
        pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, kAttacker.spActor);
            pHeldAttacker = kAttacker.spActor.m_pObject;
            pAttacker = pHeldAttacker;
            kAttacker.pActor = pAttacker;
        }
        else
        {
            kAttacker.pActor = pAttacker;
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();

        return kAttacker.pActor;
    }
};

// bsmath/nimath.h
template <class T>
__forceinline T Square(T aValue)
{
    return aValue * aValue;
}

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x141241830
    static float CalcOptimalMaxRange(Actor& arActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 CombatBehaviorContextFindAttackLocation
// (game/ai/combat/combatbehaviorfindattacklocation.h)
class CombatBehaviorContextFindAttackLocation
{
public:
    static bool CheckTargetVisible();                 // 0x1411079c0
};

class CombatCoverLocation;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bc0d0
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// game/ai/combat/combatbehavior.h
class CombatBehavior : public CombatBehaviorAccessors
{
protected:
    bool CheckTargetChanged();              // 0x1410bf000
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};
// The partner the shared path was built for.
namespace CombatSharedPath
{
    ActorHandle GetPartner(const CombatPath& arPath);        // 0x1409b4350
}

// How long the paired rush waits between path checks, how long it waits for the first one, and
// how long it waits before searching for cover again once the path found none.
extern SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime;

// The states the rush path reports while it is still running.
__forceinline bool CheckStateNotRunning(unsigned int eState)
{
    return eState != 1 && eState != 3 && eState != 7 && eState != 9;
}

// src: PC_PDB_2019 CombatBehaviorCoverPairedRush  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorCoverPairedRush : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

protected:
    void StartPath();                                        // 0x1411bfa50

public:
    NiPointer<CombatPath> spPath;                            // +0x00
    AITimer CheckPathTimer;                                  // +0x08
};

// src: PC_PDB_2019 0x1411bf540
void CombatBehaviorCoverPairedRush::Update()
{
    spPath->Update();

    if (spPath->eState == 6 || CheckTargetChanged())
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
    const CombatPath* const pPath = spPath.m_pObject;

    if (spPath->eState == 5)
    {
        {
            AITimer kCoverSearchDelay;
            kCoverSearchDelay.Reset(fCombatCoverPairedRushCoverSearchDelayTime.uValue.f);
            GetCombatController()->pCombatBlackboard->Set(CoverSearchFailedTimerKey, kCoverSearchDelay);
        }
        CombatBehaviorThread::GetCurrentThread()->Abort();

        AcquirePartnerLock partnerLock(GetAttackerHandle(),
                                       CombatSharedPath::GetPartner(*spPath.m_pObject));

        if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
            partnerLock.spActor.pObject->pCombatController &&
            partnerLock.spPartner.pObject->pCombatController)
        {
            partnerLock.Lock();

            if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject)
            {
                CombatController* const pPartnerController =
                    partnerLock.spPartner.pObject->pCombatController;
                AITimer kPartnerCoverSearchDelay;
                kPartnerCoverSearchDelay.Reset(
                    fCombatCoverPairedRushCoverSearchDelayTime.uValue.f);
                pPartnerController->pCombatBlackboard->Set(
                    CoverSearchFailedTimerKey, kPartnerCoverSearchDelay);
            }
        }
        else
        {
            if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
                partnerLock.spPartner.Reset();
            else
                partnerLock.spPartner.Reset();

            partnerLock.spActor.Reset();
        }
    }
    else if (pPath->eLastState == 7 && CheckStateNotRunning(pPath->eState))
    {
        CheckPathTimer.Reset(fCombatCoverPairedRushInitialUpdateTime.uValue.f);
        StartPath();
    }
    else if (-3.402823466e+38F < CheckPathTimer.fTargetTime && CheckPathTimer.CheckExpired())
    {
        NiPoint3 targetLocation;
        if (GetCombatState()->GetTargetLastSuspectedLocation(targetLocation))
        {
            Actor* const pRangeAttacker = GetAttacker();

            const float fDistanceSquared =
                CombatUtilities::CalculateDistanceSquared(GetAttacker(), targetLocation);

            if (fDistanceSquared <
                    Square(CombatAIFormulas::CalcOptimalMaxRange(*pRangeAttacker,
                                                                 targetLocation)) &&
                CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
            {
                spPath->Stop();
            }
        }

        CheckPathTimer.Reset(fCombatCoverPairedRushUpdateTime.uValue.f);
    }
    }
}
}   // namespace ns_CombatBehaviorCoverPairedRush_Update

// @f4 0x1411bfb20  game/ai/combat/CombatBehaviorUseCover.cpp:1617
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorChangeCoverPosition_Enter {
// src: PC_PDB_2019 0x1411bfb20
// CombatBehaviorChangeCoverPosition::Enter
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// Moving from the cover the actor holds to a connected one: the cover has to be worth leaving and
// the actor has to be able to walk, then a cover search is built for the band the target is still
// worth covering against and the connected cover locations of the held cover are collected and
// shuffled.  The first of them that is on another cover edge, or far enough along this one, and
// that the search accepts becomes the new cover: cover on the same edge is reached by a straight
// path, cover on another edge by a path whose search area is the half space beside the actor, with
// a controller that carries the direction the actor leans while it runs.  A behaviour that does not
// get a path started fails and the thread ascends.

#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator> class BSTArray;
template <int iSize> class BSTSmallArrayHeapAllocator;
template <class T, int iCount> class BSTSmallArray;

// The engine's allocator: the combat objects below are built in its blocks.
void* AllocateDefaultAlignedBytes(size_t auiSize);

// Q14: helpers, the lanes of a four-lane value.
inline float VectorX(__m128 aValue) { return _mm_cvtss_f32(aValue); }
inline float VectorY(__m128 aValue) { return _mm_cvtss_f32(_mm_shuffle_ps(aValue, aValue, 0x55)); }
inline float VectorZ(__m128 aValue) { return _mm_cvtss_f32(_mm_shuffle_ps(aValue, aValue, 0xaa)); }

extern const __m128 DirectX_g_XMInfinity;

// Q14: gamebryo's normalisation on the DirectXMath lanes: zero when the length is zero or infinite.
inline __m128 Vector3Normalize(__m128 aValue)
{
    __m128 vLengthSq = _mm_mul_ps(aValue, aValue);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
    const __m128 vLength = _mm_sqrt_ps(vLengthSq);
    __m128 vResult = _mm_div_ps(aValue, vLength);
    vResult = _mm_and_ps(vResult, _mm_cmpneq_ps(vLength, _mm_setzero_ps()));
    return _mm_and_ps(vResult, _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity));
}

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h): the 16 byte aligned point the
// vector arithmetic runs on.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const __m128& kV) { *this = kV; }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; return *this; }
    const NiPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator+(const NiPoint3A& pt) const { NiPoint3A kResult; kResult = *this; kResult += pt; return kResult; }
    NiPoint3A& operator+=(const NiPoint3A& pt) { *this = _mm_add_ps(*this, pt); return *this; }
};

template <unsigned int uiBits, unsigned int uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// One slot of the handle manager's table: the age and in-use bits of the handle, and the object.
struct HandleEntry
{
    unsigned int uiBits;             // +0x00
    BSHandleRefObject* pObject;      // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // HandleManager's handle table

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (inline in the engine header; the game keeps an out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        const unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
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

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESBoundObject;

// The reference's angle and world position.
struct OBJ_REFR
{
    NiPoint3A Angle;                // +0x00
    NiPoint3A Location;             // +0x10
    TESBoundObject* pBoundObject;   // +0x20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    std::aligned_storage<0x90, 8>::type ReferenceData;   // +0x030
    OBJ_REFR data;                                       // +0x0c0
    std::aligned_storage<0x28, 8>::type MoveData;        // +0x0e8
};


class IMovementState
{
public:
    virtual ~IMovementState();
};


// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
        : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) { }

    T* pPointer;                                         // +0x00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;  // +0x08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    operator T*() const { return pPointer; }
    T* operator->() const { return pPointer; }

    NiPointer<T> spPointer;   // +0x00
    T* pPointer;              // +0x08
};

// Actor::GetWalkSpeed, Actor::GetRadius and Actor::IsMirrored (not declared by the shared Actor).
float Actor_GetWalkSpeed(const Actor* apActor);
float Actor_GetRadius(const Actor* apActor);
bool Actor_IsMirrored(const Actor* apActor);
// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) { }

    // The band cannot reach past a range the actor has no reason to cover at.
    void LimitTo(float afMaxRange)
    {
        if (fMaxRange >= afMaxRange)
            fMaxRange = afMaxRange;
        if (fMinRange >= fMaxRange)
            fMinRange = fMaxRange;
    }

    float fMinRange;
    float fMaxRange;
};


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    void operator delete(void*, size_t) { }

    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)

class BSPathingLocation
{
public:
    ~BSPathingLocation();                                        // 0x1424891c0
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);   // 0x1424891f0

    NiPoint3 Location;                                           // +0x00
    unsigned int unk00c;
    const BSNavmeshInfo* pNavMesh;                               // +0x10
    const void* pNavMeshes;                                      // +0x18
    BSPathingCell* spCell;                                       // +0x20
    unsigned short usTriangle;                                   // +0x28
    unsigned char uiFlags;                                       // +0x2a
    unsigned char uiClientData;                                  // +0x2b
    unsigned int unk02c;
};

// src: PC_PDB_2019 BSPathingStart  (bspathfinding/bspathingrequest.h)
class BSPathingStart
{
public:
    // Q14: helper, the new start location keeps the client data of the old one.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        const unsigned char uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    BSPathingLocation Location;                                  // +0x00
    std::aligned_storage<0x8, 8>::type StartData;                // +0x30
};


// src: PC_PDB_2019 BSPathingRequest  (bspathfinding/bspathingrequest.h)
class IMovementParameters;
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                                        // +0x010
    std::aligned_storage<0x50, 8>::type Goal;                    // +0x048
    std::aligned_storage<0x18, 8>::type Restrictions;            // +0x098
    std::aligned_storage<0x10, 8>::type SearchParameters;        // +0x0b0
    std::aligned_storage<0x20, 8>::type ActorAttributes;         // +0x0c0
    std::aligned_storage<0x20, 8>::type ActorAvoidanceParameters;// +0x0e0
    IMovementParameters* spDefaultParameters;                                   // +0x100
    std::aligned_storage<0x18, 8>::type MeanderSettings;         // +0x108
    std::aligned_storage<0x18, 8>::type OptionalStartArray;      // +0x120
    bool bShouldMotionCorrectStartIdle;                          // +0x138
    bool bRequiresPathStartIdle;                                 // +0x139
    bool bDisablePathEndIdle;                                    // +0x13a
};

class CombatPathingSearchArea;
class CombatMathUtilitiesGenericShape;

// src: PC_PDB_2019 CombatMathUtilities  (game/ai/combat/combatmathutilities.h)
class CombatMathUtilities
{
public:
    // The shape kinds a search area can be given, each one copied into the generic block below.
    class Shape
    {
    public:
        Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) { }

        unsigned short usID;                  // +0x00
        unsigned char ucType;                 // +0x02
        CombatFlagsT<char> Flags;             // +0x03
    };

    // CombatMathUtilities::Plane, under a different name here: a shared header already has a
    // Plane of its own (hkcdPlanarGeometryPrimitives::Plane).
    class PlaneShape
    {
    public:
        PlaneShape(const NiPoint3A& arNormal, const NiPoint3A& arPoint)
        {
            Normal.x = arNormal.x;
            Normal.y = arNormal.y;
            Normal.z = arNormal.z;
            Normal.Unitize();
            fPosition = Normal.y * arPoint.y;
            fPosition += Normal.x * arPoint.x;
            fPosition += VectorZ(arPoint) * Normal.z;
        }

        NiPoint3 Normal;                      // +0x00
        float fPosition;                      // +0x0c
    };

    class HalfSpace : public Shape
    {
    public:
        HalfSpace(const NiPoint3A& arNormal, const NiPoint3A& arPoint);

        PlaneShape m_Plane;                   // +0x04
        NiPoint3 Point;                       // +0x14
    };

    // A shape of any kind, kept by value in a block big enough for the largest one.
    class GenericShape
    {
    public:
        template <class T>
        GenericShape(const T& arShape)
        {
            memcpy_s(pBuffer, uiMaxShapeSize, &arShape, sizeof(T));
        }

        static const unsigned int uiMaxShapeSize = 160;

        union
        {
            unsigned char pBuffer[uiMaxShapeSize];
            void* pAlign;
        };
    };
};

// The shape kind of a half space (CombatMathUtilities::HalfSpace::ucShapeType).
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

inline CombatMathUtilities::HalfSpace::HalfSpace(const NiPoint3A& arNormal, const NiPoint3A& arPoint)
    : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType), m_Plane(arNormal, arPoint)
{
    Point.x = arPoint.x;
    Point.y = arPoint.y;
    Point.z = VectorZ(arPoint);
}

// src: PC_PDB_2019 CombatPathingRequest  (game/ai/combat/combatpathingrequest.h)
class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest
{
public:
    CombatPathingRequest();                                      // 0x1411ed6e0
    virtual ~CombatPathingRequest();                             // 0x1411ed740

    void AddSearchArea(const CombatMathUtilities::GenericShape& arShape, unsigned short ausID,
                       bool abExclude);                          // 0x1411edee0

    ActorHandle hActor;                                          // +0x140
    CombatFlagsT<int> Flags;                                     // +0x144
    float fTargetHeight;                                         // +0x148
    float fSearchRadius;                                         // +0x14c
    float fSearchDistance;                                       // +0x150
    NiPointer<CombatPathingSearchArea> spSearchArea;             // +0x158
    BSPathingSolution* spUpdatingPath;                                        // +0x160
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();
    virtual void vf8();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& arDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void vf13();
    virtual void vf14();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void GetPathRequest();
    virtual CombatPathingRequest* GetPathingRequest();
};

// src: PC_PDB_2019 CombatPathController  (game/ai/combat/combatpath.h)
class CombatPathController : public CombatObject
{
public:
    CombatPathController() : spNextController(0) { }

    NiPointer<CombatPathController> spNextController;            // +0x10
};

// src: PC_PDB_2019 CombatChangePositionPathController
//      (game/ai/combat/combatbehaviorusecover.cpp)
class CombatChangePositionPathController : public CombatPathController
{
public:
    CombatChangePositionPathController(unsigned int auiDirection) : uiDirection(auiDirection) { }

    unsigned int uiDirection;                                    // +0x18
};

// CombatPath::AddPathController and CombatPath::SetSearchDistance under the placeholder names the
// pack resolves by address, and the out of line NiPointer<CombatPath>::operator=.
void CombatPath_AddPathController(CombatPath* apPath, CombatPathController* apController);
void CombatPath_SetSearchDistance(CombatPath* apPath, float afDistance);
void* NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>* apspPath, CombatPath* apPath);

// src: PC_PDB_2019 Pathing  (bspathfinding/bspathing.h)
class Pathing;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class Pathing
{
public:
    static Pathing* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_Pathing; }

    BSPathingLocation MakePathingLocation(const Actor* apActor);  // 0x140768570
};

// src: PC_PDB_2019 CombatCoverData  (game/ai/combat/combatcoverutilities.h)
class CombatCoverData
{
public:
    int eCoverType;                                              // +0x00
    unsigned char ucMinCoverHeight;                              // +0x04
    unsigned char ucMaxCoverHeight;                              // +0x05
    CombatFlagsT<short> Flags;                                   // +0x06
};


// src: PC_PDB_2019 CombatCoverEdge  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;                                   // +0x00
    NiPoint3 VertexArray[2];                                     // +0x18
    NiPoint3 Normal;                                             // +0x30
    NiPoint3 EdgeVector;                                         // +0x3c
    float fLength;                                               // +0x48
    unsigned int uiCoverKey;                                     // +0x4c
    unsigned short usCoverEdgeIndexArray[2];                     // +0x50
    unsigned int unk054;
};

// src: PC_PDB_2019 CombatCoverEdgeSegment  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];                                       // +0x08
    float fLOSOffsetArray[2];                                     // +0x10
};

// src: PC_PDB_2019 CombatConnectedCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatConnectedCoverLocation : public CombatCoverEdgeLocation
{
public:
    float fDistance;                                             // +0x08
    unsigned char ucDirection;                                    // +0x0c
    unsigned char unk00d[3];
};

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    bool CheckValid() const;                                     // 0x14100bda0
    bool ReserveCoverLocation();                                 // 0x14100bdf0
    void UnreserveCoverLocation();                               // 0x14100be50

    // The point the actor stands at: the attack location while it is leaning out of the cover, the
    // cover itself otherwise.
    const NiPoint3& QLocation() const
    {
        switch (eActorStance)
        {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }

    CombatCoverEdge CoverEdge;                                   // +0x010
    CombatCoverEdgeSegment CoverEdgeSegment;                     // +0x068
    NiPoint3 CoverLocation;                                      // +0x080
    NiPoint3 AttackLocation;                                     // +0x08c
    NiPoint3 ThreatLocation;                                     // +0x098
    ActorHandle hActor;                                          // +0x0a4
    int eActorStance;                                            // +0x0a8
    CombatFlagsT<int> Flags;                                     // +0x0ac
    float fCoverOffset;                                          // +0x0b0
    float fAttackOffset;                                         // +0x0b4
    unsigned char ucMinHeight;                                   // +0x0b8
    unsigned char ucMaxHeight;                                   // +0x0b9
    unsigned short unk0ba;
    unsigned int unk0bc;
};

// The out of line NiPointer<CombatCoverLocation>::operator= the pack resolves by address.
void* NiPointer_CombatCoverLocation_operator_assign_CombatCoveredPath(NiPointer<CombatCoverLocation>* apspLocation, CombatCoverLocation* apLocation);

// The heap backed array reaches its items through the block the allocator holds.
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const
    {
        return static_cast<T*>(data)[auiIndex];
    }
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();                                           // 0x141b11be0

    BSTSmallArrayHeapAllocatorCore()
    {
        BSTSmallArrayHeapAllocatorCore* ap[1] = { this };
        ap[0]->uiCapacity = 0;
        bLocal = 1;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
};

template <>
class BSTSmallArrayHeapAllocator<256> : public BSTSmallArrayHeapAllocatorCore
{
public:

    void* QBuffer() const
    {
        return bLocal ? const_cast<char*>(aLocal) : pHeap;
    }

    union
    {
        void* pHeap;
        char aLocal[256];
    };
};

// The engine's dynamic array on the small block: the allocator, then the element count.
template <class T>
class BSTArray<T, BSTSmallArrayHeapAllocator<256> > : public BSTSmallArrayHeapAllocator<256>, public BSTArrayBase
{
public:
    BSTArray() { }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestroyItems();
            this->Deallocate();
            this->size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) const
    {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    void DestroyItems()
    {
        T* pItem = static_cast<T*>(this->QBuffer());
        for (size_t uiLeft = this->size; uiLeft != 0; --uiLeft)
        {
            pItem->~T();
            ++pItem;
        }
    }
};

// Sixteen items of sixteen bytes kept in the array itself.
template <class T>
class BSTSmallArray<T, 16> : public BSTArray<T, BSTSmallArrayHeapAllocator<256> >
{
};

// Shuffle<T,Allocator>, the free function that mixes the collected locations.
template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray);                   // 0x1411c8c10

class CombatAimController;
class CombatController;

// src: PC_PDB_2019 CombatCoverSearchData  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearchData
{
public:
    CombatCoverSearchData(CombatController* apController, CombatFlagsT<int> aFlags,
                          const CombatRange& arOptimalRange,
                          const CombatRange& arMaximumRange);    // 0x1410090e0
    ~CombatCoverSearchData();                                    // 0x141009a60

    ActorHandle hActor;                                          // +0x00
    CombatFlagsT<int> Flags;                                     // +0x04
    CombatRange OptimalRange;                                    // +0x08
    CombatRange MaximumRange;                                    // +0x10
    float fActorRadius;                                          // +0x18
    float fActorHighAttackOffset;                                // +0x1c
    float fActorLowAttackOffset;                                 // +0x20
    float fActorSpeed;                                           // +0x24
    unsigned char ucActorMinCoverHeight;                         // +0x28
    unsigned char ucActorVeryLowCoverHeight;                     // +0x29
    unsigned char ucActorLowCoverHeight;                         // +0x2a
    unsigned char ucActorLowNarrowCoverHeight;                   // +0x2b
    unsigned char ucActorMidCoverHeight;                         // +0x2c
    unsigned char ucActorHighCoverHeight;                        // +0x2d
    unsigned char ucActorStandCoverHeight;                       // +0x2e
    unsigned char ucActorCrouchCoverHeight;                      // +0x2f
    NiPoint3 ActorLocation;                                      // +0x30
    NiPoint3 ThreatLocation;                                     // +0x3c
    NiPoint3 ThreatAimLocation;                                  // +0x48
    std::aligned_storage<0x18, 8>::type SecondaryThreatArray;    // +0x58
    NiPointer<CombatAimController> spAimController;              // +0x70
};

class CombatCoverSearchResult;

// src: PC_PDB_2019 CombatCoverSearch  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearch : public CombatObject
{
public:
    CombatCoverSearch(const CombatCoverSearchData& arData);      // 0x14100aa20

    void FinishedSearch();                                       // 0x14100add0
    void FinishedPath();                                         // 0x14100ade0
    void SetRequest(const CombatPathingRequest* apRequest);      // 0x14100b1d0

    CombatCoverSearchData SearchData;                            // +0x010
    BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;               // +0x088
    BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray; // +0x0a0
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;  // +0x0b8
    std::aligned_storage<0x30, 8>::type CoverKeySet;             // +0x0d0
    std::aligned_storage<0x30, 8>::type CoverLocationKeySet;     // +0x100
    CombatCoverSearchResult* pCoverSearchResult;                 // +0x130
    const CombatPathingRequest* pRequest;                        // +0x138
    NiPointer<CombatPathingSearchArea> spSearchArea;             // +0x140
    int eResult;                                                 // +0x148
    NiPoint3 CoverLocation;                                      // +0x14c
    NiPoint3 CurrentLocation;                                    // +0x158
    float fCurrentDistance;                                      // +0x164
    float fCurrentCoverOffset;                                   // +0x168
    unsigned int ResultLock;                                     // +0x16c
    unsigned int ResultLock_uiLockCount;
    unsigned int unk174;
};

// src: PC_PDB_2019 CombatCoverUtilities  (game/ai/combat/combatcoverutilities.h)
class CombatCoverUtilities
{
public:
    static CombatCoverLocation* CheckCoverLocation(const CombatCoverEdge& arEdge,
                                                   const CombatCoverEdgeSegment& arSegment,
                                                   float afCoverOffset,
                                                   CombatCoverSearch* apSearch);   // 0x14100c530
    static bool FindConnectedCoverLocations(
        const CombatCoverLocation* apCoverLocation, CombatCoverSearch* apSearch, float afRadius,
        BSTSmallArray<CombatConnectedCoverLocation, 16>& arArray);                 // 0x14100ce70
    static unsigned int GetCoverOffsetDirection(float afCoverOffset);              // 0x14100dab0
};

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    std::aligned_storage<0x1b0, 8>::type InventoryData;   // +0x000
    float fMaxRange;                                      // +0x1b0
    float fOptimalMinRange;                               // +0x1b4
    float fOptimalMaxRange;                               // +0x1b8
    float fActorExtents;                                  // +0x1bc
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    const NiPoint3& GetTargetLocation() const;            // 0x14108d7a0

    std::aligned_storage<0x18, 8>::type UnreachableTargetArray;   // +0x00
    CombatController* pCombatController;                          // +0x18
    bool bTargetDetected;                                         // +0x20
    bool bTargetLost;                                             // +0x21
    bool bTargetKnown;                                            // +0x22
    bool bTargetSuspected;                                        // +0x23
    bool bTargetInvestigated;                                     // +0x24
    bool bTargetConfirmed;                                        // +0x25
    bool bTargetLOS;                                              // +0x26
    bool bTarget360LOS;                                           // +0x27
    bool bTargetObstructed;                                       // +0x28
    int eTargetLOSLocation;                                       // +0x2c
    NiPoint3 TargetLastSeenLocation;                              // +0x30
    NiPoint3 TargetLastVisibleLocation;                           // +0x3c
    AITimeStamp fTargetLastSeenTimeStamp;                         // +0x48
    AITimeStamp fTargetLastDetectedTimeStamp;                     // +0x4c
    AITimeStamp fTargetLastObstructedTimeStamp;                   // +0x50
    float fTargetVisibility;                                      // +0x54
    AITimeStamp fLastAttackTimeStamp;                             // +0x58
    AITimeStamp fLastAttackedTimeStamp;                           // +0x5c
    AITimeStamp fLastDamagedTimeStamp;                            // +0x60
    AITimeStamp fLastIncapacitatedTimeStamp;                      // +0x64
    AITimeStamp fPathStartedTimeStamp;                            // +0x68
    bool bInitializing;                                           // +0x6c
    bool bFleeing;                                                // +0x6d
    unsigned char cStartingConfidence;                            // +0x6e
    unsigned char cCurrentConfidence;                             // +0x6f
    float fThreatRatio;                                           // +0x70
    float fConfidenceModifier;                                    // +0x74
    float fContinuousDamageTaken;                                 // +0x78
    float fThreatScore;                                           // +0x7c
    std::aligned_storage<0x18, 8>::type AnticipatedThreatArray;   // +0x80
    std::aligned_storage<0x18, 8>::type UnreachableLocations;     // +0x98
    AITimer ThreatRatioUpdateTimer;                               // +0xb0
    AITimer ThreatUpdateTimer;                                    // +0xb8
};

class CombatBehaviorController;
class CombatGroup;
class CombatBlackboard;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    bool SetupPathingRequest(CombatPathingRequest* apRequest) const;   // 0x1408a1d80

    uint64_t EventSource[8];                                 // +0x000
    CombatGroup* pCombatGroup;                               // +0x040
    CombatState* pCombatState;                               // +0x048
    CombatInventory* pCombatInventory;                       // +0x050
    CombatBlackboard* pCombatBlackboard;                     // +0x058
    CombatBehaviorController* pBehaviorController;           // +0x060
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;         // +0x070
    NiPointer<Actor> spCachedAttacker;                       // +0x178
    NiPointer<Actor> spCachedTarget;                         // +0x180

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
struct BSTTuple
{
public:
    T1 First;
    T2 Second;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;      // +0x000
    CombatController* pCombatController;                     // +0x068
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatBehavior : public CombatBehaviorAccessors
{
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool CheckSuppressiveFireAvailable() const;                         // 0x1411bbf50

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext& QContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apReference,
                                          const NiPoint3& arLocation);        // 0x1410b6b10
    static bool CheckStraightPath(TESObjectREFR* apReference, const NiPoint3& arStart,
                                  NiPoint3& arEnd, float afTolerance,
                                  float afStepHeight);                        // 0x1410b4950
};

class CombatAIFormulas
{
public:
    static void CalcCoverRanges(Actor* apActor, const NiPoint3& arLocation,
                                CombatRange& arRange);                        // 0x14123cb40
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arLocation, float afRadius,
                                  CombatFlagsT<__int64> aFlags);              // 0x1411f7920
    static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& arLocation,
                                          float afRadius,
                                          CombatFlagsT<__int64> aFlags);      // 0x1411f84a0
};

// The largest float there is, the smallest cover band worth searching, the radius connected cover
// is collected in, the direction the actor leans while it runs, and the search distance of the
// path to cover on another edge.
extern const float real_7f7fffff;
extern const float fCombatCoverMinimumRangeSize_uValue_str;
extern const float fCombatCoverChangePositionRadius_uValue_str;
extern const float fCombatCoverChangePositionSearchDistanceMult_uValue_str;
extern const float fCombatCoverChangePositionSearchDistanceMin_uValue_str;

// The radius of the path to the new cover.
extern const float CombatPath_DEFAULT_RADIUS;

// src: PC_PDB_2019 CombatBehaviorChangeCoverPosition  (game/ai/combat/combatbehaviorusecover.h)
__forceinline void AssignPoint3A_1(NiPoint3A& arDst, const NiPoint3& arSrc, unsigned int auiCond)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    if (auiCond & 1)
        arDst.z = arSrc.z;
    else
        arDst.z = arSrc.z;
}
__forceinline void AssignPoint3A_2(NiPoint3A& arDst, const NiPoint3& arSrc, unsigned int auiCond)
{
    if (auiCond & 1)
    {
        arDst.x = arSrc.x;
        arDst.y = arSrc.y;
    }
    else
    {
        arDst.x = arSrc.x;
        arDst.y = arSrc.y;
    }
    arDst.z = arSrc.z;
}
class CombatBehaviorChangeCoverPosition
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x08
    unsigned int uiConnectedCoverDirection;                             // +0x10
    AITimer CheckCoverLocationTimer;                                    // +0x14
};

// src: PC_PDB_2019 0x1411bfb20
void CombatBehaviorChangeCoverPosition::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());

    CombatBehaviorContextCover& rContext = QContext();
    if (rContext.spCoverLocation->CoverEdgeSegment.eCoverType >= COVER_VERY_LOW
        && Actor_GetWalkSpeed(spattacker.pPointer) > 0.0f
        && rContext.spCoverLocation->CheckValid())
    {
        CombatState* const pCombatState = GetCombatController()->pCombatState;
        const NiPoint3& rThreatLocation = pCombatState->GetTargetLocation();
        const float fDistance =
            sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, rThreatLocation));

        CombatRange coverRange;
        CombatRange maximumCoverRange;
        CombatAIFormulas::CalcCoverRanges(spattacker.pPointer, rThreatLocation, coverRange);

        float fMaximumRange = GetCombatController()->pCombatInventory->fMaxRange;
        if (fMaximumRange >= fDistance)
            fMaximumRange = fDistance;
        maximumCoverRange.fMaxRange =
            fMaximumRange > coverRange.fMaxRange ? fMaximumRange : coverRange.fMaxRange;
        maximumCoverRange.fMinRange = coverRange.fMinRange;

        coverRange.LimitTo(pCombatState->bTargetKnown ? real_7f7fffff : fDistance);
        {
            float fLim = pCombatState->bTargetKnown ? real_7f7fffff : fDistance;
            float fMax = maximumCoverRange.fMaxRange;
            if (fMax >= fLim)
                fMax = fLim;
            maximumCoverRange.fMaxRange = fMax;
            if (maximumCoverRange.fMinRange >= fMax)
                maximumCoverRange.fMinRange = fMax;
        }

        if (coverRange.fMaxRange - coverRange.fMinRange >= fCombatCoverMinimumRangeSize_uValue_str)
        {
            NiPointer<CombatCoverSearch> spCoverSearch(new CombatCoverSearch(CombatCoverSearchData(
                GetCombatController(), 0x201, coverRange, maximumCoverRange)));

            CombatPathingRequest request;
            request.Start.SetLocation(Pathing::GetSingleton()->MakePathingLocation(spattacker.pPointer));
            request.Flags.Flags |= 0x400000;

            GetCombatController()->SetupPathingRequest(&request);
            spCoverSearch->SetRequest(&request);
            rContext.spCoverLocation->UnreserveCoverLocation();
            const unsigned int uiCoverDirection = Actor_IsMirrored(spattacker.pPointer) ? 0 : 1;

            BSTSmallArray<CombatConnectedCoverLocation, 16> connectedCoverLocationArray;
            if (CombatCoverUtilities::FindConnectedCoverLocations(
                    rContext.spCoverLocation, spCoverSearch, fCombatCoverChangePositionRadius_uValue_str,
                    connectedCoverLocationArray))
            {
                Shuffle(connectedCoverLocationArray);

                for (unsigned int uiIndex = 0;
                     uiIndex < connectedCoverLocationArray.size && !spPath; ++uiIndex)
                {
                    const CombatConnectedCoverLocation& rConnected =
                        connectedCoverLocationArray[uiIndex];
                    const CombatCoverEdge& rEdge =
                        spCoverSearch->CoverEdgeArray[rConnected.usCoverEdgeIndex];
                    const CombatCoverEdgeSegment& rSegment =
                        spCoverSearch->CoverEdgeSegmentArray[rConnected.usCoverEdgeSegmentIndex];

                    if (rEdge.uiCoverKey == rContext.spCoverLocation->CoverEdge.uiCoverKey
                        && fabsf(rConnected.fCoverOffset - rContext.spCoverLocation->fCoverOffset)
                            < spCoverSearch->SearchData.fActorRadius * 2.0f
                        && (rSegment.eCoverType < COVER_MID
                            || uiCoverDirection == CombatCoverUtilities::GetCoverOffsetDirection(
                                   rConnected.fCoverOffset)))
                        continue;

                    spCoverSearch->fCurrentDistance = rConnected.fDistance;
                    NiPointer_CombatCoverLocation_operator_assign_CombatCoveredPath(&spCoverLocation,
                                  CombatCoverUtilities::CheckCoverLocation(
                                      rEdge, rSegment, rConnected.fCoverOffset,
                                      spCoverSearch));
                    if (!spCoverLocation)
                        continue;

                    uiConnectedCoverDirection = rConnected.ucDirection;
                    NiPoint3 coverLocation(spCoverLocation->QLocation());
                    if (spCoverLocation->CoverEdge.uiCoverKey
                        != rContext.spCoverLocation->CoverEdge.uiCoverKey)
                    {
                        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities::CreatePath(
                                                   spattacker.pPointer,
                                                   spCoverLocation->QLocation(), CombatPath_DEFAULT_RADIUS,
                                                   0x400402));

                        NiPoint3A kUp; AssignPoint3A_1(kUp, uiConnectedCoverDirection == 0 ? NiPoint3::UNIT_Z : -NiPoint3::UNIT_Z, uiIndex);
                        const NiPoint3& rLoc = spCoverLocation->QLocation();
                        NiPoint3A kToCover;
                        kToCover.x = rLoc.x - spattacker.pPointer->data.Location.x;
                        kToCover.y = rLoc.y - spattacker.pPointer->data.Location.y;
                        kToCover.z = rLoc.z - spattacker.pPointer->data.Location.z;
                        NiPoint3A kNormal;
                        kNormal = Vector3Normalize(DirectX::XMVector3Cross(kToCover, kUp));
                        const float fRadius = Actor_GetRadius(spattacker.pPointer);
                        const NiPoint3A kOffset(kNormal * fRadius * 2.0f);
                        spPath->GetPathingRequest()->AddSearchArea(
                            CombatMathUtilities::HalfSpace(kNormal, kOffset + spattacker.pPointer->data.Location), 0, false);

                        float fSearchDistance = fCombatCoverChangePositionSearchDistanceMult_uValue_str * rConnected.fDistance;
                        if (fSearchDistance <= fCombatCoverChangePositionSearchDistanceMin_uValue_str)
                            fSearchDistance = fCombatCoverChangePositionSearchDistanceMin_uValue_str;
                        CombatPath_SetSearchDistance(spPath, fSearchDistance);

                        CombatPath_AddPathController(spPath,
                                      new CombatChangePositionPathController(
                                          uiConnectedCoverDirection));
                        spPath->Queue();
                    }
                    else if (CombatUtilities::CheckStraightPath(
                                 spattacker.pPointer, spattacker.pPointer->data.Location, coverLocation,
                                 2.0f, -1.0f))
                    {
                        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities::CreateStraightPath(
                                                   spattacker.pPointer,
                                                   spCoverLocation->QLocation(),
                                                   CombatPath_DEFAULT_RADIUS, 2));
                        spPath->Queue();
                    }
                    else
                    {
                        spCoverLocation = 0;
                        continue;
                    }
                }
            }

            rContext.spCoverLocation->ReserveCoverLocation();
            spCoverSearch->FinishedSearch();
            spCoverSearch->FinishedPath();
        }
    }

    if (!spPath)
        CombatBehaviorAccessors::Fail();
}
}   // namespace ns_CombatBehaviorChangeCoverPosition_Enter
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
