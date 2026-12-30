// Functions of game/ai/combat/CombatBehaviorRangedBow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <atomic>
#include <windows.h>
#include <emmintrin.h>
#include "shared/BGSEquipIndex.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BehaviorThread.h"
#include "shared/ChildLink.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "shared/FixedString.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSEquipSlot.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTreeCreateContextNodeBase.h"
#include "types/BGSLoadGameBuffer.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "types/CombatBehaviorThread.h"

// @f4 0x141188350  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorRangedBow_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141188370  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorRangedBow_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorRangedBow_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1411883b0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorRangedBow_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1411883c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedBow_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorRangedBow_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorRangedBow_lambda_3917b636_operator_call

// @f4 0x141188410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedBow_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedBow_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedBow_lambda_4b841932_operator_call

// @f4 0x141188460  game/ai/combat/CombatBehaviorRangedBow.cpp:59
namespace ns_CombatBehaviorContextBow_ctor_CombatBehaviorRangedBow {
struct CombatBehaviorContextBow
{
	unsigned __int64 spAimController;
	unsigned int EquipIndex;
};
void CombatStaticBlackboard_ctor_CombatBehaviorContextBow(CombatBehaviorContextBow* apThis);

CombatBehaviorContextBow* CombatBehaviorContextBow_ctor_CombatBehaviorRangedBow(CombatBehaviorContextBow* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextBow(apThis);
	apThis->spAimController = 0;
	apThis->EquipIndex = 0xffffffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextBow_ctor_CombatBehaviorRangedBow

// @f4 0x141188490  game/ai/combat/CombatBehaviorRangedBow.cpp:65
namespace ns_CombatBehaviorContextBow_ctor_CombatInventoryItem {
class NiAVObject;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
};
class BSHandleRefObject : public NiRefObject {
public:
  void release() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *) const;
};
class Actor : public TESObjectREFR {
public:
  NiAVObject *GetFireNode(BGSEquipIndex) const;
};

class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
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
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
extern const float fCombatRangedBowAimVariance_uValue_str;
class TESAmmo;
class BGSProjectile;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(const BGSObjectInstance &);
};
class CombatInventoryItem {
public:
  struct Methods {
    void *slots[6];
    float (*GetMaxRange)(const CombatInventoryItem *);
  } *methods;
  unsigned referenceCount, itemID;
  BGSObjectInstance Item;
  float fScore;
  unsigned Flags;
  const BGSEquipSlot *Slot;
};
class CombatInventoryItemRanged : public CombatInventoryItem {
public:
  TESAmmo *QAmmo() const;
};
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kBowPriority = 4 };
  char targetingState[0x20];
  unsigned uiOwnerID, Flags;
  void SetOwnerID(const BGSObjectInstance &item, BGSEquipIndex equip) {
    uiOwnerID = (item.pObject ? item.pObject->iFormID << 8 : 0) | equip.index;
  }
  struct Timer {
    float fStartTime, fTargetTime;
    bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  } UpdateTimer;
};
class CombatProjectileAimController : public CombatAimController {
public:
  char projectileData[0x74];
  float fAimVariance;
  char fireNodeState[0x18];
  CombatProjectileAimController(CombatController *, BGSProjectile *, const BGSObjectInstance &,
                                NiAVObject *, float, PRIORITY);
  void *operator new(size_t, void *memory) { return memory; }
  void operator delete(void *, void *) {}
  struct Methods {
    void *preceding[13];
    void (*Update)(CombatProjectileAimController *);
  };
  void release() { DecRefCount(); }
  void Update() { (*reinterpret_cast<Methods **>(this))->Update(this); }
  bool CanUpdate() const {
    return (static_cast<unsigned char>(~static_cast<unsigned char>(Flags >> 1)) & 1) != 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const;
};
class CombatBehaviorContextBow;
class CombatBehaviorContextBase;
template <class Context, class Base> class CombatBehaviorStaticBlackboardBase {};
template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<
          CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase>> {};
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow> {
public:
  NiPointer<CombatProjectileAimController> spAimController;
  BGSEquipIndex EquipIndex;
  CombatBehaviorContextBow(const CombatInventoryItem *) throw();
};

// src: PC_PDB_2019 0x141188490
CombatBehaviorContextBow::CombatBehaviorContextBow(const CombatInventoryItem *apEquippedItem) throw() {

  CombatController *combat = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(combat->spCachedAttacker, ActorHandle(combat->hAttacker)));

  BGSObjectInstance item(apEquippedItem->Item);
  TBO_InstanceData *retainedData = item.spInstanceData;
  if (retainedData && !_InterlockedDecrement(&retainedData->refs))
    delete retainedData;
  Actor *attacker = spattacker.actor;
  TESObjectWEAP::InstanceData *instanceData =
      static_cast<TESObjectWEAP::InstanceData *>(item.spInstanceData);
  EquipIndex = attacker->GetEquipIndex(apEquippedItem->Slot);
  TESAmmo *ammo = static_cast<const CombatInventoryItemRanged *>(apEquippedItem)->QAmmo();
  BGSProjectile *projectile =
      static_cast<TESObjectWEAP *>(item.pObject)->GetProjectile(ammo, instanceData);
  if (ammo && projectile) {
    void *memory = MemoryManager::Instance().Allocate(sizeof(CombatProjectileAimController), 0, false);
    CombatProjectileAimController *controller;
    if (memory) {
      CombatController *owner = CombatBehaviorController_pCurrentThread->pController->pCombatController;
      BGSEquipIndex index = EquipIndex;
      float range = apEquippedItem->methods->GetMaxRange(apEquippedItem);
      NiAVObject *fireNode = attacker->GetFireNode(index);
      controller = new (memory) CombatProjectileAimController(owner, projectile, item, fireNode, range,
                                                              CombatAimController::kBowPriority);
    } else
      controller = 0;
    spAimController.Set(controller);
    CombatProjectileAimController *aim = spAimController.ptr;
    aim->SetOwnerID(item, EquipIndex);
    spAimController.ptr->fAimVariance = fCombatRangedBowAimVariance_uValue_str;
    if (spAimController.ptr->UpdateTimer.Expired() && spAimController.ptr->CanUpdate())
      spAimController.ptr->Update();
  }
}
}   // namespace ns_CombatBehaviorContextBow_ctor_CombatInventoryItem

// @f4 0x1411889b0  game/ai/combat/CombatBehaviorRangedBow.cpp:115
namespace ns_CombatBehaviorContextBow_ReleaseBow {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorController
{
    char cData[0x68];
    CombatController* pCombatController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorController* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread


namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_RELEASE_BOW = 10
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController::StartFiring)
class CombatProjectileAimController
{
public:
    void StartFiring() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    bool ReleaseBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Plays the attacker's bow release and, when it plays, starts the aim controller firing.
// src: PC_PDB_2019 0x1411889b0
bool CombatBehaviorContextBow::ReleaseBow()
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pCombatController->GetAttacker());
    const bool bReleased = CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_RELEASE_BOW, EquipIndex);
    if (bReleased && spAimController)
        spAimController->StartFiring();
    return bReleased;
}
}   // namespace ns_CombatBehaviorContextBow_ReleaseBow

// @f4 0x141188ab0  game/ai/combat/CombatBehaviorRangedBow.cpp:126
namespace ns_CombatBehaviorContextBow_LowerBow {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};



class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (ATTACK_STATE_ENUM; the bow states assumed)
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_BOW_ATTACHED = 8,
    ATTACK_STATE_BOW_DRAWN = 9,
    ATTACK_STATE_BOW_RELEASING = 10
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    __declspec(noalias) ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorController
{
    char cData[0x68];
    CombatController* pCombatController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorController* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_LOWER_BOW = 11
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController: its flags at 0x34)
class CombatProjectileAimController
{
public:
    // Stops drawing and firing.
    void StopFiring() { uiFlags &= ~0x140u; }

    char cData[0x34];
    unsigned int uiFlags;   // 0x34
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    void LowerBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Stops the aim controller drawing and firing, and lowers the attacker's bow while it is drawn.
// src: PC_PDB_2019 0x141188ab0
void CombatBehaviorContextBow::LowerBow()
{
    if (spAimController)
        spAimController->StopFiring();
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pCombatController->GetAttacker());
    if (spattacker.pActor)
    {
        const ATTACK_STATE_ENUM eState = spattacker->GetAttackState(EquipIndex);
        if (eState >= ATTACK_STATE_BOW_ATTACHED && eState <= ATTACK_STATE_BOW_RELEASING)
            CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_LOWER_BOW, EquipIndex);
    }
}
}   // namespace ns_CombatBehaviorContextBow_LowerBow

// @f4 0x141188bf0  game/ai/combat/CombatBehaviorRangedBow.cpp:156
// CombatBehaviorContextBow_SaveGame: saves the record: the base part, the member at +8, then registers the object
// at +0 with the stream.

struct SaveStream
{
    void CombatObjectT_Save_CombatObject(void* a_object);
};

struct SavedMember
{
    void BGSEquipIndex_SaveGame(SaveStream* a_stream);
};

struct SavedRecord
{
    void CombatBehaviorContextBow_SaveGame(SaveStream* a_stream);
    void CombatStaticBlackboard_SaveGame_CombatBehaviorContextBow(SaveStream* a_stream);

    void* object;
    SavedMember member;
};

void SavedRecord::CombatBehaviorContextBow_SaveGame(SaveStream* a_stream)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextBow(a_stream);
    member.BGSEquipIndex_SaveGame(a_stream);
    a_stream->CombatObjectT_Save_CombatObject(object);
}

// @f4 0x141188c30  game/ai/combat/CombatBehaviorRangedBow.cpp:167
namespace ns_CombatBehaviorContextBow_LoadGame {


class BGSLoadGameBuffer;

// src: symbol map (the callee's real name and signature)
void LoadFourByteField(unsigned int& a_field, BGSLoadGameBuffer* a_buffer);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer* a_buffer);

class CombatBehaviorContextBow;

void CombatStaticBlackboard_LoadGame_CombatBehaviorContextBow(CombatBehaviorContextBow* a_object, BGSLoadGameBuffer* a_buffer);

// Loads the first part through CombatStaticBlackboard_LoadGame_CombatBehaviorContextBow, then the four-byte field at +8 and the object pointer at +0.
class CombatBehaviorContextBow
{
public:
	void CombatBehaviorContextBow_LoadGame(BGSLoadGameBuffer* a_buffer);

	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           EquipIndex;   // 08
};

void CombatBehaviorContextBow::CombatBehaviorContextBow_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
	CombatStaticBlackboard_LoadGame_CombatBehaviorContextBow(this, apLoadGameBuffer);
	LoadFourByteField(EquipIndex, apLoadGameBuffer);
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorContextBow_LoadGame

// @f4 0x1411891d0  game/ai/combat/CombatBehaviorRangedBow.cpp:250
void AITimer_SaveGame(void* apThis);
void AITimeStamp_SaveGame(void* apThis, void* apArg);

void CombatBehaviorBowAttack_SaveGame(char* apThis, void* apArg)
{
	AITimer_SaveGame(apThis);
	AITimeStamp_SaveGame(apThis + 8, apArg);
}

// @f4 0x141189210  game/ai/combat/CombatBehaviorRangedBow.cpp:260
namespace ns_CombatBehaviorBowAttack_LoadGame {
class BGSLoadFormBuffer;
void AITimer_LoadGame(void* apThis);
void AITimeStamp_LoadGame(void* apThis, void* apArg);

void CombatBehaviorBowAttack_LoadGame(char* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
	AITimer_LoadGame(apThis);
	AITimeStamp_LoadGame(apThis + 8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorBowAttack_LoadGame

// @f4 0x141189250  game/ai/combat/CombatBehaviorRangedBow.cpp:41
namespace ns_CombatBehaviorTreeBow_Initialize {
struct BehaviorTree;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(const Actor*); Attacker attacker; };
struct RandomExpression { bool (*test)(float); ChanceExpression input; };
struct RandomNode : TreeNode { RandomExpression chance; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool RandomBoolChance(float chance);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
float CombatAIFormulas_CalcRangedBowAttackChance(const Actor*);
extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextBow;

void CombatBehaviorTreeBow_Initialize(BehaviorTree* tree)
{
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration = 0.25f;
        idle = storage;
    } else {
        idle = 0;
    }
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable;
        attack = storage;
    } else {
        attack = 0;
    }
    ChanceExpression chance;
    chance.evaluate = CombatAIFormulas_CalcRangedBowAttackChance;
    RandomExpression condition = { RandomBoolChance, chance };
    RandomNode* random;
    if (RandomNode* storage = AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->chance = condition;
        storage->enabled = true;
        random = storage;
    } else {
        random = 0;
    }
    char label[260];
    FormatTextBuffer(label, sizeof(label), "RandomNode - %s", "Bow Attack");
    FixedString labelText;
    BSFixedString_operator_assign_2(&random->name, BSFixedString_ctor_char(&labelText, label));
    BSFixedString_dtor(&labelText);
    CombatBehaviorTreeNode_AddChild(random, attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch, "Bow Attack", attack);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat = storage;
    } else {
        repeat = 0;
    }
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextBow;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* children = CombatBehaviorTree_TreeBuilder_operator_comma(&attackBranch, CombatBehaviorTree_AddNode(&idleBranch, "Bow Attack Idle", idle));
    TreeBranch selectorBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&selectorBranch, "Bow Attack Selector", selector), children);
    TreeBranch repeatBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&repeatBranch, "Bow Attack Repeat", repeat), children);
    TreeBranch contextBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&contextBranch, "Bow Context", context), children);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    attackBranch.Release();
    idleBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeBow_Initialize

// @f4 0x1411896a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedBow_lambda_5a2f7457_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorRangedBow_lambda_5a2f7457_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorRangedBow_lambda_5a2f7457_operator_call

// @f4 0x141189720  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedBow_lambda_9bf9851b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorRangedBow_lambda_9bf9851b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorRangedBow_lambda_9bf9851b_operator_call

// @f4 0x1411897a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedBow_lambda_aec62c08_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorRangedBow_lambda_aec62c08_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorRangedBow_lambda_aec62c08_operator_call

// @f4 0x141189830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedBow_lambda_479bae0f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorRangedBow_lambda_479bae0f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedBow_lambda_479bae0f_operator_call

// @f4 0x141189850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedBow_lambda_479bae0f_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatBehaviorRangedBow_lambda_479bae0f_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedBow_lambda_479bae0f_helper_func_cdecl

// @f4 0x1411898a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedBow_lambda_66ab848d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedBow_lambda_66ab848d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedBow_lambda_66ab848d_operator_call

// @f4 0x1411898f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedBow_lambda_66ab848d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedBow_lambda_66ab848d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedBow_lambda_66ab848d_helper_func_cdecl

// @f4 0x141189950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedBow_lambda_32e2ed41_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedBow_lambda_32e2ed41_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedBow_lambda_32e2ed41_operator_call

// @f4 0x1411899a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedBow_lambda_32e2ed41_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedBow_lambda_32e2ed41_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedBow_lambda_32e2ed41_helper_func_cdecl

// @f4 0x141189a00  game/ai/combat/CombatBehaviorStack.inl:74
struct ScrapBuffer;

struct BufferSlot {
    ScrapBuffer* buffer;
    uint32_t offset;
};

struct NearestEntry {
    __forceinline NearestEntry() : x(-3.402823466e+38f), y(-3.402823466e+38f), z(-3.402823466e+38f) {}

    float x;
    float y;
    float z;
};

struct ScrapBuffer {
    BufferSlot CombatBehaviorStack_Allocate_CombatBehaviorBowAttack();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a point at -FLT_MAX and returns where it was placed.
BufferSlot ScrapBuffer::CombatBehaviorStack_Allocate_CombatBehaviorBowAttack() {
    uint32_t newSize = size + sizeof(NearestEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferSlot slot;
    slot.buffer = this;
    slot.offset = size;
    size = newSize;
    new (data + slot.offset) NearestEntry();
    return slot;
}

// @f4 0x141189a60  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBow {
uint64_t BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor_CombatBehaviorContextBow(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorContextBow(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor_CombatBehaviorContextBow((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = 0xffffffffu;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBow

// @f4 0x141189ae0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBow_CombatInventoryItem {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    Ret CombatBehaviorStack_Allocate_CombatBehaviorContextBow_NiPointer(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(CombatBehaviorStack* b) throw();
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* b, uint32_t size) throw();
void CombatBehaviorContextBow_ctor_CombatInventoryItem(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorContextBow_NiPointer(Callback* arData1)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x10) + this->uiSize;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->uiSize;
    this->uiSize = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->pBuffer + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = arData1->fn(item);
        CombatBehaviorContextBow_ctor_CombatInventoryItem(ptr, *res);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBow_CombatInventoryItem

// @f4 0x141189ba0  game/ai/combat/CombatBehaviorTree.inl:195
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextBow {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextBow;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorContextBow(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextBow;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextBow

// @f4 0x141189c20  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBowAttack {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBowAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBowAttack

// @f4 0x141189ca0  game/ai/combat/CombatBehaviorStack.inl:138
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(void* self);
extern "C" void CombatBehaviorContextBow_dtor(void* ptr);

extern "C" void CombatBehaviorStack_Deallocate_CombatBehaviorContextBow(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x10;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    CombatBehaviorContextBow_dtor(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}

// @f4 0x141189d70  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBow {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();

unsigned int CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBow()
{
	Result0* combatBehaviorContextBow = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();
	return ((combatBehaviorContextBow->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBow

// @f4 0x141189d90  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBow {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();

unsigned int CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBow()
{
	Result0* combatBehaviorContextBow = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();
	return ((combatBehaviorContextBow->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBow

// @f4 0x141189dc0
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextBow(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextBow_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextBow(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_ctor

// @f4 0x141189de0
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextBow {
void CombatStaticBlackboard_ctor_CombatBehaviorContextBow(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextBow(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextBow(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextBow

// @f4 0x141189e00  game/ai/combat/CombatBehaviorTreeNode.h:351
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextBow {
// Base constructor, declared by address like the rest of the engine's unmodelled functions.
extern "C" void CombatBehaviorTreeNode_ctor(void* self, void* arg);

// vftable of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, ...> (src: RTTI symbol).
extern "C" char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextBow;

// CombatBehaviorTreeCreateContextNode1 instance layout (src: RTTI / this function's stores).
struct ContextNode {
    void* vfptr;      // +0x00
    int unk08;        // +0x08
    int unk0C;        // +0x0c
    int unk10;        // +0x10
    int unk14;        // +0x14
    int unk18;        // +0x18
    int unk1C;        // +0x1c
    int unk20;        // +0x20
    int unk24;        // +0x24
    void* context;    // +0x28
};

// Constructor: runs the base constructor, installs the derived vftable and copies the context pointer.
ContextNode* CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextBow(ContextNode* self, void** arData1) {
    CombatBehaviorTreeNode_ctor(self, arData1);
    self->vfptr = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextBow;
    self->context = *arData1;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextBow

// @f4 0x141189e40
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor

// @f4 0x141189e70
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor

// @f4 0x141189ea0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor

// @f4 0x141189ed0  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextBow {
struct QueryResult {
    void** entries;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint32_t byteCount;
};

struct QueryItem {
    virtual void fn0() {}
    virtual void GetObjectSize() {}
    virtual void fn2() {}
    virtual void apply(void* base) {}
    uint64_t Name_pData;
    uint32_t offset;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t buffer;
};

QueryResult* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(Target* self);


Target* CombatStaticBlackboard_ctor_CombatBehaviorContextBow(Target* self)
{
    QueryResult* result = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(self);
    if (result->count != 0) {
        memset(&self->buffer, 0, result->byteCount);
        for (uint32_t i = 0; i < result->count; ++i) {
            QueryItem* item = static_cast<QueryItem*>(result->entries[i]);
            item->apply(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + item->offset));
        }
    }
    return self;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextBow

// @f4 0x141189f50
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextBow {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextBow(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextBow

// @f4 0x141189f90  game/ai/combat/CombatBehaviorRangedBow.cpp:35
namespace ns_CombatBehaviorTreeBow_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const CombatBehaviorTreeBow_vftable[];
// tree name "Bow"
extern const char str_Bow[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Bow": constructor of CombatBehaviorTreeBow
CombatBehaviorTreeBow* ConstructCombatBehaviorTreeBow(CombatBehaviorTreeBow* tree)
{
    CombatBehaviorTree_ctor(tree, str_Bow);
    tree->vtable = CombatBehaviorTreeBow_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeBow_ctor

// @f4 0x141189fd0
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(void* object);

void CombatBehaviorContext_CombatBehaviorContextBow_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_dtor

// @f4 0x14118a030
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextBow {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextBow(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextBow

// @f4 0x14118a0d0  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextBow {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextBow(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextBow

// @f4 0x14118a130
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextBow {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextBow();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextBow()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextBow

// @f4 0x14118a1f0
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextBow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextBow@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextBow

// @f4 0x14118a250
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextBow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextBow

// @f4 0x14118a2b0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBowAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBowAttack

// @f4 0x14118a310
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBowAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBowAttack

// @f4 0x14118a370
namespace ns_CombatBehaviorContextBow_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextBow_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextBow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextBow_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextBow_scalar_deleting_dtor

// @f4 0x14118a3d0  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Abort {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_CombatBehaviorContextBow_Abort();
    void CombatBehaviorContext_CombatBehaviorContextBow_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_CombatBehaviorContextBow_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_CombatBehaviorContextBow_Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Abort

// @f4 0x14118a440  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextBow_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextBow_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort

// @f4 0x14118a450  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Abort

// @f4 0x14118a480  game/ai/combat/CombatBlackboard.inl:697
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextBow(Obj* self, int a) { memset_2(self->m_arr, 0, a); }

// @f4 0x14118a490  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextBow()
{
}

// @f4 0x14118a4a0  game/ai/combat/CombatBehaviorContext.h:54
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextBow_Enter()
{
}

// @f4 0x14118a4b0  game/ai/combat/CombatBehaviorTreeNode.inl:379
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextBow {
struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct IndexPair
{
    uint32_t first;
    uint32_t second;
};

struct CombatBehaviorThread;

struct Object
{
    CombatBehaviorThread* owner;
    IndexPair index;
};

struct Local
{
    uint64_t unk00;
    IndexPair pair;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint64_t unk10;
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;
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
    uint32_t StackFrameArray_iSize;
    uint32_t unk11c;
    uint64_t unk120;
    CombatBehaviorThread* ContextPtr_pThread;
    IndexPair index;
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint32_t eStatus;
};

void CombatBehaviorStack_Allocate_CombatBehaviorContextBow_NiPointer(CombatBehaviorThread* context, void* out, uint64_t* source);
void CombatBehaviorStack_CheckBuffer(void*,uint32_t);
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* context, int unused);

void CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextBow(Source* source, CombatBehaviorThread* apThread)
{
    Local pcontextPtr;
    CombatBehaviorStack_Allocate_CombatBehaviorContextBow_NiPointer(apThread, &pcontextPtr, &source->unk28);

    uint32_t newOffset = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = (&apThread->Stack_uiSize)[0];
    apThread->Stack_uiSize = newOffset;

    Object* pair = (Object*)((&apThread->Stack_pBuffer)[0] + oldOffset);
    pair->owner = apThread->ContextPtr_pThread;
    pair->index = apThread->index;

    uint32_t count = apThread->StackFrameArray_iSize;
    apThread->ContextPtr_pThread = apThread;
    pcontextPtr.pair.first = count - 1;
    apThread->index = pcontextPtr.pair;

    if (apThread->eStatus != ::CombatBehaviorThread::FAILED)
        CombatBehaviorThread_Descend_uint(apThread, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextBow

// @f4 0x14118a660  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextBow {
// src: PDB 1.10.155 - CombatBehaviorThread and its nested stack/context types
struct CombatBehaviorThread;

struct ObjectPtr
{
    CombatBehaviorThread* pThread; // 0x0
    uint32_t uiStackIndex;         // 0x8
};


struct CombatBehaviorThread
{
    CombatBehaviorStack stack;    // 0x000
    char stackFrameArray[0x108];  // 0x010
    uint32_t frameCount;          // 0x118
    uint32_t uiStackPosition;     // 0x11c
    char pad120[8];               // 0x120
    ObjectPtr contextPtr;         // 0x128
    char pad138[0x10];            // 0x138
    uint32_t eStatus;             // 0x148
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);     // CheckBuffer
extern "C" void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* thread, int childIndex);  // Descend

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::EnterContext  // src: PDB 1.10.155
extern "C" void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextBow(void* /*this*/, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->stack, newSize);

    uint32_t oldSize = apThread->stack.uiSize;
    apThread->stack.uiSize = newSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    ObjectPtr* dest = reinterpret_cast<ObjectPtr*>(reinterpret_cast<char*>(apThread->stack.pBuffer) + oldSize);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    dest->pThread = apThread->contextPtr.pThread;
    *reinterpret_cast<uint64_t*>(&dest->uiStackIndex) = *reinterpret_cast<uint64_t*>(&apThread->contextPtr.uiStackIndex);

    uint32_t frameIndex = apThread->frameCount - 1;
    ObjectPtr newContext;
    newContext.pThread = apThread;
    newContext.uiStackIndex = frameIndex;
    apThread->contextPtr = newContext;

    if (apThread->eStatus != ::CombatBehaviorThread::FAILED)
        CombatBehaviorThread_Descend_uint(apThread, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextBow

// @f4 0x14118a6f0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Exit {

class CombatBehaviorContextBow
{
public:
    ~CombatBehaviorContextBow();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};


template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 16;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct LocalStackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    LocalStackFrameArray StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};


template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14118a6f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextBow>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Exit

// @f4 0x14118a770  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Exit {
class CombatBehaviorBowAttack;
extern void CombatBehaviorContextBow_LowerBow(CombatBehaviorBowAttack*);


struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct ObjectPtr {
    BehaviorFrames* pThread;
    unsigned uiStackIndex;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    ObjectPtr current;
    ObjectPtr GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorBowAttack {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14118a770
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Exit(CombatBehaviorThread* apThread) const {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.pThread;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    CombatBehaviorContextBow_LowerBow(reinterpret_cast<CombatBehaviorBowAttack*>(frames->stack.pBuffer + entries[current.uiStackIndex].stackOffset));
    apThread->stack.uiSize -= sizeof(CombatBehaviorBowAttack);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Exit

// @f4 0x14118a7d0  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextBow_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Fail

// @f4 0x14118a840  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextBow {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextBow(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextBow

// @f4 0x14118a900  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetClassType

// @f4 0x14118aa00  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextBow {
struct Data {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextBow(void* object)
{
    return BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(object)->value;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextBow

// @f4 0x14118aa20  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_GetObjectExtraSize {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();

unsigned int CombatBehaviorContext_CombatBehaviorContextBow_GetObjectExtraSize()
{
	Result0* combatBehaviorContextBow = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();
	return (combatBehaviorContextBow->u18 + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_GetObjectExtraSize

// @f4 0x14118aa40  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBowAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetType

// @f4 0x14118abc0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Member8_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x8];
	Member8_Blob2 k8;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void AITimer_LoadGame(Blob2*, unsigned __int64);
void AITimeStamp_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_LoadGame(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0xc;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	Blob1* v2 = (Blob1*)(apThread->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 0xff7fffff;
	v2->u4 = 0xff7fffff;
	v2->u8 = 0xff7fffff;
	}
	Blob2* u1202 = (Blob2*)(apThread->u0 + (unsigned __int64)apThread->u120);
	AITimer_LoadGame(u1202, apLoadGameBuffer);
	AITimeStamp_LoadGame(&u1202->k8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_LoadGame

// @f4 0x14118ac40  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextBow {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextBow(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextBow(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextBow

// @f4 0x14118ad70  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextBow {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextBow();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextBow;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextBow;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextBow;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextBow;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextBow, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextBow;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextBow & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextBow |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextBow.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextBow);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextBow = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextBow;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextBow

// @f4 0x14118ae60  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_SaveGame {
uint64_t CombatStaticBlackboard_SaveGame_CombatBehaviorContextBow(uint64_t, uint64_t);
uint64_t BGSEquipIndex_SaveGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_SaveGame(uint64_t self, uint64_t apThread, uint64_t apSaveGameBuffer)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apThread);
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextBow((static_cast<uint64_t>(value1) + value2), apSaveGameBuffer);
    BGSEquipIndex_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, apSaveGameBuffer);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    return CombatObjectT_Save_CombatObject(apSaveGameBuffer, value5);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_SaveGame

// @f4 0x14118aeb0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_SaveGame {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)



// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBowAttack {
public:
    AITimer aiTimer00;
    AITimeStamp aiTimeStamp08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorBowAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorBowAttack* object = apThread->GetObject<CombatBehaviorBowAttack>();
    object->aiTimer00.SaveGame(apSaveGameBuffer);
    object->aiTimeStamp08.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_SaveGame

// @f4 0x14118aef0  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextBow {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextBow(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextBow

// @f4 0x14118afc0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBowAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update(BehaviorThread* apThread)
{
    CombatBehaviorBowAttack_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update

// @f4 0x14118afd0  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextBow {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Bow_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextBow

// @f4 0x14118b000  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate

// @f4 0x14118b010  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Validate {
class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Validate

// @f4 0x142abee80  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow);
}

// @f4 0x142abeeb0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedBow()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abeec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow

// @f4 0x142abeed0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedBow {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedBow();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedBow()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedBow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedBow

// @f4 0x142abeee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow

// @f4 0x142abeef0  game/ai/combat/CombatBehaviorRangedBow.cpp:55
namespace ns_init_BowTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeBow BowTree;
// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const CombatBehaviorTreeBow_vftable[];
// tree name "Bow"
extern const char str_Bow[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_BowTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Bow": dynamic initializer of the global CombatBehaviorTreeBow
void InitCombatBehaviorTreeBow()
{
    CombatBehaviorTree_ctor(&BowTree, str_Bow);
    BowTree.vtable = CombatBehaviorTreeBow_vftable;
    atexit_atonexit(atexit_BowTree);
}
}   // namespace ns_init_BowTree

// @f4 0x142abef30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorRangedBow {
extern float DEG_1_CombatBehaviorRangedBow;
extern float DEG_15_CombatBehaviorRangedBow;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorRangedBow()
{
    DEG_15_CombatBehaviorRangedBow = DEG_1_CombatBehaviorRangedBow * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorRangedBow

// @f4 0x142abef50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorRangedBow {
extern float DEG_TO_RAD_CombatBehaviorRangedBow;
extern float DEG_1_CombatBehaviorRangedBow;

void init_DEG_1_CombatBehaviorRangedBow()
{
    DEG_1_CombatBehaviorRangedBow = DEG_TO_RAD_CombatBehaviorRangedBow;
}
}   // namespace ns_init_DEG_1_CombatBehaviorRangedBow

// @f4 0x142abef70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorRangedBow[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedBow()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorRangedBow, 0);
}

// @f4 0x142abef80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedBow {
extern float fHk2BSScaleSC_CombatBehaviorRangedBow;
extern float fBS2HkScaleSC_CombatBehaviorRangedBow;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedBow()
{
    fBS2HkScaleSC_CombatBehaviorRangedBow = 1.0f / fHk2BSScaleSC_CombatBehaviorRangedBow;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedBow

// @f4 0x142abefa0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow {
extern float DEG_15_CombatBehaviorRangedBow;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow = DEG_15_CombatBehaviorRangedBow;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow

// @f4 0x142abefc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedBow {
extern float DEG_1_CombatBehaviorRangedBow;
extern float fSmallAngleS_CombatBehaviorRangedBow;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedBow()
{
    fSmallAngleS_CombatBehaviorRangedBow = DEG_1_CombatBehaviorRangedBow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedBow

// @f4 0x142abefe0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedBow {
extern float DEG_1_CombatBehaviorRangedBow;
extern float fSmallAngleSpeedS_CombatBehaviorRangedBow;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedBow()
{
    fSmallAngleSpeedS_CombatBehaviorRangedBow = DEG_1_CombatBehaviorRangedBow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedBow

// @f4 0x142abf000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedBow {
extern float fBS2HkScaleSC_CombatBehaviorRangedBow;
extern float vBS2HkScaleSC_CombatBehaviorRangedBow;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedBow;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedBow;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedBow()
{
	vBS2HkScaleSC_CombatBehaviorRangedBow = fBS2HkScaleSC_CombatBehaviorRangedBow;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedBow = fBS2HkScaleSC_CombatBehaviorRangedBow;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedBow = fBS2HkScaleSC_CombatBehaviorRangedBow;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedBow

// @f4 0x142abf030  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedBow {
extern float fHk2BSScaleSC_CombatBehaviorRangedBow;
extern float vHk2BSScaleSC_CombatBehaviorRangedBow;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedBow;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedBow;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedBow()
{
	vHk2BSScaleSC_CombatBehaviorRangedBow = fHk2BSScaleSC_CombatBehaviorRangedBow;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedBow = fHk2BSScaleSC_CombatBehaviorRangedBow;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedBow = fHk2BSScaleSC_CombatBehaviorRangedBow;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedBow

// @f4 0x142bece60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow

// @f4 0x142becec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedBow

// @f4 0x142beced0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedBow()
{
}

// @f4 0x142becee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedBow

// @f4 0x142becef0
namespace ns_atexit_BowTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BowTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_BowTree() { CombatBehaviorTree_dtor(&BowTree); }
}   // namespace ns_atexit_BowTree

// @f4 0x142becf00
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextBow {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextBow;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextBow()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextBow.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextBow, 0, BSTSingletonImplicit_instance_CombatBehaviorContextBow.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextBow.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextBow.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextBow.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextBow.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextBow

// @f4 0x142becf60
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBowAttack
