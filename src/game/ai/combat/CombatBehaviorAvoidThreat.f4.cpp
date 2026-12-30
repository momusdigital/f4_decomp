// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathingGoalPolicyAvoidThreat.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatInventory.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathBuilder.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "shared/IBSTCreator.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "ActorState.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverEdgeSegment.h"
#include "types/CombatState.h"
#include "types/CombatBehaviorTreeNode.h"
#include "shared/CombatPathController.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "types/CombatBehaviorContextAvoidThreat.h"
#include "types/TESCombatStyle.h"

// @f4 0x1410e0190  game/ai/combat/CombatBehaviorAvoidThreat.cpp:175
namespace ns_CombatBehaviorContextAvoidThreat_CheckShouldEvade {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  void *actorStateVtable;  // 0x128
  unsigned moveMode : 14;  // 0x130
  unsigned flyState : 3;
};

extern bool Actor_IsPathing(const Actor *self) throw();
extern bool Actor_IsStartingMeleeAttack(const Actor *self) throw();

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_21_5_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *apClassName) throw();
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void ThreatMethod1();
  virtual unsigned GetClassType() const;
  unsigned GetClassTypeNT() const throw() { return GetClassType(); }
  long references;
  void IncRefCount() throw() { _InterlockedIncrement(&references); }
  void DecRefCount() throw();
};
extern unsigned CombatThreatProjectile_GetClassType_local_static_guard;
extern unsigned CombatThreatProjectile_GetClassType_uiclassType;
extern unsigned CombatThreatLOF_GetClassType_local_static_guard;
extern unsigned CombatThreatLOF_GetClassType_uiclassType;
class CombatThreatProjectile : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(CombatThreatProjectile_GetClassType_local_static_guard & 1)) {
      CombatThreatProjectile_GetClassType_local_static_guard |= 1;
      CombatThreatProjectile_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
    }
    return CombatThreatProjectile_GetClassType_uiclassType;
  }
};
class CombatThreatLOF : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(CombatThreatLOF_GetClassType_local_static_guard & 1)) {
      CombatThreatLOF_GetClassType_local_static_guard |= 1;
      CombatThreatLOF_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatLOF");
    }
    return CombatThreatLOF_GetClassType_uiclassType;
  }
};

class CombatAIFormulas {
public:
  static float CalcEvadeChance(Actor *apActor) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
class CombatUtilities {
public:
  static bool IsTargetIncapacitated(Actor *apTarget) throw();
};
namespace CombatCoverActorUtilities {
bool IsActorUsingCover(const Actor &arActor) throw();
}
struct TargetingState {
  char state[0x90];
  Actor *target;
};
extern TargetingState *BSTSingletonSDMBase_pinstanceS_VATS;

class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool CheckShouldEvade() const;
};

// src: PC_PDB_2019 0x1410e0190
bool CombatBehaviorContextAvoidThreat::CheckShouldEvade() const {
  bool bShouldEvade = false;
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  float fEvadeChance = CombatAIFormulas::CalcEvadeChance(spattacker);
  if (!(BSRandom::Float0To1() > fEvadeChance)) {
    unsigned uiType = spThreat->GetClassTypeNT();
    if ((uiType == CombatThreatProjectile::GetClassTypeStatic() || uiType == CombatThreatLOF::GetClassTypeStatic()) &&
        Actor_IsPathing(spattacker) && (spattacker->flyState == 0 || spattacker->flyState == 5) &&
        !Actor_IsStartingMeleeAttack(spattacker) && !CombatUtilities::IsTargetIncapacitated(spattacker) &&
        !CombatCoverActorUtilities::IsActorUsingCover(*spattacker)) {
      if (spattacker != BSTSingletonSDMBase_pinstanceS_VATS->target) bShouldEvade = true;
    }
  }
  return bShouldEvade;
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_CheckShouldEvade

// @f4 0x1410e0590  game/ai/combat/CombatBehaviorAvoidThreat.cpp:227
namespace ns_CombatBehaviorContextAvoidThreat_CheckShouldAvoid {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  void *actorStateVtable;  // 0x128
  unsigned moveMode : 14;  // 0x130
  unsigned flyState : 3;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_21_5_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *apClassName) throw();
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void ThreatMethod1();
  virtual unsigned GetClassType() const;
  unsigned GetClassTypeNT() const throw() { return GetClassType(); }
  long references;
  void IncRefCount() throw() { _InterlockedIncrement(&references); }
  void DecRefCount() throw();
};
extern unsigned CombatThreatExplosion_GetClassType_local_static_guard;
extern unsigned CombatThreatExplosion_GetClassType_uiclassType;
class CombatThreatExplosion : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(CombatThreatExplosion_GetClassType_local_static_guard & 1)) {
      CombatThreatExplosion_GetClassType_local_static_guard |= 1;
      CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
    }
    return CombatThreatExplosion_GetClassType_uiclassType;
  }
};

extern float CombatAIFormulas_CalcAvoidThreatChance(Actor *apActor) throw();
namespace BSRandom {
float Float0To1() throw();
}

class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool CheckShouldAvoid() const;
};

// src: PC_PDB_2019 0x1410e0590
bool CombatBehaviorContextAvoidThreat::CheckShouldAvoid() const {
  bool bShouldAvoid = false;
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  CombatThreat *pThreat = spThreat;
  unsigned uiExplosion = CombatThreatExplosion::GetClassTypeStatic();
  if (pThreat->GetClassTypeNT() == uiExplosion) {
    float fDodgeChance = CombatAIFormulas_CalcAvoidThreatChance(spattacker);
    if (fDodgeChance >= BSRandom::Float0To1())
      bShouldAvoid = true;
  }
  return bShouldAvoid;
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_CheckShouldAvoid

// @f4 0x1410e06d0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:241
namespace ns_CombatBehaviorContextAvoidThreat_CheckShouldUseCover {

// src: PDB 1.10.155 (enumeration COVER_TYPE: the enumerator the function uses)
enum COVER_TYPE
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6,
    COVER_TYPE_COUNT = 7
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

template <class TObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: models interprocedural knowledge that the out-param address does not escape
    static __declspec(noalias) bool GetSmartPointer(
        const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<TObject>& arSmartPointerOut);
};

// BSUntypedPointerHandle<21, 5>::hNull (the shared map binds the address only)
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits;
    }

    TObject* pObject;                                                   // 00
    BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > hObject;   // 08
};

template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy) : spObject()
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }
    TObject& operator*() const { return *pObject; }

    NiPointer<TObject> spObject;   // 00
    TObject* pObject;               // 08
};

// src: PDB 1.10.155 (base; virtual slot 2 at +0x10; the size, 0x10)
class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const = 0;

    // src: PC_PDB_2019 0x14108a550
    static unsigned int GenerateClassType(const char* apClassName);
};

// src: PDB 1.10.155 (base, members at their offsets)
class CombatThreat : public CombatObjectBase
{
public:
    unsigned int iThreatID;                                                     // 010
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;  // 014
    NiPoint3 ThreatLocation;                                                    // 018
    NiPoint3 ThreatAngle;                                                       // 024
    float fRadius;                                                              // 030
    float fDamage;                                                              // 034
    float fLength;                                                              // 038
    float fHeight;                                                              // 03c
    float fAngle;                                                               // 040
    float fGravity;                                                             // 044
    AITimeStamp fStartTimeStamp;                                                // 048
    AITimeStamp fEndTimeStamp;                                                  // 04c
    unsigned int Flags;                                                          // 050 (CombatFlagsT<unsigned int>)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;      // 054
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // 058
    NiPoint3 CachedLinearVelocity;                                              // 05c
    AITimer CachedLinearVelocityTimer;                                          // 068
};

// The function-local static of CombatThreatProjectile::GetClassType (guard 0x145ad87ac, value 0x145ad87a8) and of
// CombatThreatExplosion::GetClassType (guard 0x145ad87a4, value 0x145ad87a0), inline in the function: the shared map
// binds their addresses only.
extern unsigned int CombatThreatProjectile_GetClassType_local_static_guard;
extern unsigned int CombatThreatProjectile_GetClassType_uiclassType;
extern unsigned int CombatThreatExplosion_GetClassType_local_static_guard;
extern unsigned int CombatThreatExplosion_GetClassType_uiclassType;

class CombatThreatProjectile : public CombatThreat
{
public:
    // Q14: GetClassType(), its function-local static written as the compiler emits it
    static unsigned int ClassType()
    {
        unsigned int uiGuard = CombatThreatProjectile_GetClassType_local_static_guard;
        if ((uiGuard & 1) == 0)
        {
            CombatThreatProjectile_GetClassType_local_static_guard = uiGuard | 1;
            CombatThreatProjectile_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
        }
        return CombatThreatProjectile_GetClassType_uiclassType;
    }
};

class CombatThreatExplosion : public CombatThreat
{
public:
    // Q14: GetClassType(), its function-local static written as the compiler emits it
    static unsigned int ClassType()
    {
        unsigned int uiGuard = CombatThreatExplosion_GetClassType_local_static_guard;
        if ((uiGuard & 1) == 0)
        {
            CombatThreatExplosion_GetClassType_local_static_guard = uiGuard | 1;
            CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return CombatThreatExplosion_GetClassType_uiclassType;
    }
};

// src: PDB 1.10.155 (members; the size, 0x190)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.getPtr(), hAttacker);
    }

    unsigned char unk000[0x68];                                         // 000
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 068
    unsigned char unk06c[0x10c];                                        // 06c
    NiPointer<Actor> spCachedAttacker;                                  // 178
    unsigned char unk180[0x10];                                         // 180
};

// src: PDB 1.10.155 (members; the size, 0x78)
class CombatBehaviorController
{
public:
    const CombatController* QCombatController() const { return pCombatController; }

    unsigned char unk000[0x68];            // 000
    CombatController* pCombatController;   // 068
    unsigned char unk070[0x8];             // 070
};

// src: PDB 1.10.155 (members; the size, 0x198)
class CombatBehaviorThread
{
public:
    unsigned char unk000[0x158];             // 000
    CombatBehaviorController* pController;   // 158
    unsigned char unk160[0x38];              // 160
};

// the thread this behavior runs on: a thread-local pointer with no name in the shared map
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (the class and its static accessors)
class CombatBehaviorAccessors
{
public:
    static CombatBehaviorThread* GetThread() { return CombatBehaviorController_pCurrentThread; }
    static CombatHandlePtrProxy<Actor> GetAttacker()
    {
        return GetThread()->pController->QCombatController()->GetAttacker();
    }
};

// src: PC_PDB_2019 0x141011130
namespace CombatCoverActorUtilities
{
    COVER_TYPE GetCoverType(const Actor& arActor);
}

// src: PDB 1.10.155 (base: CombatBehaviorContext<CombatBehaviorContextAvoidThreat>, a chain of empty blackboard classes
// over CombatBehaviorAccessors; member; the size, 0x8)
class CombatBehaviorContextAvoidThreat : public CombatBehaviorAccessors
{
public:
    bool CheckShouldUseCover() const;

    NiPointer<CombatThreat> spThreat;   // 000
};

// src: PC_PDB_2019 0x1410e06d0
bool CombatBehaviorContextAvoidThreat::CheckShouldUseCover() const
{
    bool bResult = false;
    if (spThreat->GetClassType() == CombatThreatProjectile::ClassType() ||
        (spThreat->GetClassType() == CombatThreatExplosion::ClassType() &&
         ((unsigned char)(spThreat->Flags >> 2) & 1)))   // Q14: the flag read as a byte, bit 2
    {
        CombatHandlePtr<Actor> spattacker = CombatBehaviorAccessors::GetAttacker();
        bResult = CombatCoverActorUtilities::GetCoverType(*spattacker) == COVER_LOW;
    }
    return bResult;
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_CheckShouldUseCover

// @f4 0x1410e15f0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:445
namespace ns_CombatBehaviorEvadeThreat_Update {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char objectData[0x20];
  NiRefObject handle;
};
class Actor : public TESObjectREFR {
public:
  bool IsMovementAnimationDriven() const;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);

struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern void BSPathingLocation_ctor(void *);
extern void BSPathingLocation_dtor(void *);
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo* pNavMesh;
  const void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation() { BSPathingLocation_ctor(this); }
  ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};

class CombatUtilities {
public:
  static bool IsTargetIncapacitated(Actor *apTarget);
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};

struct CombatPath {
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Start();
  virtual void Resume();
  virtual void Slot8();
  virtual bool GetEndLocation(BSPathingLocation &arLocation);
  long refCount;
  unsigned handleFlags, hActor, eState, eLastState;
  bool Running() const { return eState >= 1 && eState <= 4; }
};
class CombatAimController;

extern float fCombatEvadeRestartPathDistance_uValue_str;

class CombatBehaviorAvoidThreatBase {
public:
  CombatPath *spPath;
  CombatPath *spInterruptedPath;
protected:
  void RestartInterruptedPath(const NiPoint3 &arStartLocation);
};
class CombatBehaviorEvadeThreat : public CombatBehaviorAvoidThreatBase {
public:
  CombatAimController *spAimController;
  void Update();
};

// src: PC_PDB_2019 0x1410e15f0
void CombatBehaviorEvadeThreat::Update() {
  CombatController *pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  Actor *retained = spattacker.held;
  Actor *pAttacker = spattacker.actor;
  if (CombatUtilities::IsTargetIncapacitated(pAttacker)) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
  } else {
    spPath->Update();
    BSPathingLocation destination;
    if (spPath->eState == 6) {
      CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
      pThread->SetFailed(true);
      pThread->Ascend();
    } else if (spPath->Running()) {
      if (!pAttacker->IsMovementAnimationDriven() && spPath->GetEndLocation(destination)) {
        float fDistance = fCombatEvadeRestartPathDistance_uValue_str;
        if (!(CombatUtilities::CalculateDistanceSquared(pAttacker, destination.Location) >= fDistance * fDistance)) {
          RestartInterruptedPath(destination.Location);
          CombatBehaviorController_pCurrentThread->Ascend();
        }
      }
    } else {
      CombatBehaviorController_pCurrentThread->Ascend();
    }
  }
  if (retained)
    retained->handle.release();
}
}   // namespace ns_CombatBehaviorEvadeThreat_Update

// @f4 0x1410e37c0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:926
namespace ns_CombatBehaviorAvoidThreat_SaveGame {
class BGSSaveGameBuffer;





template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};




// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer (out: an owning reference)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, Actor** appActor) throw();

class BGSSaveGameBuffer
{
public:
    template<class T>
    void Write(T value)
    {
        uint32_t end = size + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

    void* unknown00;
    uint8_t* data;         // 0x08
    uint32_t capacity;     // 0x10
    uint32_t size;         // 0x14
};

class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    float fStart;
    float fEnd;
};

template <class T> class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    T iFlags;
};

class CombatObject
{
public:
    virtual ~CombatObject();
};
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

template <class T, class M, class S, class L> class CombatObjectT
{
public:
    static void Save(S* apSaveGameBuffer, T* apObject) throw();
};

class CombatTargetSelector : public CombatObject
{
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite() throw();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void DoWriteNumericID();
    virtual void WriteSmartPointer(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPointer) throw();   // slot 12
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) throw();
    virtual ~PathingStreamSaveGame() throw();

    BGSSaveGameBuffer* pBuffer;
};


class CombatAimController {};

class CombatBehaviorAvoidThreatBase
{
public:
    NiPointer<CombatTargetSelector> spTargetSelector;                                   // 0x00
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;        // 0x08
};

class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    NiPointer<CombatObject> spAimController;    // 0x10
    AITimer WaitTimer;                          // 0x18
    AITimer CheckThreatTimer;                   // 0x20
    float fThreatScore;                         // 0x28
};

// src: PC_PDB_2019 0x1410e37c0
void CombatBehaviorAvoidThreat::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spTargetSelector.get());
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSPathingStreamWrite& rStream = stream;
        rStream.WriteSmartPointer(spPath);
    }
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController.get());
    WaitTimer.SaveGame(apSaveGameBuffer);
    CheckThreatTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fThreatScore);
}
}   // namespace ns_CombatBehaviorAvoidThreat_SaveGame

// @f4 0x1410e3900  game/ai/combat/CombatBehaviorAvoidThreat.cpp:965
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorAvoidThreatCover_Enter {
// src: PC_PDB_2019 0x1410e3900
// CombatBehaviorAvoidThreatCover::Enter
// Unit: Game/AI/Combat/CombatBehaviorAvoidThreat.cpp (CombatBehaviorAvoidThreat.obj)
//
// Entering the "wait behind cover" step of avoiding a threat: the attacker's cover edge decides
// where the threat will land, and whether that impact point is one the edge already blocks.  When
// the edge blocks a projectile there is nothing left to do; when the cover and the threat agree the
// actor drops behind the edge (or is already hiding there) and the step waits out its timer.
// Anything else fails the behaviour and ascends.
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS



// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// NiPoint3::ZERO.
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141b8f780 (NiPoint3::GetZAngleFromVector, not declared by the shared header)
float NiPoint3_GetZAngleFromVector(const NiPoint3* apVector);

class Actor;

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

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: modding community form layout
class TESFileArray;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};




// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    std::aligned_storage<0xf8, 8>::type ActorData;              // +0x030
    ActorState State;                                           // +0x128
};

// src: PC_PDB_2019 CombatObjectBase  (game/ai/combat/combatobject.h)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetClassType() const;

    unsigned int m_uiRefCount;                                  // +0x008
    unsigned int uiObjectID;                                    // +0x00c
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
typedef float AITimeStamp;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    __forceinline void Reset(float afTargetTime);

    float fStartTime;
    float fTargetTime;
};

// The current AI time (AITimer::fTimer).
extern float AITimer_fTimer;

inline void AITimer::Reset(float afTargetTime)
{
    const float fNow = AITimer_fTimer;
    fTargetTime = afTargetTime;
    fStartTime = fNow;
}

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatThreat  (game/ai/combat/combatthreatmap.h)
class CombatThreat : public CombatObjectBase
{
public:
    unsigned int iThreatID;                                     // +0x010
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;  // +0x014
    NiPoint3 ThreatLocation;                                    // +0x018
    NiPoint3 ThreatAngle;                                       // +0x024
    float fRadius;                                              // +0x030
    float fDamage;                                              // +0x034
    float fLength;                                              // +0x038
    float fHeight;                                              // +0x03c
    float fAngle;                                               // +0x040
    float fGravity;                                             // +0x044
    AITimeStamp fStartTimeStamp;                                // +0x048
    AITimeStamp fEndTimeStamp;                                  // +0x04c
    CombatFlagsT<int> Flags;                                    // +0x050
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;      // +0x054
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // +0x058
    NiPoint3 CachedLinearVelocity;                              // +0x05c
    AITimer CachedLinearVelocityTimer;                          // +0x068
};

// CombatThreatProjectile::GetClassType and CombatThreatLOF::GetClassType: the shared symbol map has
// no name for these two addresses.
unsigned int CombatThreatProjectile_GetClassType();
unsigned int CombatThreatExplosion_GetClassType();




// src: PC_PDB_2019 ACTOR_STANCE  (game/ai/actorstate.h)
typedef unsigned int ACTOR_STANCE;

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObjectBase
{
public:
    CombatCoverEdge CoverEdge;                                  // +0x010
    CombatCoverEdgeSegment CoverEdgeSegment;                    // +0x068
    NiPoint3 CoverLocation;                                     // +0x080
    NiPoint3 AttackLocation;                                    // +0x08c
    NiPoint3 ThreatLocation;                                    // +0x098
    ActorHandle hActor;                                         // +0x0a4
    ACTOR_STANCE eActorStance;                                  // +0x0a8
    CombatFlagsT<int> Flags;                                    // +0x0ac
    float fCoverOffset;                                         // +0x0b0
    float fAttackOffset;                                        // +0x0b4
    unsigned char ucMinHeight;                                  // +0x0b8
    unsigned char ucMaxHeight;                                  // +0x0b9
};

namespace CombatCoverActorUtilities
{
    CombatCoverLocation* GetCoverLocation(const Actor& arActor);
    bool DodgeBehindCover(Actor& arActor);
}

class CombatUtilities
{
public:
    static bool CalculateProjectileTrajectory(const NiPoint3& arStartLocation,
                                              const NiPoint3& arVelocity, float afGravity,
                                              const NiPoint3& arTargetLocation, float afZAngle,
                                              NiPoint3& arImpactLocation);
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    uint64_t pCombatBlackboard;                      // +0x058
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
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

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
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};


// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        uint64_t uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);
    void Ascend();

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

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    const uint64_t uiContext = uiStackIndex;
    return pThread->Stack.pBuffer +
           pThread->StackFrameArray[static_cast<unsigned int>(uiContext)].Second;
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

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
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

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext& GetContext() const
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

// src: PC_PDB_2019 CombatBehaviorContextAvoidThreat  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorContextAvoidThreat
{
public:
    NiPointer<CombatThreat> spThreat;                                               // +0x000
};

class CombatPath;

// src: PC_PDB_2019 BSTSmartPointer<T,M>  (bscore/bstsmartpointer.h)
template <class T, class M>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 CombatBehaviorAvoidThreatBase  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorAvoidThreatBase
    : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat>
{
public:
    NiPointer<CombatPath> spPath;                                                   // +0x000
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>
        spInterruptedPath;                                                          // +0x008
};

// src: PC_PDB_2019 CombatBehaviorAvoidThreatCover  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorAvoidThreatCover : public CombatBehaviorAvoidThreatBase
{
public:
    void Enter();

    AITimer WaitTimer;                                                              // +0x010
};

// The time the step waits behind cover: the longer one when the actor still has to get there.
extern const float fCombatAvoidThreatCoverWaitTime_uValue_str;
extern const float fCombatAvoidThreatCoverHideWaitTime_uValue_str;

// src: PC_PDB_2019 0x1410e3900

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
        : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        spPointer.m_pObject = 0;
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer.m_pObject;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }
    ~CombatHandlePtr()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    NiPointer<T> spPointer;
    T* pPointer;
};

static __forceinline CombatHandlePtrProxy<Actor> GetAttackerProxy()
{
    CombatController* pController = CombatBehaviorAccessors::GetCombatController();
    return CombatHandlePtrProxy<Actor>(pController->spCachedAttacker.m_pObject, pController->hAttacker);
}

void CombatBehaviorAvoidThreatCover::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetAttackerProxy());
    Actor* pattacker = spattacker.pPointer;

    CombatCoverLocation* pCoverLocation = CombatCoverActorUtilities::GetCoverLocation(*pattacker);
    CombatBehaviorContextAvoidThreat& rContext = GetContext();
    if (rContext.spThreat.m_pObject && pCoverLocation)
    {
        NiPoint3 impactLocation = NiPoint3_ZERO;
        const NiPoint3 kThreatDirection = -pCoverLocation->CoverEdge.Normal;
        const float fThreatZAngle = NiPoint3_GetZAngleFromVector(&kThreatDirection);
        if (CombatUtilities::CalculateProjectileTrajectory(
                rContext.spThreat->ThreatLocation, rContext.spThreat->CachedLinearVelocity,
                rContext.spThreat->fGravity, pCoverLocation->CoverEdge.VertexArray[0],
                fThreatZAngle, impactLocation))
        {
            const bool bBlocked = pCoverLocation->CoverEdge.CheckLocationBlocked(impactLocation);
            if (bBlocked && rContext.spThreat->GetClassType() == CombatThreatProjectile_GetClassType())
            {
                CombatBehaviorThread::GetCurrentThread()->Ascend();
                return;
            }
            if (bBlocked == (rContext.spThreat->GetClassType() == CombatThreatExplosion_GetClassType()))
            {
                const bool bHiding = pattacker->State.IsHidingBehindCover();
                if (bHiding || CombatCoverActorUtilities::DodgeBehindCover(*pattacker))
                {
                    WaitTimer.Reset(bHiding ? fCombatAvoidThreatCoverHideWaitTime_uValue_str : fCombatAvoidThreatCoverWaitTime_uValue_str);
                    return;
                }
            }
        }
    }
    CombatBehaviorAccessors::Fail();
}
}   // namespace ns_CombatBehaviorAvoidThreatCover_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1410e4c40  game/ai/combat/CombatBehaviorAvoidThreat.cpp:162
namespace ns_CombatBehaviorAvoidThreat_lambda_627558ed_operator_call {
extern unsigned int CombatThreatExplosion_GetClassType_uiclassType;
extern unsigned int CombatThreatExplosion_GetClassType_local_static_guard;

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1,
    };
}

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const = 0;

    static unsigned int GenerateClassType(const char* apName);
};

class CombatThreat : public CombatObjectBase
{
public:
    unsigned int iThreatID;
    unsigned int hThreatRef_iBits;
    float ThreatLocation_x;
    float ThreatLocation_y;
    float ThreatLocation_z;
    float ThreatAngle_x;
    float ThreatAngle_y;
    float ThreatAngle_z;
    float fRadius;
    float fDamage;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    AITimeStamp kStartTimeStamp;

    AITimeStamp GetStartTime() const { return kStartTimeStamp; }
};

class CombatThreatExplosion : public CombatThreat
{
public:
    static unsigned int GetClassTypeStatic()
    {
        unsigned int uiGuard = CombatThreatExplosion_GetClassType_local_static_guard;
        if ((uiGuard & 1) == 0)
        {
            CombatThreatExplosion_GetClassType_local_static_guard = uiGuard | 1;
            CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return CombatThreatExplosion_GetClassType_uiclassType;
    }
};


// Q14: stand-in for AITimeStamp::operator float() const, which AITimeStamp.h does not declare
static inline float ToFloat(const AITimeStamp& arTimeStamp)
{
    return arTimeStamp.fTimeStamp;
}

struct lambda_627558ed2f36f2814ba651d21ffb7052
{
    NiPointer<CombatThreat>& rspTarget;
    const AITimeStamp& rkTimeStamp;

    BSContainer::ForEachResult operator()(const NiPointer<CombatThreat>& arspThreat) const;
};

// src: PC_PDB_2019 0x1410e4c40
BSContainer::ForEachResult lambda_627558ed2f36f2814ba651d21ffb7052::operator()(const NiPointer<CombatThreat>& arspThreat) const
{
    rspTarget = (arspThreat->GetClassType() == CombatThreatExplosion::GetClassTypeStatic() &&
                 !(ToFloat(arspThreat->GetStartTime()) > rkTimeStamp.fTimeStamp))
                    ? NiPointer<CombatThreat>()
                    : arspThreat;
    return rspTarget ? BSContainer::kAbort : BSContainer::kContinue;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_627558ed_operator_call

// @f4 0x1410e5550  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextAvoidThreat {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct CombatBehaviorTreeNode {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
CombatBehaviorTreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAvoidThreat(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextAvoidThreat(void* result, void* apName, void* arCondition, void* apNode)
{
    CombatBehaviorTreeNode* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAvoidThreat(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextAvoidThreat

// @f4 0x1410e5f10  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat

// @f4 0x1410e6000  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat_2(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat_2

// @f4 0x1410e63f0  game/ai/combat/CombatPathUtilities.h:56
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat {
class CombatPath;
class CombatPathingRequest;
class CombatNavmeshSearch;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0) pPtr->DeleteThis(1); }
    T* pPtr;
};

class CombatPathingRequest {
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0 (deleting-destructor style, flag 1); name is a guess
    volatile long uiRefCount;
};

template<class T>
class CombatFlagsT {
public:
    T Flags;
};



class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pSearch(0), pRequest(0), bUnknown10(false), bLargeCreature(false), bUnknown12(true), bUnknown13(false),
          bUnknown14(false) {}
    // Names from what Setup stores (guesses): +00 the search, +08 its request, +11 GetLargeCreature.
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    bool bUnknown10;                // meaning unknown
    bool bLargeCreature;
    bool bUnknown12, bUnknown13, bUnknown14;   // request flag bits, meaning unknown
};

template<class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric(const GoalPolicy& arGoalPolicy, const SearchPolicy& arSearchPolicy)
        : GoalPolicyCopy(arGoalPolicy), SearchPolicyCopy(arSearchPolicy) {}

    BSTSmartPointer<CombatPathingRequest> spRequest;   // meaning unknown
    GoalPolicy GoalPolicyCopy;
    SearchPolicy SearchPolicyCopy;
};

class CombatPathUtilities {
public:
    template<class GoalPolicy>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters);

protected:
    template<class Request, class Destination>
    static CombatPath* CreateCombatPath(Actor* apActor, const Request& arRequest, const Destination& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1410e63f0
template<class GoalPolicy>
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric<GoalPolicy, CombatPathingSearchPolicyStandard> kRequest(arGoalPolicy, CombatPathingSearchPolicyStandard());
    CombatPathDestinationNone kDestination;
    return CreateCombatPath(apActor, kRequest, kDestination, aParameters);
}

template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat>(Actor*, const CombatPathingGoalPolicyAvoidThreat&, CombatFlagsT<__int64>);
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8190  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void RequestVirtual01();
    virtual void RequestVirtual02();
    virtual void RequestVirtual03();
    virtual void RequestVirtual04();
    virtual void RequestVirtual05();
    virtual void RequestVirtual06();
    virtual void RequestVirtual07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char searchState[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;
    char searchNodes[0x50];
    int eSearchState;
};

class CombatPathingGoalPolicyAvoidThreat
{
public:
    CombatPathingGoalPolicyAvoidThreat() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch) { pSearch = apSearch; }

    CombatNavmeshSearch* pSearch;
    float fBestScore;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pTarget;
    CombatPathingRequest* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->InitializeSearch(this))
            eSearchState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> CombatNavmeshSearchAvoidThreat;

// src: PC_PDB_2019 0x1410e8190
template CombatNavmeshSearchAvoidThreat::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410eb600  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class BSPathingRequest {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            Unk00(1);
    }

    uint32_t uiRefCount;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(BSPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    BSPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct BSPathingSolution {
    uint32_t uiRefCount;                 // 0x00  reference count
};

BSPathingSolution* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(BSPathingSolution* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(BSPathingSolution* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->uiRefCount));
    }
    ~RequestRef()
    {
        BSPathingSolution* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    BSPathingSolution* request;
};

// The object whose first field the request is made for.
struct Source {
    BSPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb770  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct BSPathingSolution {
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(BSPathingSolution* object);

inline void BSPathingSolution::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    BSPathingSolution* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyAvoidThreat(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eba60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    CombatPathController* spPathController;
    int Flags;
};
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatAimController;
class CombatSuppressiveFireBehavior;
class __declspec(novtable) CombatCoveredPath : public CombatPath {
    int eInternalState;
    CombatPath* spCoveredPath;
    CombatCoverLocation* spCoverLocation;
    CombatCoverSearchResult* spCoverSearchResult;
    CombatAimController* spAimController;
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};
extern void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();
};
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};


typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410eba60
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410ebaf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    CombatPathController* spPathController;
    int Flags;
};
extern void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();
};
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};


typedef CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410ebaf0
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410ec780  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextAvoidThreat {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
// src: RTTI (class key)
class CombatBehaviorContextAvoidThreat;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextAvoidThreat...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(); }
};


// The context CombatBehaviorContextAvoidThreat behaviors run in.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatThreat;
class CombatBehaviorContextAvoidThreat : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextAvoidThreat() : object(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    CombatThreat* object;  // src: reasoned (cleared by the constructor)
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend_uint(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextAvoidThreat) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextAvoidThreat();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextAvoidThreat

// @f4 0x1410ef160  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextAvoidThreat {



template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};


class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public NiRefObject {};
class CombatThreat : public NiRefObject {};

class CombatThreatMap {
public:
    CombatThreat* GetThreat(uint32_t auiThreatID);
};

extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
class CombatSharedObject : public NiRefObject {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
class CombatBehaviorContextAvoidThreat : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatThreat> spThreat;
    __forceinline CombatBehaviorContextAvoidThreat() : spThreat() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        uint32_t uiThreatID = 0;
        apBuffer->LoadFormID(uiThreatID);
        spThreat.Set(BSTSingletonSDMBase_pinstanceS_CombatThreatMap->GetThreat(uiThreatID));
    }
};


class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1410ef160
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextAvoidThreat();
    reinterpret_cast<CombatBehaviorContextAvoidThreat*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextAvoidThreat

// @f4 0x1410ef470  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_LoadGame {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A timer of the combat AI; a new timer has not started.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};


// A smart pointer with an intrusive reference count.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 (CombatBehaviorContextAvoidThreat)

// The action base of a behavior with a context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// The base of the behaviors that avoid a threat.  src: PC_PDB_2019 CombatBehaviorAvoidThreatBase
class CombatBehaviorAvoidThreatBase : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    BSTSmartPointer<BSPathingRequest> spInterruptedPath;
};

// A behavior that dodges a threat.  src: PC_PDB_2019 CombatBehaviorDodgeThreat
class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatBehaviorAvoidThreatBase::LoadGame(apLoadGameBuffer);
        spAimController = static_cast<CombatAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        WaitTimer.LoadGame(apLoadGameBuffer);
        CheckThreatTimer.LoadGame(apLoadGameBuffer);
    }

    NiPointer<CombatAimController> spAimController;
    AITimer WaitTimer;
    AITimer CheckThreatTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1410ef470
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorDodgeThreat>();
    apThread->GetCurrentObject<CombatBehaviorDodgeThreat>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_LoadGame

// @f4 0x1410ef610  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyAvoidThreat {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyAvoidThreat(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1130  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat {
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

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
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


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1410f1130
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat
