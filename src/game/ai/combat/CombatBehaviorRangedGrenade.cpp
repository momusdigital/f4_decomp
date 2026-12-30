// Functions of game/ai/combat/CombatBehaviorRangedGrenade in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include <float.h>
#include "Actor.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/CountedRefHolder.h"
#include "shared/CountedRefObject.h"
#include "shared/EventObjectHandle.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/ThreadStateOwner.h"
#include "shared/VtableObject.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/SourceStruct.h"
#include "shared/TESObjectWEAP.h"
#include "shared/CombatBlackboardKey.h"
#include "NiPointer.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBehaviorEventSink.h"
#include "shared/BGSSaveGameBuffer.h"
#include "MemoryManager.h"
#include "shared/FixedString.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "AITimeStamp.h"
#include "BSHandleRefObject.h"
#include "shared/CombatPtr.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorContextGrenade.h"
#include "types/CombatBehaviorEquipContext.h"
#include "types/CombatBehaviorTreeCreateContextNodeBase.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatState.h"
#include "types/CombatSuppressiveFireRequest.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/TBO_InstanceData.h"
#include "shared/BGSObjectInstance.h"
#include "types/CombatDelegateBase.h"
#include "types/CombatBehaviorThread.h"
#include "shared/ObjectData.h"
#include "types/AutoSetCurrentCombatBehaviorThread.h"
#include "types/CombatBlackboard.h"
#include "types/BGSEquipSlot.h"
#include "types/CombatBehaviorTreeNode.h"

// @f4 0x140886e20  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorRangedGrenade_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorRangedGrenade_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_3763db3e_ctor

// @f4 0x140886e40  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorRangedGrenade_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorRangedGrenade_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorRangedGrenade_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_3763db3e_operator_call

// @f4 0x140886e80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedGrenade_lambda_3917b636_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatBehaviorRangedGrenade_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatBehaviorRangedGrenade_lambda_3917b636_ctor(const Handle32& _AeNewPriority)
{
    value = _AeNewPriority.value;
    return *this;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_3917b636_ctor

// @f4 0x140886e90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedGrenade_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedGrenade_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_3917b636_operator_call

// @f4 0x140886ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedGrenade_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedGrenade_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_4b841932_operator_call

// @f4 0x140886f30  game/ai/combat/CombatBehaviorRangedGrenade.cpp:97
namespace ns_CombatBehaviorContextGrenade_ctor_CombatBehaviorRangedGrenade {
struct CombatBehaviorContextGrenade;

struct Member1_Object
{
	char data[0x7];
};

struct Member10_Object
{
	char data[0x10];
};

struct CombatBehaviorContextGrenade
{
	char pad00[0x1];
	Member1_Object k1;
	unsigned __int64 spAimController;
	Member10_Object Weapon;
	unsigned int EquipIndex;
	char pad24[0x4];
	unsigned int fLastThrowTimeStamp;
};

void CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade();
void CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(void*);
void BGSObjectInstance_ctor_TESForm(void*, unsigned int, unsigned int);

CombatBehaviorContextGrenade* CombatBehaviorContextGrenade_ctor_CombatBehaviorRangedGrenade(CombatBehaviorContextGrenade* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade();
	CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(&apThis->k1);
	apThis->spAimController = 0;
	BGSObjectInstance_ctor_TESForm(&apThis->Weapon, 0, 0);
	apThis->EquipIndex = 0xffffffff;
	apThis->fLastThrowTimeStamp = 0xff7fffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextGrenade_ctor_CombatBehaviorRangedGrenade

// @f4 0x1408874f0  game/ai/combat/CombatBehaviorRangedGrenade.cpp:163
namespace ns_CombatBehaviorContextGrenade_CheckShouldThrow {
class CombatProjectileAimController;
extern float AITimer_fTimer;

// src: reasoned layouts for the members accessed by the grenade behavior.
class AITimeStamp {
public:
    float GetElapsedTime() const { return AITimer_fTimer - fTime; }

private:
    float fTime;
};


class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& key) const; // src: PC_PDB_2019 0x14088a390
};


class CombatGroup {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatBlackboard* blackboard;
};

class CombatController {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatGroup* group;
    CombatState* state;
};

class CombatBehaviorController {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatBehaviorController* behaviorController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern CombatBlackboardKey<AITimeStamp> LastGrenadeThrowTimeStampKey;

// src: PC_PDB_2019 game setting symbols
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowDelay;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowGroupDelay;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowUnreachableDelay;


// src: PC_PDB_2019 0x1408874f0
class CombatBehaviorContextGrenade
    : public CombatBehaviorContext<CombatBehaviorContextGrenade>,
      public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
    bool CheckShouldThrow() const;

private:
    NiPointer<CombatProjectileAimController> spAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
    float fExplosionRadius;
    AITimeStamp fLastThrowTimeStamp;
};

// src: PC_PDB_2019 0x1408874f0
bool CombatBehaviorContextGrenade::CheckShouldThrow() const
{
    bool shouldThrow = false;
    const CombatController* controller = CombatBehaviorController_pCurrentThread->behaviorController->combatController;
    const CombatState* combatState = controller->state;
    const auto getUnreachableTargetDistance = &CombatState::GetUnreachableTargetDistance;
    float unreachableDistance = (combatState->*getUnreachableTargetDistance)(nullptr);
    float throwDelay = unreachableDistance > 0.0f ? fCombatRangedGrenadeThrowUnreachableDelay.uValue.f
                                                  : fCombatRangedGrenadeThrowDelay.uValue.f;

    AITimeStamp lastThrowTime = fLastThrowTimeStamp;
    if (lastThrowTime.GetElapsedTime() >= throwDelay)
    {
        float groupDelay = fCombatRangedGrenadeThrowGroupDelay.uValue.f;
        if (throwDelay >= groupDelay)
            throwDelay = groupDelay;

        const CombatBlackboard* blackboard = CombatBehaviorController_pCurrentThread->behaviorController->combatController->group->blackboard;
        if (blackboard->GetValue(LastGrenadeThrowTimeStampKey).GetElapsedTime() >= throwDelay)
            shouldThrow = true;
    }
    return shouldThrow;
}
}   // namespace ns_CombatBehaviorContextGrenade_CheckShouldThrow

// @f4 0x140887680  game/ai/combat/CombatBehaviorRangedGrenade.cpp:202
namespace ns_CombatBehaviorContextGrenade_CalcThrowChance {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class Actor {
public:
  char objectData[0x20];
  NiRefObject handle;
  char referenceAndActorState[0x134 - 0x30];
  unsigned actorFlags;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);

extern float AITimer_fTimer;
struct AITimeStamp {
  float fTime;
  bool IsValid() const { return fTime > -FLT_MAX; }
  float GetElapsedTime() const { return AITimer_fTimer - fTime; }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char timeState[0x88 - 0x70];
  AITimeStamp StartTimeStamp;
  char actorState[0x178 - 0x8c];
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

extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultInitial;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultCover;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultSuppressing;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultLimited;

extern float CombatAIFormulas_CalcRangedGrenadeThrowChance(Actor *apActor);
class CombatTacticalUtilities {
public:
  static bool IsSuppressing(Actor *apActor);
};
extern bool Actor_ShouldUseAmmo(Actor *self, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
extern float CombatAIFormulas_Interpolate_2(float afValue, float afInputRangeMin, float afInputRangeMax,
                           float afOutputRangeMin, float afOutputRangeMax);


class CombatProjectileAimController;
class CombatBehaviorContextGrenade {
public:
  void *vtable;
  CombatProjectileAimController *spAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  unsigned EquipIndex;
  float fExplosionRadius;
  AITimeStamp fLastThrowTimeStamp;
  float CalcThrowChance() const;
};

// src: PC_PDB_2019 0x140887680
float CombatBehaviorContextGrenade::CalcThrowChance() const {
  CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(
      ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
  Actor *retained = spattacker.held;
  Actor *attacker = spattacker.actor;
  float fBaseChance = CombatAIFormulas_CalcRangedGrenadeThrowChance(attacker);
  float fElapsed =
      fLastThrowTimeStamp.IsValid()
          ? fLastThrowTimeStamp.GetElapsedTime()
          : CombatBehaviorController_pCurrentThread->pController->pCombatController->StartTimeStamp
                .GetElapsedTime();
  float fChance = CombatAIFormulas_Interpolate_2(fElapsed,
                    fCombatRangedGrenadeThrowChanceMultTimeMin.uValue.f,
                    fCombatRangedGrenadeThrowChanceMultTimeMax.uValue.f,
                    fLastThrowTimeStamp.IsValid()
                        ? fCombatRangedGrenadeThrowChanceMultMin.uValue.f
                        : fCombatRangedGrenadeThrowChanceMultInitial.uValue.f,
                    fCombatRangedGrenadeThrowChanceMultMax.uValue.f) * fBaseChance;
  fChance *= ((attacker->actorFlags >> 11) & 7) - 2 <= 3 ? fCombatRangedGrenadeThrowChanceMultCover.uValue.f : 1.0f;
  fChance *= CombatTacticalUtilities::IsSuppressing(attacker) ? fCombatRangedGrenadeThrowChanceMultSuppressing.uValue.f : 1.0f;
  float fResult = (Actor_ShouldUseAmmo(attacker, Weapon) ? fCombatRangedGrenadeThrowChanceMultLimited.uValue.f : 1.0f) * fChance;
  if (retained)
    retained->handle.release();
  return fResult;
}
}   // namespace ns_CombatBehaviorContextGrenade_CalcThrowChance

// @f4 0x140887b70  game/ai/combat/CombatBehaviorRangedGrenade.cpp:254
namespace ns_CombatBehaviorContextGrenade_SaveGame {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextGrenade(void* self);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* a);
extern "C" void BGSObjectInstance_SaveGame_BGSSaveFormBuffer(void* self, void* a);
extern "C" void BGSEquipIndex_SaveGame(void* self, void* a);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void AITimeStamp_SaveGame(void* self, void* a);

class CombatProjectileAimController;
struct CombatBehaviorContextGrenade {
    uint8_t unk00[8];
    CombatProjectileAimController* spAimController;
    uint8_t unk10[0x10];
    uint8_t unk20[4];
    float fExplosionRadius;
    uint8_t unk28[8];
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorContextGrenade_SaveGame(CombatBehaviorContextGrenade* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextGrenade(self);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spAimController);
    BGSObjectInstance_SaveGame_BGSSaveFormBuffer(&self->unk10, apSaveGameBuffer);
    BGSEquipIndex_SaveGame(&self->unk20, apSaveGameBuffer);

    uint32_t idx = apSaveGameBuffer->iBufferPosition + 4;
    float f = self->fExplosionRadius;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    AITimeStamp_SaveGame(&self->unk28, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorContextGrenade_SaveGame

// @f4 0x140887c10  game/ai/combat/CombatBehaviorRangedGrenade.cpp:267
namespace ns_CombatBehaviorContextGrenade_LoadGame {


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

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatObject {
};


// An object instance of one form type.  src: PC_PDB_2019 BGSObjectInstanceT
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};


// Reads a four-byte value from a save game.  src: f4decomp_symbols.json (LoadFourByteField)
void LoadFourByteField(uint32_t& arValue, BGSLoadGameBuffer* apLoadGameBuffer);


// A blackboard of static members.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 CombatBehaviorStaticBlackboard
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// The base of a behavior context.  src: PC_PDB_2019 CombatBehaviorContext
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// src: PC_PDB_2019 (CombatSuppressiveFireRequest)


// The context of the grenade behaviors.  src: PC_PDB_2019 CombatBehaviorContextGrenade
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>, public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
    float fExplosionRadius;
    AITimeStamp fLastThrowTimeStamp;
};

// Reads the blackboard, the aim controller, the grenade and its throw state from a save game.  src: PC_PDB_2019 0x140887c10
void CombatBehaviorContextGrenade::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextGrenade>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fExplosionRadius, sizeof(fExplosionRadius), sizeof(fExplosionRadius));
    fLastThrowTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorContextGrenade_LoadGame

// @f4 0x140887e30  game/ai/combat/CombatBehaviorRangedGrenade.cpp:299
namespace ns_CombatBehaviorGrenadeThrow_Update {

// src: PDB 1.10.155
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0x0,
    ATTACK_STATE_DRAW = 0x1,
    ATTACK_STATE_SWING = 0x2,
    ATTACK_STATE_HIT = 0x3,
    ATTACK_STATE_NEXT_ATTACK = 0x4,
    ATTACK_STATE_FOLLOW_THROUGH = 0x5,
    ATTACK_STATE_BASH = 0x6,
    ATTACK_STATE_BOW_DRAW = 0x8,
    ATTACK_STATE_BOW_ATTACHED = 0x9,
    ATTACK_STATE_BOW_DRAWN = 0xA,
    ATTACK_STATE_BOW_RELEASING = 0xB,
    ATTACK_STATE_BOW_RELEASED = 0xC,
    ATTACK_STATE_BOW_NEXT_ATTACK = 0xD,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 0xE,
    ATTACK_STATE_FIRE = 0xF,
    ATTACK_STATE_FIRING = 0x10,
    ATTACK_STATE_FIRED = 0x11,
    ATTACK_STATE_COUNT = 0x12
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Combat handle with its cached smart pointer, raw pointer and original target.  // src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned int handleBits;
};


// The small-array allocator of the stack frame array.  // src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  // src: PDB 1.10.155
struct CombatBehaviorStackFrame
{
    const void* pNode;
    unsigned int uiOffset;
    unsigned int uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  // src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                                             // 0x000
    unsigned char InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                                                                   // 0x108
};

struct CombatBehaviorThread;
struct CombatBehaviorController;

// A behaviour thread together with the stack index it was captured at.  // src: PDB 1.10.155
struct ObjectPtr
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        unsigned int uiStackIndex;              // 0x08
        unsigned long long uiStackIndexAndPad;  // 0x08: carried with its padding as one value
    };
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    unsigned int uiStackPosition;                    // 0x120
    unsigned int uiReserved;                         // 0x124
    ObjectPtr ContextPtr;              // 0x128
    const CombatBehaviorTreeNode* pCurrentNode;                        // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;                       // 0x140
    unsigned int eStatus;                            // 0x148
    unsigned int eState;                             // 0x14c
    unsigned int uiFlags;                            // 0x150
    unsigned int uiThreadID;                         // 0x154
    CombatBehaviorController* pController;           // 0x158
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad000[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    unsigned char pad06c[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;                                 // 0x178
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;   // 0x68
};


// Per-thread combat behaviour thread slot.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
// The null actor handle, used when the actor is known by pointer.  // src: PDB 1.10.155
extern "C" unsigned char BSUntypedPointerHandle_21_5_hNull[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* ahHandle,
                              CombatHandlePtr* apResult);
// Actor::GetAttackState  // src: PDB 1.10.155
extern "C" ATTACK_STATE_ENUM Actor_GetAttackState(Actor* apActor, BGSEquipIndex aEquipIndex);
// CombatBehaviorThread::Ascend  // src: PDB 1.10.155
extern "C" void CombatBehaviorThread_Ascend(CombatBehaviorThread* apThread);
// CombatBehaviorThread::GetInitialUpdate  // src: PDB 1.10.155
extern "C" bool CombatBehaviorThread_GetInitialUpdate(CombatBehaviorThread* apThread);

class CombatBehaviorGrenadeThrow
{
public:
    void Update();
};

// src: PC_PDB_2019 0x140887e30
void CombatBehaviorGrenadeThrow::Update()
{
    if (!CombatBehaviorThread_GetInitialUpdate(CombatBehaviorController_pCurrentThread))
    {
        CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;

        unsigned int iBitsLocal = controller->hAttacker.iBits;
        Actor* attacker = controller->spCachedAttacker.m_pObject;

        unsigned int* selected = (unsigned int*)BSUntypedPointerHandle_21_5_hNull;
        if (attacker == nullptr)
            selected = &iBitsLocal;
        unsigned int iBits = *selected;

        CombatHandlePtr spattacker;
        spattacker.savedAttacker = attacker;
        spattacker.spObject = nullptr;
        spattacker.handleBits = iBits;

        Actor* heldActor = nullptr;
        Actor* current = attacker;

        if (iBits != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2((BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)&spattacker.handleBits,
                          &spattacker);
            heldActor = spattacker.spObject;
            current = heldActor;
            spattacker.pObject = heldActor;
        }
        else
        {
            spattacker.pObject = current;
        }

        CombatBehaviorThread* contextThread = CombatBehaviorController_pCurrentThread->ContextPtr.pThread;
        CombatBehaviorStackFrame* frames =
            contextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
                ? (CombatBehaviorStackFrame*)&contextThread->StackFrameArray.Allocator.Buffer
                : (CombatBehaviorStackFrame*)contextThread->StackFrameArray.Allocator.Buffer.pExternal;

        CombatBehaviorStackFrame& frame = frames[CombatBehaviorController_pCurrentThread->ContextPtr.uiStackIndex];

        // The frame's data is the grenade context the throw node pushed; its equip
        // index names the weapon slot whose attack state the throw waits for.
        if (Actor_GetAttackState(current, ((CombatBehaviorContextGrenade*)
                (contextThread->Stack.pBuffer + frame.uiOffset))->EquipIndex)
            != ATTACK_STATE_FIRE)
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);

        if (heldActor != nullptr)
            heldActor->DecRefCount();
    }
}
}   // namespace ns_CombatBehaviorGrenadeThrow_Update

// @f4 0x140888760  game/ai/combat/CombatBehaviorRangedGrenade.cpp:76
namespace ns_CombatBehaviorTreeGrenade_Initialize {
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


extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_Actor;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGrenade;

struct BehaviorContext { virtual ~BehaviorContext(); };
struct GrenadeState { virtual ~GrenadeState(); };
struct GrenadeContext : BehaviorContext, GrenadeState { float CombatBehaviorContextGrenade_CalcThrowChance() const; };
class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (GrenadeContext::*evaluate)() const; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct AdvanceExpression { bool (*test)(Actor*); Attacker subject; };
struct AdvanceNode : TreeNode { AdvanceExpression expression; bool enabled; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool IsActorAdvancing(Actor*);
bool RandomBoolChance(float);

const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);

void CombatBehaviorTreeGrenade_Initialize(BehaviorTree* tree) {
    ChanceExpression chance = { &GrenadeContext::CombatBehaviorContextGrenade_CalcThrowChance };
    Attacker attacker;
    IdleNode* idle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration=0.5f;
        idle=storage;
    } else {
        idle=0;
    }
    TreeNode* group;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_vftable;
        group=storage;
    } else {
        group=0;
    }
    TreeNode* flush;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_vftable;
        flush=storage;
    } else {
        flush=0;
    }
    TreeNode* advanceThrow;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_vftable;
        advanceThrow=storage;
    } else {
        advanceThrow=0;
    }
    AdvanceExpression advancePredicate={IsActorAdvancing,attacker};
    AdvanceNode* advance;
    if (AdvanceNode* storage=AllocateNode<AdvanceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_Actor;
        storage->expression=advancePredicate;
        storage->enabled=true;
        advance=storage;
    } else {
        advance=0;
    }
    char advanceLabel[260];
    FormatTextBuffer(advanceLabel,sizeof(advanceLabel),"ConditionalNode - %s","Throw Grenade Advancing");
    FixedString advanceName;
    BSFixedString_operator_assign_2(&advance->name,BSFixedString_ctor_char(&advanceName,advanceLabel));
    BSFixedString_dtor(&advanceName);
    CombatBehaviorTreeNode_AddChild(advance,advanceThrow);
    TreeBranch advanceBranch;
    CombatBehaviorTree_AddNode(&advanceBranch,"Throw Grenade Advancing",advanceThrow);
    TreeNode* regularThrow;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_vftable;
        regularThrow=storage;
    } else {
        regularThrow=0;
    }
    RandomExpression predicate={RandomBoolChance,chance};
    RandomNode* random;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade;
        storage->expression=predicate;
        storage->enabled=true;
        random=storage;
    } else {
        random=0;
    }
    char randomLabel[260];
    FormatTextBuffer(randomLabel,sizeof(randomLabel),"RandomNode - %s","Throw Grenade");
    FixedString randomName;
    BSFixedString_operator_assign_2(&random->name,BSFixedString_ctor_char(&randomName,randomLabel));
    BSFixedString_dtor(&randomName);
    CombatBehaviorTreeNode_AddChild(random,regularThrow);
    TreeBranch regularBranch;
    CombatBehaviorTree_AddNode(&regularBranch,"Throw Grenade",regularThrow);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        selector=storage;
    } else {
        selector=0;
    }
    TreeNode* repeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat=storage;
    } else {
        repeat=0;
    }
    ContextNode* context;
    if (ContextNode* storage=AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGrenade;
        storage->item=CombatBehaviorEquipContext_QEquippedItem;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch idleBranch,groupBranch,flushBranch;
    TreeBranch* idleChild=CombatBehaviorTree_AddNode(&idleBranch,"Grenade Idle",idle);
    TreeBranch* groupChild=CombatBehaviorTree_AddNode(&groupBranch,"Throw Grenade At Group",group);
    TreeBranch* flushChild=CombatBehaviorTree_AddNode(&flushBranch,"Flush Target",flush);
    TreeBranch* children=CombatBehaviorTree_TreeBuilder_operator_comma(&regularBranch,&advanceBranch);
    children=CombatBehaviorTree_TreeBuilder_operator_comma(children,flushChild);
    children=CombatBehaviorTree_TreeBuilder_operator_comma(children,groupChild);
    children=CombatBehaviorTree_TreeBuilder_operator_comma(children,idleChild);
    TreeBranch selectorBranch;
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&selectorBranch,"Grenade Attack Selector",selector),children);
    TreeBranch repeatBranch;
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&repeatBranch,"Grenade Repeat",repeat),children);
    TreeBranch contextBranch;
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&contextBranch,"Grenade Context",context),children);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    regularBranch.Release();
    advanceBranch.Release();
    flushBranch.Release();
    groupBranch.Release();
    idleBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeGrenade_Initialize

// @f4 0x140888f30  game/ai/combat/CombatBehaviorRangedGrenade.cpp:384
namespace ns_CombatBehaviorRangedGrenade_lambda_08b76d7e_operator_call {
// src: PC_PDB_2019 0x140888f30
//
// The predicate a grenade behaviour runs once per candidate target location: it asks the explosion code for a
// line of sight from the grenade's origin to the candidate's position, counts a hit, and reports whether the
// scan may continue (the hit count is still below the limit).

struct NiPoint3A {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    float x;
    float y;
    float z;
};


template <class T>
struct BSUntypedPointerHandle {
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : handle(arOther.handle) {}

    uint32_t handle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<TESObjectREFR> > REFRHandle;

// One candidate target: the reference to test and the point on it to test against.
struct TargetLocation {
    TESObjectREFR* ref;
    NiPoint3A location;
};

// The state the lambda captures: the grenade's origin and the hit counter with its limit.
struct RangedGrenadePickState {
    const NiPoint3A* origin;
    uint32_t* count;
    uint32_t* countMax;
};

extern const NiPoint3A NiPoint3_UNIT_Z;
extern const REFRHandle BSUntypedPointerHandle_21_5_hNull;

bool Explosion_RunLOSPick(const void* explosion, const NiPoint3A& arFrom, TESObjectREFR* target,
                   const NiPoint3A& arPosition, const NiPoint3A& arUp, const REFRHandle& arHandle);

int CombatBehaviorRangedGrenade_lambda_08b76d7e_operator_call(RangedGrenadePickState* self, const TargetLocation& arTargetLocation)
{
    const NiPoint3A up(NiPoint3_UNIT_Z);
    const NiPoint3A position(arTargetLocation.location);
    const NiPoint3A from(*self->origin);
    const REFRHandle handle(BSUntypedPointerHandle_21_5_hNull);

    if (Explosion_RunLOSPick(0, from, arTargetLocation.ref, position, up, handle))
        ++*self->count;
    return *self->count < *self->countMax;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_08b76d7e_operator_call

// @f4 0x140889010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedGrenade_lambda_67109e62_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedGrenade_lambda_67109e62_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_67109e62_operator_call

// @f4 0x140889090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedGrenade_lambda_c2f96fe0_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedGrenade_lambda_c2f96fe0_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_c2f96fe0_operator_call

// @f4 0x140889120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedGrenade_lambda_b9a736aa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatBehaviorRangedGrenade_lambda_b9a736aa_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_b9a736aa_operator_call

// @f4 0x140889140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedGrenade_lambda_b9a736aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatBehaviorRangedGrenade_lambda_b9a736aa_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_b9a736aa_helper_func_cdecl

// @f4 0x140889190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedGrenade_lambda_55fe303d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedGrenade_lambda_55fe303d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_55fe303d_operator_call

// @f4 0x1408891e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedGrenade_lambda_55fe303d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedGrenade_lambda_55fe303d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedGrenade_lambda_55fe303d_helper_func_cdecl

// @f4 0x140889300  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorRangedGrenade {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x140889300
template <>
template <>
CombatBehaviorExpression<EquipItemFunc>::operator const CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*kFunction.pFunction)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorRangedGrenade

// @f4 0x140889360  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorRangedGrenade {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*pFunction)();
    }

    F pFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x140889360
template <>
template <>
EquipItemFunc::operator const CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*pFunction)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorRangedGrenade

// @f4 0x1408893d0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextGrenade {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};


typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;
};

bool CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextGrenade(const Expression* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextGrenade

// @f4 0x140889440  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_Actor {
void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* context); // the callback argument

// src: reasoned (a bound callback)
struct Callback
{
    void* CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_Actor();

    void* (*function)(void* argument); // 0x00
    uint8_t context[8];                // 0x08
};

// Calls the callback with the argument its context gives.
void* Callback::CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_Actor()
{
    return function(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(context));
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_Actor

// @f4 0x140889460  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorContextGrenade {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};


typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;
};

bool CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorContextGrenade(const Expression* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorContextGrenade

// @f4 0x1408894d0  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_Actor {
// An object holding a callback pointer first and a sub-object at 0x08.
struct CallbackObject
{
    void (*callback)(void* value);  // 00
    int unk08;                      // 08
    int unk0C;
};

void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* slot);

// Hands the sub-object's value to the object's callback.
void CombatBehaviorFunc1_operator_cast_bool_bool_Actor(CallbackObject* self)
{
    self->callback(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&self->unk08));
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_Actor

// @f4 0x1408894f0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_CombatController {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned int BSTArray_Add_CombatController(Object* apThis, float aP0, unsigned __int64 aP1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm28, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = aP0;
	v1->u8 = aP1;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_CombatController

// @f4 0x140889560  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_NiPointer_NiPoint3 {

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};


template <class A, class B>
struct BSTTuple {
public:
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

private:
    template <class A, class B>
    void ConstructItems(uint32_t index, uint32_t count, A a, B b);

public:
};

typedef BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator> ActorPointArray;

template <class T, class Allocator>
template <class A, class B>
uint32_t BSTArray<T, Allocator>::Add(A aP0, B aP1)  // src: PC_PDB_2019 0x140889560
{
    uint32_t index;
    {
        uint32_t cap = capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        index = AddUninitialized(functor, cap, sizeof(T));
    }
    if (index != 0xFFFFFFFF) {
        ConstructItems<A, B>(index, 1, aP0, aP1);
    }
    return index;
}

template uint32_t ActorPointArray::Add<Actor*, NiPoint3>(Actor*, NiPoint3);
}   // namespace ns_BSTArray_Add_NiPointer_NiPoint3

// @f4 0x1408897d0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGrenade {
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(void* self);
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(void* object);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(void* object);
extern "C" void BGSObjectInstance_ctor_TESForm(void* slot, void* first, void* second);

// The pool descriptor returned by BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade.  src: reasoned name
struct PoolDescriptor
{
    uint8_t* m_pData;       // 0x00
    uint8_t m_auGap08[8];   // 0x08
    uint32_t m_uCount;      // 0x10
    uint32_t m_uPad14;      // 0x14
    uint32_t m_uItemSize;   // 0x18
};

// The bump allocator the object is carved from.  src: reasoned name
struct BumpAllocator
{
    uint8_t* m_pBase;       // 0x00
    uint32_t m_uCapacity;   // 0x08
    uint32_t m_uOffset;     // 0x0c
};

// The handle returned to the caller.  src: reasoned name
struct AllocationHandle
{
    BumpAllocator* m_pAllocator;  // 0x00
    uint32_t m_uOffset;           // 0x08
};

// src: reasoned name — carves a new entry out of the allocator.
AllocationHandle* CombatBehaviorStack_Allocate_CombatBehaviorContextGrenade(BumpAllocator* self, AllocationHandle* result)
{
    PoolDescriptor* pool = (PoolDescriptor*)BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(self);

    uint32_t size = (pool->m_uItemSize + 3) & ~3u;
    size = (size + 0x30) & ~3u;
    size += self->m_uOffset;

    CombatBehaviorStack_CheckBuffer(self, size);

    uint32_t previous = self->m_uOffset;
    self->m_uOffset = size;
    result->m_pAllocator = self;
    result->m_uOffset = previous;

    uint8_t* object = self->m_pBase + previous;
    if (object)
    {
        CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(object);
        CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(object + 1);
        *(void**)(object + 8) = NULL;
        BGSObjectInstance_ctor_TESForm(object + 0x10, NULL, NULL);
        *(uint32_t*)(object + 0x20) = 0xffffffffu;
        *(float*)(object + 0x28) = -FLT_MAX;
    }

    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGrenade

// @f4 0x140889870  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGrenade_CombatInventoryItem {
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

    Ret CombatBehaviorStack_Allocate_CombatBehaviorContextGrenade_NiPointer(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(CombatBehaviorStack* b) throw();
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* b, uint32_t size) throw();
void CombatBehaviorContextGrenade_ctor_CombatInventoryItem(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorContextGrenade_NiPointer(Callback* arData1)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x30) + this->uiSize;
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
        CombatBehaviorContextGrenade_ctor_CombatInventoryItem(ptr, *res);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGrenade_CombatInventoryItem

// @f4 0x140889930  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGrenadeFlushTarget {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorGrenadeFlushTarget(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGrenadeFlushTarget

// @f4 0x140889980  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGrenadeThrow {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorGrenadeThrow(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGrenadeThrow

// @f4 0x1408899d0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGrenadeThrowAtGroup {
// CombatBehaviorStack  // src: PDB 1.10.155
struct CombatBehaviorStack {
    unsigned __int8* pBuffer;    // +0x00
    unsigned int uiBufferSize;   // +0x08
    unsigned int uiSize;         // +0x0C

    // CombatBehaviorStack::ObjectPtr  // src: PDB 1.10.155
    struct ObjectPtr {
        CombatBehaviorStack* pStack;    // +0x00
        unsigned int uiPosition;        // +0x08
    };

    // CombatBehaviorStack::CheckBuffer  // src: PDB 1.10.155
    void CombatBehaviorStack_CheckBuffer(unsigned int uiRequiredSize);

    // CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>  // src: PDB 1.10.155
    ObjectPtr Allocate();
};

// Makes room for one more 4-byte slot on the behavior stack and returns an ObjectPtr
// that pins the stack and remembers the offset the new slot starts at.
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    unsigned int uiNewSize = uiSize + 4;
    CombatBehaviorStack_CheckBuffer(uiNewSize);
    CombatBehaviorStack::ObjectPtr result;
    result.pStack = this;
    result.uiPosition = uiSize;
    uiSize = uiNewSize;
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x140889a20  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_CombatBlackboardMemberBase_CombatBehaviorRangedGrenade: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_CombatBlackboardMemberBase_CombatBehaviorRangedGrenade(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140889a40  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_CombatBlackboardMemberBase_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_CombatBlackboardMemberBase_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_CombatBlackboardMemberBase_BSIntToType

// @f4 0x140889a90  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_NiPointer_Actor {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};


template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer(T* value) : ptr(value) {
        if (value)
            _InterlockedIncrement(&value->refCount);
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
    ~NiPointer() {
        if (ptr) {
            BSHandleRefObject* handle = ptr;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const T& a, const U& b) : first(a), second(b) {}
};


class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1> void ConstructItems(unsigned, unsigned, P0, P1);
};


typedef BSTTuple<NiPointer<Actor>, NiPoint3> ActorPoint;

template<> template<>
// src: PC_PDB_2019 0x140889a90
void BSTArray<ActorPoint, BSScrapArrayAllocator>::ConstructItems<Actor*, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, Actor* aP0, NiPoint3 aP1)
{
    ActorPoint* next = static_cast<ActorPoint*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActorPoint(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_NiPointer_Actor

// @f4 0x140889b70  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGrenade {
// Type from PDB 1.10.155: CombatBehaviorTreeNode, size 0x48
struct CombatBehaviorTreeNode // src: PDB 1.10.155
{
    uint64_t _vftable;      // +0x00
    char pad_0x08[0x20];    // +0x08
    uint64_t field_0x28;    // +0x28
    uint64_t field_0x30;    // +0x30
    uint64_t field_0x38;    // +0x38
    uint8_t field_0x40;     // +0x40 (bool flag)
    char pad_0x41[0x7];     // +0x41
};

struct CombatBehaviorExpression_Base // src: PDB 1.10.155
{
    uint64_t Value[3];
};

// Callee declarations
extern CombatBehaviorTreeNode *CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode *thisPtr);
extern void *MemoryManager_Allocate(void *cbuffer, size_t size, unsigned align, bool zero);
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);

// Globals from DECLS.txt
extern const unsigned char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

CombatBehaviorTreeNode *CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGrenade(CombatBehaviorExpression_Base *arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    CombatBehaviorTreeNode *node = (CombatBehaviorTreeNode *)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->_vftable = (uint64_t)CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade;
        node->field_0x28 = arCondition->Value[0];
        node->field_0x30 = arCondition->Value[1];
        node->field_0x38 = arCondition->Value[2];
        node->field_0x40 = abFail;
        return node;
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGrenade

// @f4 0x140889c10  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1_Actor {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_Actor[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_Actor;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_Actor_CombatBehaviorAttacker(const NodeExpression* arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*arCondition, abFail) : nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1_Actor

// @f4 0x140889cb0  game/ai/combat/CombatBehaviorTree.inl:195
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextGrenade {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGrenade;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorContextGrenade(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGrenade;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextGrenade

// @f4 0x140889d50  game/ai/combat/CombatBehaviorTree.inl:276
namespace ns_CombatBehaviorTree_CreateExpression_bool_Actor {
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression_bool_Actor: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression_bool_Actor(Pair* result, void* aFunc)
{
    Pair local;
    local.first = aFunc;
    *result = local;
    return result;
}
}   // namespace ns_CombatBehaviorTree_CreateExpression_bool_Actor

// @f4 0x140889da0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGrenadeFlushTarget {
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

class CombatBehaviorGrenadeFlushTarget;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGrenadeFlushTarget

// @f4 0x140889e10  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGrenadeThrow {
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

class CombatBehaviorGrenadeThrow;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGrenadeThrow

// @f4 0x140889e80  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGrenadeThrowAtGroup {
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

class CombatBehaviorGrenadeThrowAtGroup;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x140889ef0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextGrenade {
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(void* self);
extern "C" void CombatBehaviorContextGrenade_dtor(void* ptr);


extern "C" void CombatBehaviorStack_Deallocate_CombatBehaviorContextGrenade(CombatBehaviorStack* self)
{
    void* p = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(self);
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    ebx = (ebx + 3) & 0xFFFFFFFCU;
    ebx += 0x30;
    uint32_t ecx = self->uiSize;
    ecx -= ebx;
    CombatBehaviorContextGrenade_dtor(self->pBuffer + ecx);
    self->uiSize -= (ebx + 3) & 0xFFFFFFFCU;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextGrenade

// @f4 0x140889f60  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_08b76d7e {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SimpleValue { uint64_t a; uint64_t b; uint64_t c; };

// the lambda declared in BGSGameScriptObjectBindPolicy.cpp; its operator() is CombatBehaviorRangedGrenade_lambda_08b76d7e_operator_call
struct Functor
{
    BSContainer::ForEachResult CombatBehaviorRangedGrenade_lambda_08b76d7e_operator_call(SimpleValue& value) const;
};

class ScrapHeap;
struct BSScrapArrayAllocator
{
    ScrapHeap* allocator;                 // 0x00
    SimpleValue* data;     // 0x08
    uint32_t capacity;               // 0x10
};

struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    SimpleValue* begin() { return size == 0 ? 0 : data; }
    SimpleValue* end() { return size == 0 ? 0 : data + size; }
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// src: PC_PDB_2019 0x140889f60
BSContainer::ForEachResult Array::ForEach(const Functor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SimpleValue* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor.CombatBehaviorRangedGrenade_lambda_08b76d7e_operator_call(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_08b76d7e

// @f4 0x140889ff0  game/ai/combat/CombatGroup.h:632
namespace ns_CombatGroup_ForEachTargetT_lambda_e926cdb3 {
// A reference-counted object whose second virtual slot runs when the count
// lands on a multiple of 0x400.  Layout: vtable at +0, count at +8.
// src: reasoned from the interlocked decrement and the virtual call
struct NiRefObject {
    virtual void firstSlot() {}
    virtual void onCountReached() {}
    long m_uiRefCount;                 // +8
};

// The object returned by the lookup carries the lock at offset 0x20.
struct FoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject lock;           // +0x20
};

// One 0xd0-byte record in the owner's array.
struct Record {
    uint32_t key;               // +0
    uint32_t unk04;
    uint64_t unk08;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

struct CombatGroup {
    void* unk00;                // +0
    Record* TargetArray_pBuffer;               // +8
    uint32_t TargetArray_iAllocSize;             // +0x10
    uint32_t unk14;             // +0x14
    uint32_t TargetArray_iSize;              // +0x18
    uint32_t ForEachTargetT(void* context, void* skip);
};

// Scratch result of one lookup: the raw out-pointer and the typed object.
struct LookupResult {
    void* ptr;
    FoundObject* found;
};

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* key, void** out);
extern "C" uint32_t CombatBehaviorRangedGrenade_lambda_e926cdb3_operator_call(void* context, FoundObject* found);

uint32_t CombatGroup::ForEachTargetT(void* arFunctor, void* apIgnoreTarget)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < TargetArray_iSize; ++i)
    {
        if (result != 1)
            break;

        uint32_t key = TargetArray_pBuffer[i].key;
        LookupResult sptarget;
        sptarget.ptr = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&key, &sptarget.ptr);
        FoundObject* found = (FoundObject*)sptarget.ptr;
        sptarget.found = found;
        if (found)
        {
            if (found != apIgnoreTarget)
                result = CombatBehaviorRangedGrenade_lambda_e926cdb3_operator_call(arFunctor, found);

            NiRefObject* lock = &found->lock;
            if ((_InterlockedDecrement(&lock->m_uiRefCount) & 0x3ff) == 0)
                lock->onCountReached();
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachTargetT_lambda_e926cdb3

// @f4 0x14088a0d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorRangedGrenade {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_CombatBehaviorRangedGrenade(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorRangedGrenade

// @f4 0x14088a2f0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextGrenade {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();

uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextGrenade()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextGrenade

// @f4 0x14088a310  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextGrenade {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();

uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextGrenade()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextGrenade

// @f4 0x14088a390  game/ai/combat/CombatBlackboard.inl:89
namespace ns_CombatBlackboard_GetValue_AITimeStamp {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}

    float fTimeStamp;           // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x14088a390
template <>
AITimeStamp CombatBlackboard::GetValue<AITimeStamp>(const CombatBlackboardKey<AITimeStamp>& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0;
    char buffer[sizeof(AITimeStamp)];      // cleared storage for the default value
    memset(buffer, 0, sizeof(buffer));
    const AITimeStamp& rvalue = Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000)
                                    ? *(const AITimeStamp*)Stack.GetData(uiOffset)
                                    : *new (buffer) AITimeStamp();
    AITimeStamp value = rvalue;
    lock.Release();
    return value;
}
}   // namespace ns_CombatBlackboard_GetValue_AITimeStamp

// @f4 0x14088a460  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatBlackboardFlag {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_CombatBlackboardFlag(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatBlackboardFlag

// @f4 0x14088a520  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_CombatBlackboardMemberBase {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_CombatBlackboardMemberBase(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_CombatBlackboardMemberBase

// @f4 0x14088a5e0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatProjectileAimController_NiPointer {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatProjectileAimController_NiPointer(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatProjectileAimController_NiPointer

// @f4 0x14088a670  game/ai/combat/CombatBlackboard.inl:38
namespace ns_CombatBlackboard_Set_AITimeStamp {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};


typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x14088a670
template <>
void CombatBlackboard::Set<AITimeStamp>(const CombatBlackboardKey<AITimeStamp>& arKey, const AITimeStamp& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(AITimeStamp*)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace ns_CombatBlackboard_Set_AITimeStamp

// @f4 0x14088a860  game/ai/combat/CombatBlackboard.h:101
namespace ns_CombatBlackboard_Set_AITimeStamp_float {
void CombatBlackboard_Set_AITimeStamp(void* first, void* second, float* value);  // takes the value by address

// src: reasoned name (one instance of a template). Copies the float and passes the copy by address.
void CombatBlackboard_Set_AITimeStamp_float(void* first, void* arKey, const float* value)
{
    float copy = *value;
    CombatBlackboard_Set_AITimeStamp(first, arKey, &copy);
}
}   // namespace ns_CombatBlackboard_Set_AITimeStamp_float

// @f4 0x14088a880  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatBlackboardMemberBase_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatBlackboardMemberBase_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor

// @f4 0x14088a9f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableKernel

// @f4 0x14088aa90  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_NiPointer_Actor_NiPoint3_ctor {
// A BSTArray of 0x18-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray18 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x18-byte items.
ScrapArray18* BSScrapArray_BSTTuple_NiPointer_Actor_NiPoint3_ctor(ScrapArray18* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 0x18);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_NiPointer_Actor_NiPoint3_ctor

// @f4 0x14088ab00  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_ctor {
// A BSTArray of 0x18-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray18 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x18-byte items.
ScrapArray18* BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_ctor(ScrapArray18* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 0x18);
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_ctor

// @f4 0x14088adc0
namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextGrenade_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_ctor

// @f4 0x14088ade0  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};


extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatSuppressiveFireRequest_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(CombatDelegateBase* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextGrenade();
void CombatEventSource_Register(Target* target, int id, CombatDelegateBase* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    CombatDelegateBase delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.pFunction = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextGrenade;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatSuppressiveFireRequest_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade

// @f4 0x14088af30
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextGrenade {
void CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextGrenade(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextGrenade

// @f4 0x14088af50  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGrenade {
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 3 words copied into the object.
struct CopiedWords3 {
    void* words[3];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    bool flag;  // 40
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 3 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGrenade(CombatBehaviorTreeConditionalNodeView* object, const CopiedWords3* arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade;
    object->copied0 = arCondition->words[0];
    object->copied1 = arCondition->words[1];
    object->copied2 = arCondition->words[2];
    object->flag = abFail;
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGrenade

// @f4 0x14088afb0  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_Actor {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    char pad08[0x28 - 0x8];
};

class Actor;

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        void* value;
    };
}

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> >
    AttackerExpression;

template <>
CombatBehaviorTreeConditionalNode<AttackerExpression>::CombatBehaviorTreeConditionalNode(const AttackerExpression& expression, bool negate)
    : expression(expression), negate(negate)
{
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_Actor

// @f4 0x14088b000  game/ai/combat/CombatBehaviorTreeNode.h:351
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextGrenade {
extern void* CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGrenade[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextGrenade(void** apThis, void* const* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGrenade;
	apThis[5] = *arData1;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextGrenade

// @f4 0x14088b040
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_ctor {
extern char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_ctor

// @f4 0x14088b070
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_ctor

// @f4 0x14088b0a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_ctor

// @f4 0x14088b0d0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_ctor

// @f4 0x14088b100
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_ctor {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGrenadeFlushTarget;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGrenadeFlushTarget;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_ctor

// @f4 0x14088b130
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_ctor

// @f4 0x14088b160
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_ctor {
// Behavior tree node wrapping the grenade-throw-at-group behavior.  src: RTTI
struct CombatGrenadeThrowAtGroupNode {
    const void* const* vtable;
};

// Vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>.
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGrenadeThrowAtGroup[];

void CombatBehaviorTreeNode_ctor(CombatGrenadeThrowAtGroupNode* node);

// Constructs the grenade-throw-at-group behavior node on top of its base.  src: RTTI
CombatGrenadeThrowAtGroupNode* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_ctor(CombatGrenadeThrowAtGroupNode* node)
{
    CombatBehaviorTreeNode_ctor(node);
    node->vtable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGrenadeThrowAtGroup;
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_ctor

// @f4 0x14088b190  game/ai/combat/CombatBlackboard.inl:513
namespace ns_CombatBlackboardKey_AITimeStamp_ctor {
extern void* CombatBlackboardKey_AITimeStamp_vftable[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* CombatBlackboardKey_AITimeStamp_ctor(CombatBlackboardKeyView_AITimeStamp* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = CombatBlackboardKey_AITimeStamp_vftable;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace ns_CombatBlackboardKey_AITimeStamp_ctor

// @f4 0x14088b200  game/ai/combat/CombatBlackboard.h:54
namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_ctor {
extern char CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_vftable;

void CombatBlackboardMemberBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_ctor(VtableObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_vftable;
    return object;
}
}   // namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_ctor

// @f4 0x14088b230  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatSuppressiveFireRequest_ctor_CombatBehaviorThread {

struct RangeView
{
    CombatPtr range;
    const void* owner;
};

CombatPtr* CombatPtr_ctor_CombatBehaviorThread(CombatPtr* range, const int32_t* firstIndex, int32_t endIndex);

RangeView* CombatDelegate_void_cdecl_CombatSuppressiveFireRequest_ctor_CombatBehaviorThread(RangeView* view, const int32_t* apThread, int32_t apObject,
                         const void* apFunction)
{
    CombatPtr_ctor_CombatBehaviorThread(&view->range, apThread, apObject);
    view->owner = apFunction;
    return view;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatSuppressiveFireRequest_ctor_CombatBehaviorThread

// @f4 0x14088b260  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void GetObjectSize();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x30 is described by a layout.
struct LayoutData30 {
    char unk00[0x30];
    char block[1];  // 30
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData30* CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(LayoutData30* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade

// @f4 0x14088b2e0
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextGrenade {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextGrenade(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextGrenade

// @f4 0x14088b310  game/ai/combat/CombatBehaviorRangedGrenade.cpp:70
namespace ns_CombatBehaviorTreeGrenade_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGrenade {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeGrenade (src: RTTI)
extern const void* const CombatBehaviorTreeGrenade_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Grenade": constructor of CombatBehaviorTreeGrenade
CombatBehaviorTreeGrenade* ConstructCombatBehaviorTreeGrenade(CombatBehaviorTreeGrenade* tree)
{
    CombatBehaviorTree_ctor(tree, "Grenade");
    tree->vtable = CombatBehaviorTreeGrenade_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeGrenade_ctor

// @f4 0x14088b390  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_dtor {


// A two-member value type, as the array stores it.
// src: PC_PDB_2019 0x14088b390
template <class First, class Second>
struct BSTTuple
{
    First first;    // 00
    Second second;  // sizeof(First)
};


// The base's out-of-line destructor (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* apArray);

// The engine's dynamic array.
// src: PC_PDB_2019 0x14088b390 (Game/AI/Combat/CombatBehaviorRangedGrenade.cpp)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(Allocator::data);
        if (pItems) {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].first.~NiPointer<Actor>();
            }
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_dtor

// @f4 0x14088b4b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatBlackboardFlag {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CombatBlackboardFlag(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CombatBlackboardFlag(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CombatBlackboardFlag(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatBlackboardFlag

// @f4 0x14088b570  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_CombatBlackboardMemberBase {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_CombatBlackboardMemberBase(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_CombatBlackboardMemberBase

// @f4 0x14088b700
namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(void* object);

void CombatBehaviorContext_CombatBehaviorContextGrenade_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_dtor

// @f4 0x14088b760  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorContextGrenade {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorContextGrenade(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatSuppressiveFireRequest_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorContextGrenade

// @f4 0x14088b7c0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextGrenade {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextGrenade(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextGrenade

// @f4 0x14088b8e0  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextGrenade {
struct FieldDescriptor;
struct FieldDispatch
{
    void* metadataMethods[4];
    void (*visit)(FieldDescriptor* descriptor, void* field);
};

struct FieldDescriptor
{
    FieldDispatch* dispatch;
    const char* name;
    uint32_t offset;
};

struct FieldArray
{
    FieldDescriptor** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct FieldOwner
{
    void CombatStaticBlackboard_dtor_CombatBehaviorContextGrenade();
};

FieldArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(FieldOwner* owner);

void FieldOwner::CombatStaticBlackboard_dtor_CombatBehaviorContextGrenade()
{
    FieldArray* fields = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(this);
    if (fields->count)
    {
        for (uint32_t index = 0; index < fields->count; ++index)
        {
            FieldDescriptor* descriptor = fields->entries[index];
            descriptor->dispatch->visit(descriptor, this + descriptor->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextGrenade

// @f4 0x14088b940
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextGrenade {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextGrenade(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextGrenade

// @f4 0x14088b9a0
namespace ns_CombatBehaviorContextGrenade_dtor {
extern unsigned CombatEventT_CombatSuppressiveFireRequest_uiEventID;

struct CombatBehaviorThread;
struct CombatController;

struct CombatProjectileAimController
{
    virtual void unk00();
    virtual void DeleteThis() = 0;
    long m_uiRefCount; // +8  // src: PDB 1.10.155
};

struct TBO_InstanceData
{
    virtual void Release(int flags) = 0;
    long uiRefCount; // +8  // src: PDB 1.10.155
};


struct CombatBehaviorThread
{
    char pad[0x158];
    CombatController* pController; // +0x158  // src: PDB 1.10.155
};

struct CombatController
{
    char pad[0x68];
    void* pCombatController; // +0x68  // src: PDB 1.10.155
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

CombatPtr* CombatPtr_ctor_CombatBehaviorThread(CombatPtr* out, CombatBehaviorThread* thread, void* context);
void CombatEventSource_Unregister(void* controller, unsigned int eventId, const CombatPtr* combatPtr);

struct CombatBlackboardMember
{
    virtual void unk0();
    virtual void GetObjectSize();
    virtual void unk2();
    virtual void unk3();
    virtual void apply(void* target) = 0;
    unsigned long long pad; // +8
    unsigned int field10; // +0x10
};

struct SingletonArray
{
    CombatBlackboardMember** pBuffer; // +0
    char pad[8];
    int iSize; // +0x10
};

SingletonArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade(); // src: PC_PDB_2019 0x14088b9a0
private:
    char gap0; // +0  // src: PDB 1.10.155
    char pad1[7];
    CombatProjectileAimController* spAimController; // +8  // src: PDB 1.10.155
    struct WeaponInstance
    {
        void* pObject;
        TBO_InstanceData* spInstanceData; // +8
    };
    WeaponInstance Weapon; // +0x10  // src: PDB 1.10.155
};

CombatBehaviorContextGrenade::~CombatBehaviorContextGrenade()
{
    TBO_InstanceData* instanceData = Weapon.spInstanceData;
    if (instanceData != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&instanceData->uiRefCount);
        if (newRefCount == 0)
            instanceData->Release(1);
    }

    CombatProjectileAimController* aimController = spAimController;
    if (aimController != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&aimController->m_uiRefCount);
        if (newRefCount == 0)
            aimController->DeleteThis();
    }

    uintptr_t contextAddress = reinterpret_cast<uintptr_t>(this) + 1;
    unsigned int zero = 0;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorContextGrenade* context;
    if (contextAddress != 0)
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(contextAddress - 1);
    else
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(zero);

    void* combatController = thread->pController->pCombatController;
    CombatPtr combatPtr;
    CombatPtr* result = CombatPtr_ctor_CombatBehaviorThread(&combatPtr, thread, context);
    CombatEventSource_Unregister(combatController, CombatEventT_CombatSuppressiveFireRequest_uiEventID, result);

    SingletonArray* array = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();
    bool hasMembers = array->iSize != 0;
    if (hasMembers)
    {
        for (unsigned int memberIndex = 0; memberIndex < (unsigned int)array->iSize; ++memberIndex)
        {
            CombatBlackboardMember* member = array->pBuffer[memberIndex];
            char* target = &this->gap0 + member->field10;
            member->apply(target);
        }
    }
}
}   // namespace ns_CombatBehaviorContextGrenade_dtor

// @f4 0x14088ba90
namespace ns_CombatBlackboardManager_dtor {
// src: reasoned name. The part at +0x38, handled first.
class Part38 {
public:
    void BSTScatterTableBase_dtor_CombatBlackboardFlag();
};

// src: reasoned name. The part at +8, handled second.
class Part08 {
public:
    void BSTScatterTableBase_dtor_BSFixedString_CombatBlackboardMemberBase();
};

// src: reasoned name. An object with two embedded parts.
class CombatBlackboardManager {
public:
    void CombatBlackboardManager_dtor();

    void* unk00;    // 00
    Part08 second;  // 08
    char unk09[0x38 - 9];
    Part38 first;  // 38
};

// Handles the part at +0x38, then the part at +8.
void CombatBlackboardManager::CombatBlackboardManager_dtor()
{
    first.BSTScatterTableBase_dtor_CombatBlackboardFlag();
    second.BSTScatterTableBase_dtor_BSFixedString_CombatBlackboardMemberBase();
}
}   // namespace ns_CombatBlackboardManager_dtor

// @f4 0x14088bab0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatProjectileAimController_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatProjectileAimController_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatProjectileAimController_operator_assign

// @f4 0x14088bbd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatBlackboardFlag {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatBlackboardFlag(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatBlackboardFlag

// @f4 0x14088bc20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_CombatBlackboardMemberBase {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_CombatBlackboardMemberBase(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_CombatBlackboardMemberBase

// @f4 0x14088bc80
namespace ns_BSTTuple_NiPointer_Actor_NiPoint3_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct Actor {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    Actor* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* BSTTuple_NiPointer_Actor_NiPoint3_scalar_deleting_dtor(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    Actor* obj = self->ptr;
    if (obj != nullptr) {
        Actor* base = reinterpret_cast<Actor*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTTuple_NiPointer_Actor_NiPoint3_scalar_deleting_dtor

// @f4 0x14088bd00
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextGrenade {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextGrenade(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextGrenade

// @f4 0x14088bd60
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_Actor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_Actor

// @f4 0x14088bdc0
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextGrenade {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextGrenade(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextGrenade

// @f4 0x14088be20
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextGrenade {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextGrenade(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextGrenade

// @f4 0x14088be80
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGrenadeFlushTarget {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGrenadeFlushTarget(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGrenadeFlushTarget

// @f4 0x14088bee0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGrenadeThrow(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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

// @f4 0x14088bf40
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGrenadeThrowAtGroup {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGrenadeThrowAtGroup(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x14088bfa0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeFlushTarget {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeFlushTarget(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeFlushTarget

// @f4 0x14088c000
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeThrow {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeThrow(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeThrow

// @f4 0x14088c060
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeThrowAtGroup {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeThrowAtGroup(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x14088c0c0
namespace ns_CombatBlackboardKey_AITimeStamp_scalar_deleting_dtor {
struct MemoryManager;
class CombatBlackboardMemberBase;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBlackboardMemberBase_dtor(CombatBlackboardMemberBase* member);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatBlackboardMemberBase* CombatBlackboardKey_AITimeStamp_scalar_deleting_dtor(CombatBlackboardMemberBase* member, uint32_t flags)
{
    CombatBlackboardMemberBase_dtor(member);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, member, false);
    }
    return member;
}
}   // namespace ns_CombatBlackboardKey_AITimeStamp_scalar_deleting_dtor

// @f4 0x14088c120
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatBlackboardMemberBase_AITimeStamp {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardMember_scalar_deleting_dtor_AITimeStamp(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatBlackboardMemberBase_AITimeStamp

// @f4 0x14088c180
namespace ns_CombatBehaviorContextGrenade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextGrenade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextGrenade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextGrenade_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextGrenade_scalar_deleting_dtor

// @f4 0x14088c1e0  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_Abort {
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

    void CombatBehaviorContext_CombatBehaviorContextGrenade_Abort();
    void CombatBehaviorContext_CombatBehaviorContextGrenade_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_CombatBehaviorContextGrenade_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_CombatBehaviorContextGrenade_Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_Abort

// @f4 0x14088c250  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Abort {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorContext_CombatBehaviorContextGrenade_Abort(unsigned __int64, CombatBehaviorThread*);
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Abort(int, CombatBehaviorThread* apThread) { CombatBehaviorContext_CombatBehaviorContextGrenade_Abort(apThread->uiStackPosition + apThread->Stack_pBuffer, apThread); }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Abort

// @f4 0x14088c260  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Abort

// @f4 0x14088c290  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Abort

// @f4 0x14088c2c0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_Abort

// @f4 0x14088c2f0  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatProjectileAimController_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatProjectileAimController_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatProjectileAimController_Acquire

// @f4 0x14088c300  game/ai/combat/CombatTacticalUtilities.h:89
namespace ns_CombatSuppressiveFireRequest_AddSuppressor {
// Reasoned: updates only for a positive time step.
struct CombatSuppressiveFireRequest
{
    void BSTArray_Add_CombatController(float step);
    void CombatSuppressiveFireRequest_AddSuppressor(float step);
};

void CombatSuppressiveFireRequest::CombatSuppressiveFireRequest_AddSuppressor(float afScore)
{
    if (afScore > 0.0f)
        BSTArray_Add_CombatController(afScore);
}
}   // namespace ns_CombatSuppressiveFireRequest_AddSuppressor

// @f4 0x14088c310  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatController {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CombatController(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatController

// @f4 0x14088c350  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Actor_NiPoint3 {
// A BSTArray of 0x18-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray18 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_Actor_NiPoint3(ScrapArray18* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x18);
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_NiPoint3

// @f4 0x14088c390  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBlackboardMemberBase_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatBlackboardMemberBase_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBlackboardMemberBase_BSTScatterTableDefaultKVStorage

// @f4 0x14088c460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_Clear {


// A two-member value type, as the array stores it.
// src: RTTI
template <class First, class Second>
struct BSTTuple
{
    First first;    // 00
    Second second;  // sizeof(First)
};


// The engine's dynamic array.  src: RTTI
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// Releases every element; a free request returns the block to the scrap heap.
// src: PC_PDB_2019 0x14088c460 (Game/AI/Combat/CombatBehaviorRangedGrenade.cpp)
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* pItems = static_cast<T*>(Allocator::data);
    if (pItems) {
        const uint32_t uiCount = size;
        for (uint32_t i = 0; i < uiCount; ++i) {
            pItems[i].first.~NiPointer<Actor>();
        }
        if (abFreeMemory) {
            Allocator::Deallocate();
        }
        size = 0;
    }
}

template class BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_Clear

// @f4 0x14088c510  game/ai/combat/CombatBlackboard.h:58
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// 32-bit value into the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_AITimeStamp_CombatBehaviorRangedGrenade(void* owner, uint32_t* slot, const uint32_t* value)
{
    new (slot) uint32_t(*value);
}

// @f4 0x14088c520  game/ai/combat/CombatBlackboard.h:57
namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_AITimeStamp_CombatBehaviorRangedGrenade_2 {
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Puts -FLT_MAX
// in the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_AITimeStamp_CombatBehaviorRangedGrenade_2(void* owner, float* apObject)
{
    new (apObject) float(-FLT_MAX);
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_AITimeStamp_CombatBehaviorRangedGrenade_2

// @f4 0x14088c530  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatBlackboardFlag {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatBlackboardFlag(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatBlackboardFlag

// @f4 0x14088c570  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatBlackboardMemberBase_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatBlackboardMemberBase_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatBlackboardMemberBase_uint

// @f4 0x14088c5b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_CombatBlackboardMemberBase {
struct MemoryManager;
struct EntryAllocator;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_CombatBlackboardMemberBase(EntryAllocator*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_CombatBlackboardMemberBase

// @f4 0x14088c600  game/ai/combat/CombatBlackboard.h:59
namespace ns_CombatBlackboardMember_DestroyObject_CombatBlackboardMemberBase_AITimeStamp {
// Does nothing (an empty override or callback).
void CombatBlackboardMember_DestroyObject_CombatBlackboardMemberBase_AITimeStamp()
{
}
}   // namespace ns_CombatBlackboardMember_DestroyObject_CombatBlackboardMemberBase_AITimeStamp

// @f4 0x14088c610  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_CombatBlackboardFlag {
void BSTScatterTableKernel_DestructEntry_CombatBlackboardFlag(void* apEntry)
{
    *(void**)((char*)apEntry + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatBlackboardFlag

// @f4 0x14088c620  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_CombatBlackboardMemberBase {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_CombatBlackboardMemberBase();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_CombatBlackboardMemberBase()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatBlackboardMemberBase

// @f4 0x14088c630  bscore/BSTArray.inl:1452
class HandleReference
{
public:
    virtual ~HandleReference();
    virtual void DeleteThis() throw();

    long references;
};

struct FormHeader
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct WorldReference
{
    FormHeader form;
    HandleReference handle;
};

struct ReferenceEntry
{
    WorldReference* reference;

    ~ReferenceEntry() throw()
    {
        WorldReference* object = reference;
        if (object)
        {
            HandleReference* handle = &object->handle;
            if (!(_InterlockedDecrement(&handle->references) & 0x3ff))
                handle->DeleteThis();
        }
    }

    void* owner;
    uint64_t flags;
};

struct ReferenceArray
{
    void* allocator;
    ReferenceEntry* entries;
};

void BSTArray_DestructItems_Actor_NiPoint3(ReferenceArray* array, uint32_t first, uint32_t count)
{
    ReferenceEntry* entry = array->entries + first;
    if (count != 0)
    {
        size_t remaining = count;
        do
        {
            entry->~ReferenceEntry();
            ++entry;
        } while (--remaining != 0);
    }
}

// @f4 0x14088c6a0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextGrenade {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ObjectPtr
{
    ValueArray* values;
    uint32_t index;
};

struct CombatBehaviorThread
{
    char pad000[0x128];
    ObjectPtr ContextPtr;
    char pad138[0x148 - 0x138];
    int eStatus;
};

// CombatBehaviorThread::Ascend
void CombatBehaviorThread_Ascend(CombatBehaviorThread* apThread);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};


typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        ObjectPtr handle = pThread->ContextPtr;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode
{
    char pad00[0x28];
    Expression expression;
    bool bFailState;
};

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextGrenade(const ConditionalNode* node, CombatBehaviorThread* apThread)
{
    if (node->expression)
    {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eStatus = ::CombatBehaviorThread::FAILED;
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextGrenade

// @f4 0x14088c740  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_Actor {
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);
extern "C" void CombatBehaviorThread_Descend_uint(void* self, int value);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls {
    uint8_t unk00[0x28];
    bool (__fastcall* fn28)(void*);
    uint8_t unk30[0x08];
    uint8_t unk38;
};


extern "C" void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_Actor(Cls* self, CombatBehaviorThread* apThread)
{
    void* p = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(reinterpret_cast<uint8_t*>(self) + 0x30);
    if (self->fn28(p)) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (self->unk38 != 0) {
        apThread->eStatus = CombatBehaviorThread::FAILED;
    }
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_Actor

// @f4 0x14088c7a0  game/ai/combat/CombatBehaviorTreeNode.inl:379
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextGrenade {
class CombatInventoryItem;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;


template <class T, class Func>
class CombatBehaviorMemberFunc;

template <class Func>
class CombatBehaviorExpression {
public:
    uint64_t func;
};

class CombatBehaviorStack {
public:
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    ObjectPtr Allocate(const void* expr);

    template <class T>
    void Push(const T& value);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

template <class T>
inline void CombatBehaviorStack::Push(const T& value) {
    uint32_t newSize = size + sizeof(T);
    CombatBehaviorStack_CheckBuffer(newSize);
    char* dest = data + size;
    size = newSize;
    *reinterpret_cast<T*>(dest) = value;
}

struct CombatBehaviorNodeFrame {
    CombatBehaviorTreeNode* node;
    uint32_t stackOffset;
};

class CombatBehaviorThread {
public:
    void CombatBehaviorThread_Descend_uint(uint32_t childIndex);

    CombatBehaviorStack stack;
    uint32_t frameCapacity;
    uint32_t unk14;
    CombatBehaviorNodeFrame inlineFrames[16];
    BSTArrayBase frameCount;
    uint32_t unk11C;
    uint32_t stackFrameOffset;
    uint32_t unk124;
    CombatBehaviorStack::ObjectPtr currentContext;
    CombatBehaviorTreeNode* currentNode;
    CombatBehaviorTreeNode* previousNode;
    uint32_t mode;
    uint32_t status;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void* GetName();
    virtual void Enter(CombatBehaviorThread* thread);

    uint64_t name;
    CombatBehaviorTreeNode* parent;
    CombatBehaviorTreeNode** children;
    uint32_t childCount;
    uint32_t unk24;
};


template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase {
};

template <class Context, class Expr>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeCreateContextNode<Context> {
public:
    virtual void Enter(CombatBehaviorThread* thread);

    Expr expr;
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<
    CombatBehaviorEquipContext,
    const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> >
    GrenadeItemExpr;

// Allocates the grenade context on the thread's stack, pushes the previous context, and descends into child 0.
// src: RTTI (CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, ...>, vtable slot 2)
template <>
void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, GrenadeItemExpr>::Enter(
    CombatBehaviorThread* apThread) {
    apThread->stack.Allocate(&expr);
    apThread->stack.Push(apThread->currentContext);

    CombatBehaviorStack::ObjectPtr pcontextPtr;
    pcontextPtr.stack = &apThread->stack;
    pcontextPtr.offset = apThread->frameCount.size - 1;
    apThread->currentContext = pcontextPtr;

    if (apThread->mode != 1) {
        apThread->CombatBehaviorThread_Descend_uint(0);
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextGrenade

// @f4 0x14088c830  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Enter {
struct SourceInfo
{
    uint8_t unk00[0x18];
    uint32_t size;
};

struct Item
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[6];
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11[0xf];
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

struct Pair
{
    uint64_t first;
    uint64_t second;
};

struct __declspec(align(16)) IndexSlot
{
    uint64_t padding;
    uint64_t value;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x108];
    uint32_t StackFrameArray_iSize;
    uint8_t unk11c[0xc];
    uint64_t ContextPtr_pThread;
    uint64_t field130;
    uint8_t unk138[0x10];
    uint32_t eStatus;
};

extern "C" {
SourceInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(const void* source);
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* context, uint32_t size);
void CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(Item* item);
void CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(uint8_t* data);
void BGSObjectInstance_ctor_TESForm(void* data, int first, int second);
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* context, int mode);
}

void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Enter(const void* source, CombatBehaviorThread* apThread)
{
    SourceInfo* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(source);
    uint32_t aligned = (info->size + 3) & ~3u;
    uint32_t padded = (aligned + 0x30) & ~3u;
    uint32_t newOffset = padded + apThread->Stack_uiSize;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newOffset;
    Item* item = reinterpret_cast<Item*>(apThread->Stack_pBuffer + oldOffset);
    if (item != 0)
    {
        CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(item);
        CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(&item->unk01);
        item->unk08 = 0;
        BGSObjectInstance_ctor_TESForm(&item->unk10, 0, 0);
        item->unk20 = 0xffffffffu;
        item->unk28 = 0xff7fffffu;
    }
    uint32_t newOffset2 = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset2);
    uint32_t oldOffset2 = (&apThread->Stack_uiSize)[0];
    apThread->Stack_uiSize = newOffset2;
    Pair* dest = reinterpret_cast<Pair*>(apThread->Stack_pBuffer + oldOffset2);
    dest->first = apThread->ContextPtr_pThread;
    dest->second = apThread->field130;
    IndexSlot slot;
    *reinterpret_cast<uint32_t*>(&slot.value) = apThread->StackFrameArray_iSize - 1;
    (&apThread->ContextPtr_pThread)[0] = reinterpret_cast<uint64_t>(apThread);
    apThread->field130 = slot.value;
    if (apThread->eStatus != ::CombatBehaviorThread::FAILED)
        CombatBehaviorThread_Descend_uint(apThread, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Enter

// @f4 0x14088c910  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
class CombatBehaviorGrenadeFlushTarget {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeFlushTarget::Enter  // src: modding community (Buffout 4 PDB)
    void Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorGrenadeFlushTarget::Context>();
    apThread->GetObject<CombatBehaviorGrenadeFlushTarget>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeFlushTarget_Enter

// @f4 0x14088c950  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
class CombatBehaviorGrenadeThrow {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeThrow::Enter  // src: modding community (Buffout 4 PDB)
    void Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorGrenadeThrow::Context>();
    apThread->GetObject<CombatBehaviorGrenadeThrow>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrow_Enter

// @f4 0x14088c990  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_Enter {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;        // 00
    uint32_t Stack_uiBufferSize;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);   // makes room for the new size
void CombatBehaviorGrenadeThrowAtGroup_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorGrenadeThrowAtGroup_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_Enter(void* owner, CombatBehaviorThread* apThread)
{
    uint32_t size = apThread->size + 4;
    CombatBehaviorStack_CheckBuffer(apThread, size);
    apThread->size = size;
    CombatBehaviorGrenadeThrowAtGroup_Enter(apThread->Stack_pBuffer + apThread->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGrenadeThrowAtGroup_Enter

// @f4 0x14088c9d0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextGrenade {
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
class CombatBehaviorTreeNode;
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

// The context CombatBehaviorContextGrenade behaviors run in.  src: RTTI
class CombatBehaviorContextGrenade {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextGrenade* context = apContextPtr.Get<CombatBehaviorContextGrenade>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextGrenade

// @f4 0x14088ca50  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextGrenade {
struct SerializedBuffer;
struct LoadParameters;

struct CombatPtr
{
    SerializedBuffer* pPointer;
    uint32_t uiOffset;

    void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextGrenade(LoadParameters* parameters);
};


void AutoSetCurrentCombatBehaviorThread_ctor(AutoSetCurrentCombatBehaviorThread* context, SerializedBuffer* buffer);
void AutoSetCurrentCombatBehaviorThread_dtor(AutoSetCurrentCombatBehaviorThread* context);
ObjectData* CombatPtr_GetObjectA(CombatPtr* reference);
void CombatBehaviorContextGrenade_ProcessEvent(ObjectData* object, LoadParameters* parameters);

void CombatPtr::CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextGrenade(LoadParameters* arEvent)
{
    AutoSetCurrentCombatBehaviorThread context;
    AutoSetCurrentCombatBehaviorThread_ctor(&context, pPointer);
    CombatBehaviorContextGrenade_ProcessEvent(CombatPtr_GetObjectA(this), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&context);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextGrenade

// @f4 0x14088cab0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Exit {
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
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
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x30;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};


template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14088cab0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextGrenade>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGrenade_Exit

// @f4 0x14088cb30  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Exit {
class CombatBehaviorGrenadeFlushTarget;
class CombatInventoryItem;
extern void CombatProjectileAimController_StopFiring(CombatInventoryItem*);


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

class CombatBehaviorGrenadeFlushTarget {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cb30
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Exit(CombatBehaviorThread* apThread) const {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.pThread;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.uiStackIndex].stackOffset);
    if (context->item)
        CombatProjectileAimController_StopFiring(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeFlushTarget);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Exit

// @f4 0x14088cba0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Exit {
class CombatBehaviorGrenadeThrow;
class CombatInventoryItem;
extern void CombatProjectileAimController_StopFiring(CombatInventoryItem*);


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

class CombatBehaviorGrenadeThrow {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cba0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Exit(CombatBehaviorThread* apThread) const {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.pThread;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.uiStackIndex].stackOffset);
    if (context->item)
        CombatProjectileAimController_StopFiring(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeThrow);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Exit

// @f4 0x14088cc10  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_Exit {
class CombatBehaviorGrenadeThrowAtGroup;
class CombatInventoryItem;
extern void CombatProjectileAimController_StopFiring(CombatInventoryItem*);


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

class CombatBehaviorGrenadeThrowAtGroup {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cc10
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Exit(CombatBehaviorThread* apThread) const {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.pThread;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.uiStackIndex].stackOffset);
    if (context->item)
        CombatProjectileAimController_StopFiring(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeThrowAtGroup);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrowAtGroup_Exit

// @f4 0x14088cc80  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_Fail {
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

void CombatBehaviorContext_CombatBehaviorContextGrenade_Fail(void* address)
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
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_Fail

// @f4 0x14088ccf0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextGrenade {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextGrenade(EntryArray* array, void* arName)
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
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextGrenade

// @f4 0x14088cd80  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorRangedGrenade_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_CombatBehaviorRangedGrenade_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_CombatBehaviorRangedGrenade_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorRangedGrenade_2

// @f4 0x14088cde0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatBlackboardMemberBase_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64V32 {
    uint64_t key;            // 00
    uint32_t value;          // 08
    uint32_t pad0C;          // 0C
    ScatterEntryU64V32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and four-byte values).
struct ScatterTableU64V32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64V32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64V32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl_CombatBlackboardMemberBase_uint(ScatterTableU64V32* table, const uint64_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    ScatterEntryU64V32* found = 0;
    if (table->entries) {
        ScatterEntryU64V32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatBlackboardMemberBase_uint

// @f4 0x14088cef0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextGrenade {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGrenade;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextGrenade()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGrenade & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGrenade = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGrenade | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextGrenade

// @f4 0x14088cf50  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_Actor {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_Actor()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_Actor

// @f4 0x14088cfb0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGrenadeFlushTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGrenadeFlushTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGrenadeFlushTarget

// @f4 0x14088d010  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetClassType {
struct FixedString;
extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrow;
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow_address();

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetClassType()
{
    const FixedString* result;
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrow & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrow |= 1;
        FixedString* typeName = &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow;
        BSFixedString_ctor_char(typeName, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow_address);
        result = typeName;
    }
    else
        result = &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow;
    return result;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetClassType

// @f4 0x14088d070  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGrenadeThrowAtGroup {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGrenadeThrowAtGroup()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x14088d1c0  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextGrenade {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextGrenade()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextGrenade

// @f4 0x14088d1e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBlackboardMemberBase_uint {
// BSTScatterTableEntry<CombatBlackboardMemberBase*, uint>: one slot of the hash table.
struct CombatBlackboardMemberBaseUintEntry {
    void* key;
    uint32_t value;
    CombatBlackboardMemberBaseUintEntry* next;
};

// BSTScatterTableKernel for keys CombatBlackboardMemberBase* and values uint: the counts of a hash table.
struct CombatBlackboardMemberBaseUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    CombatBlackboardMemberBaseUintEntry* GetNewEntry(CombatBlackboardMemberBaseUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
CombatBlackboardMemberBaseUintEntry* CombatBlackboardMemberBaseUintEntryKernel::GetNewEntry(CombatBlackboardMemberBaseUintEntry* apTable)
{
    CombatBlackboardMemberBaseUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBlackboardMemberBase_uint

// @f4 0x14088d240  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_GetObjectExtraSize {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_CombatBehaviorContextGrenade_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_GetObjectExtraSize

// @f4 0x14088d260  game/ai/combat/CombatBlackboard.h:56
namespace ns_CombatBlackboardMember_GetObjectSize_CombatBlackboardMemberBase_AITimeStamp {
// src: reasoned — constant 4
int CombatBlackboardMember_GetObjectSize_CombatBlackboardMemberBase_AITimeStamp()
{
    return 4;
}
}   // namespace ns_CombatBlackboardMember_GetObjectSize_CombatBlackboardMemberBase_AITimeStamp

// @f4 0x14088d270  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextGrenade {

extern BSFixedString CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade;
extern uint32_t CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGrenade; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade();

BSFixedString* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextGrenade()
{
    if (!(CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGrenade & 1))
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGrenade |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade);
    }
    return &CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextGrenade

// @f4 0x14088d2d0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_Actor {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_Actor()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_Actor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_Actor

// @f4 0x14088d330  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGrenadeFlushTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGrenadeFlushTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeFlushTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGrenadeFlushTarget

// @f4 0x14088d390  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrow;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrow & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrow = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrow | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetType

// @f4 0x14088d3f0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGrenadeThrowAtGroup {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGrenadeThrowAtGroup()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGrenadeThrowAtGroup | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x14088d450  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_CombatBlackboardMemberBase_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_CombatBlackboardMemberBase_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_CombatBlackboardMemberBase_Hash

// @f4 0x14088d4c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_Actor_NiPoint3 {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_Actor_NiPoint3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_Actor_NiPoint3(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_InitialReserve_Actor_NiPoint3

// @f4 0x14088d520  game/ai/ActorState.h:123
namespace ns_ActorState_IsInCover {
    struct ActorState { unsigned char unknown[12]; unsigned flags;
    bool IsInCover() const;
};

bool ActorState::IsInCover() const
{
    unsigned char kind = (flags >> 11) & 7;
    return kind - 2u <= 3u;
}
}   // namespace ns_ActorState_IsInCover

// @f4 0x14088d560  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextGrenade {
// src: PC_PDB_2019 0x14088d560

class CombatBehaviorThread;

// The per-type static blackboard storage: a BSTArray of member descriptions
// (count at 0x10) and the byte size of one context's per-instance data (0x18).
struct SingletonArray
{
    void*    pData;          // 0x00
    uint32_t uiCapacity;     // 0x08
    uint32_t uiReserved;     // 0x0C
    uint32_t uiMemberCount;  // 0x10
    uint32_t uiUnk14;        // 0x14
    uint32_t uiDataSize;     // 0x18
};

SingletonArray* GetSingletonArray();

// Constructors of the context's parts; the context's own constructor is inline
// in Game/AI/Combat/CombatBehaviorRangedGrenade.cpp and expands to these.
extern "C" void CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(void* apBlackboard);  // CombatStaticBlackboard<...>::CombatStaticBlackboard()
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(void* apSink);        // CombatBehaviorEventSink<...>::CombatBehaviorEventSink()
extern "C" void BGSObjectInstance_ctor_TESForm(void* apInstance, void* apForm, void* apInstanceData);  // BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)

class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    void*    pData;       // 0x00
    uint32_t uiCapacity;  // 0x08
    uint32_t uiPosition;  // 0x0C
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;          // 0x000
    uint8_t            aucFrames[0x108];// 0x010  StackFrameArray
    uint32_t           uiFrameCount;    // 0x118
    uint8_t            aucUnk11C[0x0C]; // 0x11C
    uint64_t           auiContext[2];   // 0x128  ContextPtr
};


template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    CombatBehaviorStack& rStack = apThread->Stack;

    // One record is the context header plus the static blackboard's per-instance data.
    uint32_t uiSize = (GetSingletonArray()->uiDataSize + 3) & ~3u;
    uiSize = (uiSize + 0x30) & ~3u;

    uint32_t uiNewPosition = uiSize + rStack.uiPosition;
    rStack.CheckBuffer(uiNewPosition);
    uint32_t uiOffset = rStack.uiPosition;
    rStack.uiPosition = uiNewPosition;

    char* pRecord = (char*)rStack.pData + uiOffset;
    if (pRecord)
    {
        // Build the context in place: its blackboard, the suppressive-fire sink,
        // the combat object slot, the instance, the source form and the timestamp.
        CombatStaticBlackboard_ctor_CombatBehaviorContextGrenade(pRecord);
        CombatBehaviorEventSink_ctor_CombatBehaviorContextGrenade(pRecord + 1);
        *(uint64_t*)(pRecord + 8) = 0;
        BGSObjectInstance_ctor_TESForm(pRecord + 0x10, 0, 0);
        *(uint32_t*)(pRecord + 0x20) = 0xFFFFFFFF;
        *(float*)(pRecord + 0x28) = -3.402823466e+38F;
    }
    ((CombatBehaviorContextGrenade*)((char*)rStack.pData + uiOffset))->LoadGame(apLoadGameBuffer);

    // Save the thread's current context in the stack, then make this context current.
    uint32_t uiNewPosition2 = rStack.uiPosition + 0x10;
    rStack.CheckBuffer(uiNewPosition2);
    uint32_t* pStackPosition = &rStack.uiPosition;
    uint32_t uiSavedOffset = *pStackPosition;
    *pStackPosition = uiNewPosition2;
    uint64_t* pSavedContext = (uint64_t*)((char*)rStack.pData + uiSavedOffset);
    pSavedContext[0] = apThread->auiContext[0];
    pSavedContext[1] = apThread->auiContext[1];

    // The new context slot records the owning thread and the frame being loaded.
    uint64_t auiContextValue[2];
    auiContextValue[0] = (uint64_t)apThread;
    *(uint32_t*)&auiContextValue[1] = apThread->uiFrameCount - 1;
    apThread->auiContext[0] = auiContextValue[0];
    apThread->auiContext[1] = auiContextValue[1];
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextGrenade

// @f4 0x14088d650  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGrenadeFlushTarget {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGrenadeFlushTarget(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGrenadeFlushTarget

// @f4 0x14088d680  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_LoadGame

// @f4 0x14088d6b0  game/ai/combat/CombatBehaviorTreeNode.inl:70
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGrenadeThrowAtGroup(void* apArg1, void* apArg2)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apArg2)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int *)&((fields::CombatBehaviorThread *)apArg2)->Stack_uiSize = offset;
}

// @f4 0x14088d6e0  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextGrenade {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(void*);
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
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextGrenade(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextGrenade(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(arg1);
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
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextGrenade

// @f4 0x14088d7f0  game/ai/combat/CombatBlackboard.inl:488
void AITimeStamp_LoadGame(void*, void*, void*);

void CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_LoadObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimeStamp_LoadGame(apArg3, apArg2, apArg3);
}

// @f4 0x14088d820  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBlackboardFlag {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatBlackboardFlag()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBlackboardFlag

// @f4 0x14088d830  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase

// @f4 0x14088d840  game/ai/combat/CombatBehaviorRangedGrenade.h:58
namespace ns_CombatBehaviorContextGrenade_QAimController {
// src: reasoned name. An owner with an embedded member at +0x8.
struct CombatBehaviorContextGrenade {
    char unk00[0x8];
    char member[1];  // 8
    void* QAimController();
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatBehaviorContextGrenade::QAimController()
{
    return member;
}
}   // namespace ns_CombatBehaviorContextGrenade_QAimController

// @f4 0x14088d850  game/ai/combat/CombatGroup.h:338
// src: reasoned name. An object with a void* field at +0x78.
struct CombatGroup {
    char unk00[0x78];
    CombatBlackboard* pCombatBlackboard;  // 78
    CombatBlackboard* QCombatBlackboard() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
CombatBlackboard* CombatGroup::QCombatBlackboard() const
{
    return pCombatBlackboard;
}

// @f4 0x14088d860  game/ai/combat/CombatController.h:166
namespace ns_CombatController_QCombatStartTimeStamp {
// CombatController_QCombatStartTimeStamp: returns the 32-bit handle at +0x88 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatController {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t Map_pTerminator;  // 18
    uint64_t unk20;  // 20
    uint64_t Map_pTable;  // 28
    uint64_t Lock;  // 30
    uint64_t unk38;  // 38
    uint64_t pCombatGroup;  // 40
    uint64_t pCombatState;  // 48
    uint64_t pCombatInventory;  // 50
    uint64_t pCombatBlackboard;  // 58
    uint64_t pBehaviorController;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pCurrentCombatStyle;  // 80
    uint32_t UpdateTimer_fStartTime;  // 88

    Handle CombatController_QCombatStartTimeStamp();
};

Handle CombatController::CombatController_QCombatStartTimeStamp()
{
    return Handle(UpdateTimer_fStartTime);
}
}   // namespace ns_CombatController_QCombatStartTimeStamp

// @f4 0x14088d870  game/ai/combat/CombatInventory.h:140
namespace ns_CombatInventory_QEffectiveDistanceMin {
// src: reasoned name. An object with a float field at +0x1c4.
struct CombatInventory {
    char unk00[0x1c4];
    float fEffectiveDistanceMin;  // 1c4
    float QEffectiveDistanceMin() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatInventory::QEffectiveDistanceMin() const
{
    return fEffectiveDistanceMin;
}
}   // namespace ns_CombatInventory_QEffectiveDistanceMin

// @f4 0x14088d880  game/ai/combat/CombatAimController.h:82
namespace ns_CombatAimController_QEnabled {
// src: reasoned name. An object with a flags word at +0x34.
struct CombatAimController {
    char unk00[0x34];
    uint32_t Flags;  // 34
    uint32_t QEnabled() const;
};

// src: reasoned name (one instance of a flag-test template). 1 when bit 1 of the flags is clear.
uint32_t CombatAimController::QEnabled() const
{
    return (uint8_t)~(Flags >> 1) & 1;
}
}   // namespace ns_CombatAimController_QEnabled

// @f4 0x14088d890  game/ai/combat/CombatBehaviorRangedGrenade.h:57
namespace ns_CombatBehaviorContextGrenade_QEquipIndex {
// CombatBehaviorContextGrenade_QEquipIndex: returns the 32-bit handle at +0x20 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatBehaviorContextGrenade {
    uint64_t unk00;  // 00
    uint64_t spAimController;  // 08
    uint64_t Weapon_pObject;  // 10
    uint64_t Weapon_spInstanceData;  // 18
    uint32_t EquipIndex;  // 20

    Handle CombatBehaviorContextGrenade_QEquipIndex();
};

Handle CombatBehaviorContextGrenade::CombatBehaviorContextGrenade_QEquipIndex()
{
    return Handle(EquipIndex);
}
}   // namespace ns_CombatBehaviorContextGrenade_QEquipIndex

// @f4 0x14088d8a0  game/ai/combat/CombatInventoryItem.h:48
// src: reasoned name. An object with a void* field at +0x0.
struct CombatInventoryItemSlot {
    BGSEquipSlot* pEquipSlot;  // 0
    const BGSEquipSlot* QEquipSlot() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
const BGSEquipSlot* CombatInventoryItemSlot::QEquipSlot() const
{
    return pEquipSlot;
}

// @f4 0x14088d8b0  game/ai/combat/CombatBehaviorEquip.h:36
namespace ns_CombatBehaviorEquipContext_QEquippedItem {
// src: reasoned name. An owner with an embedded member at +0x8.
struct CombatBehaviorEquipContext {
    char unk00[0x8];
    char member[1];  // 8
    void* QEquippedItem();
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void*CombatBehaviorEquipContext::QEquippedItem()
{
    return member;
}
}   // namespace ns_CombatBehaviorEquipContext_QEquippedItem

// @f4 0x14088d8c0  game/ai/combat/CombatEvent.h:38
namespace ns_CombatEventT_CombatSuppressiveFireRequest_QEventID {
extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_CombatSuppressiveFireRequest_QEventID()
{
    return CombatEventT_CombatSuppressiveFireRequest_uiEventID;
}
}   // namespace ns_CombatEventT_CombatSuppressiveFireRequest_QEventID

// @f4 0x14088d8d0  game/ai/combat/CombatBehaviorRangedGrenade.h:59
namespace ns_CombatBehaviorContextGrenade_QExplosionRadius {
// src: reasoned name. An object with a float field at +0x24.
struct CombatBehaviorContextGrenade {
    char unk00[0x24];
    float fExplosionRadius;  // 24
    float QExplosionRadius() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatBehaviorContextGrenade::QExplosionRadius() const
{
    return fExplosionRadius;
}
}   // namespace ns_CombatBehaviorContextGrenade_QExplosionRadius

// @f4 0x14088d8e0  game/ai/combat/CombatAimController.h:50
namespace ns_CombatAimController_QFlag {
// Stand-in for the object whose flag word at 0x34 is tested against a mask.
struct CombatAimController
{
    uint8_t unk00[0x34];
    uint32_t Flags;                 // 0x34
    bool QFlag(int mask) const;
};

// Reports whether any of the masked flag bits is set.
bool CombatAimController::QFlag(int aFlags) const
{
    return (Flags & aFlags) != 0;
}
}   // namespace ns_CombatAimController_QFlag

// @f4 0x14088d8f0  game/ai/combat/CombatTacticalUtilities.h:96
namespace ns_CombatSuppressiveFireRequest_QFlag {
// Stand-in for the object whose flag word at 0x4c is tested against a mask.
struct CombatSuppressiveFireRequest
{
    uint8_t unk00[0x4c];
    uint32_t Flags;                 // 0x4c
    bool QFlag(int mask) const;
};

// Reports whether any of the masked flag bits is set.
bool CombatSuppressiveFireRequest::QFlag(int aFlags) const
{
    return (Flags & aFlags) != 0;
}
}   // namespace ns_CombatSuppressiveFireRequest_QFlag

// @f4 0x14088d900  game/ai/combat/CombatAimController.h:241
namespace ns_CombatProjectileAimController_QImpactLocation {
// src: reasoned name. An owner with an embedded member at +0x80.
struct CombatProjectileAimController {
    char unk00[0x80];
    char member[1];  // 80
    void* QImpactLocation();
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatProjectileAimController::QImpactLocation()
{
    return member;
}
}   // namespace ns_CombatProjectileAimController_QImpactLocation

// @f4 0x14088d910  game/ai/combat/CombatAimController.h:242
namespace ns_CombatProjectileAimController_QImpactTime {
// src: reasoned name. An object with a float field at +0xa4.
struct CombatProjectileAimController {
    char unk00[0xa4];
    float fImpactTime;  // a4
    float QImpactTime() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatProjectileAimController::QImpactTime() const
{
    return fImpactTime;
}
}   // namespace ns_CombatProjectileAimController_QImpactTime

// @f4 0x14088d920  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGrenade();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextGrenade;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextGrenade;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextGrenade;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextGrenade;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextGrenade, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextGrenade;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextGrenade & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextGrenade |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextGrenade.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGrenade);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextGrenade = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextGrenade;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade

// @f4 0x14088d9d0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_CombatBlackboardManager_QInstance {
class CombatBlackboardFlag;

// The game's hash map: its allocator block, then the indexed table (counts, the end of the entry chain, the entries).
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap(const void* a_pEndOfChain)
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(a_pEndOfChain), m_table(0)
    {
    }

    void* m_pAllocator;             // 0x00  (the constructor leaves it alone)
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18  (the marker that ends a full chain)
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28  (the entries)
};

extern unsigned int BSTScatterTableKernel_deadbeef_BSFixedString_CombatBlackboardMemberBase;                 // deadbeef: the member map's end-of-chain marker
extern unsigned int BSTScatterTableKernel_deadbeef_CombatBlackboardFlag;                 // deadbeef: the flag map's end-of-chain marker

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Keeps the combat data that scripts and combat styles can read.
class CombatBlackboardManager : public BSTSingletonImplicit<CombatBlackboardManager>
{
public:
    CombatBlackboardManager()
        : MemberMap(&BSTScatterTableKernel_deadbeef_BSFixedString_CombatBlackboardMemberBase), FlagMap(&BSTScatterTableKernel_deadbeef_CombatBlackboardFlag)
    {
    }

    BSTHashMap<BSFixedString, const CombatBlackboardMemberBase*> MemberMap;   // 0x00
    BSTHashMap<unsigned int, const CombatBlackboardFlag*> FlagMap;            // 0x30
};

extern long BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier;                         // initBarrier: 0 not built, 1 being built, 2 built
extern CombatBlackboardManager BSTSingletonImplicit_CombatBlackboardManager_QInstance_instance;      // instance
extern unsigned int BSTSingletonImplicit_local_static_guard_CombatBlackboardManager;                 // instance's constructed flag
extern void atexit_BSTSingletonImplicit_instance_CombatBlackboardManager();                       // destroys the instance at exit

// src: PC_PDB_2019 0x14088d9d0
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    // Q14: the construction flag and the exit registration are written out here in the order the bytes need.
    unsigned int flags = BSTSingletonImplicit_local_static_guard_CombatBlackboardManager;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSTSingletonImplicit_local_static_guard_CombatBlackboardManager = flags;
        new (&BSTSingletonImplicit_CombatBlackboardManager_QInstance_instance) CombatBlackboardManager();
        atexit(atexit_BSTSingletonImplicit_instance_CombatBlackboardManager);
    }

    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier = 2;
    }
    return BSTSingletonImplicit_CombatBlackboardManager_QInstance_instance;
}

template class BSTSingletonImplicit<CombatBlackboardManager>;
}   // namespace ns_BSTSingletonImplicit_CombatBlackboardManager_QInstance

// @f4 0x14088db00  game/ai/combat/CombatInventoryItem.h:98
extern "C" {
    void BGSObjectInstance_ctor(void* param1, void* param2);
}

void* CombatInventoryItem_QItem(void* param1, void* param2) {
    BGSObjectInstance_ctor(param2, (uint8_t*)param1 + 0x10);
    return param2;
}

// @f4 0x14088dca0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint

// @f4 0x14088dde0  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextGrenade {
struct Context;
struct Arg;

void CombatBehaviorContextGrenade_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextGrenade(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorContextGrenade_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextGrenade

// @f4 0x14088de00  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGrenadeFlushTarget {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGrenadeFlushTarget()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGrenadeFlushTarget

// @f4 0x14088de10  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_SaveGame

// @f4 0x14088de20  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGrenadeThrowAtGroup {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGrenadeThrowAtGroup()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x14088de30  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextGrenade {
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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextGrenade(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextGrenade(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextGrenade

// @f4 0x14088def0  game/ai/combat/CombatBlackboard.inl:479
namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_SaveObject {
void AITimeStamp_SaveGame(void*, void*, void*);

void CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_SaveObject(void* apArg1, void* apSaveGameBuffer, void* apObject)
{
    AITimeStamp_SaveGame(apObject, apSaveGameBuffer, apObject);
}
}   // namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_SaveObject

// @f4 0x14088df00  bscore/bsthashmap.h:182
namespace ns_BSTHashMapBase_SetAt_CombatBlackboardMemberBase {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableHeapAllocator(void*);

void BSTHashMapBase_SetAt_CombatBlackboardMemberBase(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableHeapAllocator(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_CombatBlackboardMemberBase

// @f4 0x14088df10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_CombatBlackboardMemberBase_uint(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_CombatBlackboardMemberBase_uint(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator

// @f4 0x14088e060  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_uint_BSTScatterTableHeapAllocator

// @f4 0x14088e190  game/ai/combat/CombatAimController.h:91
namespace ns_CombatAimController_Start {
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned name. A timed object: it acts (vtable slot 13) once its duration has passed, unless finished.
class CombatAimController {
public:
    virtual void V00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void CheckExactAim();
    virtual void GetTargetLocation();
    virtual void Act();  // 68

    bool IsRunning() const { return !((Flags >> 1) & 1); }

    char unk08[0x2c];
    uint32_t Flags;   // 34
    float UpdateTimer_fStartTime;      // 38
    float UpdateTimer_fTargetTime;   // 3C
public:
    void Start();
};

// src: reasoned name. Acts once the duration has passed since the start, unless finished.
void CombatAimController::Start()
{
    if (AITimer_fTimer - UpdateTimer_fStartTime >= UpdateTimer_fTargetTime && IsRunning()) {
        Act();
    }
}
}   // namespace ns_CombatAimController_Start

// @f4 0x14088e1c0  game/ai/combat/CombatBehaviorContext.h:55
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextGrenade_Update()
{
}

// @f4 0x14088e1d0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Update(BehaviorThread* apThread)
{
    CombatBehaviorGrenadeThrow_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeFlushTarget_Update

// @f4 0x14088e1e0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Update(BehaviorThread* apThread)
{
    CombatBehaviorGrenadeThrow_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Update

// @f4 0x14088e1f0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGrenadeThrowAtGroup {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGrenadeThrowAtGroup(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGrenadeThrowAtGroup(BehaviorThread* apThread)
{
    CombatBehaviorGrenadeThrow_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x14088e200  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextGrenade {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Grenade_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextGrenade

// @f4 0x14088e230  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGrenade {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGrenade(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGrenade(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGrenade

// @f4 0x14088e240  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_Actor {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_Actor(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_Actor(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_Actor

// @f4 0x14088e250  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextGrenade {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextGrenade(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextGrenade(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextGrenade

// @f4 0x14088e260  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGrenadeFlushTarget {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGrenadeFlushTarget(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGrenadeFlushTarget

// @f4 0x14088e270  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_Validate

// @f4 0x14088e280  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGrenadeThrowAtGroup {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGrenadeThrowAtGroup(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGrenadeThrowAtGroup

// @f4 0x14088e290  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_begin {

extern "C" uint64_t* BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_begin

// @f4 0x14088e2b0  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_end {
// src: reasoned name. A 0x18-byte item.
struct ScrapItem18 {
    char bytes[0x18];
};

// src: reasoned name. The iterator handed back (one item pointer).
struct ScrapItem18Iterator {
    ScrapItem18* item;
};

// src: reasoned name (the class exists only to make the target a member). A scrap-heap array of 0x18-byte
// items (block at +8, count at +0x18).
class ScrapItem18Array {
public:
    ScrapItem18Iterator BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_end();

    void* heap;          // 00
    ScrapItem18* data;   // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

// src: reasoned name (BSTArray<T>::end, one instance of the template). The iterator past the last item, or a
// null one when the array is empty.
ScrapItem18Iterator ScrapItem18Array::BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_end()
{
    ScrapItem18Iterator result;
    result.item = size == 0 ? 0 : data + size;
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_Actor_NiPoint3_BSScrapArrayAllocator_end

// @f4 0x142a715b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGrenade {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGrenade();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGrenade() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGrenade);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGrenade

// @f4 0x142a715e0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedGrenade {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedGrenade()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedGrenade

// @f4 0x142a715f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade

// @f4 0x142a71600  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade

// @f4 0x142a71610  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade

// @f4 0x142a71620  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatBehaviorRangedGrenade {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

void init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatBehaviorRangedGrenade()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatSuppressiveFireRequest_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatBehaviorRangedGrenade

// @f4 0x142a71640  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorRangedGrenade {
extern float DEG_1_CombatBehaviorRangedGrenade;
extern float real_41700000;
extern float DEG_15_CombatBehaviorRangedGrenade;

void init_DEG_15_CombatBehaviorRangedGrenade()
{
	DEG_15_CombatBehaviorRangedGrenade = real_41700000 * DEG_1_CombatBehaviorRangedGrenade;
}
}   // namespace ns_init_DEG_15_CombatBehaviorRangedGrenade

// @f4 0x142a71660  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorRangedGrenade {
extern float DEG_TO_RAD_CombatBehaviorRangedGrenade;
extern float DEG_1_CombatBehaviorRangedGrenade;

void init_DEG_1_CombatBehaviorRangedGrenade()
{
    DEG_1_CombatBehaviorRangedGrenade = DEG_TO_RAD_CombatBehaviorRangedGrenade;
}
}   // namespace ns_init_DEG_1_CombatBehaviorRangedGrenade

// @f4 0x142a71680  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorRangedGrenade[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedGrenade()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorRangedGrenade, 0);
}

// @f4 0x142a71690  game/ai/combat/CombatBehaviorRangedGrenade.cpp:93
namespace ns_init_GrenadeTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGrenade {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeGrenade GrenadeTree;
// vtable of CombatBehaviorTreeGrenade (src: RTTI)
extern const void* const CombatBehaviorTreeGrenade_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_GrenadeTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Grenade": dynamic initializer of the global CombatBehaviorTreeGrenade
void InitCombatBehaviorTreeGrenade()
{
    CombatBehaviorTree_ctor(&GrenadeTree, "Grenade");
    GrenadeTree.vtable = CombatBehaviorTreeGrenade_vftable;
    atexit_atonexit(atexit_GrenadeTree);
}
}   // namespace ns_init_GrenadeTree

// @f4 0x142a716d0  game/ai/combat/CombatBehaviorRangedGrenade.cpp:55
namespace ns_init_LastGrenadeThrowTimeStampKey {
struct Blackboard;
struct TimestampKey
{
    const void* dispatch;
};

extern TimestampKey LastGrenadeThrowTimeStampKey;
extern const void* const CombatBlackboardKey_AITimeStamp_vftable[];
extern __declspec(thread) int32_t etMemContextS;

void CombatBlackboardMemberBase_ctor(TimestampKey* key, const char* name);
Blackboard* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(Blackboard* blackboard, TimestampKey* key);
int atexit_atonexit(void (*cleanup)());
void atexit_LastGrenadeThrowTimeStampKey();

int init_LastGrenadeThrowTimeStampKey()
{
    CombatBlackboardMemberBase_ctor(&LastGrenadeThrowTimeStampKey, "LastGrenadeThrowTimeStamp");
    LastGrenadeThrowTimeStampKey.dispatch = CombatBlackboardKey_AITimeStamp_vftable;

    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    *context = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), &LastGrenadeThrowTimeStampKey);
    *context = previous;

    return atexit_atonexit(atexit_LastGrenadeThrowTimeStampKey);
}
}   // namespace ns_init_LastGrenadeThrowTimeStampKey

// @f4 0x142a71750  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedGrenade {
extern float fHk2BSScaleSC_CombatBehaviorRangedGrenade;
extern float fBS2HkScaleSC_CombatBehaviorRangedGrenade;

float init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedGrenade()
{
    fBS2HkScaleSC_CombatBehaviorRangedGrenade = 1.0f / fHk2BSScaleSC_CombatBehaviorRangedGrenade;
    return 1.0f / fHk2BSScaleSC_CombatBehaviorRangedGrenade;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedGrenade

// @f4 0x142a71770  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedGrenade {
extern float DEG_15_CombatBehaviorRangedGrenade;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorRangedGrenade;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedGrenade()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorRangedGrenade = DEG_15_CombatBehaviorRangedGrenade;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedGrenade

// @f4 0x142a71790  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedGrenade {
extern float DEG_1_CombatBehaviorRangedGrenade;
extern float fSmallAngleS_CombatBehaviorRangedGrenade;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedGrenade()
{
    fSmallAngleS_CombatBehaviorRangedGrenade = DEG_1_CombatBehaviorRangedGrenade;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedGrenade

// @f4 0x142a717b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedGrenade {
extern float DEG_1_CombatBehaviorRangedGrenade;
extern float fSmallAngleSpeedS_CombatBehaviorRangedGrenade;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedGrenade()
{
    fSmallAngleSpeedS_CombatBehaviorRangedGrenade = DEG_1_CombatBehaviorRangedGrenade;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedGrenade

// @f4 0x142a717d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedGrenade {
extern float fBS2HkScaleSC_CombatBehaviorRangedGrenade;
extern float vBS2HkScaleSC_CombatBehaviorRangedGrenade;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedGrenade;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedGrenade;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedGrenade()
{
	vBS2HkScaleSC_CombatBehaviorRangedGrenade = fBS2HkScaleSC_CombatBehaviorRangedGrenade;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedGrenade = fBS2HkScaleSC_CombatBehaviorRangedGrenade;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedGrenade = fBS2HkScaleSC_CombatBehaviorRangedGrenade;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedGrenade

// @f4 0x142a71800  bshavok/bhkconvert.h:55
extern const float fHk2BSScaleSC_CombatBehaviorRangedGrenade;
extern float vHk2BSScaleSC_CombatBehaviorRangedGrenade;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedGrenade;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedGrenade;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedGrenade()
{
    const float initialValue = fHk2BSScaleSC_CombatBehaviorRangedGrenade;
    vHk2BSScaleSC_CombatBehaviorRangedGrenade = initialValue;
    vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedGrenade = initialValue;
    vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedGrenade = initialValue;
}

// @f4 0x142bc5240
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc52a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGrenade

// @f4 0x142bc52b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGrenade

// @f4 0x142bc52c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGrenade

// @f4 0x142bc52d0
namespace ns_atexit_GrenadeTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GrenadeTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_GrenadeTree() { CombatBehaviorTree_dtor(&GrenadeTree); }
}   // namespace ns_atexit_GrenadeTree

// @f4 0x142bc52e0
namespace ns_atexit_LastGrenadeThrowTimeStampKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LastGrenadeThrowTimeStampKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_LastGrenadeThrowTimeStampKey() { CombatBlackboardMemberBase_dtor(&LastGrenadeThrowTimeStampKey); }
}   // namespace ns_atexit_LastGrenadeThrowTimeStampKey

// @f4 0x142bc52f0
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGrenade {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextGrenade;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGrenade()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextGrenade.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextGrenade, 0, BSTSingletonImplicit_instance_CombatBehaviorContextGrenade.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextGrenade.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextGrenade.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextGrenade.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextGrenade.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGrenade

// @f4 0x142bc5350
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBlackboardManager {
struct GlobalObject;
extern GlobalObject instance_at_38;
void BSTScatterTableBase_dtor_CombatBlackboardFlag(GlobalObject* object);
void atexit_BSTSingletonImplicit_instance_helper();
int BSTScatterTableBase_dtor_BSFixedString_CombatBlackboardMemberBase(void (*function)());

// Constructs a global object and schedules its destruction.
int atexit_BSTSingletonImplicit_instance_CombatBlackboardManager()
{
    BSTScatterTableBase_dtor_CombatBlackboardFlag(&instance_at_38);
    return BSTScatterTableBase_dtor_BSFixedString_CombatBlackboardMemberBase(atexit_BSTSingletonImplicit_instance_helper);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBlackboardManager

// @f4 0x142bc5370
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGrenade

// @f4 0x142bc5380
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_Actor

// @f4 0x142bc5390
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeFlushTarget

// @f4 0x142bc53a0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrow

// @f4 0x142bc53b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGrenadeThrowAtGroup
