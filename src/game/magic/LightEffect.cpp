// Functions of game/magic/LightEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "NiAVObject.h"
#include "shared/RefObject.h"
#include "fields/LightEffect.h"
#include "types/BSLight.h"
#include "TESObjectREFR.h"
#include "types/NiNode.h"
#include "types/EffectItem.h"
#include "types/LightEffect.h"
#include "types/TESEffectShader.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/ActiveEffect.h"
#include "Actor.h"
#include "MagicTarget.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c61830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LightEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_LightEffect_lambda_3917b636_operator_call

// @f4 0x140c61880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LightEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LightEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_LightEffect_lambda_4b841932_operator_call

// @f4 0x140c618d0  game/magic/LightEffect.cpp:76
namespace ns_LightEffect_ctor {
struct LightEffect
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned __int64 uiValue;
};
extern void* LightEffect_vftable[];
void ActiveEffect_ctor(LightEffect* apThis);

LightEffect* LightEffect_ctor(LightEffect* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = LightEffect_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_LightEffect_ctor

// @f4 0x140c61910  game/magic/LightEffect.cpp:315
namespace ns_LightEffect_Instantiate {
class MagicItem;
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct LightEffect {
    void* volatile vtable;
    uint8_t pad[0x90];
    void* volatile m98;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char LightEffect_vftable[];
extern __declspec(thread) int etMemContextS;
void ActiveEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

LightEffect* LightEffect_Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ContextGuard guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    LightEffect* obj = (LightEffect*)MemoryManager_Instance_cbuffer.Allocate(0xa0, 0, false);
    if (obj)
    {
        ActiveEffect_ctor(obj, apCaster, apSpell, apEffect);
        obj->vtable = LightEffect_vftable;
        obj->m98 = 0;
        return obj;
    }
    return obj;
}
}   // namespace ns_LightEffect_Instantiate

// @f4 0x140c619e0  game/magic/LightEffect.cpp:264
namespace ns_LightEffect_SwitchAttachedRoot {
class NiNode;
struct NiNode {
    virtual void vf00() throw() {}
    virtual void DeleteThis() throw() {}
    virtual void GetRTTI() throw() {}
    virtual void vf18() throw() {}
    virtual void vf20() throw() {}
    virtual void IsSwitchNode() throw() {}
    virtual void IsFadeNode() throw() {}
    virtual void IsMultiBoundNode() throw() {}
    virtual void IsGeometry() throw() {}
    virtual void IsTriStrips() throw() {}
    virtual void IsTriShape() throw() {}
    virtual void IsDynamicTriShape() throw() {}
    virtual void IsSegmentedTriShape() throw() {}
    virtual void IsSubIndexTriShape() throw() {}
    virtual void IsNiGeometry() throw() {}
    virtual void IsNiTriBasedGeom() throw() {}
    virtual void IsNiTriShape() throw() {}
    virtual void IsParticlesGeom() throw() {}
    virtual void IsParticleSystem() throw() {}
    virtual void IsLinesGeom() throw() {}
    virtual void IsLight() throw() {}
    virtual void IsBhkNiCollisionObject() throw() {}
    virtual void IsBhkBlendCollisionObject() throw() {}
    virtual void IsBhkRigidBody() throw() {}
    virtual void IsBhkLimitedHingeConstraint() throw() {}
    virtual void IsbhkNPCollisionObject() throw() {}
    virtual void CreateClone() throw() {}
    virtual void LoadBinary() throw() {}
    virtual void LinkObject() throw() {}
    virtual void RegisterStreamables() throw() {}
    virtual void SaveBinary() throw() {}
    virtual void IsEqual() throw() {}
    virtual void ProcessClone() throw() {}
    virtual void PostLinkObject() throw() {}
    virtual void StreamCanSkip() throw() {}
    virtual void GetStreamableRTTI() throw() {}
    virtual void GetBlockAllocationSize() throw() {}
    virtual void GetGroup() throw() {}
    virtual void SetGroup() throw() {}
    virtual void IsNiControllerManager() throw() {}
    virtual void UpdateControllers() throw() {}
    virtual void PerformOp() throw() {}
    virtual void AttachProperty() throw() {}
    virtual void SetMaterialNeedsUpdate() throw() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() throw() {}
    virtual void SetAppCulled() throw() {}
    virtual void GetObjectByName() throw() {}
    virtual void SetSelectiveUpdateFlags() throw() {}
    virtual void UpdateDownwardPass() throw() {}
    virtual void UpdateSelectedDownwardPass() throw() {}
    virtual void UpdateRigidDownwardPass() throw() {}
    virtual void UpdateWorldBound() throw() {}
    virtual void UpdateWorldData() throw() {}
    virtual void UpdateTransformAndBounds() throw() {}
    virtual void UpdateTransforms() throw() {}
    virtual void PreAttachUpdate() throw() {}
    virtual void PostAttachUpdate() throw() {}
    virtual void OnVisible() throw() {}
    virtual void Attach(void* obj, bool flag) throw() {}
};

struct NiObject {
    virtual void vf00() throw() {}
    virtual void DeleteThis() throw() {}
    virtual void GetRTTI() throw() {}
    virtual void vf18() throw() {}
    virtual NiNode* GetNode() throw() { return nullptr; }
};

void* MagicTarget_GetTargetAsActor(void* p) throw();
void ActiveEffect_ForEachHitEffect(void* self, void* visitor) throw();

extern char AttachLightHitEffectVisitor_vftable[];
extern char ActiveEffect_ForEachHitEffectVisitor_vftable[];

struct AttachLightHitEffectVisitor {
    void* vftable;
    void* pRoot;
    NiObject* pNode;
    bool bAllAttached;

    AttachLightHitEffectVisitor(void* a) : vftable(AttachLightHitEffectVisitor_vftable), pRoot(a), pNode(nullptr), bAllAttached(true) {}
    ~AttachLightHitEffectVisitor() throw() { vftable = ActiveEffect_ForEachHitEffectVisitor_vftable; }
};

class ActiveEffect {
public:
    void LightEffect_SwitchAttachedRoot(NiNode* unused, NiNode* arg3);
};

void ActiveEffect::LightEffect_SwitchAttachedRoot(NiNode* unused, NiNode* apToNode)
{
    void* p58 = *(void**)(this + 0x58);
    if (p58 && MagicTarget_GetTargetAsActor(p58) && *(void**)(this + 0x98)) {
        NiObject* result = nullptr;
        {
            AttachLightHitEffectVisitor visitor(apToNode);
            ActiveEffect_ForEachHitEffect(this, &visitor);
            if (visitor.bAllAttached) {
                result = visitor.pNode;
            }
        }
        if (result) {
            NiNode* node = result->GetNode();
            if (node) {
                node->Attach(*(void**)(this + 0x98), true);
            }
        }
    }
}
}   // namespace ns_LightEffect_SwitchAttachedRoot

// @f4 0x140c61b70  game/magic/LightEffect.cpp:90
namespace ns_LightEffect_Update {
class LightManager;
extern LightManager* BSShaderManager_St;   // the light manager
void* ShadowSceneNode_GetLight_NiLight(LightManager* manager, BSLight* light);           // finds the light in the manager
void ShadowSceneNode_AddLight_NiLight(LightManager* manager, BSLight* light, bool flag);  // adds the light
void LightEffect_AttachBestLightEffect(void* value);                                       // the actor-side update

// src: reasoned layout from this function: the target actor (a member at +0x110)
struct LightTargetActor {
    uint8_t unk000[0x110];
    uint8_t unk110[8];   // 110
};
class JetpackActor;
JetpackActor* MagicTarget_GetTargetAsActor(MagicTarget* target);  // the target's actor (declared as in this unit's other drafts)

// src: RTTI (.?AVLightEffect@@, an ActiveEffect); fields from this function
struct LightEffect {
    uint8_t unk00[0x58];
    MagicTarget* pTarget;   // 58
    uint8_t unk60[0x38];
    BSLight* spPointLight;        // 98
};

// src: RTTI (slot 5 of LightEffect's vtable); the function's name is not known. With a light, adds it to the light
// manager when the manager lacks it; without one, updates the target actor's +0x110 member.
void LightEffect_Update(LightEffect* effect)
{
    if (effect->spPointLight) {
        LightManager* manager = BSShaderManager_St;
        if (manager && !ShadowSceneNode_GetLight_NiLight(manager, effect->spPointLight)) {
            ShadowSceneNode_AddLight_NiLight(manager, effect->spPointLight, true);
        }
    } else if (effect->pTarget) {
        LightTargetActor* actor = reinterpret_cast<LightTargetActor*>(MagicTarget_GetTargetAsActor(effect->pTarget));
        if (actor) {
            LightEffect_AttachBestLightEffect(actor->unk110);
        }
    }
}
}   // namespace ns_LightEffect_Update

// @f4 0x140c61bf0  game/magic/LightEffect.cpp:83
namespace ns_LightEffect_Start {
class LightEffect;

// src: RTTI (slot 22 of LightEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void LightEffect_Start(LightEffect* object)
{
}
}   // namespace ns_LightEffect_Start

// @f4 0x140c61c00  game/magic/LightEffect.cpp:112
namespace ns_LightEffect_Finish {
struct LightEffect;
struct Result1;
class MagicItem;

struct LightEffect
{
	char pad00[0x48];
	MagicItem* pSpell;
	char pad50[0x8];
	unsigned __int64 pTarget;
};

struct Member110_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0x110];
	Member110_Result1 k110;
};

class MagicItem
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void V78();
	virtual void UnClone3D();
	virtual void IsMarker();
	virtual void IsOcclusionMarker();
	virtual void V82();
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
	virtual void V94();
	virtual void V95();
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
	virtual unsigned int GetDelivery();
};

extern unsigned __int64 pPlayer_2;
void LightEffect_DetachLight();
Result1* MagicTarget_GetTargetAsActor(unsigned __int64);
void LightEffect_AttachBestLightEffect(void*);
void PlayerCharacter_SetLightTarget(unsigned __int64, unsigned int);

void LightEffect_Finish(LightEffect* apThis)
{
	LightEffect_DetachLight();
	unsigned __int64 u582 = apThis->pTarget;
	if (u582)
	{
	Result1* targetAsActor = MagicTarget_GetTargetAsActor(u582);
	Result1* v1 = targetAsActor;
	if (v1)
	{
	LightEffect_AttachBestLightEffect(&targetAsActor->k110);
	}
	}
	unsigned int r3 = apThis->pSpell->GetDelivery();
	if ((unsigned int)r3)
	{
	PlayerCharacter_SetLightTarget(pPlayer_2, 0);
	return;
	}
}
}   // namespace ns_LightEffect_Finish

// @f4 0x140c61c60  game/magic/LightEffect.cpp:204
namespace ns_LightEffect_AttachLight {
// src: PC_PDB_2019 0x140c61c60

class NiLight {};

class Actor;

struct ActorVTable {
    char padding[0x460];
    NiAVObject* (*GetAttachNode)(Actor* actor);
};

class Actor {
public:
    ActorVTable* vtable;
};

struct Owner {};

void AddWeightedReference(Owner* owner, RefObject* ref);

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

template <class T>
class NiPointer {
public:
    NiPointer<T>& operator=(T* value);
    T* ptr;
};

class TESObjectLIGH {
public:
    NiLight* GenDynamic(TESObjectREFR* ref, NiAVObject* node, bool first, bool second, bool third, NiPointer<BSLight>* light, float brightness, bool last);
    char padding[0x1a];
    uint8_t lightType;
};

class EffectSetting {
public:
    char padding[0x78];
    TESObjectLIGH* light;
};

// ActiveEffect's fields are modelled up to the light's target and pointer slots.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    char padding[0x58];
    MagicTarget* target;
    char padding2[0x38];
};

class LightEffect : public ActiveEffect {
public:
    NiPointer<NiLight> spPointLight;
protected:
    void AttachLight();
};

extern int iMagicLightMaxCount_uValue_str;
extern int LightEffect_iLightCount;

NiAVObject* FindAttachNode(LightEffect* effect, NiAVObject* node);

void LightEffect::AttachLight() {
    MagicTarget* const target = this->target;
    Actor* const actor = target ? target->GetTargetAsActor() : 0;
    if (this->spPointLight.ptr) {
        return;
    }
    if (!actor) {
        return;
    }
    if (reinterpret_cast<TESObjectREFR*>(actor)->HasSpellEffectLight()) {
        return;
    }
    if (LightEffect_iLightCount > iMagicLightMaxCount_uValue_str) {
        return;
    }
    EffectSetting* const setting = this->QEffectSetting();
    TESObjectLIGH* const light = setting->light;
    if (!light) {
        return;
    }
    if (light->lightType != 0x22) {
        return;
    }
    NiAVObject* const parent = actor->vtable->GetAttachNode(actor);
    NiAVObject* const node = FindAttachNode(this, parent);
    if (!node) {
        return;
    }
    NiLight* const newLight = light->GenDynamic(reinterpret_cast<TESObjectREFR*>(actor), node, true, true, false, 0, 0.0f, false);
    this->spPointLight = newLight;
    AddWeightedReference(reinterpret_cast<Owner*>(actor), reinterpret_cast<RefObject*>(this->spPointLight.ptr));
    ++LightEffect_iLightCount;
}
}   // namespace ns_LightEffect_AttachLight

// @f4 0x140c61d70  game/magic/LightEffect.cpp:234
namespace ns_LightEffect_DetachLight {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};

extern unsigned char LightEffect_iLightCount[];
extern unsigned char TaskQueueInterface_pInstance[];
extern unsigned char BSShaderManager_St[];
__int64 MagicTarget_GetTargetAsActor(__int64);
void TaskQueueInterface_QueueNodeDetach(__int64, __int64);
void TaskQueueInterface_QueueAddOrRemoveLight(__int64, __int64, int, unsigned char);
void ShadowSceneNode_RemoveLight_NiLight(__int64, __int64);

void LightEffect_DetachLight(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 targetAsActor;
    __int64 value4;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value5;
    int interlockedDecrement;
    __int64 value = *(__int64 *)&((fields::LightEffect *)obj)->pTarget;
    if (value != 0) {
        targetAsActor = MagicTarget_GetTargetAsActor(value);
    } else {
        targetAsActor = 0;
    }
    __int64 spPointLight_m_pObject2 = *(__int64 *)&((fields::LightEffect *)obj)->spPointLight_m_pObject;
    if (spPointLight_m_pObject2 != 0) {
        value4 = *(__int64*)BSShaderManager_St;
        if (value4 != 0) {
            ShadowSceneNode_RemoveLight_NiLight(value4, spPointLight_m_pObject2);
        }
        ptr = *(__int64 *)&((fields::LightEffect *)obj)->spPointLight_m_pObject;
        if (*(__int64*)(ptr + 0x28) != 0) {
            TaskQueueInterface_QueueNodeDetach(*(__int64*)TaskQueueInterface_pInstance, ptr);
        }
        if (targetAsActor != 0) {
            TaskQueueInterface_QueueAddOrRemoveLight(*(__int64*)TaskQueueInterface_pInstance, targetAsActor, 0, 1);
        }
        ptr2 = *(__int64 *)&((fields::LightEffect *)obj)->spPointLight_m_pObject;
        if (ptr2 != 0) {
            *(__int64 *)&((fields::LightEffect *)obj)->spPointLight_m_pObject = 0;
            interlockedDecrement = _InterlockedDecrement((long*)(ptr2 + 8));
            if (interlockedDecrement == 0) {
                ((NiRefObject*)ptr2)->DeleteThis();
            }
        }
        value5 = (unsigned int)*(int*)LightEffect_iLightCount - 1;
        *(int*)LightEffect_iLightCount = (int)value5 < 0 ? 0 : value5;
    }
}
}   // namespace ns_LightEffect_DetachLight

// @f4 0x140c61e30  game/magic/LightEffect.cpp:297
namespace ns_LightEffect_AttachBestLightEffect {
class ActiveEffect;

// src: reasoned name from the array layout and traversal counter.
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    ActiveEffect** begin() const
    {
        ActiveEffect** position = nullptr;
        if (size)
            position = static_cast<ActiveEffect**>(data);
        return position;
    }

    ActiveEffect** end() const
    {
        if (!size)
            return nullptr;
        return static_cast<ActiveEffect**>(data) + size;
    }
};

struct ActiveEffectList {
    ActiveEffectArray effects;
    uint8_t traversalCount;
};

// src: RTTI (class name), reasoned names for the virtual interface.
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void TargetSlot1();
    virtual void TargetSlot2();
    virtual void TargetSlot3();
    virtual void TargetSlot4();
    virtual void TargetSlot5();
    virtual void TargetSlot6();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: RTTI (class name), reasoned names for the observed effect state.
class MagicItem;
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint64_t soundHandle;
    uint64_t soundState;
    ActiveEffect* hitEffect;
    uint64_t casterHandle;
    void* spell;
    void* effect;
    MagicTarget* target;
    NiNode* source;
    MagicItem* conditionState;
    EffectItem* referenceEffectController;
    uint64_t controllerStateA;
    uint64_t controllerStateB;
    uint64_t controllerStateC;
    uint64_t controllerStateD;
    float elapsedSeconds;
    float duration;
    float magnitude;
    uint32_t flags;
};


// src: RTTI (class name), reasoned name for the effect archetype.
class TESFileArray;
class TESBoundObject;
class ActorValueInfo;
class TESObjectLIGH;
class EffectSetting {
public:
    enum Archetype {
        kLight = 12
    };

    const void* formVtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formState;
    const void* nameVtable;
    const char* fullName;
    const void* menuDisplayVtable;
    TESBoundObject* menuDisplayObject;
    const void* keywordVtable;
    const void* keywordInterfaceVtable;
    void* keywords;
    uint64_t keywordCount;
    void* keywordData;
    void* filterValidationFunction;
    void* filterValidationItem;
    uint32_t effectFlags;
    float baseCost;
    ActorValueInfo* associatedForm;
    uint32_t associatedSkill;
    uint32_t resistVariable;
    uint32_t numCounterEffects;
    TESObjectLIGH* castingLight;
    float taperWeight;
    TESEffectShader* hitShader;
    TESEffectShader* enchantShader;
    uint32_t minimumSkill;
    uint32_t spellmakingArea;
    float spellmakingCastingTime;
    float taperCurve;
    float taperDuration;
    float secondActorValueWeight;
    Archetype archetype;
};

EffectSetting* ActiveEffect_QEffectSetting(ActiveEffect* effect);
float ActiveEffect_GetMagnitude(LightEffect* effect);
void LightEffect_AttachLight(LightEffect* effect);
void LightEffect_DetachLight(LightEffect* effect);

// src: reasoned name from the selection of the strongest light effect.
void UpdateStrongestLightEffect(MagicTarget* apTarget)
{
    if (!apTarget)
        return;

    LightEffect* strongest = nullptr;
    ActiveEffectList* list = apTarget->GetActiveEffectList();
    if (!list)
        return;

    ++list->traversalCount;
    ActiveEffect** first = list->effects.begin();
    ActiveEffect** last = list->effects.end();
    for (ActiveEffect** current = first; current != last; ++current) {
        if (*current && ActiveEffect_QEffectSetting(*current)->archetype == EffectSetting::kLight &&
            !(static_cast<uint8_t>((*current)->flags >> 18) & 1)) {
            LightEffect* light = dynamic_cast<LightEffect*>(*current);
            if (strongest) {
                const float strongestMagnitude = ActiveEffect_GetMagnitude(strongest);
                const float lightMagnitude = ActiveEffect_GetMagnitude(light);
                if (strongestMagnitude >= lightMagnitude) {
                    LightEffect_DetachLight(light);
                    continue;
                }
                LightEffect_DetachLight(strongest);
            }
            strongest = light;
        }
    }
    --list->traversalCount;

    if (strongest)
        LightEffect_AttachLight(strongest);
}
}   // namespace ns_LightEffect_AttachBestLightEffect

// @f4 0x140c61f70  game/magic/LightEffect.cpp:324
// Finishes loading a light effect from a save game: the base effect's own step, then the effect's virtual at
// +0xB0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




void LightEffect::FinishLoadGame(BGSLoadFormBuffer* buffer)
{
    ActiveEffect::FinishLoadGame(buffer);
    Start();
}

// @f4 0x140c61fa0  game/magic/LightEffect.cpp:333
namespace ns_LightEffect_Revert {
void ActiveEffect_Revert(void *effect);
void LightEffect_DetachLight(void *effect);

void LightEffect_Revert(void *effect)
{
    ActiveEffect_Revert(effect);
    LightEffect_DetachLight(effect);
}
}   // namespace ns_LightEffect_Revert

// @f4 0x140c61fd0  game/magic/LightEffect.cpp:49
namespace ns_CheckLightTarget {
// addr: 0x140c61fd0
// src: Fallout 4 PC_PDB_2019 0x140c61fd0 (CheckLightTarget); RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>)

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalMagicTarget {
    void* vtbl;
};

struct LocalActor {
    char pad00[0x20];
    NiRefObject handleRef;
    char pad30[0xe0];
    LocalMagicTarget magicTarget;
};

template <class T>
struct LocalNiPointer {
    T* m_pObject;

    ~LocalNiPointer() throw() {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle {
    uint32_t handle;
};

struct MagicItem {
    virtual void V000();
    char pad[1];
};

struct MagicItemVtbl {
    void* slots[0x6b];
    int (*GetLightType)(MagicItem* self);
};

struct CheckTargetArgs {
    LocalMagicTarget* pTarget;
    LocalActor* pCaster;
    float fMagnitude;
    void* pEffectSetting;
    MagicItem* pSpell;
};

struct LocalPlayerCharacter {
    char pad000[0xbb8];
    BSPointerHandle lightTarget;
};

extern LocalPlayerCharacter* pPlayer_2;

// MagicTarget::GetTargetAsActor
LocalActor* MagicTarget_GetTargetAsActor(LocalMagicTarget* self) throw();
// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle& handle, LocalActor*& out) throw();
// MagicTarget::Dispel
void MagicTarget_Dispel_EffectArchetypes(LocalMagicTarget* self, int archetype, LocalActor* caster) throw();
// PlayerCharacter::SetLightTarget
void PlayerCharacter_SetLightTarget(LocalPlayerCharacter* self, LocalActor* actor) throw();

bool CheckLightTarget(CheckTargetArgs& arArgs) {
    LocalActor* pActor = arArgs.pTarget ? MagicTarget_GetTargetAsActor(arArgs.pTarget) : 0;
    if (pActor && (*(MagicItemVtbl**)arArgs.pSpell)->GetLightType(arArgs.pSpell)) {
        BSPointerHandle handle = pPlayer_2->lightTarget;
        LocalNiPointer<LocalActor> spcurrentLightTarget;
        {
            LocalActor* pRaw = 0;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, pRaw);
            spcurrentLightTarget.m_pObject = pRaw;
        }
        if (spcurrentLightTarget.m_pObject) {
            MagicTarget_Dispel_EffectArchetypes(&spcurrentLightTarget.m_pObject->magicTarget, 12, arArgs.pCaster);
        }
        if (spcurrentLightTarget.m_pObject != pActor) {
            PlayerCharacter_SetLightTarget(pPlayer_2, pActor);
        }
    }
    return pActor != 0;
}
}   // namespace ns_CheckLightTarget

// @f4 0x140c620b0  game/magic/LightEffect.cpp:185
namespace ns_FindAttachNode {
extern "C" void* AttachLightHitEffectVisitor_vftable;
extern "C" void ActiveEffect_ForEachHitEffect(void* self, void* visitor);

struct AttachLightHitEffectVisitor {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" void* FindAttachNode(void* arEffect, void* apRoot)
{
    AttachLightHitEffectVisitor visitor;
    visitor.vtable = &AttachLightHitEffectVisitor_vftable;
    visitor.unk08 = reinterpret_cast<uint64_t>(apRoot);
    visitor.unk18 = 1;
    visitor.unk10 = 0;
    ActiveEffect_ForEachHitEffect(arEffect, &visitor);
    void* result = 0;
    if (visitor.unk18 != 0) {
        result = reinterpret_cast<void*>(visitor.unk10);
    }
    return result;
}
}   // namespace ns_FindAttachNode

// @f4 0x140c62110  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_1045ff09_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c62190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LightEffect_lambda_30441d57_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_30441d57_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_LightEffect_lambda_30441d57_operator_call

// @f4 0x140c62210  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LightEffect_lambda_27896a19_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_27896a19_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_LightEffect_lambda_27896a19_operator_call

// @f4 0x140c622a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LightEffect_lambda_c4bf84cf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LightEffect_lambda_c4bf84cf_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_LightEffect_lambda_c4bf84cf_operator_call

// @f4 0x140c622f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LightEffect_lambda_c4bf84cf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LightEffect_lambda_c4bf84cf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_LightEffect_lambda_c4bf84cf_helper_func_cdecl

// @f4 0x140c62370  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LightEffect_lambda_9b38825c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c62390  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LightEffect_lambda_9b38825c_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool LightEffect_lambda_9b38825c_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LightEffect_lambda_9b38825c_helper_func_cdecl

// @f4 0x140c623c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LightEffect_lambda_f66c6115_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LightEffect_lambda_f66c6115_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_LightEffect_lambda_f66c6115_operator_call

// @f4 0x140c62410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LightEffect_lambda_f66c6115_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LightEffect_lambda_f66c6115_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_LightEffect_lambda_f66c6115_helper_func_cdecl

// @f4 0x140c62470  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_LightEffect {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int LightEffect_AttachBestLightVisitor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_LightEffect(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = LightEffect_AttachBestLightVisitor_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_LightEffect

// @f4 0x140c624e0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor {
class TESObjectREFR;

void BSTArray_ForEach_LightEffect(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor()
{
    unk18++;
    BSTArray_ForEach_LightEffect(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor

// @f4 0x140c62500  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_LightEffect_AttachBestLightVisitor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_LightEffect(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_LightEffect(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_LightEffect_AttachBestLightVisitor

// @f4 0x140c62580
namespace ns_LightEffect_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct LightEffect
{
	char pad00[0x98];
	NiRefObject* spPointLight;
};
void ActiveEffect_dtor(LightEffect* apThis);

void LightEffect_dtor(LightEffect* apThis)
{
	if (NiRefObject* p98 = apThis->spPointLight)
	{
		if (_InterlockedDecrement(&p98->m_uiRefCount) == 0)
			p98->DeleteThis();
	}
	ActiveEffect_dtor(apThis);
}
}   // namespace ns_LightEffect_dtor

// @f4 0x140c625b0  game/magic/LightEffect.cpp:142
// src: PC_PDB_2019 0x140c625b0

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}


class ReferenceEffect {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual NiAVObject* GetAttachRoot();
    virtual bool IsAttached();
};

extern BSFixedString FixedStrings_strAttachLight;
namespace {
class AttachLightHitEffectVisitor {
public:
    virtual BSContainer::ForEachResult operator()(ReferenceEffect& effect);
    NiAVObject* excludedObject;
    NiAVObject* attachObject;
    bool allAttached;
};

BSContainer::ForEachResult AttachLightHitEffectVisitor::operator()(ReferenceEffect& effect)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (effect.IsAttached()) {
        NiAVObject* object = effect.GetAttachRoot();
        NiAVObject* found = object->GetObjectByName(FixedStrings_strAttachLight);
        if (found)
            object = found;
        if (object && object != excludedObject)
            attachObject = object;
        if (attachObject)
            result = BSContainer::kStop;
    } else {
        allAttached = false;
    }
    return result;
}
}

// @f4 0x140c62630
namespace ns_AttachLightHitEffectVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (.?AVAttachLightHitEffectVisitor@?A0xe65fc748@@; in an anonymous namespace in the original)
class AttachLightHitEffectVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual ~AttachLightHitEffectVisitor() {}
};

// src: RTTI (slot 0 of AttachLightHitEffectVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttachLightHitEffectVisitor* object, unsigned int flags)
{
    object->AttachLightHitEffectVisitor::~AttachLightHitEffectVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttachLightHitEffectVisitor_scalar_deleting_dtor

// @f4 0x140c62680
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void ActiveEffect_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* LightEffect_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[19]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    ActiveEffect_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142a96730  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect

// @f4 0x142a96760  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LightEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a96770  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect

// @f4 0x142a96780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect

// @f4 0x142a96790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect

// @f4 0x142a967a0  bscore/bscoremath.h:47
extern float DEG_1_LightEffect;
extern float real_41700000;
extern float DEG_15_LightEffect;

void init_DEG_15_LightEffect()
{
	DEG_15_LightEffect = real_41700000 * DEG_1_LightEffect;
}

// @f4 0x142a967c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_LightEffect {
extern float DEG_TO_RAD_LightEffect;
extern float DEG_1_LightEffect;

void init_DEG_1_LightEffect()
{
    DEG_1_LightEffect = DEG_TO_RAD_LightEffect;
}
}   // namespace ns_init_DEG_1_LightEffect

// @f4 0x142a967e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_LightEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LightEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LightEffect, 0);
}

// @f4 0x142a967f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_LightEffect {
extern float fHk2BSScaleSC_LightEffect;
extern float fBS2HkScaleSC_LightEffect;

float init_bhkConvert_fBS2HkScaleSC_LightEffect()
{
    fBS2HkScaleSC_LightEffect = 1.0f / fHk2BSScaleSC_LightEffect;
    return 1.0f / fHk2BSScaleSC_LightEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LightEffect

// @f4 0x142a96810  bspathfinding/MovementDefines.h:247
extern float DEG_15_LightEffect;
extern float fMaxAngleToConsiderForwardC_LightEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LightEffect()
{
    fMaxAngleToConsiderForwardC_LightEffect = DEG_15_LightEffect;
}

// @f4 0x142a96830  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_LightEffect {
extern float DEG_1_LightEffect;
extern float fSmallAngleS_LightEffect;

void init_Movement_Constants_fSmallAngleS_LightEffect()
{
    fSmallAngleS_LightEffect = DEG_1_LightEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LightEffect

// @f4 0x142a96850  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LightEffect {
extern float DEG_1_LightEffect;
extern float fSmallAngleSpeedS_LightEffect;

void init_Movement_Constants_fSmallAngleSpeedS_LightEffect()
{
    fSmallAngleSpeedS_LightEffect = DEG_1_LightEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LightEffect

// @f4 0x142a96870  game/magic/LightEffect.cpp:68
namespace ns_init_lightRegistrar {
extern unsigned char lightRegistrar[];

void LightEffect_Instantiate();
void CheckLightTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_lightRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(lightRegistrar, EffectArchetypes::LIGHT, LightEffect_Instantiate, 0, CheckLightTarget);
}
}   // namespace ns_init_lightRegistrar

// @f4 0x142a968a0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_LightEffect;
extern float vBS2HkScaleSC_LightEffect;
extern float vBS2HkScaleSC_m128_f32_1_LightEffect;
extern float vBS2HkScaleSC_m128_f32_2_LightEffect;

void init_bhkConvert_vBS2HkScaleSC_LightEffect()
{
	vBS2HkScaleSC_LightEffect = fBS2HkScaleSC_LightEffect;
	vBS2HkScaleSC_m128_f32_1_LightEffect = fBS2HkScaleSC_LightEffect;
	vBS2HkScaleSC_m128_f32_2_LightEffect = fBS2HkScaleSC_LightEffect;
}

// @f4 0x142a968d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_LightEffect {
extern float fHk2BSScaleSC_LightEffect;
extern float vHk2BSScaleSC_LightEffect;
extern float vHk2BSScaleSC_m128_f32_1_LightEffect;
extern float vHk2BSScaleSC_m128_f32_2_LightEffect;

void init_bhkConvert_vHk2BSScaleSC_LightEffect()
{
	vHk2BSScaleSC_LightEffect = fHk2BSScaleSC_LightEffect;
	vHk2BSScaleSC_m128_f32_1_LightEffect = fHk2BSScaleSC_LightEffect;
	vHk2BSScaleSC_m128_f32_2_LightEffect = fHk2BSScaleSC_LightEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LightEffect

// @f4 0x142bd5350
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

// @f4 0x142bd53b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect

// @f4 0x142bd53c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect()
{
}

// @f4 0x142bd53d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect
