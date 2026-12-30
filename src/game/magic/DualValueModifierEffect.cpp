// Functions of game/magic/DualValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "Actor.h"
#include "types/EffectItem.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c5c9a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DualValueModifierEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DualValueModifierEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DualValueModifierEffect_lambda_3917b636_operator_call

// @f4 0x140c5c9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DualValueModifierEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DualValueModifierEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DualValueModifierEffect_lambda_4b841932_operator_call

// @f4 0x140c5ca40  game/magic/DualValueModifierEffect.cpp:42
namespace ns_DualValueModifierEffect_ctor {
// src: PDB 1.10.155
struct MagicItem;
struct ActorValueInfo;

// src: PDB 1.10.155
struct EffectSetting {
    char pad0[0xcc];
    float fSecondaryAVWeight;                 // 0xcc
    char pad1[0x28];                          // 0xd0..
    const ActorValueInfo* pSecondaryAV;       // 0xf8
};

// ValueModifierEffect ctor.  src: PDB 1.10.155
extern void ValueModifierEffect_ctor(void* self, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
// ActiveEffect::QEffectSetting.  src: PDB 1.10.155
extern EffectSetting* ActiveEffect_QEffectSetting(void* self);

// DualValueModifierEffect_vtbl.  src: PDB 1.10.155
extern const unsigned char DualValueModifierEffect_vftable[];

// src: PDB 1.10.155
struct ValueModifierEffect {
    const void* __vftable;                    // 0x00
    char pad[0xa0];                           // 0x08..
};

// src: PDB 1.10.155
struct DualValueModifierEffect : ValueModifierEffect {
    const ActorValueInfo* pSecondaryActorValue; // 0xa8
    float fSecondaryAVWeight;                   // 0xb0
};

// DualValueModifierEffect::DualValueModifierEffect  src: PDB 1.10.155
DualValueModifierEffect* DualValueModifierEffect_ctor(DualValueModifierEffect* self, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ValueModifierEffect_ctor(self, apCaster, apSpell, apEffect);
    self->__vftable = DualValueModifierEffect_vftable;
    self->pSecondaryActorValue = ActiveEffect_QEffectSetting(self)->pSecondaryAV;
    EffectSetting* setting = ActiveEffect_QEffectSetting(self);
    if (setting->pSecondaryAV != nullptr) {
        self->fSecondaryAVWeight = _mm_cvtss_f32(_mm_load_ss(&setting->fSecondaryAVWeight));
        return self;
    }
    self->fSecondaryAVWeight = _mm_cvtss_f32(_mm_setzero_ps());
    return self;
}
}   // namespace ns_DualValueModifierEffect_ctor

// @f4 0x140c5cac0  game/magic/DualValueModifierEffect.cpp:51
namespace ns_DualValueModifierEffect_AdjustForPerks {
struct DualValueModifierEffect;
struct Localm18;
struct Localm28;
class TBO_InstanceData;
class Type4_8;

struct Memberb0_Object
{
	char data[0x8];
};

struct DualValueModifierEffect
{
	char pad00[0x48];
	unsigned __int64 u48;
	char pad50[0x60];
	Memberb0_Object kb0;
};

struct Localm18
{
	char pad00[0x8];
	Type4_8* p8;
};

struct Localm28
{
	char pad00[0x8];
	TBO_InstanceData* p8;
};

class TBO_InstanceData
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
void ActiveEffect_AdjustForPerks(DualValueModifierEffect*, unsigned __int64, unsigned __int64);
void BGSObjectInstance_ctor_TESForm(void*, unsigned __int64, unsigned int);
void BGSEntryPoint_HandleEntryPoint(unsigned int, unsigned __int64, void*, void*, void*);

void DualValueModifierEffect_AdjustForPerks(DualValueModifierEffect* apThis, unsigned __int64 apCaster, unsigned __int64 apTarget)
{
	Localm28 targetInstance;
	Localm18 spellInstance;
	unsigned __int64 v0;
	if (apTarget)
	{
	unsigned __int64 targetAsActor = MagicTarget_GetTargetAsActor(apTarget);
	v0 = targetAsActor;
	}
	else
	{
	v0 = 0;
	}
	ActiveEffect_AdjustForPerks(apThis, apCaster, apTarget);
	if (apCaster)
	{
	BGSObjectInstance_ctor_TESForm(&spellInstance, apThis->u48, 0);
	BGSObjectInstance_ctor_TESForm(&targetInstance, v0, 0);
	BGSEntryPoint_HandleEntryPoint(0x1f, apCaster, &spellInstance, &targetInstance, &apThis->kb0);
	TBO_InstanceData* v1 = targetInstance.p8;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type4_8* v2 = spellInstance.p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	}
}
}   // namespace ns_DualValueModifierEffect_AdjustForPerks

// @f4 0x140c5cba0  game/magic/DualValueModifierEffect.cpp:120
namespace ns_DualValueModifierEffect_SaveGame {
// Saves the effect as any active effect, then the value at +0xB0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer); its data, capacity and position fields are named in our own words
class BGSSaveFormBuffer
{
public:
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // grows the buffer to hold a size

    // Appends a value to the buffer.
    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

    unsigned char unknown000[0x8];
    char* data;          // 008
    uint32_t capacity;   // 010
    uint32_t position;   // 014
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void SaveGame(BGSSaveFormBuffer* buffer) const;   // the active effect's own SaveGame
};

// src: RTTI (DualValueModifierEffect; base ValueModifierEffect); the value is named by its offset
class DualValueModifierEffect : public ActiveEffect
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer) const;   // SaveGame

    unsigned char unknown008[0xA8];
    float fSecondaryAVWeight;   // 0B0
};

void DualValueModifierEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ActiveEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fSecondaryAVWeight);
}
}   // namespace ns_DualValueModifierEffect_SaveGame

// @f4 0x140c5cc00  game/magic/DualValueModifierEffect.cpp:129
namespace ns_DualValueModifierEffect_LoadGame {
struct DualValueModifierEffect;

struct Memberb0_Object
{
	char data[0x8];
};

struct DualValueModifierEffect
{
	char pad00[0xb0];
	Memberb0_Object kb0;
};

extern __declspec(thread) unsigned int etMemContextS;
void ActiveEffect_LoadGame(DualValueModifierEffect*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void DualValueModifierEffect_LoadGame(DualValueModifierEffect* apThis, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x5c;
	ActiveEffect_LoadGame(apThis);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->kb0, 4, 4);
	etMemContextS = v0;
}
}   // namespace ns_DualValueModifierEffect_LoadGame

// @f4 0x140c5cd40  game/magic/DualValueModifierEffect.cpp:99
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* DualValueModifierEffect_GetAdditionalActorValue(Obj* self) { return self->m_value; }

// @f4 0x140c5cd50  game/magic/DualValueModifierEffect.cpp:105
namespace ns_DualValueModifierEffect_GetSecondaryMagnitude {
extern float real_3f800000;

class EffectSetting
{
public:
    uint8_t pad70[0x70];
    uint32_t flags;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void* AdjustForPerks();
    virtual void* OnAdd();
    virtual void* OnRemove();
    virtual void* GetVisualsTarget();
    virtual void* Update();
    virtual void* EvaluateConditions();
    virtual void* EvaluateActiveStatus();
    virtual void* IsCausingHealthDamage();
    virtual void* IsCausingRadDamage();
    virtual void* SetLocation();
    virtual void* SaveGame();
    virtual void* LoadGame();
    virtual void* FinishLoadGame();
    virtual void* Revert();
    virtual void* Compare();
    virtual void* HandleEvent();
    virtual void* SwitchAttachedRoot();
    virtual void* HandleQueuedStart();
    virtual void* ShouldDispelOnDeath();
    virtual void* GetAllowMultipleCastingSourceStacking();
    virtual void* ClearTargetImpl();
    virtual void* Start();
    virtual void* Finish();
    virtual void* CanFinish();
    virtual void* CheckCustomSkillUseConditions();
    virtual void* GetCustomSkillUseMagnitudeMultiplier();
    virtual void* ShouldModifyOnStart();
    virtual void* ModifyOnStart();
    virtual void* ShouldModifyOnUpdate();
    virtual void* ModifyOnUpdate();
    virtual void* ShouldModifyOnFinish();
    virtual void* ModifyOnFinish();
    virtual void* ModifyActorValue();
    virtual void* GetAdditionalActorValue();
    virtual float GetPrimaryMagnitude() const;
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
};

// src: PC_PDB_2019 0x140c5cd50
class DualValueModifierEffect : public ActiveEffect
{
public:
    float GetSecondaryMagnitude() const;
};

float DualValueModifierEffect::GetSecondaryMagnitude() const
{
    const EffectSetting* setting = QEffectSetting();
    uint32_t flags = setting->flags;
    uint32_t shifted = flags >> 10;
    uint8_t bit = static_cast<uint8_t>(shifted);
    if (bit & 1)
        return real_3f800000;
    return GetPrimaryMagnitude() * GetMagnitude();
}
}   // namespace ns_DualValueModifierEffect_GetSecondaryMagnitude

// @f4 0x140c5cdb0  game/magic/DualValueModifierEffect.cpp:113
namespace ns_DualValueModifierEffect_GetSecondaryAVWeight {
// DualValueModifierEffect_GetSecondaryAVWeight: returns the float at +0xB0.
// src: reasoned (name unknown)
struct DualValueModifierEffect {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0

    float DualValueModifierEffect_GetSecondaryAVWeight();
};

float DualValueModifierEffect::DualValueModifierEffect_GetSecondaryAVWeight()
{
    return value;
}
}   // namespace ns_DualValueModifierEffect_GetSecondaryAVWeight

// @f4 0x140c5cf60  game/magic/DualValueModifierEffect.cpp:83
struct DualValueModifierEffect;

struct DualValueModifierEffect
{
    void ModifyActorValue(void*, float, void*);

    virtual void unknown000();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void CanFinish();
    virtual void CheckCustomSkillUseConditions();
    virtual void GetCustomSkillUseMagnitudeMultiplier();
    virtual void ShouldModifyOnStart();
    virtual void ModifyOnStart();
    virtual void ShouldModifyOnUpdate();
    virtual void ModifyOnUpdate();
    virtual void ShouldModifyOnFinish();
    virtual void ModifyOnFinish();
    virtual void unknown108();
    virtual void* GetAdditionalActorValue();
    virtual float GetSecondaryAVWeight();

};

void ValueModifierEffect_ModifyActorValue(DualValueModifierEffect*, void*, float, void*);  // ValueModifierEffect::ModifyActorValue (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void DualValueModifierEffect::ModifyActorValue(void* actor, float modifier, void* overrideActorValue)
{
    void* object;
    float amount;

    if (actor != NULL)
    {
        ValueModifierEffect_ModifyActorValue(this, actor, modifier, overrideActorValue);
        object = this->GetAdditionalActorValue();
        if (object != NULL)
        {
            amount = this->GetSecondaryAVWeight();
            ValueModifierEffect_ModifyActorValue(this, actor, amount * modifier, object);
        }
    }
}

// @f4 0x140c5cff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DualValueModifierEffect_lambda_518bb6ba_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DualValueModifierEffect_lambda_518bb6ba_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DualValueModifierEffect_lambda_518bb6ba_operator_call

// @f4 0x140c5d070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DualValueModifierEffect_lambda_c412043a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DualValueModifierEffect_lambda_c412043a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DualValueModifierEffect_lambda_c412043a_operator_call

// @f4 0x140c5d0f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DualValueModifierEffect_lambda_378dad36_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DualValueModifierEffect_lambda_378dad36_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DualValueModifierEffect_lambda_378dad36_operator_call

// @f4 0x140c5d180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DualValueModifierEffect_lambda_09486991_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DualValueModifierEffect_lambda_09486991_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DualValueModifierEffect_lambda_09486991_operator_call

// @f4 0x140c5d1a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DualValueModifierEffect_lambda_09486991_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DualValueModifierEffect_lambda_09486991_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DualValueModifierEffect_lambda_09486991_helper_func_cdecl

// @f4 0x140c5d1f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DualValueModifierEffect_lambda_ffbf0ad4_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DualValueModifierEffect_lambda_ffbf0ad4_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_DualValueModifierEffect_lambda_ffbf0ad4_operator_call

// @f4 0x140c5d240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DualValueModifierEffect_lambda_ffbf0ad4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DualValueModifierEffect_lambda_ffbf0ad4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DualValueModifierEffect_lambda_ffbf0ad4_helper_func_cdecl

// @f4 0x140c5d2a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DualValueModifierEffect_lambda_84b7e148_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DualValueModifierEffect_lambda_84b7e148_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DualValueModifierEffect_lambda_84b7e148_operator_call

// @f4 0x140c5d2f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DualValueModifierEffect_lambda_84b7e148_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c5d360
namespace ns_DualValueModifierEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DualValueModifierEffect;

void ActiveEffect_dtor(DualValueModifierEffect* object);  // DualValueModifierEffect's destructor

// src: RTTI (slot 0 of DualValueModifierEffect's vtable, .?AVDualValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DualValueModifierEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DualValueModifierEffect_scalar_deleting_dtor

// @f4 0x142a95bd0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DualValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DualValueModifierEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DualValueModifierEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DualValueModifierEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DualValueModifierEffect

// @f4 0x142a95c00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DualValueModifierEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a95c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect

// @f4 0x142a95c20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect

// @f4 0x142a95c30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect

// @f4 0x142a95c40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DualValueModifierEffect {
extern float DEG_1_DualValueModifierEffect;
extern float real_41700000;
extern float DEG_15_DualValueModifierEffect;

void init_DEG_15_DualValueModifierEffect()
{
	DEG_15_DualValueModifierEffect = real_41700000 * DEG_1_DualValueModifierEffect;
}
}   // namespace ns_init_DEG_15_DualValueModifierEffect

// @f4 0x142a95c60  bscore/bscoremath.h:44
extern float DEG_TO_RAD_DualValueModifierEffect;
extern float DEG_1_DualValueModifierEffect;

void init_DEG_1_DualValueModifierEffect()
{
    DEG_1_DualValueModifierEffect = DEG_TO_RAD_DualValueModifierEffect;
}

// @f4 0x142a95c80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DualValueModifierEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DualValueModifierEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DualValueModifierEffect, 0);
}

// @f4 0x142a95c90  game/magic/DualValueModifierEffect.cpp:33
extern unsigned char dualValueRegistrar[];

void DualValueModifierEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ValueModifierEffect_CheckTarget();

void init_dualValueRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(dualValueRegistrar, EffectArchetypes::DUAL_VALUE_MODIFIER, DualValueModifierEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}

// @f4 0x142a95cc0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DualValueModifierEffect {
extern float fHk2BSScaleSC_DualValueModifierEffect;
extern float fBS2HkScaleSC_DualValueModifierEffect;

float init_bhkConvert_fBS2HkScaleSC_DualValueModifierEffect()
{
    fBS2HkScaleSC_DualValueModifierEffect = 1.0f / fHk2BSScaleSC_DualValueModifierEffect;
    return 1.0f / fHk2BSScaleSC_DualValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DualValueModifierEffect

// @f4 0x142a95ce0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DualValueModifierEffect {
extern float DEG_15_DualValueModifierEffect;
extern float fMaxAngleToConsiderForwardC_DualValueModifierEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DualValueModifierEffect()
{
    fMaxAngleToConsiderForwardC_DualValueModifierEffect = DEG_15_DualValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DualValueModifierEffect

// @f4 0x142a95d00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DualValueModifierEffect {
extern float DEG_1_DualValueModifierEffect;
extern float fSmallAngleS_DualValueModifierEffect;

void init_Movement_Constants_fSmallAngleS_DualValueModifierEffect()
{
    fSmallAngleS_DualValueModifierEffect = DEG_1_DualValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DualValueModifierEffect

// @f4 0x142a95d20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DualValueModifierEffect {
extern float DEG_1_DualValueModifierEffect;
extern float fSmallAngleSpeedS_DualValueModifierEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DualValueModifierEffect()
{
    fSmallAngleSpeedS_DualValueModifierEffect = DEG_1_DualValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DualValueModifierEffect

// @f4 0x142a95d40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DualValueModifierEffect {
extern float fBS2HkScaleSC_DualValueModifierEffect;
extern float vBS2HkScaleSC_DualValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_1_DualValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_2_DualValueModifierEffect;

void init_bhkConvert_vBS2HkScaleSC_DualValueModifierEffect()
{
	vBS2HkScaleSC_DualValueModifierEffect = fBS2HkScaleSC_DualValueModifierEffect;
	vBS2HkScaleSC_m128_f32_1_DualValueModifierEffect = fBS2HkScaleSC_DualValueModifierEffect;
	vBS2HkScaleSC_m128_f32_2_DualValueModifierEffect = fBS2HkScaleSC_DualValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DualValueModifierEffect

// @f4 0x142a95d70  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_DualValueModifierEffect;
extern float vHk2BSScaleSC_DualValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_1_DualValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_2_DualValueModifierEffect;

void init_bhkConvert_vHk2BSScaleSC_DualValueModifierEffect()
{
	vHk2BSScaleSC_DualValueModifierEffect = fHk2BSScaleSC_DualValueModifierEffect;
	vHk2BSScaleSC_m128_f32_1_DualValueModifierEffect = fHk2BSScaleSC_DualValueModifierEffect;
	vHk2BSScaleSC_m128_f32_2_DualValueModifierEffect = fHk2BSScaleSC_DualValueModifierEffect;
}

// @f4 0x142bd4ff0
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

// @f4 0x142bd5050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DualValueModifierEffect

// @f4 0x142bd5060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DualValueModifierEffect

// @f4 0x142bd5070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DualValueModifierEffect
