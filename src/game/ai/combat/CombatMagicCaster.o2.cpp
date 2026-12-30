// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstring>
#include "shared/Collector.h"
#include "shared/CombatInventoryItemMagicT.h"
#include "shared/ConstructedObject.h"
#include "shared/EntryManager.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/ObjectRegistration.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/Registrant.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/Form.h"
#include "shared/Position.h"
#include "AIProcess.h"
#include "shared/CombatObjectBase.h"
#include "shared/BSTDerivedCreator.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "shared/HandleManager.h"
#include "types/CombatGroup.h"
#include "types/CombatController.h"
#include "types/ActiveEffect.h"
#include "types/BGSLocation.h"
#include "types/BGSEquipSlot.h"
#include "shared/CombatRange.h"
#include "shared/BGSObjectInstance.h"
#include "types/EffectItem.h"
#include "types/TESObjectCELL.h"
#include "types/CheckForHostileCasterFunctor.h"
#include "enums/BSContainer.h"

// @f4 0x141059010  game/ai/combat/CombatMagicCaster.cpp:2063
namespace ns_CombatMagicCasterReanimate_NotifyStopCast {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float AITimer_fTimer;
extern char MagicReanimateRestrictionTimerKey[];
void CombatBlackboard_Set_AITimer(unsigned __int64, void*, void*);

void CombatMagicCasterReanimate_NotifyStopCast(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 u582 = apArg1->u58;
	float v1 = AITimer_fTimer;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	CombatBlackboard_Set_AITimer(u582, MagicReanimateRestrictionTimerKey, &kLocal10);
}
}   // namespace ns_CombatMagicCasterReanimate_NotifyStopCast

// @f4 0x141059050  game/ai/combat/CombatMagicCaster.cpp:2071
namespace ns_CombatMagicCasterReanimate_SetupAimController {
// src: reasoned layout. The combat target the caster reanimates (reference counted, DeleteThis is vtable slot 1).
class CombatController;
class CombatProjectileAimController {
public:
    virtual ~CombatProjectileAimController();
    virtual void DeleteThis();

    volatile long refCount;  // 08
    CombatController* pCombatController;            // 10
    void* unk18;
    uint32_t AimLocation_z;
    uint32_t hTarget;          // 24
    void* unk28;
    uint32_t uiOwnerID;
    uint32_t Flags;          // 34
};

// src: modding community (BSTSmartPointer assignment from a live object: take the new reference, then drop the old)
inline void AssignTarget(CombatProjectileAimController*& slot, CombatProjectileAimController& target)
{
    CombatProjectileAimController* old = slot;
    if (old != &target) {
        _InterlockedIncrement(&target.refCount);
        slot = &target;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}

// src: RTTI (.?AVCombatMagicCasterReanimate@@); fields from this function
class CombatInventoryItemMagic;
class MagicItem;
class CombatMagicCasterReanimate {
public:
    virtual ~CombatMagicCasterReanimate();

    void* unk08;
    CombatInventoryItemMagic* source;                    // 10
    MagicItem* pMagic;
    CombatProjectileAimController* target;   // 20
    uint32_t value;                  // 28
};

uint32_t* CombatMagicCasterReanimate_FindTarget(uint32_t* result, void* targetSource, void* casterSource);  // works out the value

// src: RTTI (slot 13 of CombatMagicCasterReanimate's vtable) and a reasoned name. Takes the new target, works out the
// value from both sources and hands it to the target, marking it.
void SetTarget(CombatMagicCasterReanimate* caster, CombatProjectileAimController& apAimController)
{
    uint32_t value;
    caster->value = *CombatMagicCasterReanimate_FindTarget(&value, apAimController.pCombatController, caster->source);
    AssignTarget(caster->target, apAimController);
    caster->target->hTarget = caster->value;
    caster->target->Flags |= 0x200;
}
}   // namespace ns_CombatMagicCasterReanimate_SetupAimController

// @f4 0x1410590c0  game/ai/combat/CombatMagicCaster.cpp:2084
namespace ns_CombatMagicCasterReanimate_SaveGame {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct ReanimateedReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct ReanimateedReferencePointer {
    ReanimateedReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct ReanimateRefHandle {
    uint32_t value;

    ReanimateRefHandle(const ReanimateRefHandle& other) : value(other.value) {}
};

class ReanimateSaveBuffer;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ReanimateRefHandle& handle, ReanimateedReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID_TESForm(ReanimateSaveBuffer* buffer, ReanimateedReference* reference, int unk) throw();      // writes a reference
void CombatObjectT_Save_CombatFormObject(ReanimateSaveBuffer* buffer, void* object);  // writes a combat object reference
void CombatObjectT_Save_CombatObject(ReanimateSaveBuffer* buffer, void* object);  // writes a second combat object reference
// src: RTTI (.?AVCombatMagicCasterReanimate@@, a CombatMagicCaster); fields from this function
class CombatInventoryItemMagic;
class MagicItem;
class CombatProjectileAimController;
struct CombatMagicCasterReanimate {
    void* vtable;
    void* unk08;
    CombatInventoryItemMagic* spMagicItem;                // 10
    MagicItem* pMagic;
    CombatProjectileAimController* spAimController;                // 20
    ReanimateRefHandle hTarget;  // 28
};

void CombatObjectT_SaveGame_CombatFormObject(CombatMagicCasterReanimate* caster, ReanimateSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterReanimate's vtable); the function's name is not known. Saves the base object,
// the objects at +0x10 and +0x20, then the reference held by the handle at +0x28.
void CombatMagicCasterReanimate_SaveGame(CombatMagicCasterReanimate* object, ReanimateSaveBuffer* apSaveGameBuffer)
{
    CombatObjectT_SaveGame_CombatFormObject(object, apSaveGameBuffer);
    CombatObjectT_Save_CombatFormObject(apSaveGameBuffer, object->spMagicItem);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->spAimController);
    ReanimateedReferencePointer target;
    target.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ReanimateRefHandle(object->hTarget), target);
    ReanimateedReference* reference = target.object;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        NiRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace ns_CombatMagicCasterReanimate_SaveGame

// @f4 0x141059150  game/ai/combat/CombatMagicCaster.cpp:2094
namespace ns_CombatMagicCasterReanimate_LoadGame {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};



// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;



// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame_CombatFormObject(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void Unk_15();
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* GetMagic() const;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_CombatFormObject(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->GetMagic();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// A combat object saved by id.  src: PC_PDB_2019 CombatObject
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatAimController {
};

// Casts a spell that brings a dead actor back.  src: PC_PDB_2019 CombatMagicCasterReanimate
class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Reads the magic item, the aim controller and the target from a save game.  src: PC_PDB_2019 0x141059150
void CombatMagicCasterReanimate::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hTarget);
}
}   // namespace ns_CombatMagicCasterReanimate_LoadGame

// @f4 0x141059200  game/ai/combat/CombatMagicCaster.cpp:156
namespace ns_CombatMagicCasterReanimate_GetObjectType {
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard, CombatMagicCasterReanimate_GetClassType_uiclassType;
extern const char str_CombatMagicCasterReanimate[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterReanimate; caches the registered type ID.
uint32_t CombatMagicCasterReanimate_GetObjectType() {
    if (!(CombatMagicCasterReanimate_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterReanimate);
    }
    return CombatMagicCasterReanimate_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterReanimate_GetObjectType

// @f4 0x1410595a0  game/ai/combat/CombatMagicCaster.cpp:2161
namespace ns_CombatMagicCasterReanimate_IsTargetValid {
class Actor
{
public:
	bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
	bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }

	uint8_t  unk000[0x10];
	uint32_t formFlags;   // 010
	uint8_t  unk014[0x11C];
	uint32_t stateFlags;  // 130
};

class CombatController
{
public:
	bool CombatMagicCaster_CheckTargetValid_Actor(Actor* a_actor, void* a_context);
	bool CombatMagicCasterReanimate_IsTargetValid(void* a_context, Actor* a_actor);
};

bool CombatController::CombatMagicCasterReanimate_IsTargetValid(void* apMagicItem, Actor* apTarget)
{
	bool result = false;
	if (apTarget && (apTarget->stateFlags & 0x1E0000) == 0x40000 && !apTarget->IsDisabled() && !apTarget->IsDeleted()) {
		if (CombatMagicCaster_CheckTargetValid_Actor(apTarget, apMagicItem))
			result = true;
	}
	return result;
}
}   // namespace ns_CombatMagicCasterReanimate_IsTargetValid

// @f4 0x141059630  game/ai/combat/CombatMagicCaster.cpp:157
namespace ns_CombatMagicCasterParalyze_GetCategory {
extern float fCombatParalyzeTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterParalyze
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterParalyze_GetCategory(const CombatMagicCasterParalyze* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatParalyzeTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterParalyze_GetCategory

// @f4 0x1410598d0  game/ai/combat/CombatMagicCaster.cpp:2224
namespace ns_CombatMagicCasterParalyze_CheckStartCast {
extern "C" bool CombatMagicCaster_CheckCost(void* self, void* other);
extern "C" bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* self, void* other);

// Accepts the pair when the first check passes and the second one rejects.
// src: reasoned name
bool Pair_Compare(void* self, void* apCombatController)
{
    bool result = false;
    if (CombatMagicCaster_CheckCost(self, apCombatController)) {
        if (!CombatMagicCaster_CheckAlreadyCast_CombatController(self, apCombatController))
            result = true;
    }
    return result;
}
}   // namespace ns_CombatMagicCasterParalyze_CheckStartCast

// @f4 0x141059940  game/ai/combat/CombatMagicCaster.cpp:2236
namespace ns_CombatMagicCasterParalyze_NotifyStopCast {
class CombatMagicCasterParalyze;
struct CombatController { char pad[0x58]; void* target; };
struct Pair_141059940 { float a; float b; };
extern float AITimer_fTimer;
extern float fCombatMagicParalyzeRestrictTime_uValue_str;
extern char MagicParalyzeRestrictionTimerKey;
void CombatBlackboard_Set_AITimer(void* target, void* key, Pair_141059940* p);

void CombatMagicCasterParalyze_NotifyStopCast(CombatMagicCasterParalyze* self, const CombatController* ctx)
{
    Pair_141059940 p;
    p.a = AITimer_fTimer;
    p.b = fCombatMagicParalyzeRestrictTime_uValue_str;
    CombatBlackboard_Set_AITimer(ctx->target, &MagicParalyzeRestrictionTimerKey, &p);
}
}   // namespace ns_CombatMagicCasterParalyze_NotifyStopCast

// @f4 0x141059980  game/ai/combat/CombatMagicCaster.cpp:158
namespace ns_CombatMagicCasterParalyze_GetObjectType {
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard, CombatMagicCasterParalyze_GetClassType_uiclassType;
extern const char str_CombatMagicCasterParalyze[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterParalyze; caches the registered type ID.
uint32_t CombatMagicCasterParalyze_GetObjectType() {
    if (!(CombatMagicCasterParalyze_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterParalyze);
    }
    return CombatMagicCasterParalyze_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterParalyze_GetObjectType

// @f4 0x141059a10  game/ai/combat/CombatMagicCaster.cpp:2262
namespace ns_CombatMagicCasterScript_CheckShouldEquip {


class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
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
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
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
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return AITimer_fTimer - fStartTime >= fTargetTime; }
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
  static bool CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterScript : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141059a10
bool CombatMagicCasterScript::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(MagicScriptRestrictionTimerKey).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(sptarget.actor, apMagicItem->GetMagicItem()) &&
        CheckTargetValid(apCombatController, sptarget.actor, apMagicItem))
      result = true;
  }
  return result;
}
}   // namespace ns_CombatMagicCasterScript_CheckShouldEquip

// @f4 0x141059bc0  game/ai/combat/CombatMagicCaster.cpp:2283
namespace ns_CombatMagicCasterScript_CheckStartCast {
class CombatController;
class CombatMagicCasterScript;
// The two cast stages of the script.  src: reasoned name
extern "C" bool CombatMagicCaster_CheckCost(void* pThis, void* pArg);
extern "C" bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* pThis, void* pArg);

bool CombatMagicCasterScript_CheckStartCast(void* pThis, void* apCombatController)
{
    bool bResult = false;
    if (CombatMagicCaster_CheckCost(pThis, apCombatController))
    {
        if (!CombatMagicCaster_CheckAlreadyCast_CombatController(pThis, apCombatController))
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterScript_CheckStartCast

// @f4 0x141059c30  game/ai/combat/CombatMagicCaster.cpp:2295
namespace ns_CombatMagicCasterScript_NotifyStopCast {
// The AI clock (seconds).
extern float AITimer_fTimer;

// A timer started at the current AI time that runs for a duration.
class AITimer
{
public:
    AITimer() {}
    explicit AITimer(float afDuration) : fStartTime(AITimer_fTimer), fDuration(afDuration) {}

    float fStartTime;   // 0x00
    float fDuration;    // 0x04
};


// The combat blackboard key this timer is stored under (its name is not known).
extern CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

class CombatController
{
public:
    char cPad00[0x58];
    CombatBlackboard* pBlackboard;   // 0x58
};

// The chain to the timer's duration (offsets read from this function; type names are placeholders).
struct SpellData
{
    char cPad000[0x168];
    float fCooldown;                 // 0x168
};

struct MagicItem
{
    char cPad00[0x10];
    SpellData* pData;                // 0x10
};

struct CombatInventoryItemMagic
{
    char cPad00[0x38];
    MagicItem* pMagicItem;           // 0x38
};

class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void NotifyStopCast(const CombatController* apCombatController);

    void* pUnknown08;
    CombatInventoryItemMagic* pInventoryItem;   // 0x10
};

class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    virtual void NotifyStopCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141059c30
// Starts the spell's cooldown timer on the combat blackboard once the script spell stops being cast.
void CombatMagicCasterScript::NotifyStopCast(const CombatController* apCombatController)
{
    const float fCooldown = pInventoryItem->pMagicItem->pData->fCooldown;
    apCombatController->pBlackboard->Set(MagicScriptRestrictionTimerKey, AITimer(fCooldown));
}
}   // namespace ns_CombatMagicCasterScript_NotifyStopCast

// @f4 0x141059c80  game/ai/combat/CombatMagicCaster.cpp:160
namespace ns_CombatMagicCasterScript_GetObjectType {
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard, CombatMagicCasterScript_GetClassType_uiclassType;
extern const char str_CombatMagicCasterScript[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterScript; caches the registered type ID.
uint32_t CombatMagicCasterScript_GetObjectType() {
    if (!(CombatMagicCasterScript_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterScript);
    }
    return CombatMagicCasterScript_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterScript_GetObjectType

// @f4 0x141059d00  game/ai/AIProcess.h:1380
namespace ns_CombatMagicCaster_lambda_ee6f2819_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t CombatMagicCaster_lambda_ee6f2819_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatMagicCaster_lambda_ee6f2819_operator_call

// @f4 0x141059d30  game/ai/AIProcess.h:1395
namespace ns_CombatMagicCaster_lambda_2bae8ffb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t CombatMagicCaster_lambda_2bae8ffb_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatMagicCaster_lambda_2bae8ffb_operator_call

// @f4 0x141059d50  game/ai/combat/CombatMagicCaster.cpp:211
// Same code as 0x1401d0fe0 (matched). Original name unknown.

extern void EffectItem_GetMagnitude(void* value);

void GetEffectMagnitudeStandard(void*, void* value)
{
    EffectItem_GetMagnitude(value);
}

// @f4 0x141059d60  game/ai/combat/CombatMagicCaster.cpp:221
struct Record_141059d60
{
    unsigned char unknown[0x18];
    float value;
};

float GetEffectMagnitudeCost(void*, const Record_141059d60* self)
{
    return self->value;
}

// @f4 0x141059d70  game/ai/combat/CombatMagicCaster.cpp:232
namespace ns_GetEffectScoreStandard {
uint64_t EffectItem_IsHostile(uint64_t);
uint64_t EffectSetting_GetResistanceVariable(uint64_t);
class Actor {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual float ClearData(uint64_t, uint64_t, uint32_t) = 0;
};

float GetEffectScoreStandard(uint64_t apMagicItem, uint64_t apEffect, uint64_t arg3, float afMagnitude)
{
    const uint64_t callResult271 = EffectItem_IsHostile(apEffect);
    if (!(static_cast<uint8_t>(callResult271) == 0)) {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(apMagicItem + 0x28);
        if (!(value361 == 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(apEffect + 0x10);
            const uint64_t callResult471 = EffectSetting_GetResistanceVariable(value431);
            if (!(callResult471 == 0)) {
                const uint64_t value571 = *reinterpret_cast<const uint64_t*>(apMagicItem + 0x28);
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(apMagicItem + 0x10);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>((value571 + 0x110));
                const float callResult811 = reinterpret_cast<Actor*>((value571 + 0x110))->ClearData(value611, apEffect, 0);
                return (callResult811 * afMagnitude);
            } else {
                return afMagnitude;
            }
        } else {
            return afMagnitude;
        }
    } else {
        return afMagnitude;
    }
}
}   // namespace ns_GetEffectScoreStandard

// @f4 0x141059e00  game/ai/combat/CombatMagicCaster.cpp:255
namespace ns_GetEffectScoreDamageStaminaMagicka {
struct Identified_141059e00
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t id;
};

struct Target_141059e00;

struct CombatMagicItemData
{
    uint64_t unk00;
    uint64_t result;
    uint64_t pMagic;
    uint64_t pCombatController;
    uint64_t spAttacker;
    Target_141059e00* spTarget;
};

struct CombatMagicEffectData
{
    uint32_t eArchetype;
    uint32_t id;
};

struct Player_141059e00
{
    uint64_t unk00;
    Identified_141059e00* unk08;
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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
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
    Identified_141059e00* unk240;
};

extern "C" float GetEffectScoreStandard(CombatMagicItemData* context, void* arg2, CombatMagicEffectData* request);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" float Actor_GetActorValuePercentage(Target_141059e00* target, void* form);
extern "C" Player_141059e00* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool CombatUtilities_IsActorUsingMelee(Target_141059e00* target);

extern "C" float real_3e4ccccd;

float GetEffectScoreDamageStaminaMagicka(CombatMagicItemData* apMagicItem, void* apEffect, CombatMagicEffectData* apEffectData)
{
    float value = GetEffectScoreStandard(apMagicItem, apEffect, apEffectData);
    if (value > 0.0f)
    {
        uint32_t id = apEffectData->id;
        void* form = id ? TESForm_GetFormByNumericID(id) : 0;

        Target_141059e00* target = apMagicItem->spTarget;
        if (target)
        {
            if (!form || Actor_GetActorValuePercentage(target, form) > real_3e4ccccd)
            {
                if (BSTSingletonImplicit_ActorValue_QInstance()->unk08->id != apEffectData->id &&
                    BSTSingletonImplicit_ActorValue_QInstance()->unk240->id != apEffectData->id)
                    return value;

                if (CombatUtilities_IsActorUsingMelee(apMagicItem->spTarget))
                    return value;
            }
        }
        return 0.0f;
    }
    return value;
}
}   // namespace ns_GetEffectScoreDamageStaminaMagicka

// @f4 0x141059eb0  game/ai/combat/CombatMagicCaster.cpp:287
struct Data_141059eb0 { unsigned char unknown[0x164]; float value; };
struct Record_141059eb0 { unsigned char unknown[0x10]; Data_141059eb0* data; };

float GetEffectScoreScript(void*, const Record_141059eb0* self)
{
    return self->data->value;
}

// @f4 0x141059fb0  game/ai/combat/CombatMagicCaster.cpp:999
namespace ns_CheckForHostileCasterFunctor_operator_call {
struct MagicItem
{
    char pad08[0xb0 - 0x8];
    int32_t iHostileCount;          // 0xb0

    virtual void slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot05();
    virtual void slot06();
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
    virtual void slot32();
    virtual void slot33();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void slot4E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void slot52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void slot5E();
    virtual void slot5F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual int GetDelivery();
};

struct Inner_141059fb0
{
    char pad00[0xe0];
    void* data;             // 0xe0
};

struct Source_141059fb0
{
    char pad00[0x28];
    MagicItem* target;   // 0x28
    uint32_t type;              // 0x30
};

Inner_141059fb0* MagicItem_GetAVEffect(MagicItem* target);
float CombatUtilities_GetProjectileMaximumRange(void* data, float arg);

struct Query_141059fb0
{
    float threshold;        // 0x00
    bool allowType2;        // 0x04
    bool found;             // 0x05

    bool CheckForHostileCasterFunctor_operator_call(Source_141059fb0* source);
};

bool Query_141059fb0::CheckForHostileCasterFunctor_operator_call(Source_141059fb0* apMagicCaster)
{
    if (apMagicCaster)
    {
        uint32_t type = apMagicCaster->type;
        if (type - 3 <= 1 || (allowType2 && type == 2))
        {
            MagicItem* target = apMagicCaster->target;
            if (target && target->iHostileCount > 0 && target->GetDelivery() == 2)
            {
                Inner_141059fb0* inner = MagicItem_GetAVEffect(target);
                if (inner && inner->data)
                {
                    float value = CombatUtilities_GetProjectileMaximumRange(inner->data, 0.0f);
                    if (value * value > threshold)
                        found = true;
                }
            }
        }
    }
    return !found;
}
}   // namespace ns_CheckForHostileCasterFunctor_operator_call

// @f4 0x14105a0a0  game/ai/combat/CombatMagicCaster.cpp:1436
namespace ns_CombatMagicCaster_lambda_f3c0c492_operator_call {
extern uint32_t BGSEquipIndex_INVALID;
extern float fCombatMagicStaggerDistance_uValue_str;

extern "C" uint8_t Actor_IsAttacking(void* actor, uint32_t index);
extern "C" uint8_t Actor_GetBlocking(void* actor);
extern "C" uint8_t Actor_IsCasting(void* actor, void* magic);
extern "C" float CombatUtilities_GetAttackerTargetExtents_TESObjectREFR(void* a, void* b);
extern "C" float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* a, void* b);

bool CombatMagicCaster_lambda_f3c0c492_operator_call(void* self, void* arAttacker, void* arTarget)
{
    void* attacker = arTarget;
    void* target = arAttacker;
    float radius;
    float measured;
    float distance;

    if (Actor_IsAttacking(attacker, BGSEquipIndex_INVALID) == 0)
    {
        if (Actor_GetBlocking(attacker) == 0)
        {
            if (Actor_IsCasting(attacker, 0) == 0)
            {
                radius = fCombatMagicStaggerDistance_uValue_str;
                measured = CombatUtilities_GetAttackerTargetExtents_TESObjectREFR(target, attacker);
                (&distance)[0] = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(target, attacker);
                float sum = measured + radius;
                if (distance >= sum * sum)
                    return false;
            }
        }
    }
    return true;
}
}   // namespace ns_CombatMagicCaster_lambda_f3c0c492_operator_call

// @f4 0x14105a180  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatMagicCaster_lambda_1c7fffcd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatMagicCaster_lambda_1c7fffcd_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatMagicCaster_lambda_1c7fffcd_operator_call

// @f4 0x14105a200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatMagicCaster_lambda_7217366c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatMagicCaster_lambda_7217366c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatMagicCaster_lambda_7217366c_operator_call

// @f4 0x14105a280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatMagicCaster_lambda_4879b27b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatMagicCaster_lambda_4879b27b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatMagicCaster_lambda_4879b27b_operator_call

// @f4 0x14105a310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMagicCaster_lambda_0af18164_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatMagicCaster_lambda_0af18164_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatMagicCaster_lambda_0af18164_operator_call

// @f4 0x14105a360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMagicCaster_lambda_0af18164_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatMagicCaster_lambda_0af18164_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatMagicCaster_lambda_0af18164_helper_func_cdecl

// @f4 0x14105a3e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMagicCaster_lambda_7c24571a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatMagicCaster_lambda_7c24571a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatMagicCaster_lambda_7c24571a_operator_call

// @f4 0x14105a400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMagicCaster_lambda_7c24571a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CombatMagicCaster_lambda_7c24571a_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_CombatMagicCaster_lambda_7c24571a_helper_func_cdecl

// @f4 0x14105a450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMagicCaster_lambda_27fd5510_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatMagicCaster_lambda_27fd5510_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatMagicCaster_lambda_27fd5510_operator_call

// @f4 0x14105a4a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMagicCaster_lambda_27fd5510_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatMagicCaster_lambda_27fd5510_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatMagicCaster_lambda_27fd5510_helper_func_cdecl

// @f4 0x14105a520  game/ai/AIProcess.h:1441
namespace ns_CombatMagicCaster_lambda_4500b518_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t CombatMagicCaster_lambda_4500b518_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatMagicCaster_lambda_4500b518_operator_call

// @f4 0x14105a560  game/ai/AIProcess.h:1453
namespace ns_CombatMagicCaster_lambda_4ef867e2_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatMagicCaster_lambda_4ef867e2_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatMagicCaster_lambda_4ef867e2_operator_call

// @f4 0x14105a6a0  game/ai/AIProcess.h:1441
namespace ns_CombatMagicCaster_lambda_0451599c_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CombatMagicCaster_lambda_0451599c_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatMagicCaster_lambda_0451599c_operator_call

// @f4 0x14105a800  game/ai/combat/CombatMagicCaster.cpp:750
namespace ns_CombatMagicCaster_lambda_046db60e_operator_call {
struct CandidateFilter;

struct SearchOrigin
{
    const Position* position;
    Actor* actor;
};

struct ActorHandle
{
    uint32_t value;
};

float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor*, const Position*);
bool CombatMagicCaster_CheckTargetValid_Actor(CombatGroup*, Actor*, CombatController*);
bool CombatMagicCaster_lambda_f3c0c492_operator_call(CandidateFilter*, Actor*, Actor*);
ActorHandle* Actor_GetActorHandle(Actor*, ActorHandle*);

struct NearbyActorVisitor
{
    SearchOrigin* origin;
    const Position* center;
    const float* radius;
    CombatGroup** group;
    CombatController** controller;
    CandidateFilter* filter;
    ActorHandle* result;

    bool CombatMagicCaster_lambda_046db60e_operator_call(Actor* candidate);
};

bool NearbyActorVisitor::CombatMagicCaster_lambda_046db60e_operator_call(Actor* arActor)
{
    if (arActor != origin->actor)
    {
        const float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(arActor, center);
        const float searchRadius = *radius;
        if (!(distanceSquared >= searchRadius * searchRadius) &&
            CombatMagicCaster_CheckTargetValid_Actor(*group, arActor, *controller))
        {
            Actor* source = origin->actor;
            if (CombatMagicCaster_lambda_f3c0c492_operator_call(filter, source, arActor))
            {
                ActorHandle handle;
                *result = *Actor_GetActorHandle(arActor, &handle);
            }
        }
    }
    return result->value == 0;
}
}   // namespace ns_CombatMagicCaster_lambda_046db60e_operator_call

// @f4 0x14105ab70  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterArmor {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterArmor(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterArmor

// @f4 0x14105ad20  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterBoundItem {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterBoundItem(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterBoundItem

// @f4 0x14105aed0  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterChameleon {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterChameleon(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterChameleon

// @f4 0x14105b080  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterCloak {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterCloak(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterCloak

// @f4 0x14105b230  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterDisarm {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterDisarm(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterDisarm

// @f4 0x14105b3e0  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterInvisibility {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterInvisibility(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterInvisibility

// @f4 0x14105b590  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterLight {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterLight;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterLight(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterLight;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterLight

// @f4 0x14105b740  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterOffensive {

struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterOffensive(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterOffensive

// @f4 0x14105b8f0  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterParalyze {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterParalyze(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterParalyze

// @f4 0x14105baa0  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterReanimate {

struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterReanimate;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterReanimate(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterReanimate;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterReanimate

// @f4 0x14105bc50  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterRestore {

struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterRestore;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterRestore(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterRestore;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterRestore

// @f4 0x14105be00  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterScript {

struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterScript(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterScript

// @f4 0x14105bfb0  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterStagger {

struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterStagger;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterStagger(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterStagger;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterStagger

// @f4 0x14105c160  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterSummon {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterSummon(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterSummon

// @f4 0x14105c310  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterTargetEffect {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterTargetEffect(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterTargetEffect

// @f4 0x14105c4c0  game/ai/combat/CombatMagicCaster.cpp:173
namespace ns_CreateMagicItem_CombatMagicCasterWard {
struct CombatInventoryItemMagic {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
CombatInventoryItemMagic* CreateMagicItem_CombatMagicCasterWard(int aeType, void* apItem, float afScore)
{
    CombatInventoryItemMagic* result = 0;
    switch (aeType) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        CombatInventoryItemMagic* object = (CombatInventoryItemMagic*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm(object, apItem, afScore);
            object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterWard

// @f4 0x14105cae0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_MagicCastOnTarget {
// addr: 0x14105cae0
// src: public symbol name, PC_PDB_2019 0x14105cae0
// MagicTarget::ForEachActiveEffect with the functor that looks for an effect cast by a given spell

class MagicItem;

struct ActiveEffectList
{
    ActiveEffect** data;                              // 0x00
    char pad08[8];
    unsigned int size;                                          // 0x10
    char pad14[4];
    char cLock;                                                 // 0x18

    struct iterator
    {
        ActiveEffect** p;
        iterator(ActiveEffect** a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        ActiveEffect*& operator*() const { return *p; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }
};

struct MagicCastOnTarget
{
    void* pSpell;                                               // 0x00
    bool bFound;                                                // 0x08

    bool operator()(ActiveEffect* apEffect)
    {
        bFound = apEffect && apEffect->pSpell == pSpell;
        return bFound;
    }
};

class MagicTarget
{
public:
    virtual void v00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();  // 0x38

    void MagicTarget_ForEachActiveEffect_MagicCastOnTarget(MagicCastOnTarget& arFunc);
};

void MagicTarget::MagicTarget_ForEachActiveEffect_MagicCastOnTarget(MagicCastOnTarget& arFunc)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->cLock;
        for (ActiveEffectList::iterator it = pList->begin(), e = pList->end(); it != e; ++it)
        {
            if (arFunc(*it))
            {
                break;
            }
        }
        --pList->cLock;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_MagicCastOnTarget

// @f4 0x14105cb60  game/ai/Actor.h:3130
namespace ns_Actor_ForEachAttackState_lambda_86de5762 {
// src: PC_PDB_2019 0x14105cb60

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
};

// An object together with its (reference-counted) instance data.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// Passed as the functor's third argument for the empty instance (uninitialized data, set at run time).
extern unsigned int BGSEquipIndex_DEFAULT;

// The caller's functor: stops on the melee attack states 8-11 and 15-16, continues on any other.
struct MeleeAttackStateFunctor {
    BSContainer::ForEachResult operator()(ATTACK_STATE_ENUM aeState, const BGSObjectInstance& arInstance, unsigned int auiValue) const {
        if (static_cast<unsigned int>(aeState - 15) <= 1 || static_cast<unsigned int>(aeState - 8) <= 3) {
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// Per equipped item: refers to the found flag and the caller's functor.
struct AttackStateItemVisitor {
    bool& rbfoundMeleeAttackState;
    const MeleeAttackStateFunctor& rFunctor;
};

// Passed to the process's equipped-item walk; refers to the per-item visitor.
struct EquippedItemVisitor {
    AttackStateItemVisitor& rVisitor;
};


// AIProcess::ForEachEquippedItem for EquippedItemVisitor.
BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_766a347b(AIProcess* apProcess, unsigned char aucUnknown, const EquippedItemVisitor& arVisitor);


class ActorState {
public:
    virtual ~ActorState();

    unsigned int moveMode : 14;
    unsigned int flyState : 3;
    unsigned int lifeState : 4;
    unsigned int knockState : 4;
    unsigned int meleeAttackState : 3;
    unsigned int uiUnknownFlags1 : 4;
    unsigned int uiFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    BSContainer::ForEachResult ForEachAttackState(const MeleeAttackStateFunctor& arFunctor) const;

    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// Actor::ForEachAttackState<lambda>: walks the current process's equipped items with a visitor that refers to the
// functor; if the walk continued to the end, found no melee attack state and the actor has a melee attack state,
// calls the functor once more with that state and an empty object instance.
BSContainer::ForEachResult Actor::ForEachAttackState(const MeleeAttackStateFunctor& arFunctor) const {
    bool bfoundMeleeAttackState = false;
    AttackStateItemVisitor kItemVisitor = {bfoundMeleeAttackState, arFunctor};
    EquippedItemVisitor kVisitor = {kItemVisitor};
    BSContainer::ForEachResult eResult = AIProcess_ForEachEquippedItem_lambda_766a347b(pCurrentProcess, 0x2B, kVisitor);
    if (eResult == BSContainer::kContinue && !bfoundMeleeAttackState && meleeAttackState != ATTACK_STATE_NONE) {
        BGSObjectInstance kUnarmed(nullptr, nullptr);
        eResult = arFunctor(static_cast<ATTACK_STATE_ENUM>(meleeAttackState), kUnarmed, BGSEquipIndex_DEFAULT);
    }
    return eResult;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_86de5762

// @f4 0x14105cd10  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_07fe3788 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_766a347b(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_07fe3788(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_766a347b(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_07fe3788

// @f4 0x14105cd30  game/ai/ProcessLists.h:445
namespace ns_ProcessLists_ForEachLoadedActor_lambda_046db60e {
uint64_t CombatMagicCaster_lambda_046db60e_operator_call(uint64_t, uint64_t);
uint64_t BSTArray_ForEach_lambda_ac43a502(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

uint64_t ProcessLists_ForEachLoadedActor_lambda_046db60e(uint64_t self, uint64_t arFunctor)
{
    uint64_t outputValue1;
    const uint64_t value1 = pPlayer_2;
    const uint64_t callResult1 = CombatMagicCaster_lambda_046db60e_operator_call(arFunctor, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arFunctor;
    const uint64_t callResult2 = BSTArray_ForEach_lambda_ac43a502(self + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_ProcessLists_ForEachLoadedActor_lambda_046db60e

// @f4 0x14105cd80  game/ai/ProcessLists.h:445
namespace ns_ProcessLists_ForEachLoadedActor_lambda_3e443665 {
uint64_t CombatMagicCaster_lambda_3e443665_operator_call(uint64_t, uint64_t);
uint64_t BSTArray_ForEach_lambda_edb3efbe(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

uint64_t ProcessLists_ForEachLoadedActor_lambda_3e443665(uint64_t self, uint64_t arFunctor)
{
    uint64_t outputValue1;
    const uint64_t value1 = pPlayer_2;
    const uint64_t callResult1 = CombatMagicCaster_lambda_3e443665_operator_call(arFunctor, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arFunctor;
    const uint64_t callResult2 = BSTArray_ForEach_lambda_edb3efbe(self + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_ProcessLists_ForEachLoadedActor_lambda_3e443665

// @f4 0x14105cdd0  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_CheckForHostileCasterFunctor {
struct Actor;
struct Object2;
struct Object3;
struct MagicItem;
struct Object6;

struct Actor
{
    uint8_t pad0[0x3c8];
    unsigned char m3c8; // +0x3c8
    void ForEachMagicCaster(CheckForHostileCasterFunctor* apArg2);
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    MagicItem* m28; // +0x28
    int m30; // +0x30
};


struct MagicItem
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void vf78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vf82();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void vf94();
    virtual void vf95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual int GetDelivery();
    uint8_t pad8[0xa8];
    int iHostileCount; // +0xb0
};

struct Object6
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
};

Object6* MagicItem_GetAVEffect(void*);
float CombatUtilities_GetProjectileMaximumRange(void*, float);

void Actor::ForEachMagicCaster(CheckForHostileCasterFunctor* visitor)
{
    unsigned char cur;
    int cur2;
    Object2* cur3;
    void* value9;
    void* value8;
    void* value4;
    int result;
    Object6* result2;
    float result3;
    cur = 1;
    cur2 = 0;
    cur3 = (Object2*)&m3c8;
    do
    {
        if (cur == 0)
        {
            return;
        }
        value9 = cur3->m0;
        if (cur3->m0 != 0)
        {
            if (((unsigned int)(cur3->m0->m30 - 3)) > 1)
            {
                if (!(visitor->bCheckCharge != 0 && cur3->m0->m30 == 2))
                {
                    goto L_99;
                }
            }
            value8 = cur3->m0->m28;
            if (cur3->m0->m28 != 0 && cur3->m0->m28->iHostileCount > 0)
            {
                value4 = cur3->m0->m28;
                result = cur3->m0->m28->GetDelivery();
                if (result == 2)
                {
                    result2 = MagicItem_GetAVEffect(value4);
                    if (result2 != 0 && result2->me0 != 0)
                    {
                        result3 = CombatUtilities_GetProjectileMaximumRange(result2->me0, 0.0f);
                        if ((result3 * result3) > visitor->fDistanceSquared)
                        {
                            visitor->bHostileCaster = 1;
                        }
                    }
                }
                value8 = value4;
            }
            value9 = value8;
        }
        L_99: ;
        cur = (visitor->bHostileCaster == 0);
        cur2 = cur2 + 1;
        cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
    } while (((unsigned int)(cur2)) < 4);
}
}   // namespace ns_Actor_ForEachMagicCaster_CheckForHostileCasterFunctor

// @f4 0x14105cea0  bscore/BSTScatterTable.h:342
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_CombatMagicCaster(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}

// @f4 0x14105cf10  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatMagicEffectData {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_CombatMagicEffectData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_CombatMagicEffectData

// @f4 0x14105cfd0  game/ai/combat/CombatObject.h:47
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(void* apThis);

void CombatObjectT_Load_CombatInventoryItemMagic(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}

// @f4 0x14105d010  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_CombatMagicEffectData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatMagicEffectData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor

// @f4 0x14105d180  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_CombatMagicEffectData_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_CombatMagicEffectData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_CombatMagicEffectData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CombatMagicEffectData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_CombatMagicEffectData_BSTScatterTableKernel

// @f4 0x14105d210
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor {
struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterArmor_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterArmor_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor

// @f4 0x14105d2b0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor

// @f4 0x14105d350
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor

// @f4 0x14105d3f0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterCloak_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterCloak_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor

// @f4 0x14105d490
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor

// @f4 0x14105d530
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor

// @f4 0x14105d5d0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterLight_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterLight(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterLight(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterLight(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterLight(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterLight_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterLight(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterLight(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterLight(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterLight(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor

// @f4 0x14105d670
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor

// @f4 0x14105d710
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor

// @f4 0x14105d7b0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor

// @f4 0x14105d850
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterRestore_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterRestore_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor

// @f4 0x14105d8f0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterScript_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterScript(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterScript(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterScript(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterScript(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterScript_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterScript(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterScript(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterScript(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterScript(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor

// @f4 0x14105d990
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterStagger_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterStagger_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor

// @f4 0x14105da30
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterSummon_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterSummon_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor

// @f4 0x14105dad0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor

// @f4 0x14105db70
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemMagic;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemStaff;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemPotion;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemScroll;
extern void AutoRegisterCombatObject_CombatMagicCasterWard_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterWard(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterWard(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterWard(void* part);
extern void AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterWard(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterWard_ctor(object);
    AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterWard(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterWard(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterWard(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterWard(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemMagic;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemStaff;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemPotion;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_CombatInventoryItemScroll;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor

// @f4 0x14105dc10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterArmor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterArmor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14105dcd0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14105dd90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterChameleon();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterChameleon();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14105de50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterCloak();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterCloak();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14105df10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterDisarm();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterDisarm();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14105dfd0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
struct CombatFactoryEntry;
struct CombatFactoryInsertContext {};
struct CombatFactoryTable
{
    CombatFactoryEntry* GetEntries() const
    {
        const size_t entriesOffset = 0x3018;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<CombatFactoryEntry* const*>(fields + entriesOffset);
    }
};

struct CombatFactoryManager
{
    void* vtable;
    CombatFactoryTable factories;
};

struct InvisibilityFactory
{
    const void* vtable;

    InvisibilityFactory* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility();
};

extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility[];
extern const void* const AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility[];

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility();
CombatFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(CombatFactoryTable* table, CombatFactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, InvisibilityFactory* const* factory, CombatFactoryInsertContext* context);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(CombatFactoryTable* table);

inline uint32_t HashFactoryKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

InvisibilityFactory* InvisibilityFactory::AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility()
{
    const uint32_t factoryKey = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility();
    const uint32_t key = factoryKey;
    InvisibilityFactory* factory = this;
    vtable = AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
    CombatFactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->factories;
    const uint32_t hash = HashFactoryKey(factoryKey);
    CombatFactoryInsertContext context;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->GetEntries(), hash, &key, &factory, &context))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
    }
    vtable = AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14105e090  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterLight {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterLight;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterLight;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterLight();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterLight(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterLight();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterLight;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterLight;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14105e150  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterOffensive();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterOffensive();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14105e210  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterParalyze();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterParalyze();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14105e2d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterReanimate();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterReanimate();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14105e390  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterRestore();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterRestore();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14105e450  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterScript {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterScript();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterScript(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterScript();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14105e510  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterStagger();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterStagger();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14105e5d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterSummon();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterSummon();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14105e690  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x14105e750  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterWard {
extern char AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterWard();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterWard(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterWard();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x14105e810  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterArmor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterArmor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14105e8d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14105e990  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterChameleon();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterChameleon();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14105ea50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterCloak();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterCloak();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14105eb10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterDisarm();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterDisarm();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14105ebd0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x14105ec90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterLight {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterLight();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterLight(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterLight();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14105ed50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterOffensive();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterOffensive();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14105ee10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterParalyze();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterParalyze();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14105eed0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterReanimate();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterReanimate();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14105ef90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterRestore();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterRestore();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14105f050  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterScript {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterScript();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterScript(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterScript();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14105f110  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterStagger();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterStagger();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14105f1d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterSummon();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterSummon();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14105f290  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x14105f350  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterWard {
extern char AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterWard();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterWard(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterWard();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14105f410  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterArmor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterArmor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14105f4d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;

struct CombatObjectRegistration {
    void* vtable;
};

struct CombatFactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct CombatFactoryRegistry {
    void* field_0000;
    CombatFactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem();
CombatFactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(CombatFactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(CombatFactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   CombatObjectRegistration** owner, bool* inserted);

// Registers the object with the combat factory manager, retrying until the registration is accepted.
CombatObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(CombatObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    CombatObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
    CombatFactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14105f590  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterChameleon();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterChameleon();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14105f650  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterCloak();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterCloak();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14105f710  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterDisarm();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterDisarm();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14105f7d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x14105f890  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterLight {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterLight();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterLight(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterLight();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14105f950  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterOffensive();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterOffensive();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14105fa10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterParalyze();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterParalyze();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14105fad0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterReanimate();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterReanimate();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14105fb90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore {
class CombatInventoryItemScroll;
class CombatMagicCasterRestore;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterRestore();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
        uint32_t computedHash;
        BSCRC32_GenerateCRC_2(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(&table, table.entries, hash, &key, &factory, &replaced))
            BSTScatterTableBase_Rehash_CombatObjectBase_512(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> >::AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore()
{
    uint32_t type = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterRestore();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14105fc50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterScript {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterScript();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterScript(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterScript();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14105fd10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger {
class CombatInventoryItemScroll;
class CombatMagicCasterStagger;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterStagger();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
        uint32_t computedHash;
        BSCRC32_GenerateCRC_2(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(&table, table.entries, hash, &key, &factory, &replaced))
            BSTScatterTableBase_Rehash_CombatObjectBase_512(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> >::AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger()
{
    uint32_t type = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterStagger();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14105fdd0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterSummon();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterSummon();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14105fe90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x14105ff50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterWard {
extern char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterWard();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterWard(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterWard();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141060010  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterArmor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterArmor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x1410600d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x141060190  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
struct FactoryMapEntry {
    uint32_t key;
    uint32_t unk04;
    const void* value;
    FactoryMapEntry* next;
};

struct FactoryInsertHint {};

// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>::creators (a scatter table keyed by type id).
struct FactoryMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FactoryMapEntry* sentinel;
    FactoryMapEntry storage[512];
    FactoryMapEntry* entries;

    bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryMapEntry* table, uint32_t hash, const uint32_t& key, const void* const& value,
                       FactoryInsertHint& hint);
    void BSTScatterTableBase_Rehash_CombatObjectBase_512();
};

struct CombatObjectFactoryManager {
    void* vtable;
    FactoryMap creators;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterChameleon();
CombatObjectFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t value, uint32_t seed);

// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>, ...>
extern const void* AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon[];
// AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>>
extern const void* AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon[];

// Registers the chameleon staff caster creator under its type id with the combat object factory manager.
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterChameleon(const void** self)  // src: RTTI
{
    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterChameleon();
    uint32_t key = id;
    const void* value = self;
    *self = AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon;
    FactoryMap& map = BSTSingletonImplicit_QInstance_CombatObjectBase()->creators;
    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(map.entries, hash, key, value, hint))
        map.BSTScatterTableBase_Rehash_CombatObjectBase_512();
    *self = AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141060250  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterCloak();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterCloak();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141060310  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterDisarm();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterDisarm();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x1410603d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141060490  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterLight {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterLight();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterLight(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterLight();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141060550  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
struct FactoryEntry
{
    uint32_t key;
    const void* value;
    FactoryEntry* next;
};

struct FactoryInsertHint
{
};

// Creator map of BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>: inline storage for 512 entries.
struct FactoryMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    FactoryEntry* sentinel;
    FactoryEntry storage[512];
    FactoryEntry* entries;

    bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryEntry* table, uint32_t hash, const uint32_t& key, const void* const& value, FactoryInsertHint& hint);
    void BSTScatterTableBase_Rehash_CombatObjectBase_512();
};

struct FactoryManager
{
    const void* const* vtable;
    FactoryMap creators;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterOffensive();
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t value, uint32_t seed);

extern const void* AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive[];
extern const void* AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive[];

// Constructor of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>>:
// the AutoRegisterFactory base registers this creator under the combat object's type id.
// src: RTTI (the AutoRegisterFactory and AutoRegisterCombatObject vtables stored by this constructor)
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterOffensive(const void** self)
{
    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterOffensive();
    uint32_t key = id;
    const void* value = self;
    *self = AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
    FactoryMap& map = BSTSingletonImplicit_QInstance_CombatObjectBase()->creators;
    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(map.entries, hash, key, value, hint))
        map.BSTScatterTableBase_Rehash_CombatObjectBase_512();
    *self = AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141060610  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterParalyze();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterParalyze();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x1410606d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
class CombatInventoryItemStaff;
class CombatMagicCasterReanimate;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterReanimate();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
        uint32_t computedHash;
        BSCRC32_GenerateCRC_2(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(&table, table.entries, hash, &key, &factory, &replaced))
            BSTScatterTableBase_Rehash_CombatObjectBase_512(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> >::AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate()
{
    uint32_t type = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterReanimate();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141060790  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterRestore();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterRestore();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141060850  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterScript {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterScript();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterScript(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterScript();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x141060910  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterStagger();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterStagger();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x1410609d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterSummon();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterSummon();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141060a90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<Staff, CasterTargetEffect>, ...>, ...>
// and AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>>
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
extern const void* const AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;

// Combat object factory table: a fixed-size hash map of creators keyed by type id.
struct CombatObjectCreatorMap {
    uint8_t buckets[0x3018];
    void* sentinel;
};

unsigned int CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect();
void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(CombatObjectCreatorMap* map, void* sentinel, unsigned int hash, const unsigned int* key,
                   const void* const* creator, void* inserted);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(CombatObjectCreatorMap* map);

// src: RTTI AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff,
// CombatMagicCasterTargetEffect>> (constructor): registers the creator under its type id with the combat object
// factory manager, growing the table until the insert succeeds.
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterTargetEffect(const void** creator)
{
    unsigned int typeId = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect();
    unsigned int key = typeId;
    *creator = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
    const void* self = creator;
    CombatObjectCreatorMap* map =
        reinterpret_cast<CombatObjectCreatorMap*>(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8);
    unsigned int hashed;
    BSCRC32_GenerateCRC_2(&hashed, typeId, 0);
    unsigned int hash = hashed;
    char inserted;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(map, map->sentinel, hash, &key, &self, &inserted)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(map);
    }
    *creator = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x141060b50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterWard {
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;
extern char AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterWard();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterWard(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterWard();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141060c10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterArmor_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterArmor_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterArmor_vftable;
extern unsigned int CombatMagicCasterArmor_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterArmor_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterArmor_ctor(Registrant* object)
{
    if ((CombatMagicCasterArmor_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
        CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterArmor_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterArmor_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterArmor_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterArmor_ctor

// @f4 0x141060d00  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterBoundItem_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterBoundItem_vftable;
extern unsigned int CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterBoundItem_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor(Registrant* object)
{
    if ((CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
        CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterBoundItem_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterBoundItem_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterBoundItem_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor

// @f4 0x141060df0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterChameleon_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterChameleon_vftable;
extern unsigned int CombatMagicCasterChameleon_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterChameleon_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor(Registrant* object)
{
    if ((CombatMagicCasterChameleon_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
        CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterChameleon_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterChameleon_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterChameleon_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor

// @f4 0x141060ee0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterCloak_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterCloak_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterCloak_vftable;
extern unsigned int CombatMagicCasterCloak_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterCloak_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterCloak_ctor(Registrant* object)
{
    if ((CombatMagicCasterCloak_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
        CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterCloak_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterCloak_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterCloak_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterCloak_ctor

// @f4 0x141060fd0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterDisarm_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterDisarm_vftable;
extern unsigned int CombatMagicCasterDisarm_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterDisarm_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor(Registrant* object)
{
    if ((CombatMagicCasterDisarm_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
        CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterDisarm_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterDisarm_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterDisarm_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor

// @f4 0x1410610c0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterInvisibility_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterInvisibility_vftable;
extern unsigned int CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterInvisibility_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor(Registrant* object)
{
    if ((CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
        CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterInvisibility_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterInvisibility_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterInvisibility_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor

// @f4 0x1410611b0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterLight_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterLight_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterLight_vftable;
extern unsigned int CombatMagicCasterLight_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterLight_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterLight_ctor(Registrant* object)
{
    if ((CombatMagicCasterLight_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
        CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterLight_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterLight_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterLight_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterLight_ctor

// @f4 0x1410612a0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterOffensive_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterOffensive_vftable;
extern unsigned int CombatMagicCasterOffensive_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterOffensive_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor(Registrant* object)
{
    if ((CombatMagicCasterOffensive_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
        CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterOffensive_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterOffensive_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterOffensive_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor

// @f4 0x141061390  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterParalyze_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterParalyze_vftable;
extern unsigned int CombatMagicCasterParalyze_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterParalyze_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor(Registrant* object)
{
    if ((CombatMagicCasterParalyze_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
        CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterParalyze_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterParalyze_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterParalyze_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor

// @f4 0x141061480  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterReanimate_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterReanimate_vftable;
extern unsigned int CombatMagicCasterReanimate_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterReanimate_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor(Registrant* object)
{
    if ((CombatMagicCasterReanimate_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
        CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterReanimate_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterReanimate_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterReanimate_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor

// @f4 0x141061570  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterRestore_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterRestore_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterRestore_vftable;
extern unsigned int CombatMagicCasterRestore_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterRestore_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterRestore_ctor(Registrant* object)
{
    if ((CombatMagicCasterRestore_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
        CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterRestore_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterRestore_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterRestore_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterRestore_ctor

// @f4 0x141061660  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterScript_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterScript_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterScript_vftable;
extern unsigned int CombatMagicCasterScript_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterScript_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterScript_ctor(Registrant* object)
{
    if ((CombatMagicCasterScript_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
        CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterScript_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterScript_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterScript_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterScript_ctor

// @f4 0x141061750  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterStagger_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterStagger_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterStagger_vftable;
extern unsigned int CombatMagicCasterStagger_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterStagger_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterStagger_ctor(Registrant* object)
{
    if ((CombatMagicCasterStagger_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
        CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterStagger_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterStagger_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterStagger_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterStagger_ctor

// @f4 0x141061840  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterSummon_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterSummon_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterSummon_vftable;
extern unsigned int CombatMagicCasterSummon_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterSummon_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterSummon_ctor(Registrant* object)
{
    if ((CombatMagicCasterSummon_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
        CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterSummon_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterSummon_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterSummon_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterSummon_ctor

// @f4 0x141061930  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterTargetEffect_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterTargetEffect_vftable;
extern unsigned int CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterTargetEffect_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor(Registrant* object)
{
    if ((CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
        CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterTargetEffect_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterTargetEffect_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterTargetEffect_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor

// @f4 0x141061a20  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMagicCasterWard_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMagicCasterWard_CombatObjectBase;
extern char AutoRegisterCombatObject_CombatMagicCasterWard_vftable;
extern unsigned int CombatMagicCasterWard_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterWard_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterWard_ctor(Registrant* object)
{
    if ((CombatMagicCasterWard_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
        CombatMagicCasterWard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterWard_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMagicCasterWard_CombatObjectBase;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterWard_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterWard_ctor

// @f4 0x141061b10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x141061b60  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
struct RegisteredCreator
{
    const void* vtable;

    void Register(const uint32_t& type);
    RegisteredCreator* AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(const uint32_t& type);
};

struct CreatorTable;
struct FactoryManager
{
    void* vtable;
    CreatorTable* Table() { return reinterpret_cast<CreatorTable*>(this + 1); }
};

extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem[];
extern const void* const AutoRegisterCreator_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem[];
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorTable* table, const uint32_t& type, RegisteredCreator* const& creator);

inline void RegisteredCreator::Register(const uint32_t& type)
{
    vtable = AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
    RegisteredCreator* creator = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->Table(), type, creator);
}

RegisteredCreator* RegisteredCreator::AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(const uint32_t& arIdentifier)
{
    Register(arIdentifier);
    vtable = AutoRegisterCreator_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x141061bb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x141061c00  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x141061c50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x141061ca0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141061cf0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterLight {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141061d40  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141061d90  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x141061de0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141061e30  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore[];
extern const void* const AutoRegisterCreator_vftable_CombatMagicCasterRestore[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCasterRestore(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatMagicCasterRestore(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatMagicCasterRestore;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141061e80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x141061ed0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141061f20  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141061f70  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x141061fc0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141062010  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x141062060  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x1410620b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141062100  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak[];
extern const void* const AutoRegisterCreator_vftable_CombatMagicCasterCloak[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCasterCloak(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatMagicCasterCloak(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatMagicCasterCloak;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141062150  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x1410621a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x1410621f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterLight {
struct CreatorDispatch;
extern const CreatorDispatch AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
extern const CreatorDispatch AutoRegisterCreator_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;

struct Creator
{
    const CreatorDispatch* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    const void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorTable* table, const uint32_t& type, Creator* const& creator);

Creator* AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterLight(Creator* factory, const uint32_t& arIdentifier)
{
    factory->dispatch = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
    Creator* creator = factory;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->Table(), arIdentifier, creator);
    factory->dispatch = &AutoRegisterCreator_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
    return factory;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141062240  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
struct CreatorDispatch;
extern const CreatorDispatch AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
extern const CreatorDispatch AutoRegisterCreator_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;

struct Creator
{
    const CreatorDispatch* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    const void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorTable* table, const uint32_t& type, Creator* const& creator);

Creator* AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive(Creator* factory, const uint32_t& arIdentifier)
{
    factory->dispatch = &AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
    Creator* creator = factory;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->Table(), arIdentifier, creator);
    factory->dispatch = &AutoRegisterCreator_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
    return factory;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141062290  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze[];
extern const void* const AutoRegisterCreator_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x1410622e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141062330  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141062380  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x1410623d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141062420  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141062470  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x1410624c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141062510  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x141062560  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem[];
extern const void* const AutoRegisterCreator_vftable_CombatInventoryItemScroll[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatInventoryItemScroll;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x1410625b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141062600  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141062650  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x1410626a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x1410626f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterLight {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141062740  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
class CombatInventoryItemScroll;
class CombatMagicCasterOffensive;


template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive(const uint32_t& key);
};

typedef CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive> OffensiveScroll;
typedef AutoRegisterCreator<OffensiveScroll, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    OffensiveScrollCreator;

template <>
OffensiveScrollCreator* OffensiveScrollCreator::AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive(const uint32_t& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x141062790  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x1410627e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141062830  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141062880  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x1410628d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141062920  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141062970  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x1410629c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141062a10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x141062a60  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x141062ab0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141062b00  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141062b50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x141062ba0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemStaff;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141062bf0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterLight {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemStaff;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141062c40  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
// vftables bound by address (checker compares resolved addresses).
extern char AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
extern char AutoRegisterCreator_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;

// Stand-in owner (Q5 flagged until include/ has the class).
class Owner {
public:
    void* vtbl;
};

extern void* BSTSingletonImplicit_QInstance_CombatObjectBase(Owner*);
extern void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void*, void*, Owner**);

Owner* AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive(Owner* self, void* arIdentifier)
{
    self->vtbl = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
    Owner* tmp = self;
    void* r = BSTSingletonImplicit_QInstance_CombatObjectBase(self);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512((char*)r + 8, arIdentifier, &tmp);
    self->vtbl = &AutoRegisterCreator_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141062c90  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze[];
extern const void* const AutoRegisterCreator_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x141062ce0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141062d30  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141062d80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x141062dd0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x141062e20  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141062e70  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x141062ec0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141062f10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterArmor_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterArmor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterArmor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterArmor_CombatObjectBase

// @f4 0x141062f60  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterBoundItem_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterBoundItem, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterBoundItem, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterBoundItem_CombatObjectBase

// @f4 0x141062fb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterChameleon_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterChameleon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterChameleon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterChameleon_CombatObjectBase

// @f4 0x141063000  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterCloak_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterCloak, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterCloak, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterCloak_CombatObjectBase

// @f4 0x141063050  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterDisarm_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterDisarm, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterDisarm, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterDisarm_CombatObjectBase

// @f4 0x1410630a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterInvisibility_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterInvisibility, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterInvisibility, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterInvisibility_CombatObjectBase

// @f4 0x1410630f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterLight_CombatObjectBase {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatMagicCasterLight_CombatObjectBase[];
extern const void* const AutoRegisterCreator_vftable_CombatMagicCasterLight_CombatObjectBase[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCasterLight_CombatObjectBase(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatMagicCasterLight_CombatObjectBase(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatMagicCasterLight_CombatObjectBase;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatMagicCasterLight_CombatObjectBase;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterLight_CombatObjectBase

// @f4 0x141063140  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterOffensive_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterOffensive, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterOffensive, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterOffensive_CombatObjectBase

// @f4 0x141063190  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterParalyze_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterParalyze, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterParalyze, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterParalyze_CombatObjectBase

// @f4 0x1410631e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterReanimate_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterReanimate, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterReanimate, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterReanimate_CombatObjectBase

// @f4 0x141063230  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterRestore_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterRestore, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterRestore, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterRestore_CombatObjectBase

// @f4 0x141063280  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterScript_CombatObjectBase {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatMagicCasterScript_CombatObjectBase[];
extern const void* const AutoRegisterCreator_vftable_CombatMagicCasterScript[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCasterScript(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatMagicCasterScript(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatMagicCasterScript_CombatObjectBase;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatMagicCasterScript;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterScript_CombatObjectBase

// @f4 0x1410632d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterStagger_CombatObjectBase {

class CombatMagicCasterStagger;


template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCasterStagger(const uint32_t& key);
};

typedef AutoRegisterCreator<CombatMagicCasterStagger, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    StaggerCasterCreator;

template <>
StaggerCasterCreator* StaggerCasterCreator::AutoRegisterCreator_ctor_CombatMagicCasterStagger(const uint32_t& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterStagger_CombatObjectBase

// @f4 0x141063320  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterSummon_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterSummon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterSummon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterSummon_CombatObjectBase

// @f4 0x141063370  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterTargetEffect_CombatObjectBase {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatMagicCasterTargetEffect_CombatObjectBase[];
extern const void* const AutoRegisterCreator_vftable_CombatMagicCasterTargetEffect[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCasterTargetEffect(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatMagicCasterTargetEffect(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatMagicCasterTargetEffect_CombatObjectBase;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatMagicCasterTargetEffect;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterTargetEffect_CombatObjectBase

// @f4 0x1410633c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterWard_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterWard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterWard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCasterWard_CombatObjectBase

// @f4 0x141063410  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor {
extern const void* AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor[];

struct FactoryMap
{
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const uint32_t& key, const void* const& creator);
};

struct FactoryManager
{
    const void* const* vtable;  // 00
    FactoryMap creators;        // 08
};

FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>,
// CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> constructor: registers the
// creator with the combat object factory manager under its type id.
const void** AutoRegisterFactory_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterArmor(
    const void** self, const uint32_t& aIdentifier)  // src: RTTI
{
    *self = AutoRegisterFactory_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;
    const void* creator = self;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(aIdentifier, creator);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x141063460  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x1410634b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
class CombatInventoryItemMagic;
class CombatMagicCasterChameleon;


// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon(const uint32_t& key);
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    ChameleonCreator;

// Constructs the creator for chameleon magic items and registers it under key.
template <>
ChameleonCreator* ChameleonCreator::AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon(const uint32_t& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x141063500  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x141063550  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x1410635a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x1410635f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterLight {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141063640  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141063690  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze {
class CombatInventoryItemMagic;
class CombatMagicCasterParalyze;


// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCasterParalyze(const uint32_t& key);
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    ParalyzeCreator;

// Constructs the creator for paralyze magic items and registers it under key.
template <>
ParalyzeCreator* ParalyzeCreator::AutoRegisterFactory_ctor_CombatMagicCasterParalyze(const uint32_t& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x1410636e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141063730  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141063780  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x1410637d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141063820  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141063870  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x1410638c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141063910  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x141063960  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x1410639b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141063a00  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141063a50  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x141063aa0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141063af0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterLight {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141063b40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141063b90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x141063be0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141063c30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141063c80  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141063cd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141063d20  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon {
class CombatObjectBase;
class CombatInventoryItemPotion;
class CombatMagicCasterSummon;

// src: RTTI
template <class Item, class Caster>
class CombatInventoryItemMagicT;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap creators; // 0x08
};

BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>* BSTSingletonImplicit_QInstance_CombatObjectBase();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& id);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>,
                            BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > PotionSummonCreator;

void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorMap* creators, const uint32_t& id, PotionSummonCreator** creator);

// Registers this creator with the combat object factory under the given id.
template <>
PotionSummonCreator::AutoRegisterFactory(const uint32_t& id)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&BSTSingletonImplicit_QInstance_CombatObjectBase()->creators, id, &self);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141063d70  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x141063dc0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141063e10  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x141063e60  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x141063eb0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141063f00  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141063f50  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x141063fa0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141063ff0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterLight {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141064040  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x141064090  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x1410640e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141064130  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141064180  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x1410641d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger {
class CombatInventoryItemScroll;
class CombatMagicCasterStagger;
class CombatObjectBase;

// src: RTTI
template <class Item, class Caster>
class CombatInventoryItemMagicT;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t   unk00;
    CreatorMap creators; // 0x08
};

BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>* BSTSingletonImplicit_QInstance_CombatObjectBase();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& id);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>,
                            BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > ScrollStaggerCreator;

void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorMap* creators, const uint32_t& id, ScrollStaggerCreator** creator);

// Registers this creator with the combat object factory under the given id.
template <>
ScrollStaggerCreator::AutoRegisterFactory(const uint32_t& id)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&BSTSingletonImplicit_QInstance_CombatObjectBase()->creators, id, &self);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141064220  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141064270  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
// Vtable pointer in .rdata  // src: PDB 1.10.155
extern const unsigned char AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect[];

// BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterFactory<BSTDerivedCreator<...>,...>  // src: PDB 1.10.155
struct AutoRegisterFactory
{
    void* vftable;           // +0
};

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase(void);  // src: PDB 1.10.155 - QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* table, uint32_t* id, AutoRegisterFactory** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterTargetEffect>,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_CombatInventoryItemScroll(AutoRegisterFactory* thisObj, uint32_t* aIdentifier)
{
    thisObj->vftable = (void*)&AutoRegisterFactory_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
    AutoRegisterFactory* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&instance->factories, aIdentifier, &registeredCreator);

    return thisObj;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x1410642c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141064310  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x141064360  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x1410643b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141064400  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_CombatInventoryItemStaff(RegisterObject *self, void *aIdentifier)
{
    self->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&BSTSingletonImplicit_QInstance_CombatObjectBase()->unk008, aIdentifier, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141064450  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x1410644a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x1410644f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterLight {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141064540  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141064590  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x1410645e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141064630  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141064680  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterScript {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x1410646d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x141064720  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141064770  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x1410647c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterWard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141064810  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterArmor_CombatObjectBase {
class CombatMagicCasterArmor;


template <class Key, class Base, unsigned int Size>
class BSTCreateFactoryManager {
};

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    virtual ~AutoRegisterFactory();
    virtual void registered(const Manager* manager);
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>,
                            BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> FactoryRecord;

void* BSTSingletonImplicit_QInstance_CombatObjectBase(void* self);
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* slot, void* factory, void** outSlot);

// CandA: explicit qualified constructor call (extension form), no new-expression.
void* AutoRegisterFactory_ctor_CombatMagicCasterArmor(FactoryRecord* self, void* aIdentifier)
{
    self->AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>,
                              BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::
        AutoRegisterFactory();

    void* saved = self;
    void* result = BSTSingletonImplicit_QInstance_CombatObjectBase(self);

    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(result) + 8, aIdentifier, &saved);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterArmor_CombatObjectBase

// @f4 0x141064860  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterBoundItem_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterBoundItem_CombatObjectBase

// @f4 0x1410648b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterChameleon_CombatObjectBase {
// Vtable pointer in .rdata  // src: PDB 1.10.155
extern const unsigned char AutoRegisterFactory_vftable_CombatMagicCasterChameleon_CombatObjectBase[];

// BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterFactory<BSTDerivedCreator<...>,...>  // src: PDB 1.10.155
struct AutoRegisterFactory
{
    void* vftable;           // +0
};

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase(void);  // src: PDB 1.10.155 - QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* table, uint32_t* id, AutoRegisterFactory** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCasterChameleon_CombatObjectBase(AutoRegisterFactory* thisObj, uint32_t* aIdentifier)
{
    thisObj->vftable = (void*)&AutoRegisterFactory_vftable_CombatMagicCasterChameleon_CombatObjectBase;
    AutoRegisterFactory* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&instance->factories, aIdentifier, &registeredCreator);

    return thisObj;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterChameleon_CombatObjectBase

// @f4 0x141064900  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterCloak_CombatObjectBase {
// Vtable pointer in .rdata  // src: PDB 1.10.155
extern const unsigned char AutoRegisterFactory_vftable_CombatMagicCasterCloak_CombatObjectBase[];

// BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterFactory<BSTDerivedCreator<...>,...>  // src: PDB 1.10.155
struct AutoRegisterFactory
{
    void* vftable;           // +0
};

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase(void);  // src: PDB 1.10.155 - QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* table, uint32_t* id, AutoRegisterFactory** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCasterCloak_CombatObjectBase(AutoRegisterFactory* thisObj, uint32_t* aIdentifier)
{
    thisObj->vftable = (void*)&AutoRegisterFactory_vftable_CombatMagicCasterCloak_CombatObjectBase;
    AutoRegisterFactory* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&instance->factories, aIdentifier, &registeredCreator);

    return thisObj;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterCloak_CombatObjectBase

// @f4 0x141064950  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterDisarm_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterDisarm_CombatObjectBase

// @f4 0x1410649a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterInvisibility_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterInvisibility_CombatObjectBase

// @f4 0x1410649f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterLight_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterLight_CombatObjectBase

// @f4 0x141064a40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterOffensive_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterOffensive_CombatObjectBase

// @f4 0x141064a90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterParalyze_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterParalyze_CombatObjectBase

// @f4 0x141064ae0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterReanimate_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterReanimate_CombatObjectBase

// @f4 0x141064b30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterRestore_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterRestore_CombatObjectBase

// @f4 0x141064b80  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterScript_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterScript_CombatObjectBase

// @f4 0x141064bd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterStagger_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterStagger_CombatObjectBase

// @f4 0x141064c20  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterSummon_CombatObjectBase {
// Factory registration record for CombatMagicCasterSummon objects.
// The vtable pointer sits at offset 0; the registry table is reached through BSTSingletonImplicit_QInstance_CombatObjectBase.
struct AutoRegisterFactoryCombatMagicCasterSummon {
    void* vtable;
};

struct CombatFactoryRegistry {
    void* reserved;
    void* table;
};

struct BSFixedString;

extern char AutoRegisterFactory_vftable_CombatMagicCasterSummon_CombatObjectBase[];

CombatFactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase(AutoRegisterFactoryCombatMagicCasterSummon* self);
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* table, BSFixedString* name, AutoRegisterFactoryCombatMagicCasterSummon** owner);

AutoRegisterFactoryCombatMagicCasterSummon* AutoRegisterFactory_ctor_CombatMagicCasterSummon(AutoRegisterFactoryCombatMagicCasterSummon* self,
                                                           BSFixedString* aIdentifier)
{
    self->vtable = AutoRegisterFactory_vftable_CombatMagicCasterSummon_CombatObjectBase;
    AutoRegisterFactoryCombatMagicCasterSummon* owner = self;
    CombatFactoryRegistry* registry = BSTSingletonImplicit_QInstance_CombatObjectBase(self);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&registry->table, aIdentifier, &owner);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterSummon_CombatObjectBase

// @f4 0x141064c70  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterTargetEffect_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterTargetEffect_CombatObjectBase

// @f4 0x141064cc0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterWard_CombatObjectBase {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCasterWard_CombatObjectBase

// @f4 0x141065360
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterArmor;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor_CombatMagicCaster

// @f4 0x1410653c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor_TESForm {
// Base constructor of the object.
void CombatInventoryItemMagic_ctor_TESForm(ConstructedObject* object);

extern const char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor_TESForm(ConstructedObject* object)
{
    CombatInventoryItemMagic_ctor_TESForm(object);
    object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterArmor;
    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor_TESForm

// @f4 0x141065460
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster

// @f4 0x1410654c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem_TESForm

// @f4 0x141065560
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_3 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_3

// @f4 0x1410655c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterChameleon;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon_TESForm

// @f4 0x141065660
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_CombatMagicCaster

// @f4 0x1410656c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_TESForm

// @f4 0x141065760
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_CombatMagicCaster

// @f4 0x1410657c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_TESForm

// @f4 0x141065860
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_5 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_5

// @f4 0x1410658c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility_TESForm

// @f4 0x141065960
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterLight;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_CombatMagicCaster

// @f4 0x1410659c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterLight[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterLight;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_TESForm

// @f4 0x141065a60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_7 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterOffensive;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_7

// @f4 0x141065ac0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive_TESForm

// @f4 0x141065b60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_9 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterParalyze;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_9

// @f4 0x141065bc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze_TESForm

// @f4 0x141065c60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_11 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterReanimate;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_11

// @f4 0x141065cc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterReanimate;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate_TESForm

// @f4 0x141065d60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterRestore;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_CombatMagicCaster

// @f4 0x141065dc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_TESForm

// @f4 0x141065e60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterScript;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_CombatMagicCaster

// @f4 0x141065ec0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_TESForm {
struct ItemForm;
struct CombatInventoryItemMagic
{
    const void* const* dispatch;

    CombatInventoryItemMagic* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_TESForm(ItemForm* form, float score);
};

extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterScript[];
CombatInventoryItemMagic* CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItemMagic* item, ItemForm* form, float score);

CombatInventoryItemMagic* CombatInventoryItemMagic::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_TESForm(ItemForm* apItem, float afScore)
{
    CombatInventoryItemMagic_ctor_TESForm(this, apItem, afScore);
    dispatch = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_TESForm

// @f4 0x141065f60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterStagger;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_CombatMagicCaster

// @f4 0x141065fc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_TESForm {
class TESForm;

extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger[];

struct CombatInventoryItemMagicStagger;

void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItemMagicStagger* item, TESForm* form, float value);

struct CombatInventoryItemMagicStagger {
    const void* const* vtable;

    CombatInventoryItemMagicStagger* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_TESForm(TESForm* form, float value);
};

// Constructs the magic inventory item base from the form and value, then installs the
// CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger> vtable.
CombatInventoryItemMagicStagger* CombatInventoryItemMagicStagger::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_TESForm(TESForm* apItem, float afScore)
{
    CombatInventoryItemMagic_ctor_TESForm(this, apItem, afScore);
    vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_TESForm

// @f4 0x141066060
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterSummon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_CombatMagicCaster

// @f4 0x1410660c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_TESForm

// @f4 0x141066160
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_13 {
// Two-phase vtable via the DAT address form (claim 155/178/192 rule).
extern char CombatInventoryItemMagic_vftable;      // ??_7CombatInventoryItemMagic@@6B@
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;      // ??_7?$CombatInventoryItemMagicT@...TargetEffect@@@@6B@

extern void CombatInventoryItem_ctor(void*, void*);

// Source of the five-field tail copy: same pack(4) layout as the target.
#pragma pack(push, 4)
struct Src194 {
    char pad1[0x38];        // Q4 debt (0x00-0x37)
    uint64_t f38;           // +0x38
    uint32_t f40;           // +0x40
    uint32_t f44;           // +0x44
    uint32_t f48;           // +0x48
    uint64_t f4c;           // +0x4c unaligned qword (pack 4)
};

// Stand-in (Q5 flagged until include/ has the class): explicit vtbl member,
// manual stores because CombatInventoryItemMagicT_ctor_CombatMagicCaster is not a name-matched ctor (claim 174).
struct Cls {
    void* vtbl;             // +0x00 (VT1, then overwritten with VT2)
    char pad1[0x30];        // Q4 debt (0x08-0x37)
    uint64_t f38;           // +0x38
    uint32_t f40;           // +0x40
    uint32_t f44;           // +0x44
    uint32_t f48;           // +0x48
    uint64_t f4c;           // +0x4c unaligned qword (pack 4)

    Cls* CombatInventoryItemMagicT_ctor_CombatMagicCaster(Src194* src);
};
#pragma pack(pop)

Cls* Cls::CombatInventoryItemMagicT_ctor_CombatMagicCaster(Src194* src)
{
    CombatInventoryItem_ctor(this, src);
    vtbl = &CombatInventoryItemMagic_vftable;
    f38 = src->f38;
    f40 = src->f40;
    f44 = src->f44;
    f48 = src->f48;
    f4c = src->f4c;
    vtbl = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_13

// @f4 0x1410661c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_TESForm {
extern "C" void CombatInventoryItemMagic_ctor_TESForm(void* a1);

class CombatInventoryItemMagic {};
class CombatMagicCasterTargetEffect {};

template<class A, class B>
class CombatInventoryItemMagicT {
public:
    CombatInventoryItemMagicT() {}
    virtual void FUN_vtable_anchor() {}
};

typedef CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect> ItemT;

ItemT* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_TESForm(ItemT* self)
{
    CombatInventoryItemMagic_ctor_TESForm(self);
    self->CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT();
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_TESForm

// @f4 0x141066260
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_CombatMagicCaster

// @f4 0x1410662c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_TESForm

// @f4 0x1410662f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_CombatMagicCaster_2 {
struct ItemForm;
struct ItemInstanceData;

struct BGSObjectInstance
{
    ItemForm* pObject;
    ItemInstanceData* spInstanceData;
};

struct CastTiming
{
    float elapsed;
    float remaining;

    CastTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(0), state(0) {}
};

struct WardInventoryItem
{
    const void* dispatch;
    uint32_t references;
    BGSObjectInstance instance;
    InventorySelection selection;
    uint8_t magicItemState[0x14];
    CastTiming timing;

    WardInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard();
};

extern const void* const NiRefObject_vftable[];
extern const void* const CombatInventoryItem_vftable[];
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard[];
extern long NiRefObject_ms_uiObjects;

BGSObjectInstance* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

WardInventoryItem* WardInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard()
{
    dispatch = NiRefObject_vftable;
    references = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    dispatch = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    timing.CastTiming::CastTiming();
    dispatch = CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard_CombatMagicCaster_2

// @f4 0x141066360
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_CombatMagicCaster {
struct MagicItem;
struct InventoryRecord;
struct InventoryExtraData;

struct CombatInventoryItem
{
    const void* vtable;
    int32_t references;
    InventoryRecord* item;
    InventoryExtraData* extraData;
    uint32_t count;
    uint32_t flags;
    BGSEquipSlot* equippedInstance;
    uint64_t instanceState;
};


struct CombatInventoryItemMagic
{
    CombatInventoryItem inventoryItem;
    MagicItem* magic;
    uint32_t category;
    uint32_t castingState;
    uint32_t effectState;
    CombatRange use;
};

extern const void* CombatInventoryItemMagic_vftable[];
extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor[];
CombatInventoryItem* CombatInventoryItem_ctor(CombatInventoryItem* item, const CombatInventoryItem* source);

CombatInventoryItemMagic* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_CombatMagicCaster(CombatInventoryItemMagic* item, const CombatInventoryItemMagic* source)
{
    CombatInventoryItem_ctor(&item->inventoryItem, &source->inventoryItem);
    item->inventoryItem.vtable = CombatInventoryItemMagic_vftable;
    item->magic = source->magic;
    item->category = source->category;
    item->castingState = source->castingState;
    item->effectState = source->effectState;
    item->use = source->use;
    item->inventoryItem.vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
    return item;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_CombatMagicCaster

// @f4 0x1410663c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_TESForm

// @f4 0x141066460
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_15 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_15

// @f4 0x1410664c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem_TESForm

// @f4 0x141066560
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_17 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_17

// @f4 0x1410665c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon_TESForm

// @f4 0x141066660
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_CombatMagicCaster

// @f4 0x1410666c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_TESForm

// @f4 0x141066760
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_CombatMagicCaster

// @f4 0x1410667c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_TESForm

// @f4 0x141066860
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_19 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_19

// @f4 0x1410668c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility_TESForm

// @f4 0x141066960
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterLight;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_CombatMagicCaster

// @f4 0x1410669c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterLight[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_TESForm

// @f4 0x141066a60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_21 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterOffensive;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_21

// @f4 0x141066ac0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive_TESForm

// @f4 0x141066b60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_23 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterParalyze;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_23

// @f4 0x141066bc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze_TESForm

// @f4 0x141066c60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_25 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterReanimate;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_25

// @f4 0x141066cc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate_TESForm

// @f4 0x141066d60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_27 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterRestore;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_27

// @f4 0x141066dc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore_TESForm

// @f4 0x141066e60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterScript;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_CombatMagicCaster

// @f4 0x141066ec0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_TESForm

// @f4 0x141066ef0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_CombatMagicCaster_2 {
extern long NiRefObject_ms_uiObjects;
extern "C" void BGSObjectInstance_ctor_TESForm(void* obj, uint32_t a, uint32_t b);

extern void* NiRefObject_vftable[];
extern void* CombatInventoryItem_vftable[];
extern void* CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript[];

struct MagicItem {
    void** vtable;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint32_t ObjectTemplate_ItemA_iSize;
    uint32_t unk4c;
    uint32_t unk50;
};

MagicItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript(MagicItem* self)
{
    self->vtable = NiRefObject_vftable;
    self->refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    (&self->unk4c)[0] = 0;
    self->unk50 = 0;
    (&self->vtable)[0] = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript_CombatMagicCaster_2

// @f4 0x141066f60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_29 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterStagger;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_29

// @f4 0x141066fc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger_TESForm

// @f4 0x141067060
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterSummon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon_CombatMagicCaster

// @f4 0x1410670c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon_TESForm {
struct Potion;

struct SummonPotionItem
{
    const void* vtable;
};

extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon[];
void CombatInventoryItemMagic_ctor_TESForm(SummonPotionItem* item, Potion* potion, float score);

SummonPotionItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon_TESForm(SummonPotionItem* item, Potion* apItem, float afScore)
{
    CombatInventoryItemMagic_ctor_TESForm(item, apItem, afScore);
    item->vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;
    return item;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon_TESForm

// @f4 0x141067160
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_31 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterTargetEffect;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_31

// @f4 0x1410671c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect_TESForm

// @f4 0x141067260
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_CombatMagicCaster

// @f4 0x1410672c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterWard[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_TESForm

// @f4 0x141067360
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterArmor;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor_CombatMagicCaster

// @f4 0x1410673c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor_TESForm {
// The constructor of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>:
// builds its base part, then sets its own vtable.  src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x14104ffe0, which also sets the base's vtable) has no bound name
// yet, so this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { CombatInventoryItemMagic_ctor_TESForm(); }
    virtual ~Base();

    void CombatInventoryItemMagic_ctor_TESForm();  // the base part's constructor body
};

class CombatInventoryItemScroll;    // src: RTTI
class CombatMagicCasterArmor;  // src: RTTI

// src: RTTI (class and template arguments from the vtable's name)
template <class A, class B>
class CombatInventoryItemMagicT : public Base {
public:
    CombatInventoryItemMagicT();
    virtual ~CombatInventoryItemMagicT();
};

template <class A, class B>
CombatInventoryItemMagicT<A, B>::CombatInventoryItemMagicT()
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>::CombatInventoryItemMagicT();
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor_TESForm

// @f4 0x1410673f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor_CombatMagicCaster_2 {
extern long NiRefObject_ms_uiObjects;
extern "C" void BGSObjectInstance_ctor_TESForm(void* obj, uint32_t a, uint32_t b);

extern void* NiRefObject_vftable[];
extern void* CombatInventoryItem_vftable[];
extern void* CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor[];

struct MagicItem {
    void** vtable;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint32_t ObjectTemplate_ItemA_iSize;
    uint32_t unk4c;
    uint32_t unk50;
};

MagicItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor(MagicItem* self)
{
    self->vtable = NiRefObject_vftable;
    self->refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    (&self->unk4c)[0] = 0;
    self->unk50 = 0;
    (&self->vtable)[0] = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor_CombatMagicCaster_2

// @f4 0x141067460
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_33 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_33

// @f4 0x1410674c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem_TESForm

// @f4 0x141067560
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_35 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_35

// @f4 0x1410675c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon_TESForm {
struct SpellScroll;

struct ChameleonScrollItem
{
    const void* vtable;
};

extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon[];
void CombatInventoryItemMagic_ctor_TESForm(ChameleonScrollItem* item, SpellScroll* scroll, float score);

ChameleonScrollItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon_TESForm(ChameleonScrollItem* item, SpellScroll* apItem, float afScore)
{
    CombatInventoryItemMagic_ctor_TESForm(item, apItem, afScore);
    item->vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;
    return item;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon_TESForm

// @f4 0x141067660
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_CombatMagicCaster

// @f4 0x1410676c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_TESForm

// @f4 0x1410676f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_CombatMagicCaster_2 {
struct ItemForm;
struct ItemInstanceData;


struct CloakTiming
{
    float elapsed;
    float remaining;

    CloakTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(nullptr), state(0) {}
};

struct CloakScrollItem
{
    const void* dispatch;
    uint32_t references;
    BGSObjectInstance instance;
    InventorySelection selection;

    CloakTiming& GetCloakTiming()
    {
        const size_t cloakTimingOffset = 0x4c;
        return *reinterpret_cast<CloakTiming*>(reinterpret_cast<char*>(this) + cloakTimingOffset);
    }

    CloakScrollItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak();
};

extern const void* NiRefObject_vftable[];
extern const void* CombatInventoryItem_vftable[];
extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak[];
extern long NiRefObject_ms_uiObjects;
BGSObjectInstance* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

CloakScrollItem* CloakScrollItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak()
{
    dispatch = NiRefObject_vftable;
    references = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    dispatch = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    GetCloakTiming().CloakTiming::CloakTiming();
    dispatch = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak_CombatMagicCaster_2

// @f4 0x141067760
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_CombatMagicCaster

// @f4 0x1410677c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_TESForm

// @f4 0x141067860
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_37 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_37

// @f4 0x1410678c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility_TESForm

// @f4 0x141067960
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_CombatMagicCaster {

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatInventoryItem (src: RTTI); its copy constructor is CombatInventoryItem_ctor.
class CombatInventoryItem_ctor_
{
public:
    CombatInventoryItem_ctor_(const CombatInventoryItem_ctor_& other) throw();
    virtual ~CombatInventoryItem_ctor_();

    char pad08[0x38 - 0x8];
};


// src: RTTI (vtable ??_7CombatInventoryItemMagic@@6B@)
class CombatInventoryItemMagic : public CombatInventoryItem_ctor_
{
public:
    virtual ~CombatInventoryItemMagic();

    EffectItem* spell;                    // 0x38
    uint32_t value40;               // 0x40
    uint32_t value44;               // 0x44
    uint32_t value48;               // 0x48
    CombatRange pair; // 0x4C
};

// src: RTTI (class name)
class CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterLight;

// src: RTTI (vtable ??_7?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@6B@)
template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw();
    virtual ~CombatInventoryItemMagicT();
};

// Copy constructor of the light-caster scroll item.
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw()
    : CombatInventoryItemScroll(other)
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_CombatMagicCaster
