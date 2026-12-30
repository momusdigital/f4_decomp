// Functions of shared/ai/BGSProcedureEat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/BGSInventoryItem.h"
#include "types/TESContainer.h"
#include "types/BGSEquipSlot.h"
#include "types/TESPackage.h"
#include "enums/DEFAULT_OBJECT.h"

// @f4 0x1406cbc20  shared/ai/BGSProcedureEat.cpp:108
namespace ns_BGSProcedureEat_Process {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};


// src: PC_PDB_2019 (TESBoundObject: a TESForm at 0; its members are not used here)
class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: PC_PDB_2019 (OBJ_REFR data at c0: the angle, the location, then the base object at e0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t pad30[0xe0 - 0x30];
    TESBoundObject* pObjectReference;   // e0  (data.objectReference)
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d8e180
    TESBoundObject* GetBestFoodItem() const;
    // src: PC_PDB_2019 0x140db8920 (Actor::GetProcessLevel; its decorated name is not in the symbol map)
    int GetProcessLevel() const;
};


// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >: the object
// a handle names, looked up when it is built)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<typename Interface::ObjectType>& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PC_PDB_2019 (AITargetContext: the actor and the second process parameter)
class AITargetContext
{
public:
    AITargetContext(Actor* apActor, void* apTargetRef) : pActor(apActor), pTargetRef(apTargetRef) {}

    Actor* pActor;          // 00
    void* pTargetRef;       // 08  src: reasoned name
};

// src: PC_PDB_2019 (PACK_TARG_TYPE; only the values used here)
enum PACK_TARG_TYPE
{
    PACK_TARG_TYPE_FORM = 1,            // src: reasoned names
    PACK_TARG_TYPE_OBJECT_TYPE = 2,
    PACK_TARG_TYPE_SELF_FOOD = 6
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_TYPE_NONE = 0
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: PC_PDB_2019 0x1407293f0
    BSPointerHandle<TESObjectREFR> GetRef(AITargetContext& arContext) const;
    // src: PC_PDB_2019 0x140729520
    PACK_TARG_TYPE GetTargType() const;
    // src: PC_PDB_2019 0x140729550
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    // src: PC_PDB_2019 0x140729530 (the target's form; its decorated name is not in the symbol map)
    TESForm* GetTargObject() const;
};

// src: reasoned layout (the package data a procedure parameter reads: a target at 10, a flag byte at 08)
class BGSPackageDataBase
{
public:
    virtual ~BGSPackageDataBase();

    // src: reasoned name (bit 1 of the flags)
    bool GetFlag() const { return (ucFlags >> 1) & 1; }

    // src: reasoned name (the package target the data holds)
    PackageTarget* GetTarget() const { return pTarget; }

    uint8_t ucFlags;                    // 08
    uint8_t pad09[7];
    PackageTarget* pTarget;             // 10
};

// src: PC_PDB_2019 (BGSProcessParams: the actor at 00, the package's data list at 10)
class BGSProcessParams
{
public:
    Actor* pActor;                      // 00
    void* pTargetRef;                   // 08  src: reasoned name
    void* pDataList;                    // 10  src: reasoned name
};

class BGSProcessContext;

// src: PC_PDB_2019 (BGSProcedureEatExecState: the food at 08, its object type at 10, the flag at 15)
class BGSProcedureEatExecState : public IProcedureTreeExecState
{
    friend class BGSProcedureEat;

public:

protected:
    // src: PC_PDB_2019 0x1406cc180
    void ProcessHigh(BGSProcessContext& arContext);

public:
    TESBoundObject* pFoodObject;        // 08  src: reasoned names
    PACKAGE_OBJECT_TYPE eObjectType;    // 10
    uint8_t pad14;                      // 14
    bool bEatAllowed;                   // 15
};

// src: PC_PDB_2019 (BGSProcessContext)
class BGSProcessContext
{
public:
    // src: PC_PDB_2019 0x1407170e0
    void SetNodeSucceeded();
    // src: PC_PDB_2019 0x140717100
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureBase::ParameterArray)
class ParameterArray
{
public:
    // src: PC_PDB_2019 0x1406c09e0 (BGSProcedureBase::ParameterArray::GetParam; its decorated name is not in the map)
    BGSPackageDataBase* GetParam(uint32_t auiIndex, void* apDataList) const;

    void* pParams;
};

// src: PC_PDB_2019 (BGSProcedureEat, 0x38 bytes; the parameter array at 08)
class BGSProcedureEat
{
public:
    virtual ~BGSProcedureEat();
    virtual void Process(BGSProcessContext& arContext) const;

    ParameterArray Parameters;          // 08
};

// src: PC_PDB_2019 0x1406cbc20
void BGSProcedureEat::Process(BGSProcessContext& arContext) const
{
    BGSProcedureEatExecState& rExecState = static_cast<BGSProcedureEatExecState&>(arContext.rExecState);
    if (!rExecState.pFoodObject && !rExecState.eObjectType) {
        void* pDataList = arContext.rParams.pDataList;
        BGSPackageDataBase* pTargetData = Parameters.GetParam(0, pDataList);
        PackageTarget* pTarget = pTargetData ? pTargetData->GetTarget() : 0;
        switch (pTarget ? pTarget->GetTargType() : -1) {
        case PACK_TARG_TYPE_FORM: {
            TESForm* pForm = pTarget->GetTargObject();
            if (pForm && pForm->IsBoundObject())
                rExecState.pFoodObject = static_cast<TESBoundObject*>(pForm);
            break;
        }
        case PACK_TARG_TYPE_OBJECT_TYPE:
            rExecState.eObjectType = pTarget->GetTargObjectType();
            break;
        case PACK_TARG_TYPE_SELF_FOOD: {
            Actor* pActor = arContext.rParams.pActor;
            rExecState.pFoodObject = pActor->GetBestFoodItem();
            break;
        }
        default:
            if (pTarget) {
                AITargetContext targetContext(arContext.rParams.pActor, arContext.rParams.pTargetRef);
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfoodRef(pTarget->GetRef(targetContext));
                if (spfoodRef)
                    rExecState.pFoodObject = spfoodRef->pObjectReference;
            }
            break;
        }
        if (!rExecState.pFoodObject && !rExecState.eObjectType) {
            arContext.SetNodeFailed();
            return;
        }
    }
    void* pDataList = arContext.rParams.pDataList;
    BGSPackageDataBase* pAllowData = Parameters.GetParam(1, pDataList);
    rExecState.bEatAllowed = pAllowData ? pAllowData->GetFlag() : true;
    Actor* pActor = arContext.rParams.pActor;
    const int iLevel = pActor->GetProcessLevel();
    if (iLevel >= 0) {
        if (iLevel > 1) {
            if (iLevel <= 3)
                arContext.SetNodeSucceeded();
        } else {
            rExecState.ProcessHigh(arContext);
        }
    }
}
}   // namespace ns_BGSProcedureEat_Process

// @f4 0x1406cc180  shared/ai/BGSProcedureEat.cpp:229
namespace ns_BGSProcedureEatExecState_ProcessHigh {
class BGSProcedureEatExecState;
class AIProcess;
class PlayerCharacter;
class ActorEquipManager;
class TESBoundObject : public TESForm {};
class IngredientItem : public TESBoundObject {
public:
  enum { FORM_ID = 0x21 };
};
class AlchemyItem : public TESBoundObject {
public:
  enum { FORM_ID = 0x30 };
};
class BGSListForm : public TESForm {
public:
  enum { FORM_ID = 0x5e };
};
class BSReadLockGuard {
  BSReadWriteLock *lock;

public:
  BSReadLockGuard(BSReadWriteLock &rw) : lock(&rw) { rw.LockForRead(); }
  ~BSReadLockGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  struct Items {
    char array[0x18];
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESObjectREFR : public TESForm {
public:
  virtual void refSlot74();
  virtual void refSlot75();
  virtual void refSlot76();
  virtual void refSlot77();
  virtual bool IsTalking() const;
  char referenceData[0xf8 - sizeof(TESForm)];
  BGSInventoryList *pInventoryList;
  char referenceState[0x28];
};
class ActorState {
public:
  struct Methods {
    void *movementSlots[36];
    unsigned (*DoGetSitSleepState)(const ActorState *);
  } *methods;
  unsigned GetSitSleepState() const {
    return methods->DoGetSitSleepState(this);
  }
};
class Actor : public TESObjectREFR, public ActorState {
public:
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;
};
class AIProcess {
public:
  char processData[0xa8];
  TESBoundObject *pItemBeingUsed;
};
class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
};
class BGSDefaultObjectManager {
public:
  char form[0x20];
  enum { kEatPackageDefaultFood = 15 };
  TESForm *pObjects[394];
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data) {
      if (!_InterlockedDecrement(&data->refCount))
        delete data;
    }
  }
};
class BGSProcedureEatExecState {
public:
  virtual ~BGSProcedureEatExecState();
  TESBoundObject *pTargetFoodObject;
  unsigned uiTargetFoodType;
  bool bAteRealFood;
  bool bCreateFakeFood;

protected:
  void ProcessHigh(BGSProcessContext &arContext);
};
struct EatInventoryItemFunc {
  BGSProcedureEatExecState &state;
  bool &found;
};
struct EatContainerObjectFunc {
  BGSInventoryItem &item;
  EatInventoryItemFunc &visitor;
};
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(BGSInventoryList::Items *,
                          const EatInventoryItemFunc &);
extern int TESContainer_ForEachContainerObject_lambda_c57f90ee(TESContainer *, const EatContainerObjectFunc &);
extern PlayerCharacter *pPlayer_2;
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern bool AIProcess_GetEating(AIProcess const *self);
extern bool Actor_IsPathing(Actor const *self);
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self);
extern bool AIProcess_StopCurrentIdle(AIProcess *self, class Actor &arActor, bool abInstant,
                          bool abKillFlavor);
extern void AIProcess_SetEating(AIProcess *self, bool abFleeing);
extern bool AIProcess_GetGreetingFlag(AIProcess const *self);
extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern class TESContainer *TESObjectREFR_HasContainer(TESObjectREFR const *self);
extern class BGSInventoryItem &BGSInventoryItem_GetScratchItem();
extern bool ActorEquipManager_EquipObject(ActorEquipManager *self, class Actor *apActor,
                          class BGSObjectInstance const &arObject,
                          unsigned int auiStackID, unsigned int auiNumber,
                          class BGSEquipSlot const *apSlot, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          bool abLocked);
extern void AIProcess_SetCurrentActionComplete(AIProcess *self, bool abValue);
extern void Actor_Eat(Actor *self, class TESBoundObject *apFood,
                          unsigned int auiStackID);
extern void BGSProcessContext_SetNodeFailed(BGSProcessContext *self);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern unsigned int BGSListForm_QSizeOfArray(BGSListForm const *self);
extern unsigned int BSRandom_UnsignedInt_uint(unsigned int aMax);
extern class TESForm *BGSListForm_GetItemAtFormListIndex(BGSListForm *self, unsigned int auiIndex);
extern void AIProcess_SetItemBeingUsed(AIProcess *self, class TESBoundObject *apobject);
extern bool AIProcess_FindSpecialIdletoPlay(AIProcess *self, class Actor &arActor,
                          int aeDefaultAction, class TESBoundObject *apObject,
                          class TESObjectREFR *apRef);

// src: PC_PDB_2019 0x1406cc180
void BGSProcedureEatExecState::ProcessHigh(BGSProcessContext &arContext) {
  Actor *actor = arContext.pData->pActor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  if (AIProcess_GetEating(process)) {
    if ((Actor_IsPathing(actor) && actor->GetSitSleepState() != 3) ||
        PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
      AIProcess_StopCurrentIdle(process, *actor, false, true);
      AIProcess_SetEating(process, false);
    }
    return;
  }

  unsigned sitState = actor->GetSitSleepState();
  if (actor->IsTalking() || AIProcess_GetGreetingFlag(actor->pCurrentProcess) ||
      (sitState != 3 && (sitState != 0 || Actor_IsPathing(actor))) ||
      PlayerCharacter_IsSleepingorResting(pPlayer_2) || !AIProcess_GetPackageThatIsRunning_2(process))
    return;
  if (!bCreateFakeFood && !bAteRealFood) {
    bool bfoundItem = false;
    EatInventoryItemFunc visitor = {*this, bfoundItem};
    if (BGSInventoryList *list = actor->pInventoryList) {
      BSReadLockGuard guard(list->RWLock);
      BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(&list->DataA, visitor);
    } else if (TESContainer *container = TESObjectREFR_HasContainer(actor)) {
      EatContainerObjectFunc containerVisitor = {BGSInventoryItem_GetScratchItem(), visitor};
      TESContainer_ForEachContainerObject_lambda_c57f90ee(container, containerVisitor);
    }
    if (bfoundItem) {
      {
        BGSObjectInstance foodInstance(pTargetFoodObject, 0);
        ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, foodInstance, 0, 1, 0, false, false,
                      true, false, false);
      }
      AIProcess_SetCurrentActionComplete(process, true);
      Actor_Eat(actor, pTargetFoodObject, 0);
      bAteRealFood = true;
    } else {
      BGSProcessContext_SetNodeFailed(&arContext);
      pTargetFoodObject = 0;
      return;
    }
  } else {
    TESForm *food = pTargetFoodObject;
    if (!food)
      food = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()
                 .pObjects[BGSDefaultObjectManager::kEatPackageDefaultFood];
    if (food && food->cFormType == BGSListForm::FORM_ID) {
      BGSListForm *list = static_cast<BGSListForm *>(food);
      food = BGSListForm_GetItemAtFormListIndex(list, BSRandom_UnsignedInt_uint(BGSListForm_QSizeOfArray(list)));
    }
    if (food) {
      const ENUM_FORM_ID type = static_cast<ENUM_FORM_ID>(food->cFormType);
      switch (type) {
      case IngredientItem::FORM_ID:
        pTargetFoodObject = static_cast<IngredientItem *>(food);
        break;
      case AlchemyItem::FORM_ID:
        pTargetFoodObject = static_cast<AlchemyItem *>(food);
        break;
      default:
        pTargetFoodObject = 0;
        break;
      }
      if (pTargetFoodObject)
        AIProcess_SetCurrentActionComplete(process, true);
      else {
        BGSProcessContext_SetNodeFailed(&arContext);
        return;
      }
    } else {
      BGSProcessContext_SetNodeFailed(&arContext);
      return;
    }
  }
  if (pTargetFoodObject) {
    TESBoundObject *previous = process->pItemBeingUsed;
    AIProcess_SetItemBeingUsed(process, pTargetFoodObject);
    if (AIProcess_FindSpecialIdletoPlay(process, *actor, DO_ACTION_IDLE, pTargetFoodObject, 0))
      AIProcess_SetEating(process, true);
    AIProcess_SetItemBeingUsed(process, previous);
  }
}
}   // namespace ns_BGSProcedureEatExecState_ProcessHigh

// @f4 0x1406ccd90  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_1f523da6 {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c57f90ee(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_c57f90ee(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_1f523da6

// @f4 0x1406cd170  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureEat_IProcedure_Create {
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

class BGSProcedureEat : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureEat();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureEat_IProcedure_Create()
{
    return new BGSProcedureEat();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureEat_IProcedure_Create
