// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stddef.h>
#include <new>
#include <xmmintrin.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"
#include "AIProcess.h"
#include "BSSimpleList.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "BSPathingLocation.h"
#include "NiTransform.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/TESModel.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "shared/BGSEquipIndex.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSObjectInstanceT.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/EffectSetting.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSink.h"
#include "shared/BGSDefaultObjectManager.h"
#include "TESFileContainer.h"
#include "shared/CombatTarget.h"
#include "shared/hknpQueryFilterData.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSKeyword.h"
#include "types/BGSPerk.h"
#include "types/BGSSoundCategorySnapshot.h"
#include "types/BSTimer.h"
#include "types/HUDModeType.h"
#include "types/PlayerCamera.h"
#include "types/PlayerControls.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/CombatManager.h"
#include "types/Projectile.h"
#include "types/BGSProjectileData.h"
#include "types/BGSCameraPath.h"
#include "types/VATSCameraContext.h"
#include "types/BGSAttackData.h"
#include "types/NiNode.h"
#include "types/BGSSynchronizedAnimationManager.h"
#include "types/VATS.h"
#include "types/hknpCollisionQuery.h"
#include "types/IValidateGoalFunctor.h"
#include "types/TESObjectCELL.h"
#include "types/BGSCameraPathManager.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/MagicSystem.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "types/ActionPoints.h"

// @f4 0x140fdffa0  game/ai/combat/VATS.cpp:3558
namespace ns_VATS_PredictCommandDamage {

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


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    float DifficultyLevelAdjustHealthModifier(float afHealthModifier);   // src: PC_PDB_2019 0x140d8cd20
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

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    operator T*() const { return pPtr; }

    T* pPtr;   // 00
};

// src: reasoned layout (VATSCommand: the handle of the targeted reference at 08; the start of the object is not
// read here and is written as a virtual table pointer)
class VATSCommand
{
public:
    virtual ~VATSCommand();

    BSPointerHandle<TESObjectREFR> hTarget;   // 08
};

// src: PC_PDB_2019 (HitData)
class HitData
{
public:
    // src: PC_PDB_2019 0x140fbf390
    static float PredictVATSCommandHealthDamage(
        const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand);
};

// src: reasoned name (adds up the damage the commands aimed at one actor are predicted to do)
class CommandDamageCalculator
{
public:
    explicit CommandDamageCalculator(Actor* apTarget) : pTarget(apTarget), hTarget(apTarget->GetHandle()), fDamage(0.0f)
    {
    }

    // Adds the predicted damage of a command aimed at the target, scaled by the difficulty level.
    void operator()(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand)
    {
        if (arspCommand && arspCommand.pPtr->hTarget == hTarget)
            fDamage += pTarget->DifficultyLevelAdjustHealthModifier(HitData::PredictVATSCommandHealthDamage(arspCommand));
    }

    Actor* pTarget;                           // 00
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    float fDamage;                            // 0c
};

// src: PC_PDB_2019 (VATS)
class VATS
{
public:
    static float PredictCommandDamage(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);
};

// src: PC_PDB_2019 0x140fdffa0
float VATS::PredictCommandDamage(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand)
{
    float fDamage = 0.0f;
    if (aspCommand) {
        // Find the reference the command targets.
        // Q14: the looked-up pointer is copied into a second holder that owns the release, declared once the lookup
        // succeeded; a single holder handed straight to the lookup compiles to different code.
        NiPointer<TESObjectREFR> splookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspCommand.pPtr->hTarget, splookup);
        if (splookup) {
            BSScopedHandleRef<TESObjectREFR> sptarget(splookup);
            // Only an actor takes damage.
            Actor* pActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
            if (pActor) {
                // Add up the damage the command is predicted to do to that actor.
                CommandDamageCalculator damageCalculator(pActor);
                damageCalculator(aspCommand);
                fDamage = damageCalculator.fDamage;
            }
        }
    }
    return fDamage;
}
}   // namespace ns_VATS_PredictCommandDamage

// @f4 0x140fe03a0  game/ai/combat/VATS.cpp:4452
namespace ns_VATS_IsValidGoalLocation {
// src: symbol map
struct BSTSmartPointerIntrusiveRefCount;

// src: symbol map
template <class T, class M = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
    }

    T* pPtr;
};

// src: RTTI
class BSPathingLocation;

// src: PC_PDB_2019 0x1424b34d0
class BSNavmesh {
public:
    virtual ~BSNavmesh();  // src: PC_PDB_2019 0x1424aca20

    bool ComputeNavMeshZForLocation(const NiPoint3& arLocation, float afAbove, float afBelow, float& arZ) const;  // src: PC_PDB_2019 0x1424b34d0

    long uiRefCount;
};

// src: PC_PDB_2019 0x14250edb0
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arNavmesh) const;  // src: PC_PDB_2019 0x14250edb0
};

class BSPathingLocation {
public:
    BSPathingLocation();  // src: PC_PDB_2019 0x142488da0
    ~BSPathingLocation();  // src: PC_PDB_2019 0x1424891c0

    const BSNavmeshInfo* GetBestNavMeshInfo() const;  // src: PC_PDB_2019 0x142489760

    NiPoint3 Location;
    char unk0C[0x24];
};

// src: RTTI
class TESObjectREFR {
public:
    virtual void v00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v05(); virtual void v06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v50(); virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void v76(); virtual void v77(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual bool DoesFloat() const;

    char unk08[0x12];
    unsigned char cFormType;
    char unk1B[0xB5];
    NiPoint3 Location;
    char unkDC[0x34];
};

class Base110 {
public:
    virtual void v0();

    char unk08[0x10];
};

class IMovementState {
public:
    virtual void v0();
    virtual void DoGetNumericID();
    virtual void GetPathingLocation(BSPathingLocation& arLocation) const;
};

// src: RTTI
class Actor : public TESObjectREFR, public Base110, public IMovementState {
};

extern float fVATSTargetMaxNavmeshZOffsetAbove_uValue_str;
extern float fVATSTargetMaxNavmeshZOffsetBelow_uValue_str;

// src: RTTI
class VATS {
public:
    static bool IsValidGoalLocation(const TESObjectREFR* apTarget, float& arNavmeshZ);
};

// src: PC_PDB_2019 0x140fe03a0
bool VATS::IsValidGoalLocation(const TESObjectREFR* apTarget, float& arNavmeshZ)
{
    bool result = false;
    if (apTarget) {
        const Actor* actor = apTarget->cFormType == 0x41 ? static_cast<const Actor*>(apTarget) : 0;
        if (actor && actor->DoesFloat()) {
            BSTSmartPointer<BSNavmesh> spnavmesh;
            BSPathingLocation targetLoc;
            actor->GetPathingLocation(targetLoc);
            const BSNavmeshInfo* info = targetLoc.GetBestNavMeshInfo();
            result = info && info->GetNavMesh(spnavmesh) &&
                spnavmesh.pPtr->ComputeNavMeshZForLocation(targetLoc.Location, fVATSTargetMaxNavmeshZOffsetAbove_uValue_str, fVATSTargetMaxNavmeshZOffsetBelow_uValue_str, arNavmeshZ);
        } else {
            result = true;
            arNavmeshZ = apTarget->Location.z;
        }
    }
    return result;
}
}   // namespace ns_VATS_IsValidGoalLocation

// @f4 0x140fe0780  game/ai/combat/VATS.cpp:1635
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATS_SetMode {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      T *next = rhs.m_pObject;
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  char refData[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char orientation[16];
  NiPoint3 Location;
};
class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  char actorState[0x43c - 0xe0];
  unsigned uiFlags;
  struct Methods {
    void *refMethods[176];
    void (*Disable)(Actor *);
    void *actorMethods[74];
    void (*StopCombat)(Actor *);
  };
  Methods &GetMethods() { return **reinterpret_cast<Methods **>(this); }
};
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPointer;
  T *operator->() const { return pPointer; }
};
class VATSCommand {
public:
  unsigned refCount;
  int eAction;
  ObjectRefHandle hTarget;
  int eLimb;
  NiPointer<NiAVObject> spAimAtObj;
  char commandData[0x10c - 0x18];
  float fMinActionTime;
  char shotData[0x120 - 0x110];
  unsigned char ucFireShots, executionFlags;
  unsigned char flags;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class VATS {
public:
  enum VATS_MODE_ENUM { Inactive, Playback };
  void SetMode(VATS_MODE_ENUM aeMode);
  static void
  SetupSightedCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &aspSightCommand,
                      ObjectRefHandle ahTarget, const NiPointer<NiAVObject> &aspAimObj);
  void *weaponFiredSink, *projectileBeginSink, *hitSink, *deathSink;
  char singletonState[8];
  BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;
  VATS_MODE_ENUM eMode;
  VATSCameraContext *rCameraContext;
  float fCastingAfterKillDelay;
  NiPointer<TESObjectREFR> spFirstProjectile, spLastProjectile;
  float fFakeShotCounter;
  void *pMeleeAttack, *spVATSLight;
  int iKillCount;
  float fMagicTimeSlowdown, fPlayerMagicTimeSlowdown;
  NiPointer<TESObjectREFR> spVATSTarget;
  NiPointer<Actor> spVATSAttacker, spStranger;
  NiPointer<TESObjectREFR> spPredictionProjectile;
  BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand, spSightedCommand;
  float fVATSPlaybackTimer, fVATSCommandTimer;
  bool bProjectileNearTarget, bApplyCritical, bFirstAttackExecuted, bFirstAttackFired, bReadyForShutdown,
      bWantsStranger;
  BSSpinLock kSpinLock;
};
class TESWorldSpace;
extern void VATSCameraContext_StartPlayback(VATSCameraContext *self);
extern void BGSCameraShot_ResetContext();
extern class HUDModeType const &HUDMode_QVATSPlayback();
extern void SendHUDMessage_PushHudMode(class HUDModeType const &arHUDMode);
extern void PlayerControls_SetupHeldStatesForForceRelease(PlayerControls *self);
extern void TESObjectWEAP_RegisterWeaponFiredEvent(void *apSink);
extern void Projectile_Manager_RegisterForProjectileCreated(void *self, void *arSink);
extern void TESObjectREFR_Events_RegisterForDeath(void *apSink);
extern void TESObjectREFR_Events_RegisterForHit(void *apSink);
extern unsigned char Actor_GetPerkRank(Actor *self, class BGSPerk const *apPerk);
extern bool ActionPoints_IsAttackAction(int aeAction);
extern float BSRandom_Float0To1();
extern void TESObjectREFR_Enable(TESObjectREFR *self, bool aResetInventory);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void Actor_WarpTo(Actor *self, NiPoint3 const &arPos, float fHeading, float fPitch,
                          class TESObjectCELL *apInterior, class TESWorldSpace *apWorld, bool abUpdateData,
                          bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
extern void Actor_SetAlphaMult(Actor *self, float afAlpha);
extern unsigned int Actor_GetCurrentAmmoCount(Actor const *self, class BGSEquipIndex aEquipIndex);
extern bool BSTArray_Insert_VATSCommand(void *self, unsigned int aiIndex, void *aValue);
extern void VATS_ClearCommandList(VATS *self);
extern void MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits();
extern void TESObjectREFR_SetLinkedRef(TESObjectREFR *self, class TESObjectREFR *apRef, class BGSKeyword *apKeyword);
extern bool TESObjectREFR_MoveToEditorLocation(TESObjectREFR *self, TESForm *apLocationForm, bool abAllowUnloadedMove);
extern void TESAudio_RemoveCategorySnapshot(class BGSSoundCategorySnapshot const *apSnapshot);
extern void BSTimer_SetGlobalTimeMultiplier(BSTimer *self, float afMult, bool abNow);
extern void VATSCameraContext_EndPlayback(VATSCameraContext *self);
extern void PlayerControls_ForceReleaseHeldStateHandlers(PlayerControls *self);
extern void SendHUDMessage_PopHudMode(class HUDModeType const &arHUDMode);
extern bool Actor_PerformAction_uint(Actor *self, unsigned int auiAction, class TESObjectREFR *apTarget);
extern void TESObjectWEAP_UnregisterWeaponFiredEvent(void *apSink);
extern void Projectile_Manager_UnregisterForProjectileCreated(void *self, void *arSink);
extern void TESObjectREFR_Events_UnregisterForDeath(void *apSink);
extern void TESObjectREFR_Events_UnregisterForHit(void *apSink);
extern void PlayerCamera_StopVATSMode(PlayerCamera *self);
extern BSFixedString const &InterfaceStrings_QScopeMenu();
extern void BSUIMessageData_SendUIMessage(BSFixedString const &arMenuName, int aeType, unsigned int auiData);
extern void *QModeChangeSource();
extern void BSTEventSource_VATSEvents_ModeChange_Notify(void *self, void *arEvent);

extern Actor *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern BGSPerk *VATSMysteriousStrangerPerk_pForm;
extern BGSSoundCategorySnapshot *VATSMysteriousStrangerSoundCategorySnapshot_pForm;
extern BSTimer appTimer;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void *BSTSingletonSDMBase_pinstanceS_Projectile;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float fVATSCastingAfterKillDelay_uValue_str;
extern bool bVATSCriticalDeathPlayback_uValue_str;
class TESGlobal : public TESForm {
public:
  char globalData[0x30 - sizeof(TESForm)];
  float value;
};
extern TESGlobal *VATSStrangerChance_pForm;
struct ModeChange {
  VATS::VATS_MODE_ENUM oldMode, newMode;
};

extern const float fVATSSightedEnterSec_uValue_str;

// @f4-second-body 0x140fe04d0
void VATS::SetupSightedCommand(
    const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &aspSightCommand,
    ObjectRefHandle ahTarget, const NiPointer<NiAVObject> &aspAimObj) {
  VATSCommand *command = aspSightCommand.pPointer;
  const ObjectRefHandle &target = ObjectRefHandle(ahTarget);
  pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  command->eAction = 11;
  command->hTarget = target;
  unsigned char &executionFlags = command->executionFlags;
  executionFlags &= ~16;
  command->ucFireShots = 1;
  aspSightCommand->executionFlags |= 8;
  aspSightCommand->fMinActionTime = fVATSSightedEnterSec_uValue_str;
  aspSightCommand->spAimAtObj = aspAimObj.m_pObject;
}

// src: PC_PDB_2019 0x140fe0780
void VATS::SetMode(VATS_MODE_ENUM aeMode) {
  BSAutoLock<BSSpinLock> guard(kSpinLock);
  if (aeMode == eMode)
    return;
  switch (aeMode) {
  case Playback: {
    spVATSAttacker = pPlayer_2;
    iKillCount = 0;
    fVATSPlaybackTimer = fVATSCommandTimer = 0;
    fCastingAfterKillDelay = fVATSCastingAfterKillDelay_uValue_str;
    bProjectileNearTarget = false;
    bApplyCritical = false;
    bFirstAttackExecuted = false;
    bFirstAttackFired = false;
    bReadyForShutdown = false;
    bWantsStranger = false;
    VATSCameraContext_StartPlayback(rCameraContext);
    BGSCameraShot_ResetContext();
    SendHUDMessage_PushHudMode(HUDMode_QVATSPlayback());
    PlayerControls_SetupHeldStatesForForceRelease(BSTSingletonSDMBase_pinstanceS_PlayerControls);
    TESObjectWEAP_RegisterWeaponFiredEvent(this);
    Projectile_Manager_RegisterForProjectileCreated(BSTSingletonSDMBase_pinstanceS_Projectile, &projectileBeginSink);
    TESObjectREFR_Events_RegisterForDeath(&deathSink);
    if (!bVATSCriticalDeathPlayback_uValue_str)
      TESObjectREFR_Events_RegisterForHit(&hitSink);
    if (Actor_GetPerkRank(pPlayer_2, VATSMysteriousStrangerPerk_pForm) && CommandsA.size &&
        ActionPoints_IsAttackAction(CommandsA[0]->eAction) && VATSStrangerChance_pForm) {
      const float chance = VATSStrangerChance_pForm->value;
      if (!(BSRandom_Float0To1() > chance) && spStranger) {
        bWantsStranger = true;
        TESObjectREFR_Enable(spStranger, true);
        Actor *player = pPlayer_2;
        Actor *stranger = spStranger;
        TESObjectCELL *cell = player->pParentCell;
        TESWorldSpace *world = TESObjectREFR_GetWorldSpace(player);
        Actor_WarpTo(stranger, player->Location, 0, 0, cell, world, true, false, false);
        spStranger->uiFlags |= 0x20000;
        Actor_SetAlphaMult(spStranger, 0);
        spStranger->GetMethods().StopCombat(spStranger);
      }
    }
    if (CommandsA.size && Actor_GetCurrentAmmoCount(pPlayer_2, BGSEquipIndex_DEFAULT) && CommandsA[0]->eAction == 4 &&
        !(CommandsA[0]->flags & 1)) {
      NiPointer<NiAVObject> spaimAtObj;
      ObjectRefHandle target;
      for (unsigned i = 0; i < CommandsA.size && target.iBits == BSUntypedPointerHandle_21_5_hNull; ++i) {
        target = CommandsA[i]->hTarget;
        spaimAtObj = CommandsA[i]->spAimAtObj;
      }
      SetupSightedCommand(spSightedCommand, target, spaimAtObj);
      BSTArray_Insert_VATSCommand(&CommandsA, 0, &spSightedCommand);
    }
    break;
  }
  case Inactive:
    VATS_ClearCommandList(this);
    if (spStranger) {
      if (bWantsStranger)
        MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits();
      TESObjectREFR_SetLinkedRef(spStranger, 0, 0);
      TESObjectREFR_MoveToEditorLocation(spStranger, 0, false);
      spStranger->GetMethods().Disable(spStranger);
    }
    if (VATSMysteriousStrangerSoundCategorySnapshot_pForm)
      TESAudio_RemoveCategorySnapshot(VATSMysteriousStrangerSoundCategorySnapshot_pForm);
    BSTimer_SetGlobalTimeMultiplier(&appTimer, 1, false);
    spVATSTarget = 0;
    VATSCameraContext_EndPlayback(rCameraContext);
    fCastingAfterKillDelay = 0;
    spFirstProjectile = 0;
    spLastProjectile = 0;
    PlayerControls_ForceReleaseHeldStateHandlers(BSTSingletonSDMBase_pinstanceS_PlayerControls);
    SendHUDMessage_PopHudMode(HUDMode_QVATSPlayback());
    Actor_PerformAction_uint(pPlayer_2, 39, 0);
    TESObjectWEAP_UnregisterWeaponFiredEvent(this);
    Projectile_Manager_UnregisterForProjectileCreated(BSTSingletonSDMBase_pinstanceS_Projectile, &projectileBeginSink);
    TESObjectREFR_Events_UnregisterForDeath(&deathSink);
    if (!bVATSCriticalDeathPlayback_uValue_str)
      TESObjectREFR_Events_UnregisterForHit(&hitSink);
    PlayerCamera_StopVATSMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
    BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), UIMT_HIDE, 3);
    break;
  }
  ModeChange event = {eMode, aeMode};
  eMode = aeMode;
  BSTEventSource_VATSEvents_ModeChange_Notify(QModeChangeSource(), &event);
  if (aeMode == Inactive)
    spVATSAttacker = 0;
}
}   // namespace ns_VATS_SetMode
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fe0e30  game/ai/combat/VATS.cpp:4500
namespace ns_VATS_GetQueuedTargetCountUnique {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }
    ~BSTObjectArena();

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos)
                   ? end()
                   : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    int Find(const T& arVal) const
    {
        int iIndex = 0;
        for (Iterator it = begin(), itEnd = end(); it != itEnd; ++iIndex, ++it)
        {
            if ((*it).iBits == arVal.iBits)
                return iIndex;
        }
        return -1;
    }

    void push_back(const T& arVal)
    {
        T* pEntry = AllocateEntry();
        if (pEntry)
            *pEntry = arVal;
    }
    void AddUnique(const T& arVal)
    {
        if (Find(arVal) == -1)
            push_back(arVal);
    }

    T* AllocateEntry()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->kItems + N))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pPage->pNext;
            }
            else
            {
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
            {
                pCurr = 0;
            }
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pCurr);
            pCurrAddPos = reinterpret_cast<char*>(pCurr);
        }
        ++Size;
        T* pEntry = reinterpret_cast<T*>(pCurrAddPos);
        pCurrAddPos += sizeof(T);
        return pEntry;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class VATSCommand;


class HitData
{
public:
    ~HitData();
    void ClearVATSCommand();

    unsigned char pad00[0x78];
    VATSCommand* spVATSCommand;
};


class VATSCommand
{
public:
    static void operator delete(void* p)
    {
        MemoryManager::Instance().Deallocate(p, false);
    }

    void DecRefCount()
    {
        if (uiRefCount == 2 && kHitData.spVATSCommand == this)
            kHitData.ClearVATSCommand();
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount;
    unsigned int uiPad04;
    ObjectRefHandle hTarget;
    unsigned int uiPad0c;
    NiPointer<NiRefObject> spRefObj;
    unsigned char pad18[0x8];
    HitData kHitData;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs)
    {
        T* pPtr = arRhs.pObject;
        pObject = pPtr;
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
        {
            if (pObject->uiRefCount == 2 && pObject->kHitData.spVATSCommand == pObject)
                pObject->kHitData.ClearVATSCommand();
            long lCount = _InterlockedDecrement(&pObject->uiRefCount);
            if (lCount == 0)
                delete pObject;
        }
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct CmdArray : BSTArrayHeapAllocator, BSTArrayBase
{
    typedef BSTSmartPointer<VATSCommand> T;
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const_iterator(const const_iterator& o) : p(o.p) {}
        bool operator!=(const const_iterator& o) const { return p != o.p; }
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
    };
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class VATS
{
public:
    unsigned int GetQueuedTargetCountUnique() const;

    unsigned char pad00[0x28];
    CmdArray CommandsA;
};

// src: PC_PDB_2019 0x140fe0e30
unsigned int VATS::GetQueuedTargetCountUnique() const
{
    BSTObjectArena<ObjectRefHandle, BSTObjectArenaScrapAlloc, 32> uniqueTargetsA;
    typedef BSTSmartPointer<VATSCommand> CmdPtr;
    for (CmdArray::const_iterator it = CommandsA.begin(), itEnd = CommandsA.end(); it != itEnd; ++it)
    {
        CmdPtr spCmd(*it);
        uniqueTargetsA.AddUnique(spCmd->hTarget);
    }
    return uniqueTargetsA.Size;
}

}   // namespace ns_VATS_GetQueuedTargetCountUnique

// @f4 0x140fe10d0  game/ai/combat/VATS.cpp:3597
#pragma push_macro("VPAD8")
namespace ns_VATS_ProcessAttack {
#define VPAD8(n) virtual void n##0() throw(); virtual void n##1() throw(); virtual void n##2() throw(); virtual void n##3() throw(); virtual void n##4() throw(); virtual void n##5() throw(); virtual void n##6() throw(); virtual void n##7() throw();

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, unsigned __int64, unsigned, bool) throw();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    volatile long refCount;
    void IncRef() throw() { _InterlockedIncrement(&refCount); }
    void DecRef() throw() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(T* p) throw() : ptr(p) {
        if (ptr)
            ptr->IncRef();
    }
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~NiPointer() throw() {
        if (ptr)
            ptr->DecRef();
    }
    NiPointer& operator=(T* p) throw() {
        if (ptr != p) {
            T* old = ptr;
            if (p)
                p->IncRef();
            ptr = p;
            if (old)
                old->DecRef();
        }
        return *this;
    }
    operator T*() const throw() { return ptr; }
    T* operator->() const throw() { return ptr; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(T* p) throw() { value = p->GetHandle().value; }
    BSPointerHandle() throw() { value = 0; }
    BSPointerHandle(const BSPointerHandle& h) throw() { value = h.value; }
    operator bool() const throw() { return value != 0; }
};
class Actor;
class TESForm {
public:
    virtual ~TESForm() throw();
    VPAD8(form00)
    VPAD8(form01)
    VPAD8(form02)
    VPAD8(form03)
    VPAD8(form04)
    VPAD8(form05)
    VPAD8(form06)
    VPAD8(form07)
    VPAD8(form08)
    VPAD8(form09)
    VPAD8(form10)
    VPAD8(form11)
    VPAD8(form12)
    VPAD8(form13)
    VPAD8(form14)
    VPAD8(form15)
    VPAD8(form16)
    VPAD8(form17)
    VPAD8(form18)
    VPAD8(form19)
    VPAD8(form20)
    VPAD8(form21)
    VPAD8(form22)
    virtual void formx0() throw();
    virtual void formx1() throw();
    virtual void formx2() throw();
    virtual void formx3() throw();
    virtual void formx4() throw();
    virtual void formx5() throw();
    virtual void formx6() throw();
    virtual bool IsDeadImpl(bool abNotEssential) const throw();
    char formData[0x12];
    unsigned char formType;
    char formPad[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    Actor* AsActor() throw();
};
class TESObjectWEAP;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    volatile long refCount;
    void DeleteThis() throw() { delete this; }
};

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() throw() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            data->DeleteThis();
    }
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class MagicItem;
class bhkCharacterController {
public:
    char pad[0x300];
    unsigned flags;
    bool HasFlag(unsigned bit) const throw() { return ((flags >> bit) & 1) != 0; }
};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
    bool IsDead(bool abNotEssential) const throw() { return IsDeadImpl(abNotEssential); }
};
inline Actor* TESObjectREFR::AsActor() throw()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

class PlayerCharacter : public Actor {};
extern PlayerCharacter* pPlayer_2;

extern bool Actor_IsOnMount(const Actor*) throw();
extern bhkCharacterController* Actor_GetCharController(const Actor*) throw();
extern void PlayerCharacter_GetAutoAimActor(const PlayerCharacter*, NiPointer<Actor>&) throw();
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR>&, TESObjectREFR*&) throw();
extern void PlayerCharacter_UpdateAutoAimActor(PlayerCharacter*, float, bool) throw();
extern bool Actor_IsDeferredKill(Actor*) throw();
class BGSProjectile {
public:
    char pad[0xcc];
    float range;
};
class ViewCasterBase {
public:
    BSPointerHandle<TESObjectREFR> QActivatePickRef() const throw();
};
extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern unsigned CombatManager_CountCombatants(const CombatManager*, Actor*) throw();
class VATSCommand;
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand*) throw();

class VATSCommand {
public:
    volatile long refCount;
    int eAction;
    BSPointerHandle<TESObjectREFR> hTarget;
    char actionData[0x114];
    bool bPlayback;
    unsigned char flags;
    char pad[0xe];
    VATSCommand() throw();
    static __forceinline void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(T* p) throw() : ptr(p) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() throw() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
    T* operator->() const throw() { return ptr; }
    T& operator*() const throw() { return *ptr; }
};

extern Setting bVATSDisable;
extern Setting bVATSAllowNoKill;
extern Setting bVATSMultipleCombatants;
extern Setting bVATSRangedSelective;
extern Setting bVATSIgnoreProjectileTest;

template <class T>
inline T Clamp(T value, T low, T high) throw()
{
    return value > high ? high : (value >= low ? value : low);
}

class VATS {
public:
    void ProcessAttack(bool abForceVATS, TESObjectREFR* apTarget);
    bool CalculateProbableKillShot(Actor*) throw();
    void DoVATSPlayback(VATSCommand& arCommand, bool abForce) throw();
    bool DoVATSRangedKillCamera(Actor* apAttacker, Actor* apTarget, TESObjectWEAP* apWeapon) throw();
    TESObjectREFR* PredictRangedAttackCollision(TESObjectREFR& arTarget, MagicItem* apSpell, int aeSource) throw();

    bool PredictHit(TESObjectREFR* target) throw() { return target == PredictRangedAttackCollision(*target, 0, MagicSystem::RIGHT_HAND); }
    char sinks[0x40];
    int eMode;
    char pad0[0x64];
    Projectile* spPredictionProjectile;
};


class TESObjectWEAP {
public:
    char weaponData[0x2cf];
    signed char type;
};
class TESAmmo;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;
extern TESAmmo* Actor_GetCurrentAmmo(const Actor*, BGSEquipIndex) throw();
extern BGSProjectile* TESObjectWEAP_GetProjectile(const TESObjectWEAP*, const TESAmmo*, TBO_InstanceData*) throw();
extern bool TESObjectWEAP_IsVariablePowerWeapon(const TESObjectWEAP*, TBO_InstanceData*) throw();
extern float CombatFormulas_CalcWeaponAnimationSpeed(const Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex) throw();
extern float PlayerControls_GetRightAttackHeldSeconds(PlayerControls*) throw();
extern float CombatFormulas_CalcArrowPower(float, float) throw();
inline float GetAttackPower(const BGSObjectInstanceT<TESObjectWEAP>& weapon) throw() {
    PlayerControls* controls = BSTSingletonSDMBase_pinstanceS_PlayerControls;
    float speed = CombatFormulas_CalcWeaponAnimationSpeed(pPlayer_2, weapon, BGSEquipIndex_DEFAULT);
    return CombatFormulas_CalcArrowPower(PlayerControls_GetRightAttackHeldSeconds(controls), speed);
}
extern Actor* Actor_FindMeleeTarget(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&) throw();
extern void VATS_InitializeCommand(VATSCommand&, BSPointerHandle<TESObjectREFR>, int) throw();

// src: PC_PDB_2019 0x140fe10d0
void VATS::ProcessAttack(bool abForceVATS, TESObjectREFR* apTarget)
{
    if (eMode || bVATSDisable.uValue.b || Actor_IsOnMount(pPlayer_2))
        return;
    bhkCharacterController* controller = Actor_GetCharController(pPlayer_2);
    if (!controller || !controller->HasFlag(8) || spPredictionProjectile)
        return;
    BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    if ((!weapon.object || static_cast<unsigned int>(weapon.object->type + 1) <= 7) && !abForceVATS)
        return;

    Actor* target = 0;
    if (!abForceVATS) {
        NiPointer<Actor> sppickRef;
        if (CombatManager_CountCombatants(BSTSingletonSDMBase_pinstanceS_CombatManager, pPlayer_2) <= 1 || bVATSMultipleCombatants.uValue.b) {
            if (weapon.object && weapon.object->type >= 7 && weapon.object->type <= 9) {
                bool viewPick = false;
                PlayerCharacter_GetAutoAimActor(pPlayer_2, sppickRef);
                if (!sppickRef) {
                    BSPointerHandle<TESObjectREFR> hviewPickRef = BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef();
                    if (hviewPickRef) {
                        TESObjectREFR* spviewPickRef = 0;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hviewPickRef, spviewPickRef);
                        sppickRef = spviewPickRef->AsActor();
                        viewPick = sppickRef != 0;
                        // The successful lookup owns a reference until the picked actor is retained.
                        spviewPickRef->DecRef();
                    }
                    if (!sppickRef) {
                        TESAmmo* ammo = Actor_GetCurrentAmmo(pPlayer_2, BGSEquipIndex_DEFAULT);
                        BGSProjectile* projectile = TESObjectWEAP_GetProjectile(weapon.object, ammo, weapon.instanceData);
                        float distance = projectile ? Clamp(projectile->range, 0.0f, 10000.0f) : 0.0f;
                        PlayerCharacter_UpdateAutoAimActor(pPlayer_2, distance, true);
                        PlayerCharacter_GetAutoAimActor(pPlayer_2, sppickRef);
                        PlayerCharacter_UpdateAutoAimActor(pPlayer_2, 0.0f, false);
                    }
                }
                if (sppickRef && !sppickRef->IsDead(false) &&
                    (!TESObjectWEAP_IsVariablePowerWeapon(weapon.object, weapon.instanceData) ||
                     GetAttackPower(weapon) >= 0.8f) &&
                    ((!Actor_IsDeferredKill(sppickRef) && CalculateProbableKillShot(sppickRef->AsActor())) || bVATSAllowNoKill.uValue.b) &&
                    (DoVATSRangedKillCamera(pPlayer_2, sppickRef, weapon.object) || !bVATSRangedSelective.uValue.b) &&
                    (viewPick || PredictHit(sppickRef.ptr) || bVATSIgnoreProjectileTest.uValue.b))
                    target = sppickRef->AsActor();
            } else {
                Actor* meleeTarget = Actor_FindMeleeTarget(pPlayer_2, weapon);
                if (meleeTarget && CalculateProbableKillShot(meleeTarget))
                    target = meleeTarget;
            }
        }
    }

    BSPointerHandle<TESObjectREFR> hTarget = target ? BSPointerHandle<TESObjectREFR>(target) :
        (apTarget ? BSPointerHandle<TESObjectREFR>(apTarget) : BSUntypedPointerHandle_21_5_hNull);
    if (hTarget) {
        BSTSmartPointer<VATSCommand> command(new VATSCommand);
        VATS_InitializeCommand(*command, hTarget, ActionPoints::ACTION_COUNT);
        DoVATSPlayback(*command, false);
    }
}
}   // namespace ns_VATS_ProcessAttack
#pragma pop_macro("VPAD8")

// @f4 0x140fe15b0  game/ai/combat/VATS.cpp:3789
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("VPAD8")
namespace ns_VATS_ProcessSpell {
#define VPAD8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();

#define NIPOINT3A_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) : m_pObject(p) {
        AddRef(m_pObject);
    }
    NiPointer(const NiPointer& o) {
        T* value = o.m_pObject;
        AddRef(value);
        m_pObject = value;
    }
    void Release(T* p) { if (p) p->DecRefCount(); }
    void AddRef(T* p) { if (p) p->IncRefCount(); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            AddRef(p);
            m_pObject = p;
            Release(old);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct HandleEntry {
    unsigned state;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    unsigned value = aHandle.iBits;
    if (value) {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != 0;
}

extern const __m128 DirectX_g_XMInfinity;

static inline float Length(const NiPoint3A& delta)
{
    __m128 v = _mm_load_ps(&delta.x);
    __m128 squares = _mm_mul_ps(v, v);
    __m128 zy = _mm_shuffle_ps(squares, squares, 0x66);
    squares = _mm_add_ss(squares, zy);
    zy = _mm_shuffle_ps(zy, zy, 0x55);
    squares = _mm_add_ss(squares, zy);
    squares = _mm_shuffle_ps(squares, squares, 0);
    __m128 length = _mm_sqrt_ps(squares);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

static inline float Distance(const NiPoint3A& a, const NiPoint3A& b)
{
    __declspec(align(16)) NiPoint3A delta = a - b;
    return Length(delta);
}

static inline float GetValue(const Actor* actor, const ActorValueInfo& info)
{
    return actor->GetActorValue(info);
}

struct ActorMethods {
    void* slots[192];
    bool (*IsDead)(const Actor*, bool);
};

static inline bool IsDead(const Actor* actor)
{
    return (*reinterpret_cast<const ActorMethods* const*>(actor))->IsDead(actor, false);
}

static inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    void DeleteThis() { delete this; }
};

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(reinterpret_cast<long*>(&data->uiRefCount)) == 0)
            data->DeleteThis();
    }
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class MagicItem;
class bhkCharacterController {
public:
    char pad[0x300];
    unsigned iFlags;
    bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
};

// The caller passes the result buffer after the object and reads the returned pointer.
extern RefHandle& TESObjectREFR_GetHandle(TESObjectREFR* self, RefHandle& result);
// The returned instance lives in a caller-owned buffer passed before the equipment index.
extern BGSObjectInstanceT<TESObjectWEAP>& Actor_GetCurrentWeapon(const Actor* self, BGSObjectInstanceT<TESObjectWEAP>& result, BGSEquipIndex aEquipIndex);

class PlayerCharacter : public Actor {};
extern PlayerCharacter* pPlayer_2;

extern bool Actor_IsOnMount(const Actor*);
extern bhkCharacterController* Actor_GetCharController(const Actor*);
extern bool Actor_GetIsDualCasting(const Actor*);
extern bool MagicItem_HasAreaEffect(MagicItem*);
extern void PlayerCharacter_GetAutoAimActor(const PlayerCharacter*, NiPointer<Actor>&);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle&, NiPointer<Actor>&);
extern void PlayerCharacter_UpdateAutoAimActor(PlayerCharacter*, float, bool);
extern bool Actor_IsDeferredKill(Actor*);
extern bool Actor_WouldSpellKill(Actor*, Actor*, MagicItem*, bool, float&, float&, bool);

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

inline NiPointer<Actor> GetNullActor()
{
    NiPointer<Actor> result;
    ActorHandle handle(BSUntypedPointerHandle_21_5_hNull);
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, result);
    return result;
}

class BGSProjectile {
public:
    char pad[0xc0];
    BGSProjectileData Data;
};
extern EffectSetting* MagicItem_GetAVEffect(MagicItem*);
extern BGSProjectile* EffectSetting_GetProjectile(EffectSetting*, bool);

class MagicItem {
public:
    VPAD8(magic00)
    VPAD8(magic01)
    VPAD8(magic02)
    VPAD8(magic03)
    VPAD8(magic04)
    VPAD8(magic05)
    VPAD8(magic06)
    VPAD8(magic07)
    VPAD8(magic08)
    VPAD8(magic09)
    VPAD8(magic10)
    VPAD8(magic11)
    VPAD8(magic12)
    virtual void magicx0();
    // Both virtual calls return enum values tested as 32-bit integers.
    virtual int GetCastingTypeImpl() const;
    virtual void magicx1();
    virtual int GetDeliveryImpl() const;
    int GetCastingType() const { return GetCastingTypeImpl(); }
    int GetDelivery() const { return GetDeliveryImpl(); }
};

class ActorMagicCaster {
public:
    VPAD8(caster00)
    VPAD8(caster01)
    virtual void casterx0();
    virtual void casterx1();
    virtual void casterx2();
    virtual void casterx3();
    virtual void casterx4();
    virtual void casterx5();
    // The virtual call returns the casting source in a 32-bit register.
    virtual int GetCastingSourceImpl() const;
    int GetCastingSource() const { return GetCastingSourceImpl(); }
    char pad[0x20];
    MagicItem* pCurrentSpell;
};

class ViewCasterBase {
public:
    RefHandle QActivatePickRef() const;
};
extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;

struct IdentifyNearestCombatantFunctor {
    NiPointer<Actor> spNearest;
    float fNearestDistance;
    IdentifyNearestCombatantFunctor() : spNearest(GetNullActor()), fNearestDistance(6250000.0f) {}
};

struct WouldKillAllCombatantsAlreadyHaveTargetFunctor {
    MagicItem* pSpell;
    bool bDualCast;
    bool bResult;
    WouldKillAllCombatantsAlreadyHaveTargetFunctor(MagicItem* apSpell, bool abDualCast) : pSpell(apSpell), bDualCast(abDualCast), bResult(true) {}
};

struct WouldKillAllCombatantsIdentifyNearestTargetFunctor {
    MagicItem* pSpell;
    NiPointer<Actor> spNearest;
    float fNearestDistance;
    bool bDualCast;
    bool bFound;
    WouldKillAllCombatantsIdentifyNearestTargetFunctor(MagicItem* apSpell, bool abDualCast)
        : pSpell(apSpell), spNearest(GetNullActor()), fNearestDistance(6250000.0f), bDualCast(abDualCast), bFound(false) {}
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern int CombatManager_ForEachCombatGroupTargetingActor_IdentifyNearestCombatantFunctor(CombatManager*, IdentifyNearestCombatantFunctor&, Actor*);
extern int CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsAlreadyHaveTargetFunctor(CombatManager*, WouldKillAllCombatantsAlreadyHaveTargetFunctor&, Actor*);
extern int CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsIdentifyNearestTargetFunctor(CombatManager*, WouldKillAllCombatantsIdentifyNearestTargetFunctor&, Actor*);
extern unsigned CombatManager_CountCombatants(const CombatManager*, Actor*);

class VATSCommand;
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand*);

class VATSCommand : public BSIntrusiveRefCounted {
public:
    int eAction;
    RefHandle hTarget;
    char actionData[0x114];
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    char pad[0xe];
    VATSCommand();
    static __forceinline void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

template <class T, template<class> class Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer(T* p) : m_pObject(p) {
        if (m_pObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->uiRefCount));
    }
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(m_pObject); }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

extern Setting bVATSDisable;
extern Setting bVATSAllowNoKill;
extern Setting bVATSMultipleCombatants;
extern Setting bVATSRangedSelective;
extern Setting bVATSIgnoreProjectileTest;

template <class T>
inline T Clamp(T value, T low, T high)
{
    return value > high ? high : (value >= low ? value : low);
}

class Projectile;
class VATS {
public:
    void ProcessSpell(ActorMagicCaster& arCaster);
    void DoVATSPlayback(VATSCommand& arCommand, bool abForce);
    bool DoVATSRangedKillCamera(Actor* apAttacker, Actor* apTarget, TESObjectWEAP* apWeapon);
    // The casting source enum occupies the fourth integer argument.
    TESObjectREFR* PredictRangedAttackCollision(TESObjectREFR& arTarget, MagicItem* apSpell, int aeSource);

    char sinks[0x40];
    int eMode;
    char pad0[0x64];
    NiPointer<Projectile> spPredictionProjectile;
};

// src: PC_PDB_2019 0x140fe15b0
void VATS::ProcessSpell(ActorMagicCaster& arCaster)
{
    if (eMode != 0 || bVATSDisable.uValue.b || Actor_IsOnMount(pPlayer_2))
        return;
    bhkCharacterController* pController = Actor_GetCharController(pPlayer_2);
    if (!pController || !pController->HasFlag(8) || spPredictionProjectile || !arCaster.pCurrentSpell)
        return;

    bool bDualCast = Actor_GetIsDualCasting(pPlayer_2);
    MagicItem* pSpell = arCaster.pCurrentSpell;
    NiPointer<Actor> sppickRef;
    int eType = 0;
    if (pSpell->GetCastingType() == 1 && pSpell->GetDelivery() == 0 && MagicItem_HasAreaEffect(pSpell))
        eType = 1;
    else if (pSpell->GetCastingType() == 2 && pSpell->GetDelivery() == 2)
        eType = 2;
    PlayerCharacter_GetAutoAimActor(pPlayer_2, sppickRef);

    Actor* pTarget;
    if (eType == 1) {
        if (bVATSAllowNoKill.uValue.b) {
            if (sppickRef) {
                pTarget = sppickRef;
            } else {
                IdentifyNearestCombatantFunctor functor;
                CombatManager_ForEachCombatGroupTargetingActor_IdentifyNearestCombatantFunctor(BSTSingletonSDMBase_pinstanceS_CombatManager, functor, pPlayer_2);
                pTarget = functor.spNearest;
            }
        } else if (sppickRef) {
            WouldKillAllCombatantsAlreadyHaveTargetFunctor functor(pSpell, bDualCast);
            CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsAlreadyHaveTargetFunctor(BSTSingletonSDMBase_pinstanceS_CombatManager, functor, pPlayer_2);
            pTarget = functor.bResult ? sppickRef : nullptr;
        } else {
            WouldKillAllCombatantsIdentifyNearestTargetFunctor functor(pSpell, bDualCast);
            CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsIdentifyNearestTargetFunctor(BSTSingletonSDMBase_pinstanceS_CombatManager, functor, pPlayer_2);
            pTarget = functor.bFound ? functor.spNearest.m_pObject : 0;
        }
    } else {
        if (CombatManager_CountCombatants(BSTSingletonSDMBase_pinstanceS_CombatManager, pPlayer_2) > 1 && !bVATSMultipleCombatants.uValue.b)
            return;
        float fRange;
        EffectSetting* pEffect = MagicItem_GetAVEffect(pSpell);
        if (pEffect) {
            BGSProjectile* pProjectile = EffectSetting_GetProjectile(pEffect, bDualCast);
            if (pProjectile)
                fRange = Clamp(pProjectile->Data.fRange, 0.0f, 10000.0f);
            else
                fRange = 0.0f;
        } else {
            fRange = 0.0f;
        }
        bool bViewPick = false;
        if (!sppickRef && eType != 2) {
            RefHandle hviewPickRef = BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef();
            if (hviewPickRef.iBits) {
                NiPointer<TESObjectREFR> spviewPickRef;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hviewPickRef, spviewPickRef);
                sppickRef = AsActor(spviewPickRef);
                bViewPick = sppickRef != 0;
            }
            if (!sppickRef) {
                PlayerCharacter_UpdateAutoAimActor(pPlayer_2, fRange, false);
                PlayerCharacter_GetAutoAimActor(pPlayer_2, sppickRef);
                PlayerCharacter_UpdateAutoAimActor(pPlayer_2, 0.0f, false);
            }
        }
        float fdelay = 0.0f;
        float fdamage = 0.0f;
        if (!sppickRef)
            return;
        if (IsDead(sppickRef))
            return;
        if ((Actor_IsDeferredKill(sppickRef) || !Actor_WouldSpellKill(sppickRef, pPlayer_2, pSpell, bDualCast, fdelay, fdamage, false) || fdelay > 0.0f)
            && !bVATSAllowNoKill.uValue.b)
            return;
        if (!DoVATSRangedKillCamera(pPlayer_2, sppickRef, 0) && bVATSRangedSelective.uValue.b)
            return;
        if (eType == 2) {
            Actor* pActor = AsActor(sppickRef);
            if (!pActor)
                sppickRef = 0;
            else if (fdamage > GetValue(pActor, *ActorValue::QInstance().pHEALTH) * 2.0f
                || Distance(pPlayer_2->data.Location, sppickRef->data.Location) > fRange)
                sppickRef = 0;
        } else if (eType == 0 && !bViewPick) {
            Actor* target = sppickRef;
            if (target != PredictRangedAttackCollision(*target, pSpell, arCaster.GetCastingSource()) || bVATSIgnoreProjectileTest.uValue.b)
                sppickRef = 0;
        }
        if (!sppickRef)
            return;
        pTarget = AsActor(sppickRef);
    }

    if (pTarget) {
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCommand(new VATSCommand);
        RefHandle handle;
        const RefHandle& hTarget = TESObjectREFR_GetHandle(pTarget, handle);
        {
            BGSObjectInstanceT<TESObjectWEAP> weapon;
            Actor_GetCurrentWeapon(pPlayer_2, weapon, BGSEquipIndex_DEFAULT);
        }
        spCommand->eAction = 3;
        spCommand->hTarget = hTarget;
        spCommand->bActionExecuteSuccess = false;
        spCommand->ucFireShots = 1;
        DoVATSPlayback(*spCommand, false);
    }
}
}   // namespace ns_VATS_ProcessSpell
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("VPAD8")

// @f4 0x140fe1d30  game/ai/combat/VATS.cpp:3578
namespace ns_VATS_DoVATSPlayback {
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class TESDeathEvent;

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

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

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

// src: reasoned name (looks a reference up by its handle)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count at 00)
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (VATSCommand: BSIntrusiveRefCounted at 00, the handle of the targeted reference at 08)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    uint32_t eAction;                         // 04
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the allocator at 00, the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Appends an element built from the argument at the end of the array.
    template <class Arg>
    void push_back(Arg aArg)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            new (pItem) T(aArg);
        }
    }
};


// src: reasoned name (the camera path manager)
extern BGSCameraPathManager* pCameraPathManager;
// src: reasoned name (the player's reference, the source of the camera path)
extern TESObjectREFR* pPlayer_2;



// src: PC_PDB_2019 (VATS: four event sinks at 00 to 18, the singleton base at 20, CommandsA at 28)
class VATS : public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<ProjectileBeginUpdateEvent>,
    public BSTEventSink<TESHitEvent>, public BSTEventSink<TESDeathEvent>,
    public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 (VATS::VATS_MODE_ENUM)
    // src: reasoned name (mode 1 plays the queued commands back)
    enum VATS_MODE_ENUM
    {
        VATS_MODE_PLAYBACK = 1
    };

    // src: PC_PDB_2019 0x140fe0780
    void SetMode(VATS_MODE_ENUM aeMode);
    void DoVATSPlayback(VATSCommand& arCommand, bool abForce);

protected:
    // src: PC_PDB_2019 0x140fe6690
    void KillPredictionProjectile();

public:
    BSTArray<BSTSmartPointer<VATSCommand> > CommandsA;     // 28
};

// src: PC_PDB_2019 0x140fe1d30
void VATS::DoVATSPlayback(VATSCommand& arCommand, bool abForce)
{
    KillPredictionProjectile();

    // Find the reference the command targets and ask for a camera path that shows the shot.
    float fmaxtime = 0.0f;
    // Q14: the looked-up pointer is copied into a holder that keeps it as a member and owns the release; a holder
    // derived from the pointer, or one owning pointer handed straight to the lookup, compiles to different code.
    BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(arCommand.hTarget));
    if (abForce || pCameraPathManager->GetCameraPathToPlay(pPlayer_2, sptarget, fmaxtime)) {
        // Queue the command and start playback.
        CommandsA.push_back(&arCommand);
        SetMode(VATS_MODE_PLAYBACK);
    }
}
}   // namespace ns_VATS_DoVATSPlayback

// @f4 0x140fe1e30  game/ai/combat/VATS.cpp:2892
namespace ns_VATS_InitPlayerDeath {
class VATS;
class BGSCameraShot;
class VATSCommand;
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(class VATSCommand *apPtr);

class VATSCommand {
public:
  long refCount;
  int eAction;
  unsigned hTarget;
  char actionData[0x108];
  float fFakeShotFrequency;
  char playbackData[8];
  unsigned char ucFireShots;
  unsigned char bStranger : 1;
  char shotState[14];
  VATSCommand();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *value) : ptr(value) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
  ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>
    CommandPtr;
class VATS {
public:
  char eventSinks[0x28];
  struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    CommandPtr &operator[](unsigned index) const { return static_cast<CommandPtr *>(data)[index]; }
    void Append(const CommandPtr &command) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned index = AddUninitialized(functor, capacity, sizeof(CommandPtr));
      if (index != UINT32_MAX) new (&(*this)[index]) CommandPtr(command);
    }
  } CommandsA;
  int eMode;
  VATSCameraContext &rCameraContext;
  char playbackState[0x80];
  mutable BSSpinLock kSpinLock;
  void InitPlayerDeath();
};
class PlayerCharacter {
public:
  char actorData[0x134];
  unsigned actorState;
  bool HasState(unsigned bit) const { return ((actorState >> bit) & 1) != 0; }
};
extern PlayerCharacter *pPlayer_2;
extern BSTimer appTimer;
extern bool VATS_GetCurrentAction(const VATS *, void *);
extern void VATS_ClearCommandList(VATS *);
extern void BSTimer_SetGlobalTimeMultiplier(BSTimer *, float, bool);
extern void BSTArray_Remove_VATSCommand(void *, unsigned, unsigned);

extern unsigned hPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void VATS_SetMode(VATS *, int);

// src: PC_PDB_2019 0x140fe1e30
void VATS::InitPlayerDeath() {
  {
    bool canQuit = true;
    BSAutoLock<BSSpinLock> guard(kSpinLock);
    if (!eMode) canQuit = false;
    if (CommandsA.size && CommandsA[0].ptr->eAction == 9) canQuit = false;
    if (canQuit) {
      CommandPtr spcurrCommand;
      if (pPlayer_2->HasState(21) ||
          (VATS_GetCurrentAction(this, &spcurrCommand) && spcurrCommand.ptr->bStranger)) {
        CommandPtr command;
        bool haveAction;
        {
          BSAutoLock<BSSpinLock> innerLock(kSpinLock);
          if (CommandsA.size) {
            VATSCommand *current = CommandsA[0].ptr;
            if (current != command.ptr) {
              VATSCommand *old = command.ptr;
              command.ptr = current;
              if (current) _InterlockedIncrement(&current->refCount);
              BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
            }
          }
          haveAction = command.ptr != 0;
        }
        if (haveAction && command.ptr->ucFireShots > 1)
          command.ptr->fFakeShotFrequency = 0.0f;
        if (CommandsA.size > 1)
          BSTArray_Remove_VATSCommand(&CommandsA, 1, CommandsA.size - 1);
      } else {
        VATS_ClearCommandList(this);
        BSTimer_SetGlobalTimeMultiplier(&appTimer, 1.0f, false);
      }
    }
  }
  CommandPtr deathCommand(new VATSCommand);
  deathCommand.ptr->eAction = 9;
  deathCommand.ptr->hTarget = hPlayer_2;
  CommandsA.Append(deathCommand);
  VATS_SetMode(this, ::VATS::VATS_PLAYBACK);
  BSTSingletonSDMBase_pinstanceS_PlayerCamera->StartPlayerDeathCamera();
}
}   // namespace ns_VATS_InitPlayerDeath

// @f4 0x140fe20e0  game/ai/combat/VATS.cpp:2331
namespace ns_VATS_QuitVATSPlayback {
class VATS;
class BGSCameraShot;
class VATSCommand;
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(class VATSCommand *apPtr);

class VATSCommand {
public:
  long refCount;
  int eAction;
  char actionData[0x10c];
  unsigned playbackState;
  char playbackData[8];
  unsigned char remainingActions, playbackFlags;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>
    CommandPtr;
class VATS {
public:
  char eventSinks[0x28];
  struct {
    CommandPtr *data;
    unsigned __int64 capacity;
    unsigned size;
  } CommandsA;
  int eMode;
  VATSCameraContext &rCameraContext;
  char playbackState[0x80];
  mutable BSSpinLock kSpinLock;
  bool GetCurrentAction(CommandPtr &aspCommand) const {
    BSAutoLock<BSSpinLock> guard(kSpinLock);
    if (aspCommand.ptr) {
      VATSCommand *old = aspCommand.ptr;
      aspCommand.ptr = 0;
      BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
    }
    if (CommandsA.size) {
      VATSCommand *command = CommandsA.data[0].ptr;
      VATSCommand *old = aspCommand.ptr;
      if (command != old) {
        aspCommand.ptr = command;
        if (command)
          _InterlockedIncrement(&command->refCount);
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
      }
    }
    return aspCommand.ptr != 0;
  }
  void QuitVATSPlayback(bool, bool, bool);
};
class PlayerCharacter {
public:
  char actorData[0x134];
  unsigned actorState;
  bool HasState(unsigned bit) const { return ((actorState >> bit) & 1) != 0; }
};
extern PlayerCharacter *pPlayer_2;
extern BSTimer appTimer;
extern bool VATS_GetCurrentAction(const VATS *, void *);
extern void VATS_ClearCommandList(VATS *);
extern void BSTimer_SetGlobalTimeMultiplier(BSTimer *, float, bool);
extern void BSTArray_Remove_VATSCommand(void *, unsigned, unsigned);

// src: PC_PDB_2019 0x140fe20e0
void VATS::QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback,
                            bool abForceQuitNow) {
  bool canQuit = true;
  BSAutoLock<BSSpinLock> guard(kSpinLock);
  if (!eMode)
    canQuit = false;
  if (!abForceQuit && CommandsA.size && CommandsA.data[0].ptr->eAction == 9)
    canQuit = false;
  if (canQuit) {
    CommandPtr spcurrCommand;
    if (abFinishCommandPlayback || pPlayer_2->HasState(21) ||
        (VATS_GetCurrentAction(this, &spcurrCommand) &&
         (spcurrCommand.ptr->playbackFlags & 1))) {
      CommandPtr command;
      if (GetCurrentAction(command) && command.ptr->remainingActions > 1) {
        if (abForceQuitNow)
          command.ptr->remainingActions = 0;
        command.ptr->playbackState = 0;
      }
      if (CommandsA.size > 1)
        BSTArray_Remove_VATSCommand(&CommandsA, 1, CommandsA.size - 1);
    } else {
      VATS_ClearCommandList(this);
      BSTimer_SetGlobalTimeMultiplier(&appTimer, 1.0f, false);
    }
  }
}
}   // namespace ns_VATS_QuitVATSPlayback

// @f4 0x140fe2340  game/ai/combat/VATS.cpp:1827
namespace ns_VATS_GetConditionFunctionAction {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* object) throw();                            // releases a reference

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Object;

void BSTArray_ForEach_lambda_bbf9dfaf(void* table, Object*** out);

struct VATS
{
    bool VATS_GetConditionFunctionAction(Object** out);

    char pad00[0x28];
    char table[0xd0 - 0x28];        // 0x28
    BSSpinLock lock;                // 0xd0
};

bool VATS::VATS_GetConditionFunctionAction(Object** aspCommand)
{
    bool found;
    {
        BSAutoLock guard(&lock);
        Object* old = *aspCommand;
        if (old)
        {
            *aspCommand = 0;
            BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
        }
        Object** copy = aspCommand;
        BSTArray_ForEach_lambda_bbf9dfaf(table, &copy);
        found = *aspCommand != 0;
    }
    return found;
}
}   // namespace ns_VATS_GetConditionFunctionAction

// @f4 0x140fe3ab0  game/ai/combat/VATS.cpp:2587
namespace ns_VATS_GetPlayerUpdateMult {
extern float real_3f800000;
extern float BSTimer_fGlobalTimeMultiplier;
extern float BSTimer_fGlobalTimeMultiplierTarget;
extern float fVATSReloadMinTimeMult_uValue_str;

struct BGSCameraShot {
    unsigned char unk0[0x70];
    float Data_fPlayerTimeMult;
    bool IsInitialized() const;
};

struct VATSCameraContext {
    unsigned char unk0[0x18];
    BGSCameraShot* pCamera;
};

struct Counted {
    unsigned int unk0;
    int type;
};

extern void Release(Counted* p);

class VATSCommand;
template <typename T>
struct SmartCmd {
    Counted* ptr;
    SmartCmd() : ptr(0) {}
    ~SmartCmd() { Release(ptr); }
};

struct VATS;
extern bool VATS_GetCurrentAction(const VATS* self, SmartCmd<VATSCommand>& out);

struct VATS {
    unsigned char unk0[0x40];
    int mode40;
    unsigned int unk44;
    VATSCameraContext* rCameraContext;
    unsigned char unk50[0x34];
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    unsigned char unk8C[0x44];
    BSSpinLock lock;

    float GetPlayerUpdateMult();
};

// src: PC_PDB_2019 0x140fe3ab0
float VATS::GetPlayerUpdateMult() {
    float mult = real_3f800000;
    if (mode40 == 1) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (rCameraContext->pCamera && rCameraContext->pCamera->IsInitialized()) {
            float v = rCameraContext->pCamera->Data_fPlayerTimeMult;
            if (v > 0.0f) {
                mult = v;
            }
        }
    }
    if (fMagicTimeSlowdown > 0.0f) {
        mult *= fPlayerMagicTimeSlowdown / fMagicTimeSlowdown;
    }
    if (BSTimer_fGlobalTimeMultiplier > 0.0f) {
        mult *= BSTimer_fGlobalTimeMultiplierTarget / BSTimer_fGlobalTimeMultiplier;
    } else {
        mult = 0.0f;
    }
    SmartCmd<VATSCommand> spcurrentCommand;
    if (mult > 0.0f && BSTimer_fGlobalTimeMultiplier > 0.0f && VATS_GetCurrentAction(this, spcurrentCommand) && spcurrentCommand.ptr->type == 5) {
        float scaled = BSTimer_fGlobalTimeMultiplier * mult;
        scaled = (scaled > fVATSReloadMinTimeMult_uValue_str) ? scaled : fVATSReloadMinTimeMult_uValue_str;
        mult = scaled / BSTimer_fGlobalTimeMultiplier;
    }
    return mult;
}
}   // namespace ns_VATS_GetPlayerUpdateMult

// @f4 0x140fe3c00  game/ai/combat/VATS.cpp:2638
namespace ns_VATS_GetTargetUpdateMult {
class VATS;
class BGSCameraShot;
class VATSCommand;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void * aHandle, void * spSmartPointerOut);
extern float VATS_GetPlayerUpdateMult(VATS const *self);
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(class VATSCommand * apPtr);
extern bool BGSCameraShot_IsInitialized(BGSCameraShot const *self);

struct TESObjectREFR {
    char form[0x20];
    BSHandleRefObject handleRef;
};
class VATSCommand {
public:
    long refCount;
    int eAction;
    unsigned hTarget;
    char actionData[0x116];
    unsigned char bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1;
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> CommandPtr;
struct TargetPtr {
    TESObjectREFR *ptr;
    explicit TargetPtr(TESObjectREFR *p) : ptr(p) {}
    ~TargetPtr() { if (ptr) ptr->handleRef.DecRefCount(); }
};
class BGSCameraShot {
public:
    char shotData[0x74];
    float targetUpdateMult;
};
struct VATSCameraContext {
    void *pForceCameraPath, *pCameraPath, *pCameraList;
    BGSCameraShot *pCamera;
};
class VATS {
public:
    char eventSinks[0x28];
    struct { CommandPtr *data; unsigned __int64 capacity; unsigned size; } CommandsA;
    int eMode;
    VATSCameraContext &rCameraContext;
    char playbackState[0x80];
    mutable BSSpinLock kSpinLock;
    bool GetCurrentAction(CommandPtr &aspCommand) const {
        BSAutoLock<BSSpinLock> guard(kSpinLock);
        if (aspCommand.ptr) {
            VATSCommand *old = aspCommand.ptr;
            aspCommand.ptr = 0;
            BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
        }
        if (CommandsA.size) {
            VATSCommand *command = CommandsA.data[0].ptr;
            VATSCommand *old = aspCommand.ptr;
            if (command != old) {
                if (command) _InterlockedIncrement(&command->refCount);
                aspCommand.ptr = command;
                BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
            }
        }
        return aspCommand.ptr != 0;
    }
    float GetTargetUpdateMult(const TESObjectREFR *apUpdatingRef) const;
};
extern float BSTimer_fGlobalTimeMultiplier, BSTimer_fGlobalTimeMultiplierTarget;

// src: PC_PDB_2019 0x140fe3c00
float VATS::GetTargetUpdateMult(const TESObjectREFR *apUpdatingRef) const
{
    float updateMult = 1.0f;
    bool synced = false;
    if (eMode == 1) {
        BSAutoLock<BSSpinLock> guard(kSpinLock);
        if (apUpdatingRef) {
            CommandPtr spcommand;
            if (GetCurrentAction(spcommand) && spcommand.ptr->bSyncedAnim) {
                TESObjectREFR *target = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&spcommand.ptr->hTarget, &target);
                TargetPtr sptarget(target);
                synced = sptarget.ptr == apUpdatingRef;
                if (synced)
                    updateMult = VATS_GetPlayerUpdateMult(this);
            }
        }
        if (!synced && rCameraContext.pCamera && BGSCameraShot_IsInitialized(rCameraContext.pCamera)) {
            float multiplier = rCameraContext.pCamera->targetUpdateMult;
            if (multiplier > 0.0f)
                updateMult = multiplier;
        }
    }
    if (!synced) {
        if (BSTimer_fGlobalTimeMultiplier > 0.0f)
            updateMult *= BSTimer_fGlobalTimeMultiplierTarget / BSTimer_fGlobalTimeMultiplier;
        else
            return 0.0f;
    }
    return updateMult;
}
}   // namespace ns_VATS_GetTargetUpdateMult

// @f4 0x140fe3f00  game/ai/combat/VATS.cpp:2940
struct LockGuard {
    BSSpinLock* target;
    LockGuard(BSSpinLock* lock) : target(lock) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
};

struct LocalS {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint32_t m_o38;
    uint32_t m_o3c;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint64_t m_o60;
    uint64_t m_o68;
    uint64_t m_o70;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint64_t m_o98;
    uint64_t m_oa0;
    uint64_t m_oa8;
    uint64_t m_ob0;
    uint64_t m_ob8;
    uint64_t m_oc0;
    uint64_t m_oc8;
    BSSpinLock m_od0;
};

void BSTArray_DestructItems_VATSCommand(void*, uint32_t, uint32_t);

void VATS_RemoveLastCommand(LocalS* self) {
    LockGuard guard(&self->m_od0);
    BSTArray_DestructItems_VATSCommand(&self->m_o28, self->m_o38 - 1, 1);
    --self->m_o38;
}

// @f4 0x140fe3fb0  game/ai/combat/VATS.cpp:4521
namespace ns_VATS_CanActivateCriticals {
class VATSCommand
{
public:
    volatile long uiRefCount;  // +0x000
    uint8_t unk004[0x121 - 0x4];
    uint8_t ucFlags121;        // +0x121
    uint8_t ucFlags122;        // +0x122
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object) { _InterlockedIncrement(&object->uiRefCount); }
    static void Release(T* object);
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pObject != other.pObject)
        {
            T* old = pObject;
            pObject = other.pObject;
            if (pObject)
                RefManager<T>::Acquire(pObject);
            RefManager<T>::Release(old);
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE
    };

    virtual ~VATS();

    bool CanActivateCriticals() const;

    uint8_t unk08[0x28 - 0x8];
    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;  // +0x28
    VATS_MODE_ENUM eMode;  // +0x40
    uint8_t unk44[0xd0 - 0x44];
    mutable BSSpinLock kSpinLock;  // +0xd0
};

// src: PC_PDB_2019 0x140fe3fb0
bool VATS::CanActivateCriticals() const
{
    bool result = true;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> command;
    bool hasCommand;
    {
        BSAutoLock<BSSpinLock> lock(kSpinLock);
        if (CommandsA.size != 0)
            command = CommandsA[0];
        hasCommand = command.get() != 0;
    }
    if (hasCommand)
    {
        if (!(command->ucFlags121 & 1) && (!(command->ucFlags122 & 1) || CommandsA.size > 1))
            result = true;
        else
            result = false;
    }
    return result;
}
}   // namespace ns_VATS_CanActivateCriticals

// @f4 0x140fe55d0  game/ai/combat/VATS.cpp:4019
namespace ns_VATS_ProcessEvent_TESHitEvent {
class TESForm;
class TESObjectWEAP;
class TESAmmo;
class SpellItem;
class NiAVObject;
class Projectile;
class BSLight;
class TESIdleForm;
class VATSCameraContext;
class VATSCommand;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }   // name is a guess
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }   // name is a guess

    volatile long uiRefCount;   // +0x00, name is a guess
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr);
};

template <class T>
void BSTSmartPointerIntrusiveRefCount<T>::Release(T* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0)
        delete apPtr;
}

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// The command keeps its own hit data, so its release is written in the command's unit.
template <>
void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand* apPtr);

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& aRhs);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused000(), Unused008(), Unused010(), Unused018(), Unused020(), Unused028();
    virtual void Unused030(), Unused038(), Unused040(), Unused048(), Unused050(), Unused058();
    virtual void Unused060(), Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void Unused090(), Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8();
    virtual void Unused0C0(), Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8();
    virtual void Unused0F0(), Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118();
    virtual void Unused120(), Unused128(), Unused130(), Unused138(), Unused140(), Unused148();
    virtual void Unused150(), Unused158(), Unused160(), Unused168(), Unused170(), Unused178();
    virtual void Unused180(), Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8();
    virtual void Unused1B0(), Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8();
    virtual void Unused1E0(), Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208();
    virtual void Unused210(), Unused218(), Unused220(), Unused228(), Unused230(), Unused238();
    virtual void Unused240(), Unused248();

    TESFileContainer SourceFiles;        // +0x08
    unsigned int iFormFlags;             // +0x10
    unsigned int iFormID;                // +0x14
    unsigned short sInGameFormFlags;     // +0x18
    unsigned char cFormType;             // +0x1A
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots before IsDead (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278();
    virtual void Unused280(), Unused288(), Unused290(), Unused298(), Unused2A0(), Unused2A8();
    virtual void Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8(), Unused2D0(), Unused2D8();
    virtual void Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338();
    virtual void Unused340(), Unused348(), Unused350(), Unused358(), Unused360(), Unused368();
    virtual void Unused370(), Unused378(), Unused380(), Unused388(), Unused390(), Unused398();
    virtual void Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8();
    virtual void Unused400(), Unused408(), Unused410(), Unused418(), Unused420(), Unused428();
    virtual void Unused430(), Unused438(), Unused440(), Unused448(), Unused450(), Unused458();
    virtual void Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8();
    virtual void Unused4C0(), Unused4C8(), Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8();
    virtual void Unused4F0(), Unused4F8(), Unused500(), Unused508(), Unused510(), Unused518();
    virtual void Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578();
    virtual void Unused580(), Unused588(), Unused590(), Unused598(), Unused5A0(), Unused5A8();
    virtual void Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8(), Unused5D0(), Unused5D8();
    virtual void Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600

    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    void ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource);
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;
class PlayerCharacter : public Actor
{
public:
    static PlayerCharacter* GetSingleton() { return pPlayer_2; }
};

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
class UI
{
public:
    static UI* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
    const BSFixedString& QVATSMenu();
}

namespace ActionPoints
{
    enum Action
    {
        kActionUnknown12 = 12   // name unknown
    };
}

// Called by its address: ActionPoints::IsMeleeAttackAction.
bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action aeAction);
// Called by their addresses: `anonymous namespace'::IncreaseCriticalCharge and SpendCriticalCharge.
void IncreaseCriticalCharge_VATS();
void SpendCriticalCharge();

// Three 16-byte vectors; only the layout matters here.
struct __declspec(align(16)) NiPoint3A   // name is a guess
{
    float x;
    float y;
    float z;
    float w;
};

class bhkNPCollisionObject;

struct DamageImpactData
{
    NiPoint3A unknown00;   // meaning unknown
    NiPoint3A unknown10;   // meaning unknown
    NiPoint3A unknown20;   // meaning unknown
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // +0x30, name is a guess
};

typedef int STAGGER_MAGNITUDE;

namespace BGSBodyPartDefs
{
    typedef int LIMB_ENUM;
}

class HitData
{
public:
    DamageImpactData ImpactData;                       // +0x00
    BSPointerHandle<Actor> hAggressor;                 // +0x40
    BSPointerHandle<Actor> hTarget;                    // +0x44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // +0x48
    NiPointer<BGSAttackData> spAttackData;             // +0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // +0x58
    SpellItem* pCriticalEffect;                        // +0x68
    SpellItem* pHitEffect;                             // +0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // +0x78
    const TESAmmo* pAmmo;                              // +0x80
    void* pDamageTypesA;                               // +0x88, BSTArray of damage types (not used here)
    float fHealthDamage;                               // +0x90
    float fTotalDamage;                                // +0x94
    float fPhysicalDamage;                             // +0x98
    float fTargetedLimbDamage;                         // +0x9C
    float fPercentBlocked;                             // +0xA0
    float fResistedPhysicalDamage;                     // +0xA4
    float fResistedTypedDamage;                        // +0xA8
    STAGGER_MAGNITUDE eStagger;                        // +0xAC
    float fSneakAttackBonus;                           // +0xB0
    float fBonusHealthDamageMult;                      // +0xB4
    float fPushBack;                                   // +0xB8
    float fReflectedDamage;                            // +0xBC
    float fCriticalDamageMult;                         // +0xC0
    uint32_t uiFlags;                                  // +0xC4
    bool IsCritical() const { return (uiFlags >> 5) & 1; }
    BGSEquipIndex EquipIndex;                          // +0xC8
    uint32_t uiMaterial;                               // +0xCC
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;            // +0xD0
};

class VATSCommand : public BSIntrusiveRefCounted
{
public:
    VATSCommand();

    ActionPoints::Action eAction;                    // +0x004
    BSPointerHandle<TESObjectREFR> hTarget;          // +0x008
    BGSBodyPartDefs::LIMB_ENUM eLimb;                // +0x00C
    NiPointer<NiAVObject> spAimAtObj;                // +0x010
    HitData hitData;                                 // +0x020
    SpellItem* pMeleeImpactEffect;                   // +0x100
    float fActionPointCost;                          // +0x108
    float fMinActionTime;                            // +0x10C
    float fActionExecuteDelay;                       // +0x110
    float fFakeShotFrequency;                        // +0x114
    float fDamageMult;                               // +0x118
    unsigned int uiLoadedAmmoCount;                  // +0x11C
    unsigned char ucFireShots;                       // +0x120
    bool bStranger : 1;                              // +0x121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                             // +0x122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

namespace VATSUtils
{
    void StopCommandAction(const VATSCommand& arCommand, Actor& arActor);
}

class TESHitEvent
{
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    HitData HitData;                       // +0x00
    NiPointer<TESObjectREFR> spTarget;     // +0xE0
    NiPointer<TESObjectREFR> spCause;      // +0xE8
    BSFixedString Material;                // +0xF0
    unsigned int uiSourceFormID;           // +0xF8
    unsigned int uiProjectileFormID;       // +0xFC
    bool bUsesHitData;                     // +0x100
};

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,   // names are guesses
    BSEventNotifyControl_Stop = 1
};

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource);
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESDeathEvent;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern SettingT<INISettingCollection> bVATSCriticalDeathPlayback;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                  // UI::pinstanceS (unbound in the map)
extern BGSEquipIndex BGSEquipIndex_DEFAULT;        // the default equip index
extern Actor* TESObjectREFR_pPlayerRefr;               // guess: the player actor
extern PlayerCharacter* pPlayer_2;     // the player character singleton

class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent>
{
public:
    enum VATS_MODE_ENUM
    {
        kModeUnknown0 = 0   // values unknown
    };

    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*);

    __declspec(noalias) bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand) const;
    void DoVATSPlayback(VATSCommand& arCommand, bool abStranger);
    static void InitializeCommand(VATSCommand& arCommand, BSPointerHandle<TESObjectREFR> ahTarget, ActionPoints::Action aeAction);

    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;   // +0x28
    VATS_MODE_ENUM eMode;                            // +0x40
    VATSCameraContext* pCameraContext;               // +0x48 (a reference in the source)
    float fCastingAfterKillDelay;                    // +0x50
    NiPointer<Projectile> spFirstProjectile;         // +0x58
    NiPointer<Projectile> spLastProjectile;          // +0x60
    float fFakeShotCounter;                          // +0x68
    TESIdleForm* pMeleeAttack;                       // +0x70
    NiPointer<BSLight> spVATSLight;                  // +0x78
    int iKillCount;                                  // +0x80
    float fMagicTimeSlowdown;                        // +0x84
    float fPlayerMagicTimeSlowdown;                  // +0x88
    NiPointer<TESObjectREFR> spVATSTarget;           // +0x90
    NiPointer<Actor> spVATSAttacker;                 // +0x98
    NiPointer<Actor> spStranger;                     // +0xA0
    NiPointer<Projectile> spPredictionProjectile;    // +0xA8
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand;    // +0xB0
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spSightedCommand;   // +0xB8
    float fVATSPlaybackTimer;                        // +0xC0
    float fVATSCommandTimer;                         // +0xC4
    bool bProjectileNearTarget;                      // +0xC8
    bool bApplyCritical;                             // +0xC9
    bool bFirstAttackExecuted;                       // +0xCA
    bool bFirstAttackFired;                          // +0xCB
    bool bReadyForShutdown;                          // +0xCC
    bool bWantsStranger;                             // +0xCD
};

// src: PC_PDB_2019 0x140fe55d0
BSEventNotifyControl VATS::ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*)
{
    if (spVATSAttacker) {
        TESObjectREFR* pCause = arEvent.GetCause();
        if (pCause && pCause == spVATSAttacker) {
            BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand;
            if (GetCurrentAction(spcommand) && arEvent.HitData.spVATSCommand.pPtr == spcommand.pPtr
                && ActionPoints_IsMeleeAttackAction(spcommand->eAction)) {
                TESObjectREFR* pTarget = arEvent.GetTarget();
                if (pTarget && pTarget == spVATSTarget) {
                    // A melee hit applies the command's impact spell once.
                    if (spcommand->pMeleeImpactEffect && !spcommand->bSyncedAnim) {
                        Actor* pTargetActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
                        if (pTargetActor) {
                            {
                                Actor* pAttacker = spVATSAttacker;
                                BGSObjectInstanceT<TESObjectWEAP> weapon = pAttacker->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
                                if (!weapon.pObject)
                                    weapon = pAttacker->GetUnarmedWeapon();
                                pTargetActor->ApplySpell(spcommand->pMeleeImpactEffect, spVATSAttacker,
                                                         static_cast<TESBoundObject*>(weapon.pObject));
                            }
                            spcommand->pMeleeImpactEffect = 0;
                        }
                    }

                    if (spVATSAttacker == TESObjectREFR_pPlayerRefr && !spcommand->bShotFired) {
                        if (spcommand->bCriticalAttack && spcommand->bSpendCriticalCharge)
                            SpendCriticalCharge();
                        else if (!spcommand->bCriticalAttack && spcommand->bAttackChanceHit && spcommand->bActionExecuteSuccess)
                            IncreaseCriticalCharge_VATS();
                    }

                    if (spcommand->ucFireShots)
                        --spcommand->ucFireShots;
                    spcommand->bShotFired = true;
                    bFirstAttackFired = true;
                    if (spcommand->ucFireShots == 0)
                        VATSUtils::StopCommandAction(*spcommand, *spVATSAttacker);
                }
            }
        }
    } else if (bVATSCriticalDeathPlayback.uValue.b && !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QVATSMenu())
               && arEvent.GetCause() == PlayerCharacter::GetSingleton() && arEvent.GetTarget() && arEvent.GetTarget() != PlayerCharacter::GetSingleton()
               && !arEvent.GetTarget()->IsDead(false) && arEvent.bUsesHitData && arEvent.HitData.IsCritical()) {
        // The player killed someone outside VATS: play the kill back as a critical shot.
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand(new VATSCommand);
        InitializeCommand(*spcommand, arEvent.GetTarget()->GetHandle(), ActionPoints::kActionUnknown12);
        spcommand->bActionExecuteSuccess = true;
        spcommand->bAttackChanceHit = true;
        spcommand->bCriticalAttack = true;
        spcommand->bExecuteAction = false;
        spcommand->bShotFired = true;
        DoVATSPlayback(*spcommand, true);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_VATS_ProcessEvent_TESHitEvent

// @f4 0x140fe5f50  game/ai/combat/VATS.cpp:2704
#pragma push_macro("AllocateDefaultAlignedBytes")
#pragma push_macro("FindCommand")
#pragma push_macro("GetCurrentAmmo")
#pragma push_macro("GetCurrentAmmoCount")
#pragma push_macro("GetInventoryAmmoTotal")
#pragma push_macro("IsAttackAction")
#pragma push_macro("IsMeleeAttackAction")
#pragma push_macro("ReleaseCommand")
#pragma push_macro("SetupReloadCommand")
#pragma push_macro("SetupSightedCommand")
namespace ns_VATS_PrepareCommandQueue {
#define IsAttackAction ActionPoints_IsAttackAction
#define IsMeleeAttackAction ActionPoints_IsMeleeAttackAction
#define FindCommand Find_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_BSTArray
#define GetCurrentAmmoCount Actor_GetCurrentAmmoCount
#define GetCurrentAmmo Actor_GetCurrentAmmo
#define GetInventoryAmmoTotal TESAmmo_GetInventoryAmmoTotal
#define AllocateDefaultAlignedBytes operator_new
#define SetupReloadCommand VATS_SetupReloadCommand
#define SetupSightedCommand VATS_SetupSightedCommand
#define ReleaseCommand BSTSmartPointerIntrusiveRefCount_VATSCommand_Release

class TESAmmo {
public:
  char formData[0x16c];
  unsigned char cFlags;
  bool IsPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};
extern Actor *pPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class ObjectRefHandle {
public:
  unsigned int handle;
  ObjectRefHandle(const ObjectRefHandle &other) : handle(other.handle) {}
};
class VATSCommand {
public:
  VATSCommand(const VATSCommand &);
  long uiRefCount;
  int eAction;
  ObjectRefHandle hTarget;
  unsigned eLimb;
  NiPointer<NiAVObject> spAimAtObj;
  char hitAndEffect[0x108 - 0x18];
  float fActionPointCost;
  char actionSettings[0x120 - 0x10c];
  unsigned char ucFireShots;
  bool bStranger : 1;
  char playbackState[14];
};
extern void ReleaseCommand(VATSCommand *);
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *cmd) : ptr(cmd) {
    if (cmd)
      _InterlockedIncrement(&cmd->uiRefCount);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
    if (other.ptr)
      _InterlockedIncrement(&other.ptr->uiRefCount);
  }
  ~BSTSmartPointer() { ReleaseCommand(ptr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *next = rhs.ptr;
    T *old = ptr;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      ptr = next;
      ReleaseCommand(old);
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};
typedef BSTSmartPointer<VATSCommand> CommandPtr;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool Insert(unsigned, const T &);
};
// @f4-second-body 0x140fec8a0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(unsigned index, const T &value) {
  bool inserted =
      this->InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                this->data, this->capacity, index, sizeof(T));
  if (inserted)
    new (static_cast<T *>(this->data) + index) T(value);
  return inserted;
}
typedef BSTArray<CommandPtr, BSTArrayHeapAllocator> CommandArray;
extern unsigned FindCommand(const CommandArray &, const CommandPtr &);
extern bool IsAttackAction(int);
extern bool IsMeleeAttackAction(int);
extern unsigned GetCurrentAmmoCount(const Actor *, BGSEquipIndex);
extern TESAmmo *GetCurrentAmmo(const Actor *, BGSEquipIndex);
extern unsigned GetInventoryAmmoTotal(TESObjectREFR &, TESAmmo *);
extern void *AllocateDefaultAlignedBytes(size_t);
extern void SetupReloadCommand(const CommandPtr &, ObjectRefHandle,
                               const NiPointer<NiAVObject> &);
extern void SetupSightedCommand(const CommandPtr &, ObjectRefHandle,
                                const NiPointer<NiAVObject> &);
template <class T> inline T Minimum(T a, T b) { return a > b ? b : a; }
class VATS {
protected:
  char eventSinks[0x28];
  CommandArray CommandsA;
  char cameraAndPlayback[0xb0 - 0x40];
  CommandPtr spReloadCommand, spSightedCommand;
  char timersAndFlags[16];
  BSSpinLock kSpinLock;
  void PrepareCommandQueue(CommandPtr &aspCommand);
};

// src: PC_PDB_2019 0x140fe5f50
void VATS::PrepareCommandQueue(CommandPtr &aspCommand) {
  if (!aspCommand.ptr || !IsAttackAction(aspCommand->eAction) ||
      IsMeleeAttackAction(aspCommand->eAction) || aspCommand->bStranger)
    return;
  BSAutoLock<BSSpinLock> lock(kSpinLock);
  unsigned index = FindCommand(CommandsA, aspCommand);
  if (index == ~0u)
    return;
  unsigned loaded = GetCurrentAmmoCount(pPlayer_2, BGSEquipIndex_DEFAULT);
  if (!loaded) {
    SetupReloadCommand(spReloadCommand, aspCommand->hTarget,
                       aspCommand->spAimAtObj);
    CommandsA.Insert(index, spReloadCommand);
    if (aspCommand->eAction == 4) {
      SetupSightedCommand(spSightedCommand, aspCommand->hTarget,
                          aspCommand->spAimAtObj);
      CommandsA.Insert(index + 1, spSightedCommand);
    }
    aspCommand = spReloadCommand;
  } else {
    TESAmmo *ammo = GetCurrentAmmo(pPlayer_2, BGSEquipIndex_DEFAULT);
    unsigned available = ~0u;
    if (!ammo || ammo->IsPlayable())
      available = GetInventoryAmmoTotal(*pPlayer_2, ammo);
    unsigned shots =
        ammo ? Minimum(available, unsigned(aspCommand->ucFireShots)) : 1;
    int originalShots = aspCommand->ucFireShots;
    float totalCost = aspCommand->fActionPointCost;
    aspCommand->ucFireShots =
        Minimum(static_cast<unsigned char>(loaded), aspCommand->ucFireShots);
    float costPerShot = totalCost / originalShots;
    aspCommand->fActionPointCost = aspCommand->ucFireShots * costPerShot;
    if (loaded < shots) {
      unsigned char remaining = static_cast<unsigned char>(shots - loaded);
      void *storage = AllocateDefaultAlignedBytes(sizeof(VATSCommand));
      CommandPtr spsplitAttack(
          storage ? new (storage) VATSCommand(*aspCommand.ptr) : 0);
      spsplitAttack->ucFireShots = remaining;
      spsplitAttack->fActionPointCost = remaining * costPerShot;
      CommandsA.Insert(index + 1, spsplitAttack);
    }
  }
}
}   // namespace ns_VATS_PrepareCommandQueue
#pragma pop_macro("AllocateDefaultAlignedBytes")
#pragma pop_macro("FindCommand")
#pragma pop_macro("GetCurrentAmmo")
#pragma pop_macro("GetCurrentAmmoCount")
#pragma pop_macro("GetInventoryAmmoTotal")
#pragma pop_macro("IsAttackAction")
#pragma pop_macro("IsMeleeAttackAction")
#pragma pop_macro("ReleaseCommand")
#pragma pop_macro("SetupReloadCommand")
#pragma pop_macro("SetupSightedCommand")

// @f4 0x140fe6300  game/ai/combat/VATS.cpp:2787
namespace ns_VATS_SetupAttackerWarp {
class HandleManager;
class NiAVObject;
class SpellItem;
class VATSCameraContext;
class Projectile;
class BSLight;
class TESIdleForm;
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class TESDeathEvent;
class BSTSingletonSDMOpStaticBuffer;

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


// src: PC_PDB_2019 (TESBoundObject; 0x68 bytes)
class TESBoundObject : public TESForm
{
public:
    // src: PC_PDB_2019 (the bounds and the rest of TESBoundObject, 20 to 68)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t PreviewTransform_pTransform;                 // 58
    uint64_t SoundTagComponent;                 // 60
};

// src: PC_PDB_2019 (TESFullName; 0x10 bytes)
class TESFullName
{
public:
    virtual ~TESFullName();

    void* fullName;             // 08  BSFixedString
};

// src: PC_PDB_2019 (TESObjectWEAP: TESBoundObject at 0, TESFullName at 68, BGSModelMaterialSwap at 78)
// src: modding-community layout (the animation type at 2cf)
class TESObjectWEAP : public TESBoundObject, public TESFullName, public TESModel
{
public:
    // src: PC_PDB_2019 (the rest of BGSModelMaterialSwap, the other base sub-objects and the weapon data, 80 to 2c8)
    uint64_t cModel_pData;                 // 80
    uint64_t pTexturesA;                 // 88
    uint64_t pMaterialsA;                 // 90
    uint64_t pAddonsA;                 // 98
    uint64_t unka0;                 // a0
    uint64_t pSwapForm;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t TextureName_pData;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t pFormEnchanting;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t pData;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t pEquipSlot;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t Icon_TextureName_pData;                // 118
    uint64_t unk120;                // 120
    uint64_t pPickupSound;                // 128
    uint64_t pPutdownSound;                // 130
    uint64_t unk138;                // 138
    uint64_t pBlockBashImpactDataSet;                // 140
    uint64_t pAltBlockMaterialType;                // 148
    uint64_t unk150;                // 150
    uint64_t unk158;                // 158
    uint64_t pKeywordsA;                // 160
    uint64_t unk168;                // 168
    uint64_t unk170;                // 170
    uint64_t unk178;                // 178
    uint64_t unk180;                // 180
    uint64_t unk188;                // 188
    uint64_t pInstanceNamingRules;                // 190
    uint64_t unk198;                // 198
    uint64_t unk1a0;                // 1a0
    uint64_t WeaponData_pAttackSound;                // 1a8
    uint64_t WeaponData_pAttackSound2D;                // 1b0
    uint64_t WeaponData_pAttackLoop;                // 1b8
    uint64_t WeaponData_pAttackFailSound;                // 1c0
    uint64_t WeaponData_pIdleSound;                // 1c8
    uint64_t WeaponData_pEquipSound;                // 1d0
    uint64_t WeaponData_pUnEquipSound;                // 1d8
    uint64_t WeaponData_pFastEquipSound;                // 1e0
    uint64_t WeaponData_pBlockBashData;                // 1e8
    uint64_t WeaponData_pImpactDataSet;                // 1f0
    uint64_t WeaponData_pNPCAddAmmoList;                // 1f8
    uint64_t WeaponData_pAmmo;                // 200
    uint64_t WeaponData_pEquipSlot;                // 208
    uint64_t WeaponData_pEffect;                // 210
    uint64_t WeaponData_pKeywords;                // 218
    uint64_t WeaponData_pAimModel;                // 220
    uint64_t WeaponData_pZoomData;                // 228
    uint64_t WeaponData_pRangedData;                // 230
    uint64_t WeaponData_pEnchantments;                // 238
    uint64_t WeaponData_pMaterialSwapA;                // 240
    uint64_t WeaponData_pDamageTypesA;                // 248
    uint64_t WeaponData_pActorValuesA;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2a0;                // 2a0
    uint64_t unk2a8;                // 2a8
    uint64_t unk2b0;                // 2b0
    uint64_t WeaponData_pSkill;                // 2b8
    uint64_t WeaponData_pResistance;                // 2c0
    uint32_t unk2c8;                        // 2c8
    uint16_t WeaponData_usRank;                        // 2cc
    uint8_t WeaponData_cAccuracyBonus;                         // 2ce
    int8_t animationType;                   // 2cf
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count at 00)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;            // 00
};

// src: PC_PDB_2019 (TBO_InstanceData, the counted instance data of an object)
// src: modding-community layout (a virtual destructor, then its BSIntrusiveRefCounted base with the count at 08)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
// Drops its reference when it goes out of scope; the last reference deletes the object.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        // Q14: the pointer is read into a local once; testing and deleting through the member reads it again
        // after the count is dropped and is 20 bytes longer.
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;                 // 00
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dffdd0
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    // src: PC_PDB_2019 0x140dffd00
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>, NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by its owner.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (drops the reference that a handle lookup added to the pointer it filled, when it goes out of
// scope; it is made only where the lookup found the reference)
template <class T>
class BSScopedHandleRelease
{
public:
    explicit BSScopedHandleRelease(NiPointer<T>& arspPointer) : rspPointer(arspPointer) {}
    ~BSScopedHandleRelease() { rspPointer->DecRefCount(); }

    NiPointer<T>& rspPointer;

private:
    BSScopedHandleRelease(const BSScopedHandleRelease&);
    BSScopedHandleRelease& operator=(const BSScopedHandleRelease&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (ActionPoints::Action)
namespace ActionPoints
{
    // The actions themselves are not used here.
    enum Action
    {
    };
}

// src: PC_PDB_2019 0x140699530 (ActionPoints::IsMeleeAttackAction)
bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action aeAction);

// src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        // src: reasoned name (no limb)
        LIMB_NONE = -1
    };
}

// src: PC_PDB_2019 (HitData; 0xe0 bytes, the size taken from the layout of VATSCommand)
// src: reasoned layout (16-byte aligned, as its offset in VATSCommand shows; the members are not used here and
// stand as 8-byte words)
class __declspec(align(16)) HitData
{
public:
    uint64_t unk00;       // 00
    uint64_t unk08;       // 08
    uint64_t unk10;       // 10
    uint64_t unk18;       // 18
    uint64_t unk20;       // 20
    uint64_t unk28;       // 28
    uint64_t unk30;       // 30
    uint64_t unk38;       // 38
    uint64_t unk40;       // 40
    uint64_t unk48;       // 48
    uint64_t unk50;       // 50
    uint64_t unk58;       // 58
    uint64_t unk60;       // 60
    uint64_t unk68;       // 68
    uint64_t unk70;       // 70
    uint64_t unk78;       // 78
    uint64_t unk80;       // 80
    uint64_t unk88;       // 88
    uint64_t unk90;       // 90
    uint64_t unk98;       // 98
    uint64_t unka0;       // a0
    uint64_t unka8;       // a8
    uint64_t unkb0;       // b0
    uint64_t unkb8;       // b8
    uint64_t unkc0;       // c0
    uint64_t unkc8;       // c8
    uint64_t unkd0;       // d0
    uint64_t unkd8;       // d8
};

// src: PC_PDB_2019 (VATSCommand: BSIntrusiveRefCounted at 00; 0x130 bytes)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    ActionPoints::Action eAction;             // 04
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    BGSBodyPartDefs::LIMB_ENUM eLimb;         // 0c
    NiAVObject* spAimAtObj;                   // 10  NiPointer<NiAVObject>
    HitData hitData;                          // 20
    SpellItem* pMeleeImpactEffect;            // 100
    float fActionPointCost;                   // 108
    float fMinActionTime;                     // 10c
    float fActionExecuteDelay;                // 110
    float fFakeShotFrequency;                 // 114
    float fDamageMult;                        // 118
    unsigned int uiLoadedAmmoCount;           // 11c
    unsigned char ucFireShots;                // 120
    bool bStranger : 1;                       // 121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                      // 122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

static_assert(sizeof(VATSCommand) == 0x130, "VATSCommand is 0x130 bytes");

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410aeac0
    static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// src: PC_PDB_2019 (VATSUtils)
namespace VATSUtils
{
    // src: PC_PDB_2019 0x140fe7bb0
    bool SetupDeferredPath(const NiPointer<Actor>& arspActor, const NiPointer<TESObjectREFR>& arspTarget,
        float afDistance);
    // src: PC_PDB_2019 0x140fe7e10
    bool SetupDeferredClosePointPath(const NiPointer<Actor>& arspActor, const NiPointer<TESObjectREFR>& arspTarget,
        float afMinDistance, float afMaxDistance);
}

// src: PC_PDB_2019 0x143726c10
extern SettingT<GameSettingCollection> fVATSStrangerDistance;
// src: PC_PDB_2019 0x143726c28
extern SettingT<GameSettingCollection> fVATSStrangerMaxDistance;
// src: PC_PDB_2019 0x143726ca0
extern SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult;
// src: PC_PDB_2019 0x143726cb8
extern SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult;


// src: PC_PDB_2019 (BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>, at 20)
template <class T, class Buffer>
class BSTSingletonSDM
{
public:
    bool bInitialized;   // 00  src: reasoned name (the one byte of the singleton base)
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the allocator at 00, the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (VATS: four event sinks at 00 to 18, the singleton base at 20, CommandsA at 28)
class VATS : public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<ProjectileBeginUpdateEvent>,
    public BSTEventSink<TESHitEvent>, public BSTEventSink<TESDeathEvent>,
    public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 (VATS::VATS_MODE_ENUM)
    // The modes themselves are not used here.
    enum VATS_MODE_ENUM
    {
    };

protected:
    void SetupAttackerWarp(VATSCommand& arCommand);

public:
    BSTArray<BSTSmartPointer<VATSCommand> > CommandsA;   // 28
    VATS_MODE_ENUM eMode;                            // 40
    VATSCameraContext* pCameraContext;               // 48  a reference in the source
    float fCastingAfterKillDelay;                    // 50
    NiPointer<Projectile> spFirstProjectile;         // 58
    NiPointer<Projectile> spLastProjectile;          // 60
    float fFakeShotCounter;                          // 68
    TESIdleForm* pMeleeAttack;                       // 70
    NiPointer<BSLight> spVATSLight;                  // 78
    int iKillCount;                                  // 80
    float fMagicTimeSlowdown;                        // 84
    float fPlayerMagicTimeSlowdown;                  // 88
    NiPointer<TESObjectREFR> spVATSTarget;           // 90
    NiPointer<Actor> spVATSAttacker;                 // 98
    NiPointer<Actor> spStranger;                     // a0
};

// src: PC_PDB_2019 0x140fe6300
// Sets up the path on which VATS warps the attacker for a command: the stranger goes to a point close to the
// command's target, an attacker making a melee attack goes towards the VATS target until it is within the reach of
// its current weapon.
void VATS::SetupAttackerWarp(VATSCommand& arCommand)
{
    // Only a command that fires and is not played as a synced animation warps the attacker.
    if (arCommand.ucFireShots && !arCommand.bSyncedAnim) {
        // Look up the reference the command targets.
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arCommand.hTarget, spref);
        if (spref) {
            // Q14: the reference the lookup added is dropped through a holder that refers to spref itself and does
            // not test it again; one owning pointer with a destructor that tests for null tests it again before the
            // release (406 bytes), and a holder that copies the pointer keeps the copy in a stack slot of its own.
            BSScopedHandleRelease<TESObjectREFR> sprefRelease(spref);
            // The stranger always warps; any other attacker only for a melee attack.
            if (spVATSAttacker && (spVATSAttacker == spStranger || ActionPoints_IsMeleeAttackAction(arCommand.eAction))) {
                if (spVATSAttacker == spStranger) {
                    // The stranger paths to a point near the target, between the two stranger distances.
                    VATSUtils::SetupDeferredClosePointPath(spVATSAttacker, spref, fVATSStrangerDistance.uValue.f,
                        fVATSStrangerMaxDistance.uValue.f);
                } else {
                    // The reach of the attacker's current weapon, scaled for hand to hand (no weapon) and for the
                    // animation types -1 to 6, is how close the attacker paths to the VATS target.
                    BGSObjectInstanceT<TESObjectWEAP> weapon = spVATSAttacker->GetCurrentWeapon(
                        spVATSAttacker->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)));
                    float fReach = CombatUtilities::GetWeaponReach(spVATSAttacker, weapon);
                    if (!weapon.pObject) {
                        fReach *= fVATSH2HWarpDistanceMult.uValue.f;
                    } else {
                        // Q14: the animation type is read into an int before the range test; tested on the byte
                        // member itself, as a range or as a switch over the same values, the test is done on the
                        // byte and the code is one byte shorter.
                        int iType = static_cast<TESObjectWEAP*>(weapon.pObject)->animationType;
                        if (iType >= -1 && iType <= 6)
                            fReach *= fVATSMeleeWarpDistanceMult.uValue.f;
                    }
                    VATSUtils::SetupDeferredPath(spVATSAttacker, spVATSTarget, fReach);
                }
            }
        }
    }
}
}   // namespace ns_VATS_SetupAttackerWarp

// @f4 0x140fe6510  game/ai/combat/VATS.cpp:3474
namespace ns_VATS_PredictRangedAttackCollision {


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle) { iBits = arHandle.iBits; return *this; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle) { Handle::operator=(arHandle); return *this; }
};

class MagicItem;
namespace MagicSystem { enum CastingSource { kLeftHand = 0 }; }

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Unused250();
    virtual void Unused258();
    virtual void Unused260();
    virtual void Unused268();
    virtual void Unused270();
    virtual void Unused278();
    virtual void Unused280();
    virtual void Unused288();
    virtual void Unused290();
    virtual void Unused298();
    virtual void Unused2A0();
    virtual void Unused2A8();
    virtual void Unused2B0();
    virtual void Unused2B8();
    virtual void Unused2C0();
    virtual void Unused2C8();
    virtual void Unused2D0();
    virtual void Unused2D8();
    virtual void Unused2E0();
    virtual void Unused2E8();
    virtual void Unused2F0();
    virtual void Unused2F8();
    virtual void Unused300();
    virtual void Unused308();
    virtual void Unused310();
    virtual void Unused318();
    virtual void Unused320();
    virtual void Unused328();
    virtual void Unused330();
    virtual void Unused338();
    virtual void Unused340();
    virtual void Unused348();
    virtual void Unused350();
    virtual void Unused358();
    virtual void Unused360();
    virtual void Unused368();
    virtual void Unused370();
    virtual void Unused378();
    virtual void Unused380();
    virtual void Unused388();
    virtual void Unused390();
    virtual void Unused398();
    virtual void Unused3A0();
    virtual void Unused3A8();
    virtual void Unused3B0();
    virtual void Unused3B8();
    virtual void Unused3C0();
    virtual void Unused3C8();
    virtual void Unused3D0();
    virtual void Unused3D8();
    virtual void Unused3E0();
    virtual void Unused3E8();
    virtual void Unused3F0();
    virtual void Unused3F8();
    virtual void Unused400();
    virtual void Unused408();
    virtual void Unused410();
    virtual void Unused418();
    virtual void Unused420();
    virtual void Unused428();
    virtual void Unused430();
    virtual void Unused438();
    virtual void Unused440();
    virtual void Unused448();
    virtual void Unused450();
    virtual void Unused458();
    virtual void Unused460();
    virtual void Unused468();
    virtual void Unused470();
    virtual void Unused478();
    virtual void Unused480();
    virtual void Unused488();
    virtual void Unused490();
    virtual void Unused498();
    virtual void Unused4A0();
    virtual void Unused4A8();
    virtual void Unused4B0();
    virtual void Unused4B8();
    virtual void Unused4C0();
    virtual void Unused4C8();
    virtual void Unused4D0();
    virtual void Unused4D8();
    virtual void Unused4E0();
    virtual void Unused4E8();
    virtual void Unused4F0();
    virtual void Unused4F8();
    virtual void Unused500();
    virtual void Unused508();
    virtual void Unused510();
    virtual void Unused518();
    virtual void Unused520();
    virtual void Unused528();
    virtual void Unused530();
    virtual void Unused538();
    virtual void Unused540();
    virtual void Unused548();
    virtual void Unused550();
    virtual void Unused558();
    virtual void Unused560();
    virtual void Unused568();
    virtual void Unused570();
    virtual void Unused578();
    virtual void Unused580();
    virtual void Unused588();
    virtual void Unused590();
    virtual void Unused598();
    virtual void Unused5A0();
    virtual void Unused5A8();
    virtual void Unused5B0();
    virtual void Unused5B8();
    virtual void Unused5C0();
    virtual void Unused5C8();
    virtual void Unused5D0();
    virtual void Unused5D8();
    virtual void Unused5E0();
    virtual void Unused5E8();
    virtual void Unused5F0();
    virtual void Unused5F8();
    virtual void Unused600();
    virtual void Unused608();
    virtual void Unused610();
    virtual void Unused618();
    virtual void Unused620();
    virtual void Unused628();
    virtual void Unused630();
    virtual void Unused638();
    virtual void Unused640();

    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Projectile : public TESObjectREFR
{
public:
    virtual bool IsMissileProjectile();   // name is a guess; slot +0x648

    void AimProjectile();
    void UpdateInstant();
    void CalcVelocityVector();
    void Kill();

    bool IsAutoAim() const { return (uiFlags >> 21) & 1; }   // name is a guess
    bool IsInstant() const { return (uiFlags & 1) != 0; }   // name is a guess

    unsigned char pad010[0x1ac - 0x30];
    BSPointerHandle<TESObjectREFR> hDesiredTarget;   // +0x1ac, name is a guess
    unsigned char pad1b0[0x260 - 0x1b0];
    unsigned __int64 uiFlags;   // +0x260
};

namespace VATSUtils
{
    __declspec(noalias) void CreateAttackPredictionProjectile(NiPointer<Projectile>& arspProjectile);
    __declspec(noalias) void CreateSpellPredictionProjectile(MagicItem& arSpell, MagicSystem::CastingSource aeSource, NiPointer<Projectile>& arspProjectile);
    __declspec(noalias) void SimulatePredictionProjectile(Projectile& arProjectile, NiPointer<TESObjectREFR>& arspCollidee);
}

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

class VATS
{
public:
    TESObjectREFR* PredictRangedAttackCollision(TESObjectREFR& arTarget, MagicItem* apSpell, MagicSystem::CastingSource aeSource);

    unsigned char pad000[0xa8];
    NiPointer<Projectile> spPredictionProjectile;   // +0xa8
};

// src: PC_PDB_2019 0x140fe6510
TESObjectREFR* VATS::PredictRangedAttackCollision(TESObjectREFR& arTarget, MagicItem* apSpell, MagicSystem::CastingSource aeSource)
{
    NiPointer<TESObjectREFR> spcollidee;
    NiPointer<Projectile> spdummyProj;
    if (apSpell)
        VATSUtils::CreateSpellPredictionProjectile(*apSpell, aeSource, spdummyProj);
    else
        VATSUtils::CreateAttackPredictionProjectile(spdummyProj);

    if (spdummyProj)
    {

        if (spdummyProj->IsAutoAim())
        {
            spdummyProj->hDesiredTarget = arTarget.GetHandle();
            spdummyProj->AimProjectile();
        }
        if (spdummyProj->IsInstant())
            spdummyProj->UpdateInstant();
        spdummyProj->CalcVelocityVector();
        if (spdummyProj->IsMissileProjectile())
        {
            spPredictionProjectile = spdummyProj;
        }
        else
        {
            VATSUtils::SimulatePredictionProjectile(*spdummyProj, spcollidee);
            spdummyProj->Kill();
            DeferredDeleter::Add(spdummyProj->GetHandle());
        }
    }
    return spcollidee;
}
}   // namespace ns_VATS_PredictRangedAttackCollision

// @f4 0x140fe6b30  game/ai/combat/VATS.cpp:4140
namespace ns_VATS_SetNextAttackAsCritical {

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy) throw();
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = instanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { CALCULATE_VATS_CRITICAL = 0x9b };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};


class SpellItem;

class VATSCommand {
public:
    long refCount;
    int eAction;
    char actionData[0x100 - 8];
    SpellItem* pCriticalSpell;
    char playbackData[0x121 - 0x108];
    unsigned char bUnk0 : 1;
    unsigned char bHasCriticalSpell : 1;
    unsigned char bUnk2 : 3;
    unsigned char bCriticalFlags : 3;
    unsigned char ucFlags;
};

extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand* apPtr) throw();

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(T* apPtr) : ptr(apPtr) { _InterlockedIncrement(&apPtr->refCount); }
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> CommandPtr;

class VATS {
public:
    static bool IsValidForCritical(const VATSCommand& arCommand) throw();
protected:
    void ClearCurrentCamera() throw();
    void EvaluateCommand(const CommandPtr& aspCommand) throw();
    void SetNextAttackAsCritical();

    char eventSinks[0x28];
    struct {
        CommandPtr* data;
        unsigned __int64 capacity;
        unsigned int size;
    } CommandsA;
    char state[0x90 - 0x40];
    NiPointer<TESObjectREFR> spVATSTarget;
    NiPointer<Actor> spVATSAttacker;
    char state2[0xc9 - 0xa0];
    bool bApplyCritical;
};

// src: PC_PDB_2019 0x140fe6b30
void VATS::SetNextAttackAsCritical()
{
    bool bFound = false;
    if (spVATSAttacker) {
        for (unsigned int i = 0; i < CommandsA.size && !bFound; ++i) {
            VATSCommand* pCommand = CommandsA.data[i].ptr;
            if (IsValidForCritical(*pCommand)) {
                if (i == 0 || (i == 1 && CommandsA.data[0].ptr->eAction == 0xb))
                    ClearCurrentCamera();
                pCommand->ucFlags |= 2;
                pCommand->bCriticalFlags = 7;
                bApplyCritical = false;
                bFound = true;
                if (pCommand->eAction == ActionPoints::ACTION_ATTACK_UNARMED) {
                    pCommand->pCriticalSpell = 0;
                    Actor* pAttacker = spVATSAttacker;
                    BGSObjectInstanceT<TESObjectWEAP> weapon = pAttacker->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
                    if (!weapon.object)
                        weapon = pAttacker->GetUnarmedWeapon();
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::CALCULATE_VATS_CRITICAL, spVATSAttacker, &weapon, &spVATSTarget, &pCommand->pCriticalSpell);
                    pCommand->bHasCriticalSpell = pCommand->pCriticalSpell != 0;
                }
                EvaluateCommand(CommandPtr(pCommand));
            }
        }
    }
}
}   // namespace ns_VATS_SetNextAttackAsCritical

// @f4 0x140fe6cf0  game/ai/combat/VATS.cpp:2378
namespace ns_VATS_QueryCommandAction {
class TESObjectREFR;
template <unsigned Bits, unsigned Shift> class BSUntypedPointerHandle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
class TESObjectREFR {
public:
  ReferenceHandle GetHandle();
};
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const BGSSynchronizedAnimationManager *,
                          const ReferenceHandle &);
extern float BSRandom_Float0To1();
extern float fVATSMeleeChanceToSyncKill_uValue_str;

template <class T> class BGSObjectInstanceT;
class TESObjectWEAP;
class Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  char referenceAndState[0x134];
  unsigned weaponState;
};
class TESObjectWEAP {
public:
  struct InstanceData {
    virtual ~InstanceData();
    long refCount;
    char weaponProperties[0x110 - 12];
    unsigned uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    char weaponSettings[0x137 - 0x114];
    char eType;
  };
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  TESObjectWEAP *object;
  TESObjectWEAP::InstanceData *instanceData;
  ~BGSObjectInstanceT() {
    TESObjectWEAP::InstanceData *held = instanceData;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
  bool TestFlag(unsigned bit) const {
    return instanceData ? instanceData->TestFlag(bit)
                        : object->WeaponData.TestFlag(bit);
  }
};
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;

extern int ActorUtils_GetAttackAction_Actor(const Actor &);
extern bool ActionPoints_IsAttackAction(int), ActionPoints_IsMeleeAttackAction(int);
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
class BGSAction;
class TESActionData {
public:
  struct Methods {
    void *base[5];
    bool (*Process)(TESActionData *);
  } *methods;
  TESObjectREFR *source;
  TESObjectREFR *target;
  void *action;
  char output[56];
  unsigned uiFlags;
};
class VATSCommand {
public:
  unsigned refs;
  int eAction;
  char targeting[32 - 8];
  struct HitData {
    char impact[196];
    unsigned uiFlags;
    char remainder[24];
  } hitData;
  bool HitFlag(unsigned bit) const {
    return ((hitData.uiFlags >> bit) & 1) != 0;
  }
  char timing[0x120 - 0x100];
  unsigned char ucFireShots;
  bool bStranger : 1, bParalyzingPalm : 1, bLeftHandCast : 1,
      bExecuteAction : 1, bActionExecuteSuccess : 1,
      bNextShotCausesCritical : 1, bSpendCriticalCharge : 1,
      bAttackChanceHit : 1;
  bool bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1;
};
class VATS {
public:
  void QueryCommandAction(Actor &, VATSCommand &, TESActionData &);
};
// src: PC_PDB_2019 0x140fe6cf0
void VATS::QueryCommandAction(Actor &arActor, VATSCommand &arCommand,
                              TESActionData &arActionData) {
  if (!arCommand.bExecuteAction)
    return;
  arCommand.bSyncedAnim = false;
  arActionData.uiFlags = 1;
  const bool melee = ActionPoints_IsMeleeAttackAction(arCommand.eAction);
  if (!arCommand.bActionExecuteSuccess && melee && arActionData.target) {
    BGSSynchronizedAnimationManager *manager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;

    if (!BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(manager, arActionData.target->GetHandle())) {
      if (arCommand.HitFlag(5)) {
        if (!arCommand.bCriticalAttack) {
          float chance = fVATSMeleeChanceToSyncKill_uValue_str;
          if (BSRandom_Float0To1() > chance)
            goto checkSync;
        }
        arActionData.action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[62];
        arCommand.bSyncedAnim = arActionData.methods->Process(&arActionData);
      }
    checkSync:
      if (arCommand.bSyncedAnim) {
        (&arCommand.hitData.uiFlags)[0] |= 32;
        if (arCommand.ucFireShots)
          --arCommand.ucFireShots;
      }
    }
  }
  if (arCommand.bSyncedAnim)
    return;
  int action;
  if (ActionPoints_IsAttackAction(arCommand.eAction) &&
      (arActor.weaponState & 0x3c000) != 0x10000) {
    if (melee && arCommand.bCriticalAttack)
      action = 59;
    else {
      action = ActorUtils_GetAttackAction_Actor(arActor);
      if (action >= 394)
        return;
    }
  } else if (arCommand.eAction == ActionPoints::ACTION_RELOAD)
    action = 108;
  else if (arCommand.eAction == ActionPoints::ACTION_SIGHTED_ENTER)
    action = 110;
  else
    return;
  BGSObjectInstanceT<TESObjectWEAP> weapon =
      arActor.GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  if (weapon.object) {
    if (weapon.TestFlag(9)) {
      if (action == 110)
        action = 143;
      else if (action == 114) {
        if (weapon.TestFlag(15))
          action = 116;
        else if (weapon.object->WeaponData.eType == 9)
          action = 113;
      }
    } else if ((weapon.TestFlag(11)) && action == 115)
      action = 113;
  }
  arActionData.action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[action];
  arActionData.methods->Process(&arActionData);
}
}   // namespace ns_VATS_QueryCommandAction

// @f4 0x140fe7100  game/ai/combat/VATS.cpp:406
namespace ns_VATSEvents_UnregisterForModeChange {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace VATSEvents {
// class key unknown (no RTTI)
class ModeChange;
}

// src: RTTI
template <>
class BSTEventSource<VATSEvents::ModeChange> {
public:
    // BSTEventSource<VATSEvents::ModeChange>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<VATSEvents::ModeChange>* sink);
};

// `anonymous namespace'::QModeChangeSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<VATSEvents::ModeChange>* QModeChangeSource();

namespace VATSEvents {

// Removes a sink from the event source.  src: modding community (Buffout 4 PDB)
void UnregisterForModeChange(BSTEventSink<VATSEvents::ModeChange>& arSink)
{
    MemoryContextScope context(102);
    QModeChangeSource()->UnregisterSink(&arSink);
}

}
}   // namespace ns_VATSEvents_UnregisterForModeChange

// @f4 0x140fe7160  game/ai/combat/VATS.cpp:412
namespace ns_VATSEvents_RegisterForCommandEvent {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class VATSCommand;

// src: RTTI
template <>
class BSTEventSource<VATSCommand> {
public:
    // BSTEventSource<VATSCommand>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<VATSCommand>* sink);
};

// `anonymous namespace'::QVATSCommandSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<VATSCommand>* QVATSCommandSource();

namespace VATSEvents {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCommandEvent(BSTEventSink<VATSCommand>& arSink)
{
    MemoryContextScope context(102);
    QVATSCommandSource()->RegisterSink(&arSink);
}

}
}   // namespace ns_VATSEvents_RegisterForCommandEvent

// @f4 0x140fe71c0  game/ai/combat/VATS.cpp:418
namespace ns_VATSEvents_UnregisterForCommandEvent {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class VATSCommand;

// src: RTTI
template <>
class BSTEventSource<VATSCommand> {
public:
    // BSTEventSource<VATSCommand>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<VATSCommand>* sink);
};

// `anonymous namespace'::QVATSCommandSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<VATSCommand>* QVATSCommandSource();

namespace VATSEvents {

// Removes a sink from the event source.  src: modding community (Buffout 4 PDB)
void UnregisterForCommandEvent(BSTEventSink<VATSCommand>& arSink)
{
    MemoryContextScope context(102);
    QVATSCommandSource()->UnregisterSink(&arSink);
}

}
}   // namespace ns_VATSEvents_UnregisterForCommandEvent

// @f4 0x140fe85b0  game/ai/combat/VATS.cpp:1570
namespace ns_VATSUtils_StopCommandAction {

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;  // +08
};

class TESObjectWEAP
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
        uint64_t uiUnknown20;
        uint64_t uiUnknown28;
        uint64_t uiUnknown30;
        uint64_t uiUnknown38;
        uint64_t uiUnknown40;
        uint64_t uiUnknown48;
        uint64_t uiUnknown50;
        uint64_t uiUnknown58;
        uint64_t uiUnknown60;
        uint64_t uiUnknown68;
        uint64_t uiUnknown70;
        uint64_t uiUnknown78;
        uint64_t uiUnknown80;
        uint64_t uiUnknown88;
        uint64_t uiUnknown90;
        uint64_t uiUnknown98;
        uint64_t uiUnknownA0;
        uint64_t uiUnknownA8;
        uint64_t uiUnknownB0;
        uint64_t uiUnknownB8;
        uint64_t uiUnknownC0;
        uint64_t uiUnknownC8;
        uint64_t uiUnknownD0;
        uint64_t uiUnknownD8;
        uint64_t uiUnknownE0;
        uint64_t uiUnknownE8;
        uint64_t uiUnknownF0;
        uint64_t uiUnknownF8;
        uint64_t uiUnknown100;
        uint64_t uiUnknown108;
        uint32_t uiFlags;  // +110, weapon flags
    };

    // fields +00..+197: meaning unknown
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    uint64_t uiUnknownC0;
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    uint64_t uiUnknownD8;
    uint64_t uiUnknownE0;
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    uint64_t uiUnknownF8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint64_t uiUnknown118;
    uint64_t uiUnknown120;
    uint64_t uiUnknown128;
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    uint64_t uiUnknown168;
    uint64_t uiUnknown170;
    uint64_t uiUnknown178;
    uint64_t uiUnknown180;
    uint64_t uiUnknown188;
    uint64_t uiUnknown190;
    InstanceData weaponData;  // +198, the base form's own weapon data (inferred: +198 + 110 = +2A8)
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};




// Only the size matters here.
struct HitData
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    uint64_t uiUnknownC0;
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    uint64_t uiUnknownD8;
};

class VATSCommand : public BSIntrusiveRefCounted
{
public:
    unsigned int eAction;                 // +004 ActionPoints::Action
    unsigned int hTarget;                 // +008 BSPointerHandle<TESObjectREFR>
    unsigned int eLimb;                   // +00C BGSBodyPartDefs::LIMB_ENUM
    NiAVObject* spAimAtObj;               // +010 NiPointer<NiAVObject>
    uint64_t uiUnknown18;                 // +018 padding before hitData
    HitData hitData;                      // +020
    class SpellItem* pMeleeImpactEffect;  // +100
    float fActionPointCost;               // +108
    float fMinActionTime;                 // +10C
    float fActionExecuteDelay;            // +110
    float fFakeShotFrequency;             // +114
    float fDamageMult;                    // +118
    unsigned int uiLoadedAmmoCount;       // +11C
    unsigned char ucFireShots;            // +120
    bool bStranger : 1;                   // +121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                  // +122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

class Actor
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    void InterruptAttack();
};

namespace VATSUtils
{
    void StopCommandAction(const VATSCommand& arCommand, Actor& arActor);
}

// src: PC_PDB_2019 0x140fe85b0
void VATSUtils::StopCommandAction(const VATSCommand& arCommand, Actor& arActor)
{
    if (!arCommand.bActionExecuteSuccess)
        return;

    BGSObjectInstanceT<TESObjectWEAP> kWeapon = arActor.GetCurrentWeapon(arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)));
    if (kWeapon.pObject) {
        bool bInterrupt = kWeapon.spInstanceData
            ? ((static_cast<const TESObjectWEAP::InstanceData*>(kWeapon.spInstanceData)->uiFlags & 0x8000) != 0)
            : ((kWeapon.GetObject()->weaponData.uiFlags & 0x8000) != 0);
        if (bInterrupt)
            arActor.InterruptAttack();
    }
}
}   // namespace ns_VATSUtils_StopCommandAction

// @f4 0x140fe8750  game/ai/combat/VATS.cpp:1855
namespace ns_VATS_lambda_bea43af5_operator_call {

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
    // The copy constructor is written out, so a handle passed by value goes through a copy on the stack.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    // src: reasoned name (the heap, set up on first use)
    static MemoryManager& GetHeap();
};

extern "C" char MemoryManager_Instance_cbuffer[];            // cbuffer: the storage of the heap
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence: 2 once the heap is set up

inline MemoryManager& MemoryManager::GetHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count at 00)
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (HitData; 0xe0 bytes, the size taken from the layout of VATSCommand)
// src: reasoned layout (16-byte aligned, as its offset in VATSCommand shows; the members are not used here and
// stand as 8-byte words)
class __declspec(align(16)) HitData
{
public:
    uint64_t unk00;       // 00
    uint64_t unk08;       // 08
    uint64_t unk10;       // 10
    uint64_t unk18;       // 18
    uint64_t unk20;       // 20
    uint64_t unk28;       // 28
    uint64_t ImpactData_spColObj_m_pObject;       // 30
    uint64_t unk38;       // 38
    uint64_t unk40;       // 40
    uint64_t unk48;       // 48
    uint64_t spAttackData_m_pObject;       // 50
    uint64_t Weapon_pObject;       // 58
    uint64_t Weapon_spInstanceData_pPtr;       // 60
    uint64_t pCriticalEffect;       // 68
    uint64_t pHitEffect;       // 70
    uint64_t spVATSCommand_pPtr;       // 78
    uint64_t pAmmo;       // 80
    uint64_t pDamageTypesA;       // 88
    uint64_t unk90;       // 90
    uint64_t unk98;       // 98
    uint64_t unka0;       // a0
    uint64_t unka8;       // a8
    uint64_t unkb0;       // b0
    uint64_t unkb8;       // b8
    uint64_t unkc0;       // c0
    uint64_t unkc8;       // c8
    uint64_t unkd0;       // d0
    uint64_t unkd8;       // d8
};

// src: PC_PDB_2019 (ActionPoints::Action)
namespace ActionPoints
{
    enum Action
    {
        // src: reasoned name (the action a playback of an impact uses)
        kAction12 = 12
    };
}

// src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        // src: reasoned name (no limb)
        LIMB_NONE = -1
    };
}

class SpellItem;

// src: PC_PDB_2019 (VATSCommand: BSIntrusiveRefCounted at 00; 0x130 bytes)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    // src: PC_PDB_2019 0x140fdf800
    VATSCommand();

    // Commands are allocated from the game heap.
    void* operator new(size_t aSize) { return MemoryManager::GetHeap().Allocate(aSize, 0, false); }
    void operator delete(void* apMemory);

    ActionPoints::Action eAction;             // 04
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    BGSBodyPartDefs::LIMB_ENUM eLimb;         // 0c
    NiAVObject* spAimAtObj;                   // 10  NiPointer<NiAVObject>
    HitData hitData;                          // 20
    SpellItem* pMeleeImpactEffect;            // 100
    float fActionPointCost;                   // 108
    float fMinActionTime;                     // 10c
    float fActionExecuteDelay;                // 110
    float fFakeShotFrequency;                 // 114
    float fDamageMult;                        // 118
    unsigned int uiLoadedAmmoCount;           // 11c
    unsigned char ucFireShots;                // 120
    bool bStranger : 1;                       // 121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                      // 122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

static_assert(sizeof(VATSCommand) == 0x130, "VATSCommand is 0x130 bytes");

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<VATSCommand>)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    // src: PC_PDB_2019 0x1402bfcd0
    static void Release(T* apPtr);
};

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }

    T* pPtr;   // 00

private:
    BSTSmartPointer(const BSTSmartPointer&);
    BSTSmartPointer& operator=(const BSTSmartPointer&);
};

// src: PC_PDB_2019 (VATS)
class VATS
{
public:
    // src: PC_PDB_2019 0x140fdfef0
    static void InitializeCommand(VATSCommand& arCommand, BSPointerHandle<TESObjectREFR> ahTarget,
        ActionPoints::Action aeAction);
    // src: PC_PDB_2019 0x140fe1d30
    void DoVATSPlayback(VATSCommand& arCommand, bool abForce);
};

// src: PC_PDB_2019 (Projectile::ImpactData)
// src: reasoned layout (the hit point and normal, the collision object, the handle of the reference hit at 20)
class Projectile
{
public:
    struct ImpactData
    {
        float fLocationX;                             // 00
        float fLocationY;                             // 04
        float fLocationZ;                             // 08
        float fNormalX;                               // 0c
        float fNormalY;                               // 10
        float fNormalZ;                               // 14
        void* pCollisionObject;                       // 18
        BSPointerHandle<TESObjectREFR> hCollidee;     // 20
    };
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Combat/VATS.cpp; it captures the VATS object)
struct lambda_bea43af5cffa8f74d423a1e8cbae9f91
{
    BSContainer::ForEachResult operator()(const Projectile::ImpactData& arImpact) const;

    VATS* pVATS;   // 00
};

// src: reasoned name (the reference as an actor, or null when it is not an actor reference)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// src: PC_PDB_2019 0x140fe8750
// Plays back in VATS the first impact that hit an actor; the walk over the impacts stops there.
BSContainer::ForEachResult lambda_bea43af5cffa8f74d423a1e8cbae9f91::operator()(const Projectile::ImpactData& arImpact) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    // Look up the reference the impact hit.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one owning holder handed
    // straight to the lookup re-reads the pointer from the stack and tests it again before the release.
    BSScopedHandleRef<TESObjectREFR> spimpactRef(LookupRefByHandle(arImpact.hCollidee));
    if (spimpactRef) {
        // Q14: the actor test goes through an inline helper; written in place (conditional or if) the compiler
        // folds it into the null test and drops the separate test of the cast pointer.
        if (AsActor(spimpactRef)) {
            // Build a command aimed at the reference and play it back.
            BSTSmartPointer<VATSCommand> spCommand(new VATSCommand);
            VATS::InitializeCommand(*spCommand, arImpact.hCollidee, ActionPoints::kAction12);
            pVATS->DoVATSPlayback(*spCommand, false);
            eResult = BSContainer::kStop;
        }
    }
    return eResult;
}
}   // namespace ns_VATS_lambda_bea43af5_operator_call

// @f4 0x140fe8870  game/ai/combat/VATS.cpp:2285
namespace ns_VATS_lambda_e0e0cb45_operator_call {
// VATS_lambda_e0e0cb45_operator_call (Game/AI/Combat/VATS.cpp): a lambda handed to a ConditionalRemove over the queued VATS commands.
// A melee command is dropped when its target is gone or dead, or, for commands flagged that way, when the target
// still has more health than the threshold at iVATSStrangerMaxHP_uValue_str. Other commands are kept.



// src: PC_PDB_2019 (TESForm, reduced: virtual slots 0-191 only keep the slot numbers)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    char m_pad08[0x20 - 0x08];
};

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject, ...)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual bool IsDead(bool abNotEssential) const;   // slot 192, src: vtable + shared symbol map

    float GetHealth() const;
};

// src: PC_PDB_2019 (NiPointer<T> over a BSHandleRefObject count)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle<T, Handle>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer, with its NiPointer out-param seen as the raw
// pointer it holds (a reference the caller then owns).
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR>& ahHandle, TESObjectREFR*& arpObject);

// The reference a handle points to, or none.
inline NiPointer<TESObjectREFR> GetSmartPointer(BSPointerHandle<TESObjectREFR>& ahHandle)
{
    TESObjectREFR* pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahHandle, pObject);
    return NiPointer<TESObjectREFR>(pObject, NiPointer<TESObjectREFR>::Adopt());
}

// src: PC_PDB_2019 (ActionPoints::IsMeleeAttackAction, not bound yet)
bool ActionPoints_IsAttackAction(unsigned int aeAction);

extern int iVATSStrangerMaxHP_uValue_str;   // health threshold for flagged melee commands

// Whether the target still has more health than the threshold.
inline bool IsAboveHealthThreshold(const TESObjectREFR* apTarget)
{
    int iThreshold = iVATSStrangerMaxHP_uValue_str;
    return apTarget->GetHealth() > (float)iThreshold;
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (VATS command, reduced)
struct VATSCommand
{
    unsigned int uiRefCount;                 // 00
    unsigned int eAction;                    // 04
    BSPointerHandle<TESObjectREFR> hTarget;  // 08
    char m_pad0c[0x121 - 0x0c];
    unsigned char ucFlags;                   // 121
};

// The lambda's closure (captures nothing used here).
struct RemoveInvalidMeleeCommands
{
    BSContainer::ForEachResult VATS_lambda_e0e0cb45_operator_call(VATSCommand*& arpCommand, bool& abRemove) const throw();
};

BSContainer::ForEachResult RemoveInvalidMeleeCommands::VATS_lambda_e0e0cb45_operator_call(VATSCommand*& arpCommand, bool& arbRemove) const throw()
{
    if (ActionPoints_IsAttackAction(arpCommand->eAction))
    {
        NiPointer<TESObjectREFR> spTarget(GetSmartPointer(arpCommand->hTarget));
        arbRemove = !spTarget || spTarget->IsDead(false) ||
                   ((arpCommand->ucFlags & 1) && IsAboveHealthThreshold(spTarget));
    }
    return BSContainer::kContinue;
}
}   // namespace ns_VATS_lambda_e0e0cb45_operator_call

// @f4 0x140fe8f10  game/ai/combat/VATS.cpp:3241
namespace ns_VATSUtils_CreateAttackPredictionProjectile {
// Only the bases and fields this function uses are modelled.

// src: PC_PDB_2019 (class NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};


// src: PC_PDB_2019 (class key)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        if (pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = pObject;
            pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* pObject;
};

// src: PC_PDB_2019 (class key)
class BSIntrusiveRefCounted {
public:
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// src: PC_PDB_2019 (class key)
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
};

// The reference-count policy of BSTSmartPointer.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager::Release(pObject);
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (class key)
class TESForm {
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void IncRefCount();
};

class ProjectileLaunchData;

// src: PC_PDB_2019 (class key)
class Projectile : public TESObjectREFR {
public:
    // src: PC_PDB_2019 0x140fcada0
    static bool SetOriginAndDirection(ProjectileLaunchData& launchData);
};

// src: PC_PDB_2019 (class key)
class TESAmmo;

// src: PC_PDB_2019 (class key)
class TESObjectWEAP : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0A0;
    uint64_t pSwapForm;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t TextureName_pData;
    uint64_t unk0C8;
    uint64_t pFormEnchanting;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t pData;
    uint64_t unk0F0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName_pData;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    uint64_t WeaponData_pImpactDataSet;
    uint64_t WeaponData_pNPCAddAmmoList;
    uint64_t WeaponData_pAmmo;
    uint64_t WeaponData_pEquipSlot;
    uint64_t WeaponData_pEffect;
    uint64_t WeaponData_pKeywords;
    uint64_t WeaponData_pAimModel;
    uint64_t WeaponData_pZoomData;
    uint64_t WeaponData_pRangedData;
    uint64_t WeaponData_pEnchantments;
    uint64_t WeaponData_pMaterialSwapA;
    uint64_t WeaponData_pDamageTypesA;
    uint64_t WeaponData_pActorValuesA;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t WeaponData_pSkill;
    uint64_t WeaponData_pResistance;
    uint32_t unk2C8;
    uint16_t WeaponData_usRank;
    uint8_t WeaponData_cAccuracyBonus;
    uint8_t weaponType;  // 2CF  src: reasoned name (7 to 9 are the ranged types)
};

// src: PC_PDB_2019 (class key)
class BGSProjectile {
public:
    // src: PC_PDB_2019 (enum name); values: src: reasoned name
    enum BGSProjectileFlags {
        kTypeBeam = 0x40000,
        kTypeArrow = 0x400000,
        kTypeMask = 0x7F0000
    };

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pData;
    uint32_t flags;  // C0  src: reasoned name
};

// src: PC_PDB_2019 (class key)
class BGSObjectInstance {
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& other);

    TESForm* object;                                // 00
    BSTSmartPointer<TBO_InstanceData> instanceData;  // 08
};

// src: PC_PDB_2019 (class key)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};


// src: PC_PDB_2019 (class key)
class ProjectileLaunchData {
public:
    ProjectileLaunchData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BGSProjectile* projectileBase;   // 18  src: reasoned name
    TESObjectREFR* shooter;          // 20  src: reasoned name
    uint64_t pShooterCombatController;
    BGSObjectInstance fromWeapon;    // 30  src: reasoned name
    TESAmmo* fromAmmo;               // 40  src: reasoned name
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pHomingTarget;
    uint64_t pParentCell;
    uint64_t pSpell;
    uint64_t unk70;
    uint64_t pPoison;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t eTargetLimb;
    uint16_t unk94;
    bool bAutoAim;
    uint8_t bUseOrigin;
    uint64_t unk98;
};

// src: PC_PDB_2019 (class key)
class Actor : public TESObjectREFR {
public:
    // src: PC_PDB_2019 0x140dffd00
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex equipIndex) const;
    // src: PC_PDB_2019 0x140db4ea0
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: PC_PDB_2019 (class key)
class PlayerCharacter : public Actor {
};

// src: PC_PDB_2019 0x14034c870
void* ResolveOverrideWithFallbacks(const void* form, const void* fallback, const void* instanceData);

extern PlayerCharacter* pPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

namespace VATSUtils {

// src: PC_PDB_2019 0x140fe8990
void CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags type, ProjectileLaunchData& launchData, NiPointer<Projectile>& projectile);

// src: PC_PDB_2019 0x140fe8f10
void CreateAttackPredictionProjectile(NiPointer<Projectile>& aspProjectile)
{
    aspProjectile = 0;

    TESAmmo* ammo = 0;
    BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    if (weapon.object) {
        TESObjectWEAP* weaponForm = static_cast<TESObjectWEAP*>(weapon.object);
        if (weaponForm->weaponType >= 7 && weaponForm->weaponType <= 9) {
            ammo = pPlayer_2->GetCurrentAmmo(BGSEquipIndex_DEFAULT);
        }
    }
    if (weapon.object) {
        BGSProjectile* projectileBase = static_cast<BGSProjectile*>(ResolveOverrideWithFallbacks(weapon.object, ammo, weapon.instanceData.pObject));
        if (projectileBase) {
            BGSProjectile::BGSProjectileFlags type = static_cast<BGSProjectile::BGSProjectileFlags>(projectileBase->flags & BGSProjectile::kTypeMask);
            if (type == BGSProjectile::kTypeArrow || type == BGSProjectile::kTypeBeam) {
                ProjectileLaunchData data;
                data.shooter = pPlayer_2;
                data.projectileBase = projectileBase;
                data.bAutoAim = true;
                data.fromWeapon = weapon;
                data.fromAmmo = ammo;
                Projectile::SetOriginAndDirection(data);
                CreatePredictionProjectile(type, data, aspProjectile);
            }
        }
    }
}

}  // namespace VATSUtils
}   // namespace ns_VATSUtils_CreateAttackPredictionProjectile

// @f4 0x140fe9340  game/ai/combat/VATS.cpp:3348
namespace ns_VATSUtils_SimulatePredictionProjectile {
extern const NiPoint3 NiPoint3_ZERO;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char formState[18];
  unsigned char formType;
  char formTail[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
  char otherData[0x110 - 0xdc];
  void SetLocationOnReference(const NiPoint3 &);
};

class BGSProjectile {
public:
  char formState[192];
  unsigned typeAndFlags;
  bool IsBeamLike() const { return (typeAndFlags & 0x7f0000) == 0x400000; }
};
class Projectile : public TESObjectREFR {
public:
  class ImpactData {
  public:
    NiPoint3 location;
    char impactState[20];
    BSPointerHandle<TESObjectREFR> collidee;
  };
  struct ImpactArray : BSTArrayHeapAllocator, BSTArrayBase {
    ImpactData *first() const {
      if (!size)
        return 0;
      return static_cast<ImpactData *>(data);
    }
  } ImpactsA;
  char trajectory[0x1ac - 0x128];
  BSPointerHandle<TESObjectREFR> hDesiredTarget;
  char movement[0x220 - 0x1b0];
  float fRange;
  char travel[0x254 - 0x224];
  float fDistanceMoved;
  char state[8];
  unsigned __int64 uiFlags;
  BGSProjectile *GetProjectileBase() const;
  const ImpactData *GetImpactData() const;
  void AimAtPoint(const NiPoint3 &);
  void Move(const NiPoint3 &, const NiPoint3 &);
  void Move(float);
  void RemoveImpacts();
};
class NiAVObject {
public:
  char transformData[160];
  NiPoint3 translate;
};
class Actor : public TESObjectREFR {};
extern Actor *pPlayer_2;
extern unsigned BGSEquipIndex_DEFAULT;
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
extern NiAVObject *Actor_GetFireNode(const Actor *, unsigned);
extern int Actor_RequestLOSLocation(Actor *, Actor *, int);
struct ActorMethods {
  void *previous[275];
  NiPoint3 *(*GetLOSLocation)(Actor *, NiPoint3 *, int);
};
namespace VATSUtils {
// src: PC_PDB_2019 0x140fe9340
void SimulatePredictionProjectile(Projectile &arProjectile,
                                  NiPointer<TESObjectREFR> &aspCollidedRef) {
  float elapsed = 0;
  if (arProjectile.GetProjectileBase()->IsBeamLike()) {
    NiPoint3 ptfrom = pPlayer_2->location;
    if (!(ptfrom.z >= arProjectile.location.z))
      ptfrom.z = arProjectile.location.z;
    arProjectile.Move(ptfrom, arProjectile.location);
  }
  const Projectile::ImpactData *impact = arProjectile.ImpactsA.first();
  if (!(arProjectile.uiFlags & 1)) {
    while (!impact && arProjectile.fDistanceMoved <= arProjectile.fRange &&
           !(elapsed >= 10.0f)) {
      if (arProjectile.hDesiredTarget.uiHandle) {
        NiPoint3 collideeAnticipatedLoc = NiPoint3_ZERO;
        BSPointerHandleSmartPointer<TESObjectREFR> sptarget(
            arProjectile.hDesiredTarget);
        CombatUtilities_CalculateAnticipatedLocation(sptarget.pObject, elapsed, collideeAnticipatedLoc);
        arProjectile.AimAtPoint(collideeAnticipatedLoc);
      }
      arProjectile.Move(0.033f);
      impact = arProjectile.GetImpactData();
      elapsed += 0.033f;
    }
  }
  if (impact) {
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(impact->collidee,
                                                       aspCollidedRef);
    if (aspCollidedRef.pObject) {
      arProjectile.RemoveImpacts();
      if (arProjectile.GetProjectileBase()->IsBeamLike()) {
        NiAVObject *node = Actor_GetFireNode(pPlayer_2, BGSEquipIndex_DEFAULT);
        if (node) {
          NiPoint3 testLocFrom3rdP = node->translate;
          NiPoint3 targetLoc = NiPoint3_ZERO;
          Actor *actor = aspCollidedRef.pObject->formType == 65
                             ? static_cast<Actor *>(
                                   static_cast<TESObjectREFR *>(aspCollidedRef))
                             : 0;
          if (actor) {
            NiPoint3 location;
            int kind = Actor_RequestLOSLocation(pPlayer_2, actor, DETECTION_PRIORITY_NORMAL);
            targetLoc =
                *(*reinterpret_cast<ActorMethods **>(actor))
                     ->GetLOSLocation(actor, &location, kind);
          } else
            targetLoc = impact->location;
          arProjectile.SetLocationOnReference(testLocFrom3rdP);
          arProjectile.Move(testLocFrom3rdP, targetLoc);
          impact = arProjectile.ImpactsA.first();
          if (impact) {
            NiPointer<TESObjectREFR> spcollideeFrom3rdP;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
                GetSmartPointer(impact->collidee, spcollideeFrom3rdP);
            if (spcollideeFrom3rdP.pObject &&
                spcollideeFrom3rdP.pObject != aspCollidedRef.pObject) {
              NiPointer<TESObjectREFR> old;
              old.pObject = aspCollidedRef.pObject;
              if (old.pObject)
                aspCollidedRef.pObject = 0;
            }
            arProjectile.RemoveImpacts();
          }
        }
      }
    }
  }
}
} // namespace VATSUtils
}   // namespace ns_VATSUtils_SimulatePredictionProjectile

// @f4 0x140feb400  game/ai/combat/VATS.cpp:3690
namespace ns_WouldKillAllCombatantsAlreadyHaveTargetFunctor_operator_call {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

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
};
class MagicItem;




class TESFile;

class Actor : public TESObjectREFR
{
public:
    bool WouldSpellKill(Actor* apAttacker, MagicItem* apSpell, bool abFlag, float& arDamage, float& arDelay, bool abFlag2);
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* Data() const { return static_cast<T*>(data); }
};


struct CombatMember
{
    BSPointerHandle<Actor> hActor;   // name is a guess
    uint64_t uiUnknown8;             // meaning unknown
    uint64_t uiUnknown10;            // meaning unknown
};

class CombatGroup
{
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* pPlayer_2;   // the player

namespace
{
class WouldKillAllCombatantsAlreadyHaveTargetFunctor
{
public:
    BSContainer::ForEachResult operator()(CombatGroup* apGroup);

    MagicItem* pSpell;   // name is a guess
    bool bFlag;          // name is a guess
    bool bResult;        // name is a guess
};

// src: PC_PDB_2019 0x140feb400
BSContainer::ForEachResult WouldKillAllCombatantsAlreadyHaveTargetFunctor::operator()(CombatGroup* apGroup)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < apGroup->MemberArray.size; ++i)
    {
        NiPointer<Actor> spactor;
        BSPointerHandle<Actor> hMember = apGroup->MemberArray.Data()[i].hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spactor);
        if (spactor)
        {
            float fdamage = 0.0f;
            float fdelay = 0.0f;
            if (!spactor->WouldSpellKill(pPlayer_2, pSpell, bFlag, fdamage, fdelay, true))
            {
                bResult = false;
                i = apGroup->MemberArray.size;
                result = BSContainer::kStop;
            }
        }
    }
    return result;
}
}
}   // namespace ns_WouldKillAllCombatantsAlreadyHaveTargetFunctor_operator_call

// @f4 0x140fec3b0  game/ai/combat/VATS.cpp:821
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_VATSCameraContext_InitializeCamera {
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
class BGSBodyPart {
  public:
    BSFixedString NodeName;
    BSFixedString TargetName;
};
template <class T> class NiPointer {
  public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BGSBodyPartData;
class BGSCameraShot;

// The camera path query returns a Boolean that guards the zoom timer update.
extern bool BGSCameraPath_GetZoomShotList(BGSCameraPath* self);
extern void UIUtils_PlayMenuSound_char(const char* apSoundName); // UIUtils::PlayMenuSound
extern NiNode* AIProcess_GetWeaponBone(AIProcess* self, const Actor& arActor, const BipedPtr& aspBiped,
                             BGSEquipIndex aEquipIndex);
extern BGSBodyPartData* Actor_GetBodyPartData(const Actor* self); // Actor::GetBodyPartData
// The limb selector and action enum are both passed as 32-bit integers.
extern BGSBodyPart* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData* self, int aType);
extern NiAVObject* BSUtilities_GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph,
                                 bool abDefer);
extern bool ActionPoints_IsMeleeAttackAction(int aeAction);           // ActionPoints::IsMeleeAttackAction
extern NiAVObject* AIProcess_GetTorsoNode(AIProcess* self); // AIProcess::GetTorsoNode
extern NiAVObject* BGSCameraShot_GetLocationNode(const BGSCameraShot* self);
extern NiAVObject* BGSCameraShot_GetTargetNode(const BGSCameraShot* self);
template <class T> class BGSObjectInstanceT;
// Both member calls take their return slot after the object. The scene lookup takes a handle copy by address.
extern RefHandle* BGSSynchronizedAnimationManager_GetLeadForSceneContaining(const BGSSynchronizedAnimationManager* self, RefHandle* out, RefHandle* ahCompare);
// GetWeaponEquipIndex returns the address of the index read by GetWeaponBone.
extern BGSEquipIndex* Actor_GetWeaponEquipIndex(const Actor* self, BGSEquipIndex* out,
                                    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float fVATSCameraDollyTime_uValue_str;

class BGSObjectInstance {
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() {
        TBO_InstanceData* p = spInstanceData;
        if (p) {
            long count = _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount));
            if (!count)
                delete p;
        }
    }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
// Construct an empty object instance for the equipment lookup.
extern void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* self, TESForm* apObject, TBO_InstanceData* apData);

// TESObjectREFR virtual slots: 0x458 is Get3D(bool), 0x460 is Get3D(). Actor slot 0x510 returns the biped smart
// pointer.
struct RefSlots {
    unsigned char pad_0000[0x458];
    NiAVObject* (*Get3DFlag)(TESObjectREFR* self, bool abFirstPerson);
    NiAVObject* (*Get3D)(TESObjectREFR* self);
    unsigned char pad_0468[0x510 - 0x468];
    const BipedPtr& (*GetBiped)(Actor* self);
};
static inline const RefSlots* Slots(const TESObjectREFR* ref) {
    return *reinterpret_cast<const RefSlots* const*>(ref);
}

struct HitData {
    unsigned char pad_0000[0xc4];
    unsigned uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
class VATSCommand : public BSIntrusiveRefCounted {
  public:
    int eAction;
    RefHandle hTarget;
    int eLimb;
    NiPointer<NiAVObject> spAimAtObj;
    unsigned char pad_0018[8];
    HitData hitData;
};
class BGSCameraShot {
  public:
    enum CAM_USER : int;
    bool IsInitialized() const;
    void InitCamera(TESObjectREFR* apAttackerRef, TESObjectREFR* apTargetRef, float afPlaybackTimer,
                    CAM_USER aeCamUser, float afTargetOffscreenBorder, float afTargetOffscreenSpring);
    void SetCameraLocation(NiAVObject* apLocation);
    void SetCameraTarget(NiAVObject* apTarget);
    unsigned char pad_0000[0x60];
    struct CAMERA_SHOT_DATA {
        int eCameraAction;
        int eLocation;
        int eTarget;
        unsigned iFlags;
        bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
        bool UseWeaponBone() const { return !TestFlag(2); }
        float fPlayerTimeMult, fTargetTimeMult, fGlobalTimeMult, fMaxTime, fMinTime;
    } Data;
};
class Projectile : public TESObjectREFR {
  public:
    void TurnOffParticles(bool abDetach);
    void TurnOffTracer();
    unsigned char pad_0110[0x260 - 0x110];
    unsigned __int64 uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class VATSCameraContext {
  public:
    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    unsigned char pad_0020[0x48 - 0x20];
    float fCameraTimer, fCameraMinTimer, fDynamicCamCutTime, fDynamicCamShotTimer, fDynamicCamActionTime;
    float fDynamicCamIntroTime, fDynamicCamOutroTime, fNextHitFrameSec;
    bool bAdvanceCameraShot, bHasFollowCamera, bHasHitCamera, bDynamicCameraTimes, bCalculateHitFrame;
    bool bForce1stPerson, bCameraPathFinished;
    NiPoint3 DollyStartingPos;
    float fDollyStartTime, fDollyPercentage, fDollyTime;
    bool bDollyToNewPos, bPlayCameraZoomSounds;

    void StartCameraImagespaceMod();
    void InitializeCamera(const VATSCommand& arCommand, const NiPointer<Actor>& aspVATSAttacker,
                          const NiPointer<TESObjectREFR>& aspVATSTarget,
                          const NiPointer<Projectile>& aspFirstProjectile,
                          const NiPointer<Projectile>& aspLastProjectile);
};

// src: PC_PDB_2019 0x140fec3b0
void VATSCameraContext::InitializeCamera(const VATSCommand& arCommand, const NiPointer<Actor>& aspVATSAttacker,
                                         const NiPointer<TESObjectREFR>& aspVATSTarget,
                                         const NiPointer<Projectile>& aspFirstProjectile,
                                         const NiPointer<Projectile>& aspLastProjectile) {
    if (!pCameraPath || !pCamera || pCamera->IsInitialized())
        return;
    int eLocation = pCamera->Data.eLocation;
    if (eLocation == 3) {
        RefHandle hlead;
        RefHandle hTarget = arCommand.hTarget;
        BGSSynchronizedAnimationManager_GetLeadForSceneContaining(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, &hlead, &hTarget);
        eLocation = hlead == arCommand.hTarget ? 2 : 0;
    }
    pCamera->InitCamera(aspVATSAttacker.m_pObject, aspVATSTarget.m_pObject, BSTSingletonSDMBase_pinstanceS_VATS->fVATSPlaybackTimer,
                        static_cast<BGSCameraShot::CAM_USER>(1), 0.0f, 0.0f);
    DollyStartingPos = NiPoint3::ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
    if (pCameraPath->GetZoomDefault()) {
        bDollyToNewPos = true;
        fDollyTime = fVATSCameraDollyTime_uValue_str;
    } else if (BGSCameraPath_GetZoomShotList(pCameraPath) && pCamera->Data.eCameraAction == 3) {
        bDollyToNewPos = true;
        float fTime = pCamera->Data.fMinTime;
        fDollyTime = fTime > 0.0f ? fTime : fVATSCameraDollyTime_uValue_str;
    }
    if (!bPlayCameraZoomSounds && pCamera->Data.eCameraAction == 2 &&
        (arCommand.hitData.TestFlag(3) || arCommand.hitData.TestFlag(4) || arCommand.hitData.TestFlag(5))) {
        bPlayCameraZoomSounds = true;
        UIUtils_PlayMenuSound_char("UIVATSCameraIn");
    } else if (bPlayCameraZoomSounds && pCamera->Data.eCameraAction != 2) {
        bPlayCameraZoomSounds = false;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }

    Actor* pAttacker = aspVATSAttacker.m_pObject;
    NiAVObject* pRoot = Slots(pAttacker)->Get3DFlag(pAttacker, 0);
    NiAVObject *pWeaponBone = 0, *pTarget3D = 0, *pAim = 0;
    if (pCamera->Data.UseWeaponBone()) {
        BGSObjectInstanceT<TESObjectWEAP> kWeapon;
        BGSObjectInstance_ctor_TESForm(&kWeapon, 0, 0);
        AIProcess* pProcess = aspVATSAttacker->pCurrentProcess;
        Actor* pActor = aspVATSAttacker;
        BGSEquipIndex uiEquip;
        BGSEquipIndex* pIndex = Actor_GetWeaponEquipIndex(pActor, &uiEquip, kWeapon);
        const BipedPtr& biped = Slots(pActor)->GetBiped(pActor);
        pWeaponBone = AIProcess_GetWeaponBone(pProcess, *pActor, biped, *pIndex);
    }
    BGSBodyPartData* pPartData = Actor_GetBodyPartData(aspVATSAttacker.m_pObject);
    if (pPartData) {
        BGSBodyPart* pPart = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(pPartData, BGSBodyPartDefs::LIMB_TORSO);
        if (pPart)
            pRoot = BSUtilities_GetObjectByName(pRoot, pPart->TargetName, true, true);
    }
    TESObjectREFR* pTarget = aspVATSTarget.m_pObject;
    if (pTarget) {
        Actor* pTargetActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        pTarget3D = Slots(pTarget)->Get3D(pTarget);
        if (pTargetActor && pTargetActor->pCurrentProcess) {
            AIProcess* pProc = pTargetActor->pCurrentProcess;
            if (ActionPoints_IsMeleeAttackAction(arCommand.eAction) || !(pAim = arCommand.spAimAtObj.m_pObject))
                pAim = AIProcess_GetTorsoNode(pProc);
        }
    }
    switch (eLocation) {
    case 0:
        if (pWeaponBone)
            pCamera->SetCameraLocation(pWeaponBone);
        else
            pCamera->SetCameraLocation(pRoot);
        break;
    case 1:
        if (!BGSCameraShot_GetLocationNode(pCamera)) {
            Projectile* pProj =
                aspFirstProjectile.m_pObject ? aspFirstProjectile.m_pObject : aspLastProjectile.m_pObject;
            if (pProj)
                pCamera->SetCameraLocation(Slots(pProj)->Get3D(pProj));
            else if (pWeaponBone)
                pCamera->SetCameraTarget(pWeaponBone);
            else
                pCamera->SetCameraTarget(pRoot);
        }
        break;
    case 2:
        if (pAim)
            pCamera->SetCameraLocation(pAim);
        else if (pTarget3D)
            pCamera->SetCameraLocation(pTarget3D);
        else if (pWeaponBone)
            pCamera->SetCameraLocation(pWeaponBone);
        else
            pCamera->SetCameraLocation(pRoot);
        break;
    }

    int eTarget = pCamera->Data.eTarget;
    if (eTarget == 3) {
        RefHandle hlead;
        RefHandle hTarget = arCommand.hTarget;
        BGSSynchronizedAnimationManager_GetLeadForSceneContaining(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, &hlead, &hTarget);
        eTarget = hlead == arCommand.hTarget ? 2 : 0;
    }
    switch (eTarget) {
    case 0:
        if (pWeaponBone)
            pCamera->SetCameraTarget(pWeaponBone);
        else
            pCamera->SetCameraTarget(pRoot);
        break;
    case 1:
        if (!BGSCameraShot_GetTargetNode(pCamera)) {
            const NiPointer<Projectile>& rProj =
                aspFirstProjectile.m_pObject ? aspFirstProjectile : aspLastProjectile;
            Projectile* pProj = rProj.m_pObject;
            if (pProj) {
                if (pProj->TestFlag(26))
                    pProj->TurnOffParticles(false);
                if (pCamera->Data.TestFlag(4))
                    pProj->TurnOffTracer();
                pCamera->SetCameraTarget(Slots(pProj)->Get3D(pProj));
            } else {
                if (pWeaponBone)
                    pCamera->SetCameraTarget(pWeaponBone);
                else
                    pCamera->SetCameraTarget(pRoot);
            }
        }
        break;
    case 2:
        if (pAim)
            pCamera->SetCameraTarget(pAim);
        else if (pTarget3D)
            pCamera->SetCameraTarget(pTarget3D);
        else if (pWeaponBone)
            pCamera->SetCameraTarget(pWeaponBone);
        else
            pCamera->SetCameraTarget(pRoot);
        break;
    }
    StartCameraImagespaceMod();
}
}   // namespace ns_VATSCameraContext_InitializeCamera
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140feeb90  game/ai/combat/VATS.cpp:1351
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_VATSUtils_ValidateStrangerLineOfSightGoalToOriginFunctor_ValidateGoalCandidate {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float real_3f000000;
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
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
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
  }
};

class CFilter {
public:
  union {
    unsigned value;
    struct {
      unsigned short layer, group;
    };
  };
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionFilter;
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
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
  // The constructor uses one world scale for both endpoints.
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &, float);
  void SetCollector(hknpCollisionQueryCollector *collector) {
    pnpCollector = collector;
    eCollectorType = 0;
  }
};

extern const float fBS2HkScaleSC_TES;
static inline hkVector4f ToHavok(const NiPoint3 &point, float scale) {
  hkVector4f scaled;
  scaled.m_quad.m128_f32[0] = point.x * scale;
  scaled.m_quad.m128_f32[1] = point.y * scale;
  scaled.m_quad.m128_f32[2] = point.z * scale;
  scaled.m_quad.m128_f32[3] = 0.0f;
  return scaled;
}

__forceinline bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo, float scale)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
      IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
  npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.value;
  hkVector4f start = ToHavok(arFrom, scale), end = ToHavok(arTo, scale);
  hkVector4f delta, dir, inv;
  delta.setSub(end, start);
  dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  dir.zeroIfTrue(dir.equalZero());
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inv.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
  npCastQuery.m_ray.m_direction = dir;
  npCastQuery.m_ray.m_invDirection = inv;
  npCastQuery.m_ray.m_origin = start;
}

// The destination precedes the filter and the two endpoints in the constructor call.
// @f4-second-body 0x140105f20
bhkPickData bhkPickData_ctor_NiPoint3(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo) {
  return bhkPickData(aiFilter, arFrom, arTo, fBS2HkScaleSC_TES);
}

class NiAVObject {
public:
  char sceneState[0x70];
  NiTransform m_world;
};

// The eye-height fallback dispatches through virtual slot 221.
struct ActorMethods {
  void *precedingMethods[221];
  float (*eyeHeight)(const Actor *);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template<class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *previous = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// The filter accessor receives storage for its class result after the actor.
extern CFilter *Actor_GetCollisionFilter(const Actor *, CFilter *);
extern bool AIProcess_GetActorEyeLocation(const AIProcess *, const Actor *, NiPoint3 &);
extern NiAVObject *AIProcess_GetHeadNode(AIProcess *);
extern NiAVObject *AIProcess_GetTorsoNode(AIProcess *);
extern float Actor_GetCurrentHeight(const Actor *);

namespace VATSUtils {
class ValidateStrangerLineOfSightGoalToOriginFunctor : public IValidateGoalFunctor {
  ActorHandle hStranger;
  RefHandle hTarget;

public:
  virtual bool ValidateGoalCandidate(const BSPathingLocation &,
                                     const BSPathingLocation &) const;
};
} // namespace VATSUtils
// src: PC_PDB_2019 0x140feeb90
bool VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::
    ValidateGoalCandidate(const BSPathingLocation &arOrigin,
                          const BSPathingLocation &arPotentialGoal) const {
  NiPointer<Actor> spstranger;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(hStranger, spstranger);
  Actor *stranger = spstranger.m_pObject;
  if (stranger) {
    NiPoint3 origin = arPotentialGoal.Location;
    NiPoint3 eyeLocation;
    AIProcess *process = stranger->pCurrentProcess;
    if (process && AIProcess_GetActorEyeLocation(process, stranger, eyeLocation))
      origin = eyeLocation;
    else {
      NiAVObject *node = process ? AIProcess_GetHeadNode(process) : 0;
      if (node)
        origin = node->m_world.m_Translate;
      else
        origin.z += (*reinterpret_cast<ActorMethods **>(stranger))->eyeHeight(stranger);
    }
    NiPoint3 target = arOrigin.Location;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hTarget, sptarget);
    TESObjectREFR *ref = sptarget.m_pObject;
    if (ref) {
      const unsigned char characterForm = 65;
      Actor *actor =
          ref->cFormType == characterForm ? static_cast<Actor *>(ref) : 0;
      if (actor) {
        NiAVObject *node =
            actor->pCurrentProcess ? AIProcess_GetTorsoNode(actor->pCurrentProcess) : 0;
        if (node)
          target = node->m_world.m_Translate;
        else
          target.z += Actor_GetCurrentHeight(actor) * real_3f000000;
      }
    }
    {
      CFilter filter, actorFilter;
      filter.value =
          (static_cast<unsigned>(Actor_GetCollisionFilter(stranger, &actorFilter)->group) << 16) |
          6;
      bhkPickData pd = bhkPickData_ctor_NiPoint3(filter, origin, target);
      hknpAllHitsCollector collector;
      pd.SetCollector(&collector);
    }
  }
  return true;
}
}   // namespace ns_VATSUtils_ValidateStrangerLineOfSightGoalToOriginFunctor_ValidateGoalCandidate
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142ab6580  game/ai/combat/VATS.cpp:143
namespace ns_init_bVATSAllowNoKill {
// src: PC_PDB_2019 0x142ab6580: bVATSAllowNoKill. One definition, two functions: its dynamic initializer 0x142ab6580 and its atexit
// destructor 0x142be9340.
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
}   // namespace ns_init_bVATSAllowNoKill

// @f4 0x142ab65e0  game/ai/combat/VATS.cpp:147
namespace ns_init_bVATSCriticalDeathPlayback {
// src: PC_PDB_2019 0x142ab65e0: bVATSCriticalDeathPlayback. One definition, two functions: its dynamic initializer 0x142ab65e0 and its atexit
// destructor 0x142be9380.
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
}   // namespace ns_init_bVATSCriticalDeathPlayback

// @f4 0x142ab6640  game/ai/combat/VATS.cpp:140
namespace ns_init_bVATSDisable {
// src: PC_PDB_2019 0x142ab6640: bVATSDisable. One definition, two functions: its dynamic initializer 0x142ab6640 and its atexit
// destructor 0x142be93c0.
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
}   // namespace ns_init_bVATSDisable

// @f4 0x142ab66a0  game/ai/combat/VATS.cpp:141
namespace ns_init_bVATSForceRanged {
// src: PC_PDB_2019 0x142ab66a0: bVATSForceRanged. One definition, two functions: its dynamic initializer 0x142ab66a0 and its atexit
// destructor 0x142be9400.
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
}   // namespace ns_init_bVATSForceRanged

// @f4 0x142ab6700  game/ai/combat/VATS.cpp:144
namespace ns_init_bVATSIgnoreProjectileTest {
// src: PC_PDB_2019 0x142ab6700: bVATSIgnoreProjectileTest. One definition, two functions: its dynamic initializer 0x142ab6700 and its atexit
// destructor 0x142be9440.
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
}   // namespace ns_init_bVATSIgnoreProjectileTest

// @f4 0x142ab6760  game/ai/combat/VATS.cpp:142
namespace ns_init_bVATSMultipleCombatants {
// src: PC_PDB_2019 0x142ab6760: bVATSMultipleCombatants. One definition, two functions: its dynamic initializer 0x142ab6760 and its atexit
// destructor 0x142be9480.
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
}   // namespace ns_init_bVATSMultipleCombatants

// @f4 0x142ab67c0  game/ai/combat/VATS.cpp:146
namespace ns_init_bVATSPlayerDeath {
// src: PC_PDB_2019 0x142ab67c0: bVATSPlayerDeath. One definition, two functions: its dynamic initializer 0x142ab67c0 and its atexit
// destructor 0x142be94c0.
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
}   // namespace ns_init_bVATSPlayerDeath

// @f4 0x142ab6820  game/ai/combat/VATS.cpp:145
namespace ns_init_bVATSRangedSelective {
// src: PC_PDB_2019 0x142ab6820: bVATSRangedSelective. One definition, two functions: its dynamic initializer 0x142ab6820 and its atexit
// destructor 0x142be9500.
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
}   // namespace ns_init_bVATSRangedSelective

// @f4 0x142ab6880  game/ai/combat/VATS.cpp:176
namespace ns_init_bVatsDebug {
// src: PC_PDB_2019 0x142ab6880: bVatsDebug. One definition, two functions: its dynamic initializer 0x142ab6880 and its atexit
// destructor 0x142be9540.
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
}   // namespace ns_init_bVatsDebug

// @f4 0x142ab69f0  game/ai/combat/VATS.cpp:173
namespace ns_init_fVATSCastingAfterKillDelay {
// src: PC_PDB_2019 0x142ab69f0: fVATSCastingAfterKillDelay. One definition, two functions: its dynamic initializer 0x142ab69f0 and its atexit
// destructor 0x142be95c0.
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
}   // namespace ns_init_fVATSCastingAfterKillDelay

// @f4 0x142ab6a60  game/ai/combat/VATS.cpp:170
namespace ns_init_fVATSKillMoveEnd {
// src: PC_PDB_2019 0x142ab6a60: fVATSKillMoveEnd. One definition, two functions: its dynamic initializer 0x142ab6a60 and its atexit
// destructor 0x142be9600.
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
}   // namespace ns_init_fVATSKillMoveEnd

// @f4 0x142ab6ad0  game/ai/combat/VATS.cpp:156
namespace ns_init_fVATSLightAngle {
// src: PC_PDB_2019 0x142ab6ad0: fVATSLightAngle. One definition, two functions: its dynamic initializer 0x142ab6ad0 and its atexit
// destructor 0x142be9640.
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
}   // namespace ns_init_fVATSLightAngle

// @f4 0x142ab6b40  game/ai/combat/VATS.cpp:159
namespace ns_init_fVATSLightDistance {
// src: PC_PDB_2019 0x142ab6b40: fVATSLightDistance. One definition, two functions: its dynamic initializer 0x142ab6b40 and its atexit
// destructor 0x142be9680.
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
}   // namespace ns_init_fVATSLightDistance

// @f4 0x142ab6c90  game/ai/combat/VATS.cpp:150
namespace ns_init_fVATSLightLevelMin {
// src: PC_PDB_2019 0x142ab6c90: fVATSLightLevelMin. One definition, two functions: its dynamic initializer 0x142ab6c90 and its atexit
// destructor 0x142be9740.
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
}   // namespace ns_init_fVATSLightLevelMin

// @f4 0x142ab71d0  game/ai/combat/VATS.cpp:167
namespace ns_init_fVatsLightColorB {
// src: PC_PDB_2019 0x142ab71d0: fVatsLightColorB. One definition, two functions: its dynamic initializer 0x142ab71d0 and its atexit
// destructor 0x142be9a40.
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
}   // namespace ns_init_fVatsLightColorB

// @f4 0x142ab7240  game/ai/combat/VATS.cpp:166
// src: PC_PDB_2019 0x142ab7240: fVatsLightColorG. One definition, two functions: its dynamic initializer 0x142ab7240 and its atexit
// destructor 0x142be9a80.
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);

// @f4 0x142be9340
namespace ns_atexit_bVATSAllowNoKill {
// src: PC_PDB_2019 0x142ab6580: bVATSAllowNoKill. One definition, two functions: its dynamic initializer 0x142ab6580 and its atexit
// destructor 0x142be9340.
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
}   // namespace ns_atexit_bVATSAllowNoKill

// @f4 0x142be9380
namespace ns_atexit_bVATSCriticalDeathPlayback {
// src: PC_PDB_2019 0x142ab65e0: bVATSCriticalDeathPlayback. One definition, two functions: its dynamic initializer 0x142ab65e0 and its atexit
// destructor 0x142be9380.
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
}   // namespace ns_atexit_bVATSCriticalDeathPlayback

// @f4 0x142be93c0
namespace ns_atexit_bVATSDisable {
// src: PC_PDB_2019 0x142ab6640: bVATSDisable. One definition, two functions: its dynamic initializer 0x142ab6640 and its atexit
// destructor 0x142be93c0.
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
}   // namespace ns_atexit_bVATSDisable

// @f4 0x142be9400
namespace ns_atexit_bVATSForceRanged {
// src: PC_PDB_2019 0x142ab66a0: bVATSForceRanged. One definition, two functions: its dynamic initializer 0x142ab66a0 and its atexit
// destructor 0x142be9400.
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
}   // namespace ns_atexit_bVATSForceRanged

// @f4 0x142be9440
namespace ns_atexit_bVATSIgnoreProjectileTest {
// src: PC_PDB_2019 0x142ab6700: bVATSIgnoreProjectileTest. One definition, two functions: its dynamic initializer 0x142ab6700 and its atexit
// destructor 0x142be9440.
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
}   // namespace ns_atexit_bVATSIgnoreProjectileTest

// @f4 0x142be9480
namespace ns_atexit_bVATSMultipleCombatants {
// src: PC_PDB_2019 0x142ab6760: bVATSMultipleCombatants. One definition, two functions: its dynamic initializer 0x142ab6760 and its atexit
// destructor 0x142be9480.
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
}   // namespace ns_atexit_bVATSMultipleCombatants

// @f4 0x142be94c0
namespace ns_atexit_bVATSPlayerDeath {
// src: PC_PDB_2019 0x142ab67c0: bVATSPlayerDeath. One definition, two functions: its dynamic initializer 0x142ab67c0 and its atexit
// destructor 0x142be94c0.
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
}   // namespace ns_atexit_bVATSPlayerDeath

// @f4 0x142be9500
namespace ns_atexit_bVATSRangedSelective {
// src: PC_PDB_2019 0x142ab6820: bVATSRangedSelective. One definition, two functions: its dynamic initializer 0x142ab6820 and its atexit
// destructor 0x142be9500.
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
}   // namespace ns_atexit_bVATSRangedSelective

// @f4 0x142be9540
namespace ns_atexit_bVatsDebug {
// src: PC_PDB_2019 0x142ab6880: bVatsDebug. One definition, two functions: its dynamic initializer 0x142ab6880 and its atexit
// destructor 0x142be9540.
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
}   // namespace ns_atexit_bVatsDebug

// @f4 0x142be9580
// src: PC_PDB_2019 0x142ab6980: fVATSAttackTimeSecMin. One definition, two functions: its dynamic initializer 0x142ab6980 and its atexit
// destructor 0x142be9580.
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);

// @f4 0x142be95c0
namespace ns_atexit_fVATSCastingAfterKillDelay {
// src: PC_PDB_2019 0x142ab69f0: fVATSCastingAfterKillDelay. One definition, two functions: its dynamic initializer 0x142ab69f0 and its atexit
// destructor 0x142be95c0.
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
}   // namespace ns_atexit_fVATSCastingAfterKillDelay

// @f4 0x142be9600
namespace ns_atexit_fVATSKillMoveEnd {
// src: PC_PDB_2019 0x142ab6a60: fVATSKillMoveEnd. One definition, two functions: its dynamic initializer 0x142ab6a60 and its atexit
// destructor 0x142be9600.
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
}   // namespace ns_atexit_fVATSKillMoveEnd

// @f4 0x142be9640
namespace ns_atexit_fVATSLightAngle {
// src: PC_PDB_2019 0x142ab6ad0: fVATSLightAngle. One definition, two functions: its dynamic initializer 0x142ab6ad0 and its atexit
// destructor 0x142be9640.
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
}   // namespace ns_atexit_fVATSLightAngle

// @f4 0x142be9680
namespace ns_atexit_fVATSLightDistance {
// src: PC_PDB_2019 0x142ab6b40: fVATSLightDistance. One definition, two functions: its dynamic initializer 0x142ab6b40 and its atexit
// destructor 0x142be9680.
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
}   // namespace ns_atexit_fVATSLightDistance

// @f4 0x142be96c0
// src: PC_PDB_2019 0x142ab6bb0: fVATSLightElevation. One definition, two functions: its dynamic initializer 0x142ab6bb0 and its atexit
// destructor 0x142be96c0.
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);

// @f4 0x142be9700
// src: PC_PDB_2019 0x142ab6c20: fVATSLightLevelMax. One definition, two functions: its dynamic initializer 0x142ab6c20 and its atexit
// destructor 0x142be9700.
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);

// @f4 0x142be9740
namespace ns_atexit_fVATSLightLevelMin {
// src: PC_PDB_2019 0x142ab6c90: fVATSLightLevelMin. One definition, two functions: its dynamic initializer 0x142ab6c90 and its atexit
// destructor 0x142be9740.
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
}   // namespace ns_atexit_fVATSLightLevelMin

// @f4 0x142be9780
// src: PC_PDB_2019 0x142ab6d00: fVATSPathGenTimeMax. One definition, two functions: its dynamic initializer 0x142ab6d00 and its atexit
// destructor 0x142be9780.
SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);

// @f4 0x142be97c0
// src: PC_PDB_2019 0x142ab6d70: fVATSProjectileHide3DAngleDeg. One definition, two functions: its dynamic initializer 0x142ab6d70 and its atexit
// destructor 0x142be97c0.
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);

// @f4 0x142be9800
// src: PC_PDB_2019 0x142ab6de0: fVATSProjectileMissLimitDeg. One definition, two functions: its dynamic initializer 0x142ab6de0 and its atexit
// destructor 0x142be9800.
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);

// @f4 0x142be9840
// src: PC_PDB_2019 0x142ab6e50: fVATSRangedLongDistance. One definition, two functions: its dynamic initializer 0x142ab6e50 and its atexit
// destructor 0x142be9840.
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);

// @f4 0x142be9880
// src: PC_PDB_2019 0x142ab6ec0: fVATSRangedLowHealthPercent. One definition, two functions: its dynamic initializer 0x142ab6ec0 and its atexit
// destructor 0x142be9880.
SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);

// @f4 0x142be98c0
// src: PC_PDB_2019 0x142ab6f30: fVATSRangedPercentMin. One definition, two functions: its dynamic initializer 0x142ab6f30 and its atexit
// destructor 0x142be98c0.
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);

// @f4 0x142be9900
// src: PC_PDB_2019 0x142ab6fa0: fVATSRangedPercentSneakKill. One definition, two functions: its dynamic initializer 0x142ab6fa0 and its atexit
// destructor 0x142be9900.
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);

// @f4 0x142be9940
// src: PC_PDB_2019 0x142ab7010: fVATSRangedPercentTargetNoThreat. One definition, two functions: its dynamic initializer 0x142ab7010 and its atexit
// destructor 0x142be9940.
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);

// @f4 0x142be9980
// src: PC_PDB_2019 0x142ab7080: fVATSRangedTargetLowLevelMult. One definition, two functions: its dynamic initializer 0x142ab7080 and its atexit
// destructor 0x142be9980.
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);

// @f4 0x142be99c0
// src: PC_PDB_2019 0x142ab70f0: fVATSReloadMinTimeMult. One definition, two functions: its dynamic initializer 0x142ab70f0 and its atexit
// destructor 0x142be99c0.
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);

// @f4 0x142be9a00
// src: PC_PDB_2019 0x142ab7160: fVATSSightedEnterSec. One definition, two functions: its dynamic initializer 0x142ab7160 and its atexit
// destructor 0x142be9a00.
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);

// @f4 0x142be9a40
namespace ns_atexit_fVatsLightColorB {
// src: PC_PDB_2019 0x142ab71d0: fVatsLightColorB. One definition, two functions: its dynamic initializer 0x142ab71d0 and its atexit
// destructor 0x142be9a40.
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
}   // namespace ns_atexit_fVatsLightColorB

// @f4 0x142be9a80
namespace ns_atexit_fVatsLightColorG {
// src: PC_PDB_2019 0x142ab7240: fVatsLightColorG. One definition, two functions: its dynamic initializer 0x142ab7240 and its atexit
// destructor 0x142be9a80.
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);
}   // namespace ns_atexit_fVatsLightColorG

// @f4 0x142be9ac0
// src: PC_PDB_2019 0x142ab72b0: fVatsLightColorR. One definition, two functions: its dynamic initializer 0x142ab72b0 and its atexit
// destructor 0x142be9ac0.
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
