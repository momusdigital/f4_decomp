// Functions of game/ai/Actor_Magic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <new>
#include <cstdint>
#include "shared/BSTArrayIterator.h"
#include "shared/ContainerObject.h"
#include "shared/Form.h"
#include "shared/MagicItemTraversalFunctor.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerList.h"
#include "shared/ReadWriteLock.h"
#include "shared/Scratch.h"
#include "types/ScrapHeap.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"
#include "enums/MagicSystem.h"
#include "enums/SOUL_LEVEL.h"
#include "types/ActionInput.h"
#include "types/BGSEquipType.h"

// @f4 0x140e10680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_Magic_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Magic_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Actor_Magic_lambda_3917b636_operator_call

// @f4 0x140e106d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Magic_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Magic_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_Magic_lambda_4b841932_operator_call

// @f4 0x140e10720  game/ai/Actor_Magic.cpp:105
namespace ns_SoulsTrapped_RegisterSink {
struct Object;
struct Owner;
Owner* SoulsTrapped_QEventSource(Object* object);
void BSTEventSource_SoulsTrapped_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SoulsTrapped_RegisterSink(Object* apSink)
{
    BSTEventSource_SoulsTrapped_Event_RegisterSink(SoulsTrapped_QEventSource(apSink), apSink);
}
}   // namespace ns_SoulsTrapped_RegisterSink

// @f4 0x140e10750  game/ai/Actor_Magic.cpp:110
namespace ns_SoulsTrapped_UnregisterSink {
struct Object;
struct Owner;
Owner* SoulsTrapped_QEventSource(Object* object);
void BSTEventSource_SoulsTrapped_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SoulsTrapped_UnregisterSink(Object* apSink)
{
    BSTEventSource_SoulsTrapped_Event_UnregisterSink(SoulsTrapped_QEventSource(apSink), apSink);
}
}   // namespace ns_SoulsTrapped_UnregisterSink

// @f4 0x140e10780  game/ai/Actor_Magic.cpp:132
namespace ns_SpellsLearned_RegisterSink {
struct Object;
struct Owner;
Owner* SpellsLearned_QEventSource(Object* object);
void BSTEventSource_SpellsLearned_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpellsLearned_RegisterSink(Object* apSink)
{
    BSTEventSource_SpellsLearned_Event_RegisterSink(SpellsLearned_QEventSource(apSink), apSink);
}
}   // namespace ns_SpellsLearned_RegisterSink

// @f4 0x140e107b0  game/ai/Actor_Magic.cpp:137
namespace ns_SpellsLearned_UnregisterSink {
struct Object;
struct Owner;
Owner* SpellsLearned_QEventSource(Object* object);
void BSTEventSource_SpellsLearned_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpellsLearned_UnregisterSink(Object* apSink)
{
    BSTEventSource_SpellsLearned_Event_UnregisterSink(SpellsLearned_QEventSource(apSink), apSink);
}
}   // namespace ns_SpellsLearned_UnregisterSink

// @f4 0x140e107e0  game/ai/Actor_Magic.cpp:2161
namespace ns_Actor_SetRefraction {
float ReadOptionalFloatAt8Offset44C(const float* const* ptr);

void BSLightingShaderProperty_SetRefractionRecurse(void* target, uint8_t flag, float value, int zero);
void ExtraDataList_SetRefractionPropertyExtra(void* target, uint8_t flag, float value);

class ExtraDataList;
struct Actor {
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v028();
    virtual void v030();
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
    virtual void v190();
    virtual void v198();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v260();
    virtual void v268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v380();
    virtual void v388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v458();
    virtual void* getTarget460();
    uint8_t pad08[0xf8];
    ExtraDataList* spExtraList;
    uint8_t pad108[0x1f8];
    const float* const* pCurrentProcess;
};

void Actor_SetRefraction(Actor* self, bool abEnable, float afRefractionPower)
{
    float chosen = afRefractionPower;
    if (abEnable && !(afRefractionPower > 0.0f) && self->pCurrentProcess != 0)
        chosen = ReadOptionalFloatAt8Offset44C(self->pCurrentProcess);

    uint8_t useFlag = abEnable;
    if (abEnable && !(chosen > 0.0f))
        useFlag = 0;

    void* target = self->getTarget460();
    BSLightingShaderProperty_SetRefractionRecurse(target, useFlag, chosen, 0);
    ExtraDataList_SetRefractionPropertyExtra(self->spExtraList, useFlag, afRefractionPower);
}
}   // namespace ns_Actor_SetRefraction

// @f4 0x140e10890  game/ai/Actor_Magic.cpp:1324
namespace ns_Actor_AddSpell {
// src: PC_PDB_2019 0x140e10890

class TESForm {
public:
    void** m_vtable;
};

class TESObjectREFR : public TESForm {
public:
};

class MagicItem : public TESForm {
public:
    unsigned int data[8];
};

class SpellItem : public MagicItem {
public:
    unsigned int data2[12];
};

class ForEachSpellVisitor {
public:
    void** m_vtable;
};

class MagicTarget {
public:
    char pad00[0x110];
};

class CombatController {
public:
    char data[8];
};

// The functor that applies a permanent magic effect to a magic caster.
class CastPermanentMagicFunctor {
public:
    void* pCaster;                  // 0x00
    TESObjectREFR* pActor;                   // 0x08
    void* pfnNewVoicePower;         // 0x10
    unsigned char eSourceFormType;  // 0x18
    unsigned char eTargetFormType;  // 0x19
    unsigned char bFlags : 3;       // 0x1a
};

template <uint32_t NBytes>
class BSTSmallArrayHeapAllocator {
public:
    void* Data() const {
        return (capacity & 0x80000000u) ? (void*)u.inlineBuffer : u.heapBuffer;
    }

    unsigned int capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    } u;
    BSTArrayBase array;   // the element count lives past the storage
};

class Actor : public TESObjectREFR, public MagicTarget {
public:
    bool AddSpell(SpellItem* apSpellIn);

    char pad128[0x210];
    CombatController* pCombatController;
    char pad330[0x80];
    BSTSmallArrayHeapAllocator<8> AddedSpellsA;
};

union Scratch {
    void* array[2];
    CastPermanentMagicFunctor functor;
    struct { void* vtable; SpellItem* spell; bool found; } visitor;
    char event[0x20];
    void* evt[2];
};

extern "C" bool MagicItem_IsPermanent(MagicItem* a);
extern "C" bool MagicTarget_IsSpellTarget(MagicTarget* a, MagicItem* b);
extern "C" void CombatController_SetInventoryDirty(CombatController* a, bool b);
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" void BGSStoryEventManager_AddEvent(void* a, unsigned int b, const void* c);
extern "C" void BGSNewVoicePowerEvent_ctor(void* a, TESObjectREFR* b, TESForm* c);
extern "C" void Actor_ForEachSpell(Actor* a, ForEachSpellVisitor* b);
extern "C" int CastPermanentMagicFunctor_operator_call(CastPermanentMagicFunctor* a, MagicItem* b);
extern "C" void* SpellsLearned_QEventSource();
struct SpellsLearnedEvent {};
extern "C" void BSTEventSource_SpellsLearned_Event_Notify(void* a, const SpellsLearnedEvent& b);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void*, void*, unsigned int, unsigned int);

extern "C" unsigned int BGSNewVoicePowerEvent_uiIndex;
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" char HasSpellVisitor_vftable;
extern "C" char AddSpellPermanentMagicSuccessCallback;
extern "C" char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;


bool Actor::AddSpell(SpellItem* apSpellIn)
{
    if (!apSpellIn)
        goto fail;

    {
        Scratch scratch;
        if (MagicItem_IsPermanent(apSpellIn)) {
            if (!MagicTarget_IsSpellTarget((MagicTarget*)((char*)this + 0x110), apSpellIn)) {
                void* (__thiscall **vt)(Actor*, int) = (void* (__thiscall **)(Actor*, int))this->m_vtable;
                void* caster = vt[0x3e0 / 8](this, 3);
                if (caster) {
                    scratch.functor.bFlags = 0;
                    scratch.functor.pCaster = caster;
                    scratch.functor.pfnNewVoicePower = (void*)&AddSpellPermanentMagicSuccessCallback;
                    scratch.functor.pActor = this;
                    scratch.functor.eSourceFormType = 0xff;
                    scratch.functor.eTargetFormType = MICN_ID;
                    CastPermanentMagicFunctor_operator_call(&scratch.functor, apSpellIn);
                }
            }
        }

        scratch.visitor.vtable = (void*)&HasSpellVisitor_vftable;
        scratch.visitor.spell = apSpellIn;
        scratch.visitor.found = false;
        Actor_ForEachSpell(this, (ForEachSpellVisitor*)&scratch.visitor);
        if (scratch.visitor.found)
            goto fail;

        BSTSmallArrayHeapAllocator<8>* alloc = &AddedSpellsA;
        scratch.array[0] = (void*)&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        scratch.array[1] = alloc;
        unsigned int index = BSTArrayBase_AddUninitialized(
            &alloc->array,
            &*(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >*)scratch.array,
            alloc->capacity & 0x7fffffffu, 8);
        if (index != (unsigned int)-1) {
            SpellItem** item = (SpellItem**)alloc->Data() + index;
            if (item)
                *item = apSpellIn;
        }

        if (pCombatController)
            CombatController_SetInventoryDirty(pCombatController, true);

        unsigned int formType = ((unsigned int (__thiscall *)(MagicItem*))apSpellIn->m_vtable[0x338 / 8])(apSpellIn);
        if (formType == 0xb) {
            BGSNewVoicePowerEvent_ctor(scratch.event, this, apSpellIn);
            BGSStoryEventManager_AddEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSNewVoicePowerEvent_uiIndex, scratch.event);
            return true;
        }

        if (this == TESObjectREFR_pPlayerRefr) {
            if (((unsigned int (__thiscall *)(MagicItem*))apSpellIn->m_vtable[0x338 / 8])(apSpellIn) == 0)
                goto notify;
        }
        if (((unsigned int (__thiscall *)(MagicItem*))apSpellIn->m_vtable[0x338 / 8])(apSpellIn) != 9)
            return true;

    notify:
        {
            SpellsLearnedEvent ev;
            BSTEventSource_SpellsLearned_Event_Notify(SpellsLearned_QEventSource(), ev);
        }
        return true;
    }
fail:
    return false;
}
}   // namespace ns_Actor_AddSpell

// @f4 0x140e10a60  game/ai/Actor_Magic.cpp:1374
namespace ns_Actor_RemoveSpell {
class ActiveEffect;
class Actor;
class TESForm;
class SpellItem;

namespace MagicSystem {
enum SpellType { kDisease = 1, kPower = 2 };
}

class TESForm {};

class MagicItem : public TESForm {
public:
    bool IsPermanent() const;
    MagicSystem::SpellType GetSpellType() const { return vtable->getSpellType(this); }

private:
    struct VTable {
        void* beforeGetSpellType[0x338 / sizeof(void*)];
        MagicSystem::SpellType (*getSpellType)(const MagicItem*);
    };
    const VTable* vtable;
};

class SpellItem : public MagicItem {};

extern "C" const uint32_t BSUntypedPointerHandle_21_5_hNull;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class MagicTarget {
public:
    bool Dispel(const MagicItem*, BSPointerHandle<Actor>, ActiveEffect*);

private:
    void* vtable;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSCureEvent {
public:
    explicit BGSCureEvent(TESForm* disease);

private:
    TESForm* curedDisease;
};

extern "C" const uint32_t BGSCureEvent_uiIndex; // BGSCureEvent's event ID.

class BGSStoryEventManager {
public:
    void AddEvent(const BGSCureEvent& event) { AddEvent(BGSCureEvent_uiIndex, &event); }

protected:
    unsigned AddEvent(unsigned eventID, const void* event);
};

class CombatController {
public:
    void SetInventoryDirty(bool);
};

void EraseInlineRangeByMovingTailOfItemSize8(unsigned char*, unsigned, unsigned);

template <class T> class BSTSmallArrayHeapAllocator {
protected:
    enum { kInline = 0x80000000u };
    uint32_t capacityAndFlags;
    union {
        T* heap;
        T inlineItems[1];
    } storage;
};

template <class T> class BSTSmallArray : public BSTSmallArrayHeapAllocator<T>, public BSTArrayBase {
public:
    unsigned Find(const T& item) const
    {
        unsigned index = UINT32_MAX;
        for (unsigned i = 0; i < this->size && index == UINT32_MAX; ++i) {
            const T* data = this->capacityAndFlags & this->kInline ? this->storage.inlineItems : this->storage.heap;
            if (data[i] == item)
                index = i;
        }
        return index;
    }

    void Erase(unsigned index) { EraseInlineRangeByMovingTailOfItemSize8(reinterpret_cast<unsigned char*>(this), index, 1); }
};

class Actor {
public:
    bool RemoveSpell(SpellItem* spell);
    void RemoveCastPower(SpellItem*);
    void DeselectSpell(MagicItem*);

private:
    char beforeMagicTarget[0x110];
    MagicTarget magicTarget;
    char beforeCombatController[0x328 - 0x118];
    CombatController* combatController;
    char beforeAddedSpells[0x3b0 - 0x330];
    BSTSmallArray<SpellItem*> addedSpells;
};

// src: PC_PDB_2019 0x140e10a60
bool Actor::RemoveSpell(SpellItem* spell)
{
    bool dispelled = false;
    if (spell) {
        if (spell->IsPermanent()) {
            dispelled = magicTarget.Dispel(spell, BSPointerHandle<Actor>(), 0);
            if (spell->GetSpellType() == MagicSystem::kDisease) {
                BGSCureEvent event(spell);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(event);
            }
        }
        const unsigned index = addedSpells.Find(spell);
        if (index < addedSpells.size) {
            if (combatController)
                combatController->SetInventoryDirty(true);
            if (spell->GetSpellType() == MagicSystem::kPower)
                RemoveCastPower(spell);
            DeselectSpell(spell);
            addedSpells.Erase(index);
            dispelled = true;
        }
    }
    return dispelled;
}
}   // namespace ns_Actor_RemoveSpell

// @f4 0x140e10d40  game/ai/Actor_Magic.cpp:1574
namespace ns_Actor_SetAlpha {
// Actor_SetAlpha: Actor, virtual function slot 252. The address placeholder is used
// because the game's own name for this slot is not known.

// A returned object with a float at offset 0x118.
struct Float118 {
    char unk00[0x118];
    float value;
};

// The relevant part of the Actor vtable: the two slots reached by this function.
struct ActorVTable {
    char unk00[0x458];
    Float118* (*slot458)(void* self, bool which);
    Float118* (*slot460)(void* self);
};

// The Actor layout fields used here.
class AIProcess;
struct Actor {
    ActorVTable* vtable;
    char unk08[0x2f8];
    AIProcess* pCurrentProcess;
};

extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void AIProcess_SetMaxAlpha(void* target, float value);
extern "C" void* TESObjectREFR_pPlayerRefr;

void Actor_SetAlpha(Actor* self, float afNewAlpha) {
    if (Actor_GetProcessLevel(self))
        return;

    AIProcess_SetMaxAlpha(self->pCurrentProcess, afNewAlpha);

    if (self == TESObjectREFR_pPlayerRefr) {
        Float118* result = self->vtable->slot458(self, false);
        if (result)
            result->value = afNewAlpha;
        result = self->vtable->slot458(self, true);
        if (result)
            result->value = afNewAlpha;
    } else {
        Float118* result = self->vtable->slot460(self);
        if (result)
            result->value = afNewAlpha;
    }
}
}   // namespace ns_Actor_SetAlpha

// @f4 0x140e10dd0  game/ai/Actor_Magic.cpp:1607
namespace ns_Actor_GetAlpha {
extern float real_3f800000;

int Actor_GetProcessLevel(void* self);
float AIProcess_QMaxAlpha(void* object);

class AIProcess;
struct Actor {
    char unk000[0x300];
    AIProcess* pCurrentProcess;
};

float Actor_GetAlpha(Actor* self)
{
    if (Actor_GetProcessLevel(self) == 0) {
        return AIProcess_QMaxAlpha(self->pCurrentProcess);
    }
    return real_3f800000;
}
}   // namespace ns_Actor_GetAlpha

// @f4 0x140e10e10  game/ai/Actor_Magic.cpp:1618
namespace ns_Actor_GetAlphaMult {
extern "C" float AIProcess_GetAlphaMult(void* rcx);

extern "C" {
    extern float real_3f800000;
}

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
};

extern "C" float Actor_GetAlphaMult(Actor* self)
{
    void* ptr = self->pCurrentProcess;
    if (ptr != nullptr)
    {
        return AIProcess_GetAlphaMult(ptr);
    }

    return real_3f800000;
}
}   // namespace ns_Actor_GetAlphaMult

// @f4 0x140e10e30  game/ai/Actor_Magic.cpp:1622
namespace ns_Actor_SetAlphaMult {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;
    void SetAlphaMult();
};

void AIProcess_SetAlphaMult(Part* part);

// Passes the part on when there is one.
void Actor::SetAlphaMult()
{
    if (pCurrentProcess)
        AIProcess_SetAlphaMult(pCurrentProcess);
}
}   // namespace ns_Actor_SetAlphaMult

// @f4 0x140e10ea0  game/ai/Actor_Magic.cpp:499
namespace ns_Actor_SetCurrentWeaponEnchantment {
struct Actor;
struct Localm18;
struct Result0;
class TBO_InstanceData;

struct Actor
{
	char pad00[0xf8];
	unsigned __int64 pInventoryList;
    void SetCurrentWeaponEnchantment(unsigned __int64 auiArg1);
};

struct Localm18
{
	char pad00[0x8];
	TBO_InstanceData* p8;
};

struct Result0
{
	unsigned __int64 u0;
};

class TBO_InstanceData
{

public:
	virtual unsigned __int64 V0(unsigned int);
	volatile long u8;
};

Result0* Actor_GetCurrentWeapon(Actor*, void*);
unsigned __int64 BGSInventoryList_EnchantObject(unsigned __int64, unsigned __int64, unsigned __int64);

void Actor::SetCurrentWeaponEnchantment(unsigned __int64 apEnchantment)
{
	Localm18 kLocalm18;
	if (pInventoryList)
	{
	Result0* currentWeapon = Actor_GetCurrentWeapon(this, &kLocalm18);
	unsigned __int64 enchantObject = BGSInventoryList_EnchantObject(pInventoryList, currentWeapon->u0, apEnchantment);
	TBO_InstanceData* v0 = kLocalm18.p8;
	unsigned __int64 v2;
	v2 = enchantObject;
	if (v0)
	{
	unsigned __int64 v1;
	v1 = enchantObject;
	if (!_InterlockedDecrement(&v0->u8))
	{
	unsigned __int64 r2 = v0->V0(1);
	v1 = r2;
	}
	v2 = v1;
	}
	}
}
}   // namespace ns_Actor_SetCurrentWeaponEnchantment

// @f4 0x140e11710  game/ai/Actor_Magic.cpp:263
extern int BGSEquipIndex_DEFAULT;
void TESObjectREFR_GetEquipSlot(void*, int);

void Actor_GetMagicEquipSlot(void* apArg1)
{
    TESObjectREFR_GetEquipSlot(apArg1, BGSEquipIndex_DEFAULT);
}

// @f4 0x140e11730  game/ai/Actor_Magic.cpp:243
// src: reasoned — constant 1
int Actor_GetMagicCastingSource_BGSEquipSlot()
{
    return 1;
}

// @f4 0x140e11740  game/ai/Actor_Magic.cpp:253
// Returns the fixed value 0x1; what the value means is not known yet.
int Actor_GetMagicCastingSource_BGSEquipIndex()
{
    return 0x1;
}

// @f4 0x140e117f0  game/ai/Actor_Magic.cpp:290
// src: reasoned layout from this function: the owner (a table of pointers at +0x3C8; slot 4 means none)
struct SlotTableOwner {
    uint8_t unk000[0x3c8];
    void* slots[4];   // 3C8
};

// src: the function's name is not known. Returns the pointer in the slot, or null for slot 4.
void* Actor_GetMagicCasterAt(SlotTableOwner* owner, int32_t slot)
{
    if (slot != 4) {
        return owner->slots[slot];
    }
    return 0;
}

// @f4 0x140e118e0  game/ai/Actor_Magic.cpp:1967
namespace ns_Actor_AddCastPower_Actor_Magic {
class Actor;
extern "C" float MagicUtilities_GetCooldownTimer(void* self);
extern "C" void Actor_AddCastPower_float(void* self, void* other, float value);
extern "C" void* TESObjectREFR_pPlayerRefr;

struct SpellItem {
    void* vtable;
};

extern "C" void Actor_AddCastPower_Actor_Magic(Actor* self, SpellItem* apPower)
{
    if (apPower == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(apPower);
    int type = reinterpret_cast<int (*)(void*)>(vtbl[0x338 / 8])(apPower);
    if (type == 2 || self == TESObjectREFR_pPlayerRefr) {
        float f = MagicUtilities_GetCooldownTimer(apPower);
        Actor_AddCastPower_float(self, apPower, f);
    }
}
}   // namespace ns_Actor_AddCastPower_Actor_Magic

// @f4 0x140e11940  game/ai/Actor_Magic.cpp:1862
namespace ns_Actor_CheckResistance {
class ActorValueInfo;
class TESBoundObject;
class TESObjectREFR { public: bool WearingObject(TESBoundObject* o, unsigned* p) const; };
class ActorValueOwner { public: virtual void v0(); virtual float GetValue(const ActorValueInfo* av) const; };
class EffectSetting
{
public:
    char unk00[0xf0];
    int data_eCastingType;
    int data_eDelivery;
    const ActorValueInfo* GetResistanceVariable() const;
};
class EffectItem
{
public:
    char unk00[0x10];
    EffectSetting* pEffectSetting;
    float GetMagnitude() const;
};
class MagicItem
{
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v005(); virtual void v006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v050(); virtual void v051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject();
    virtual void GetWaterType(); virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void v078(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void v082(); virtual void IncRef(); virtual void DecRef();
    virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType(); virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void v094();
    virtual void v095(); virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D();
    virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale();
    virtual int GetType() const;
    virtual void w000(); virtual void w001(); virtual void w002(); virtual void w003(); virtual void w004();
    virtual void w005(); virtual void w006(); virtual void w007(); virtual void w008();
    virtual bool IsFoodOrPoison() const;
};
namespace MagicUtilities { const ActorValueInfo* GetSpellResistance(const MagicItem& s); }
struct CombatFormulas { static float CalcResistedPercentage(const ActorValueInfo& av, float mag, float cur); };
extern const float real_3f800000;
class Actor
{
public:
    float Actor_CheckResistance(const MagicItem* apSpell, EffectItem* apEffect, TESBoundObject* apSource) const;
};
// src: PC_PDB_2019 0x140e11940
float Actor::Actor_CheckResistance(const MagicItem* apSpell, EffectItem* apEffect, TESBoundObject* apSource) const
{
    if (apSpell && apEffect)
    {
        if (apSpell->GetType() == 6)
        {
            EffectSetting* es = apEffect->pEffectSetting;
            if (es && es->data_eCastingType == 0 && es->data_eDelivery == 0 && apSource && ((const TESObjectREFR*)(this - 0x110))->WearingObject(apSource, 0))
                return real_3f800000;
        }
        if (apSpell->GetType() != 8 || !apSpell->IsFoodOrPoison())
        {
            const ActorValueInfo* av = MagicUtilities::GetSpellResistance(*apSpell);
            const float one = real_3f800000;
            float a;
            if (av)
            {
                float cur = ((const ActorValueOwner*)(this - 0xb8))->GetValue(av);
                a = CombatFormulas::CalcResistedPercentage(*av, apEffect->GetMagnitude(), cur);
            }
            else
                a = one;
            float b = one;
            const ActorValueInfo* av2 = apEffect->pEffectSetting->GetResistanceVariable();
            if (av2)
            {
                float cur = ((const ActorValueOwner*)(this - 0xb8))->GetValue(av2);
                b = CombatFormulas::CalcResistedPercentage(*av2, apEffect->GetMagnitude(), cur);
            }
            return b * a;
        }
    }
    return real_3f800000;
}
}   // namespace ns_Actor_CheckResistance

// @f4 0x140e11bd0  game/ai/Actor_Magic.cpp:1802
namespace ns_Actor_EffectAdded {
// Reacts to a magic effect being added to an actor: refreshes the AI process flare flags the effect affects and
// triggers a pain reaction for hostile effects.

class EffectSetting;
class ActiveEffectList;

namespace MagicSystem {
    // src: PC_PDB_2019 (enum name)
    enum FlareType {
        kNoFlare
    };

    // src: PC_PDB_2019 0x14007bdb0
    FlareType CheckEffectFlares(const EffectSetting* effect);
    // src: PC_PDB_2019 0x14007bdc0
    FlareType CheckEffectTriggersFlare(const EffectSetting* effect);
}

// The base effect of a magic effect.  src: PC_PDB_2019 (class name)
class EffectSetting {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t pMenuDispObject;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pKeywordsA;
    uint64_t unk58;
    uint64_t pFilterValidationFunction;
    uint64_t pFilterValidationItem;
    // The Painless flag (bit 26, as in the Skyrim effect flags).  src: reasoned name
    bool IsPainless() const { return (flags >> 26) & 1; }

    uint32_t flags;
};

// One effect entry of a magic item.  src: PC_PDB_2019 (class name)
class EffectItem {
public:
    // src: PC_PDB_2019 0x14006d2f0
    uint32_t GetHostileFlag() const;
};

// The spell or other magic item an active effect comes from.  src: reasoned name
class MagicItem {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void Unk_4E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk_52();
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
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual bool IsFood();
};

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4eb80
    EffectSetting* QEffectSetting() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t HitEffectController_pEffect;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spSourceNode_m_pObject;
    MagicItem* spell;
    EffectItem* effect;
};

// src: PC_PDB_2019 (class name)
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e78030
    bool ShouldCheckFlare(ActiveEffectList* effects, MagicSystem::FlareType flare);
    // src: PC_PDB_2019 0x140e78100
    void SetRefreshFlareFlags();
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
    uint32_t unk0C;
};

// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
    struct Event;
}

// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder {
public:
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

// Something magic effects can be applied to.  src: PC_PDB_2019 (class name)
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

protected:
    virtual void EffectAdded(ActiveEffect* effect);

public:
    uint64_t pPostUpdateDispelList;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR, public MagicTarget {
public:
    // src: PC_PDB_2019 0x140da2350
    void TriggerPain(bool hit, bool force);

protected:
    void EffectAdded(ActiveEffect* effect);

public:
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140e11bd0
void Actor::EffectAdded(ActiveEffect* apEffect)
{
    if (!apEffect || !currentProcess) {
        return;
    }
    MagicSystem::FlareType flare = MagicSystem::CheckEffectFlares(apEffect->QEffectSetting());
    if (flare && !currentProcess->ShouldCheckFlare(GetActiveEffectList(), flare)) {
        currentProcess->SetRefreshFlareFlags();
    }
    flare = MagicSystem::CheckEffectTriggersFlare(apEffect->QEffectSetting());
    if (flare) {
        currentProcess->ShouldCheckFlare(GetActiveEffectList(), flare);
    }
    if (static_cast<uint8_t>(apEffect->effect->GetHostileFlag()) && apEffect->spell->GetSpellType() != 4 && !apEffect->QEffectSetting()->IsPainless()
        && !apEffect->spell->IsFood()) {
        TriggerPain(true, true);
    }
}
}   // namespace ns_Actor_EffectAdded

// @f4 0x140e11ce0  game/ai/Actor_Magic.cpp:1842
namespace ns_Actor_EffectRemoved {
class ActiveEffect;
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" int MagicSystem_CheckEffectFlares(void* self);
extern "C" void AIProcess_SetRefreshFlareFlags(void* self);

struct Actor {
    uint8_t unk00[0x1f0];
    void* ptr1f0;
};

extern "C" void Actor_EffectRemoved(Actor* self, ActiveEffect* apEffect)
{
    if (apEffect == nullptr) {
        return;
    }
    if (self->ptr1f0 != nullptr) {
        void* p = ActiveEffect_QEffectSetting(apEffect);
        if (MagicSystem_CheckEffectFlares(p) != 0) {
            AIProcess_SetRefreshFlareFlags(self->ptr1f0);
        }
    }
}
}   // namespace ns_Actor_EffectRemoved

// @f4 0x140e11d30  game/ai/Actor_Magic.cpp:1896
namespace ns_Actor_CheckAbsorb {
class Actor;
class MagicItem;
class EffectItem;
class ActorValueInfo;
class NiAVObject;
class ModelReferenceEffect;

extern SettingT<GameSettingCollection> fMagicAbsorbVisualTimer;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int maximum);
}

float GetAdjustedNonnegativeAmount(const void* effect, void* target);

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* absorbChance;
    ActorValueInfo* actionPoints;
};

enum ACTOR_VALUE_MODIFIER { kDamageModifier = 2 };

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
    virtual float GetBaseActorValue(const ActorValueInfo& value) const;
    virtual void SetBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float amount);
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    unsigned char formAndReferenceInterfaces[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    unsigned char referenceState[0xb0];
};

class MagicTarget {
protected:
    virtual bool CheckAbsorb(Actor* caster, MagicItem* spell, const EffectItem* effect);

private:
    unsigned char magicTargetState[0x10];
};

class AIProcess {
public:
    float GetAbsorbTimer() const;
    void SetAbsorbTimer(float duration);
};

enum PROCESS_TYPE { kHighProcess = 0 };
extern "C" PROCESS_TYPE Actor_GetProcessLevel(const Actor* actor);

class TESForm {
public:
    bool IsArtObject() const { return formType == 0x81; }

private:
    unsigned char formData[0x1a];
    unsigned char formType;
};

class BGSArtObject : public TESForm {};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
    unsigned char beforeAbsorbArt[0x7c8];
public:
    TESForm* absorbArt;
};

class ReferenceEffect {
public:
    template <class Art, class Effect>
    static Effect* InstantiateTransientHitEffect(TESObjectREFR* target, Art* art, float duration, TESObjectREFR* facing,
                                                  bool attachToCamera, bool inheritRotation, NiAVObject* node, bool useRoot);
};

class Actor : public TESObjectREFR, public MagicTarget {
public:
    float GetActorValue(const ActorValueInfo& value) const override;
    void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float amount) override;

protected:
    bool CheckAbsorb(Actor* caster, MagicItem* spell, const EffectItem* effect) override;

private:
    unsigned char actorState[0x300 - 0x128];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140e11d30
bool Actor::CheckAbsorb(Actor* apCaster, MagicItem*, const EffectItem* apEffectItem) {
    const int roll = static_cast<int>(BSRandom::UnsignedInt(0xffffffff) % 100);
    const ActorValueInfo& absorbChance = *ActorValue::QInstance().absorbChance;
    const int chance = static_cast<int>(GetActorValue(absorbChance));
    if (roll < chance) {
        const ActorValueInfo& actionPoints = *ActorValue::QInstance().actionPoints;
        ModActorValue(kDamageModifier, actionPoints, GetAdjustedNonnegativeAmount(apEffectItem, 0));
        if (Actor_GetProcessLevel(this) == kHighProcess && !(currentProcess->GetAbsorbTimer() > 0.0f)) {
            TESForm* form = BGSDefaultObjectManager::QInstance().absorbArt;
            if (form && form->IsArtObject()) {
                const float duration = fMagicAbsorbVisualTimer.uValue.f;
                ReferenceEffect::InstantiateTransientHitEffect<BGSArtObject, ModelReferenceEffect>(
                    this, static_cast<BGSArtObject*>(form), duration, apCaster, false, true, 0, false);
                currentProcess->SetAbsorbTimer(duration);
                return true;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_Actor_CheckAbsorb

// @f4 0x140e11e80  game/ai/Actor_Magic.cpp:2046
struct Actor_IsInCastPowerList_Node
{
    void*               item; // 0x00
    uint64_t            unk08;
    Actor_IsInCastPowerList_Node* next; // 0x10
};

// Reasoned: whether the list (0x408) contains the item.
struct Actor_IsInCastPowerList_Object
{
    bool Actor_IsInCastPowerList(void* item) const;

    uint8_t             unk00[0x408];
    Actor_IsInCastPowerList_Node* list; // 0x408
};

bool Actor_IsInCastPowerList_Object::Actor_IsInCastPowerList(void* item) const
{
    bool found = false;
    for (const Actor_IsInCastPowerList_Node* node = list; node && !found; node = node->next)
        found = node->item == item;
    return found;
}

// @f4 0x140e11eb0  game/ai/Actor_Magic.cpp:1932
namespace ns_Actor_SaveCastPowers {
class BGSSaveFormBuffer;
class TESForm;

class BGSSaveLoadBuffer
{
public:
    uint8_t* data;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* source, uint32_t size, uint32_t elementSize, uint32_t flags);

    template <class T>
    void SaveData(T value)
    {
        const uint32_t nextPosition = iBufferPosition + sizeof(T);
        if (nextPosition > iBufferSize)
            ExpandBuffer(nextPosition);
        *reinterpret_cast<T*>(Buffer.data + iBufferPosition) = value;
        iBufferPosition = nextPosition;
    }

    void SaveData(const void* source, uint32_t size)
    {
        if (size == 4)
            SaveData(*static_cast<const uint32_t*>(source));
        else if (size == 2)
            SaveData(*static_cast<const uint16_t*>(source));
        else
            SaveDataEndian(source, size, size, 0);
    }

protected:
    void ExpandBuffer(uint32_t newSize);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint64_t Header[2];
    TESForm* pForm;
};

// One power being cast, kept in a singly linked list.
class CastPowerItem
{
public:
    uint32_t ItemsInList() const
    {
        uint32_t uiCount = 1;
        for (const CastPowerItem* pItem = pNext; pItem; pItem = pItem->pNext)
            ++uiCount;
        return uiCount;
    }

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    TESForm* pPower;
    float fTimer;
    CastPowerItem* pNext;
};

class Actor
{
public:
    void SaveCastPowers(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t uiReferenceData[0x408];
    CastPowerItem* pCastPowerItems;
};

// src: PC_PDB_2019 0x140e11eb0
void Actor::SaveCastPowers(BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t icount;
    if (pCastPowerItems)
    {
        icount = pCastPowerItems->ItemsInList();
        apSaveGameBuffer->SaveData(&icount, sizeof icount);
        pCastPowerItems->SaveGame(apSaveGameBuffer);
    }
    else
    {
        icount = 0;
        apSaveGameBuffer->SaveData(&icount, sizeof icount);
    }
}
}   // namespace ns_Actor_SaveCastPowers

// @f4 0x140e11f70  game/ai/Actor_Magic.cpp:1949
namespace ns_Actor_LoadCastPowers {
class Actor;
class BGSLoadFormBuffer;
struct Object;
struct Object2;

void BGSLoadGameBuffer_LoadDataEndian(void* reader, uint32_t* out, uint32_t count, uint32_t itemSize);
void BGSLoadGameBuffer_LoadFormID(void* reader, uint32_t* out);
Object2* TESForm_GetFormByNumericID(uint32_t formId);
void Actor_AddCastPower_float(void* target, Object* spell, float magnitude);

extern void* SpellItem_RTTI_Type_Descriptor;
extern void* TESForm_RTTI_Type_Descriptor;

void Actor_LoadCastPowers(Actor* target, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t icastPowerCount;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &icastPowerCount, 4, 4);
    if (icastPowerCount != 0)
    {
        do
        {
            --icastPowerCount;
            uint32_t formId = 0;
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formId);
            Object2* form = TESForm_GetFormByNumericID(formId);
            Object* spell = (Object*)__RTDynamicCast(
                form, 0, &TESForm_RTTI_Type_Descriptor, &SpellItem_RTTI_Type_Descriptor, 0);
            float ftimeRemaining;
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (uint32_t*)&ftimeRemaining, 4, 4);
            Actor_AddCastPower_float(target, spell, ftimeRemaining);
        } while (icastPowerCount != 0);
    }
}
}   // namespace ns_Actor_LoadCastPowers

// @f4 0x140e12040  game/ai/Actor_Magic.cpp:539
namespace ns_Actor_Eat {
class BSReadWriteLock;
class BGSInventoryItem;
class TESBoundObject;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *) throw();
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem() throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
struct SmallArrayFunctor {
  const void *const *vtable;
  void *allocator;
};

class BSReadWriteLock {
public:
  void LockForRead() { BSReadWriteLock_LockForRead(this); }
  void UnlockRead() { BSReadWriteLock_UnlockRead(this); }
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
  ~BSAutoReadLock() {
    if (lock)
      lock->UnlockRead();
  }
  BSReadWriteLock *lock;
};

struct SmallAllocator16 {
  SmallAllocator16() {
    capacity = 0;
    local = 1;
  }
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[16];
  };
  void *GetData() { return local ? buffer : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
  SmallUIntArray() { BSTArrayBase_ctor(this); }
  ~SmallUIntArray() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const unsigned &item) {
    SmallArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
    functor.allocator = this;
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        4);
    if (index != 0xffffffff) {
      unsigned *slot = static_cast<unsigned *>(GetData()) + index;
      if (slot)
        *slot = item;
    }
  }
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
  void *stack;
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArrayHeapAllocator items;
  BSTArrayBase itemsBase;
  char pad6c[0x78 - 0x6c];
  BSReadWriteLock lock;
  struct Iterator {
    BGSInventoryItem *p;
    Iterator(BGSInventoryItem *item) : p(item) {}
    BGSInventoryItem &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &o) const { return p != o.p; }
  };
  Iterator begin() const {
    return !itemsBase.size ? 0 : static_cast<BGSInventoryItem *>(items.data);
  }
  Iterator end() const {
    return !itemsBase.size
               ? 0
               : static_cast<BGSInventoryItem *>(items.data) + itemsBase.size;
  }
};

struct RemoveItemData {
  RemoveItemData(TESBoundObject *object, int count)
      : object(object), count(count), reason(0), pOtherContainer(0),
        pDropLoc(0), pRotate(0) {}
  SmallUIntArray stackData;
  TESBoundObject *object;
  int count;
  unsigned reason;
  void *pOtherContainer;
  void *pDropLoc;
  void *pRotate;
};

class TESForm;
struct FormMethods {
  void *methods[48];
  bool (*IsMagicItem)(const TESForm *);
};
class TESForm {
public:
  const FormMethods *methods;
  char data[0x1a - 8];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
struct EffectItem {
  char effectData[16];
  TESForm *baseEffect;
};
class IngredientItem : public MagicItem {
public:
  char magicData[0x98 - 0x20];
  EffectItem **effects;
  char allocation[8];
  unsigned effectCount;
  char ingredientData[0x180 - 0xac];
  unsigned short knownEffects;
  void SetIngredientEffectLearned(unsigned) throw();
  unsigned AddIngredientUse(unsigned short) throw();
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct BGSObjectInstance {
  TESForm *object;
  TBO_InstanceData *instance;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
struct IsQuestObjectFunctor {
  TESBoundObject *pObj;
  unsigned uiStackID;
  bool bResult;
  int BGSInventoryList_IsQuestObjectFunctor_operator_call(const BGSInventoryItem &) throw();
};
struct ItemVisitor {
  BGSInventoryItem *scratch;
  IsQuestObjectFunctor *functor;
};
class TESContainer {
public:
  void ForEachContainerObject(ItemVisitor &) throw();
};
class Actor;
class TESObjectREFR;
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
struct ReferenceMethods {
  void *referenceMethods[109];
  void (*RemoveItem)(TESObjectREFR *, ObjectRefHandle *, RemoveItemData &);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char referenceData[0xf8 - 8];
  BGSInventoryList *pInventoryList;
  char extra[16];
  TESContainer *HasContainer() const throw();
  void QuickRelease(MagicItem *, TESObjectREFR *, TESBoundObject *) throw();
};
class MagicTarget {
public:
  void *targetData;
  void StartSpell(MagicItem *) throw();
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
  void Eat(TESBoundObject *, unsigned) throw();
};
class PlayerCharacter : public Actor {
public:
  class ScopedInventoryChangeMessageContext {
    bool SuppressMessages, SuppressAudio;

  public:
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
extern PlayerCharacter *TESObjectREFR_pPlayerRefr;
extern const char *sDiscoveredIngredientEffectEating_uValue_str;
extern unsigned short IngredientItem_iIngredientWortcraftUses_uValue_str;
extern float IngredientItem_fSkillUseModifier;
struct InterfaceManager {
  char menuData[0x1e0];
  unsigned menuCount;
};
extern InterfaceManager *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern float IngredientItem_GetSkillUseModifier() throw();
extern const char *TESFullName_GetFullName_TESForm(const TESForm *) throw();
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...) throw();
extern void SendHUDMessage_ShowHUDMessage(const char *, const char *, bool, bool) throw();
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...) throw();

static inline void DescribeEffect(char (&text)[260], IngredientItem *food,
                                  unsigned i) {
  TESForm *effect = food->effects[i]->baseEffect;
  const char *format = sDiscoveredIngredientEffectEating_uValue_str;
  BSsprintf_char_uint64(text, sizeof(text), format, TESFullName_GetFullName_TESForm(effect),
                TESFullName_GetFullName_TESForm(food));
  SendHUDMessage_ShowHUDMessage(text, "UIAlchemyLearnEffect", true, true);
}
// src: PC_PDB_2019 0x140e12040
void Actor::Eat(TESBoundObject *apFood, unsigned auiStackID) throw() {
  bool canEat = apFood != 0;
  if (canEat) {
    IsQuestObjectFunctor checkFoodForQuestObjectAlias = {apFood, auiStackID,
                                                         false};
    BGSInventoryList *list = pInventoryList;
    if (list) {
      BSAutoReadLock guard(&list->lock);
      for (BGSInventoryItem &item : *list)
        if (checkFoodForQuestObjectAlias.BGSInventoryList_IsQuestObjectFunctor_operator_call(item) != 1)
          break;
    } else if (TESContainer *container = HasContainer()) {
      ItemVisitor callback = {&BGSInventoryItem_GetScratchItem(), &checkFoodForQuestObjectAlias};
      container->ForEachContainerObject(callback);
    }
    canEat = !checkFoodForQuestObjectAlias.bResult;
  }
  if (canEat) {
    float skillUse = 0;
    if (this == TESObjectREFR_pPlayerRefr && apFood->formType == 0x21) {
      IngredientItem *food = static_cast<IngredientItem *>(apFood);
      char effectDescription[260];
      float feffectsToLearn = 1.0f;
      BGSObjectInstance instance(food, 0);
      BGSEntryPoint_HandleEntryPoint(0x48, this, &instance, &feffectsToLearn);
      int n = static_cast<int>(feffectsToLearn);
      float rounded = static_cast<float>(n + (feffectsToLearn - n >= 0.5f));
      unsigned count = static_cast<unsigned>(rounded > 0.0f ? rounded : 0.0f);
      count = food->effectCount < count ? food->effectCount : count;
      unsigned short known = food->knownEffects;
      for (unsigned i = 0; i < count; ++i) {
        if (!(food->knownEffects & (1u << i))) {
          food->SetIngredientEffectLearned(i);
          DescribeEffect(effectDescription, food, i);
        }
      }
      unsigned learned = food->AddIngredientUse(IngredientItem_iIngredientWortcraftUses_uValue_str);
      if (learned != ~0u)
        DescribeEffect(effectDescription, food, learned);
      if (food->knownEffects > known)
        skillUse = -1.0f;
    }
    if (apFood->methods->IsMagicItem(apFood)) {
      MagicItem *magic = static_cast<MagicItem *>(apFood);
      float saved = IngredientItem_GetSkillUseModifier();
      IngredientItem_fSkillUseModifier = skillUse;
      QuickRelease(magic, 0, 0);
      {
        PlayerCharacter::ScopedInventoryChangeMessageContext
            scopedMessageContext(this == TESObjectREFR_pPlayerRefr, false);
        RemoveItemData data(apFood, 1);
        if (auiStackID != ~0u)
          data.stackData.Push(auiStackID);
        ObjectRefHandle removed;
        methods->RemoveItem(this, &removed, data);
      }
      if (this == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuCount > 0)
        StartSpell(magic);
      IngredientItem_fSkillUseModifier = saved;
    }
  }
}
}   // namespace ns_Actor_Eat

// @f4 0x140e12500  game/ai/Actor_Magic.cpp:656
// Actor_DrinkPotion: Actor, virtual function slot 281: runs the visitor callback DrinkPotionSuccessCallback over
// the actor's items for the given target and value; false when there is no target.

struct ItemVisitContext;

bool DrinkPotionSuccessCallback(ItemVisitContext* a_context, void* a_item);

struct ItemVisitContext
{
    void* target;
    void* actor;
    void* found;
    bool (*callback)(ItemVisitContext* a_context, void* a_item);
    unsigned int value;
    bool done;
};

class VisitingActor
{
public:
    bool Actor_DrinkPotion(void* a_target, unsigned int a_value);
    void TESObjectREFR_QuickRelease_MagicUtilities(ItemVisitContext* a_context);
};

bool VisitingActor::Actor_DrinkPotion(void* a_target, unsigned int a_value)
{
    if (a_target) {
        ItemVisitContext context;
        context.target = a_target;
        context.actor = this;
        context.found = 0;
        context.done = false;
        context.callback = DrinkPotionSuccessCallback;
        context.value = a_value;
        TESObjectREFR_QuickRelease_MagicUtilities(&context);
        return true;
    }
    return false;
}

// @f4 0x140e12550  game/ai/Actor_Magic.cpp:531
// Does nothing (an empty override or callback).
void Actor_RemoveCastScroll()
{
}

// @f4 0x140e12560  game/ai/Actor_Magic.cpp:420
namespace ns_Actor_CanCastWornEnchantment {
// Actor::CanCastWornEnchantment: a constant-effect enchantment that binds an item cannot be cast while one of its
// bound-item effects is already active on the actor.

class Actor;
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace MagicSystem
{
    enum CastingType
    {
        kConstantEffect = 0,
        kFireAndForget = 1,
        kConcentration = 2,
        kScroll = 3
    };
}

class EffectItem;

namespace MagicSystem
{
    bool CheckBoundItemEffects(const EffectItem* apEffectA, const EffectItem* apEffectB);
}

class EffectSetting
{
public:
    enum EffectFlag
    {
        kBoundItem = 0x40000
    };
};

class MagicItem
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual MagicSystem::CastingType GetCastingType() const;   // slot 105 (+0x348)

    bool HasEffect(EffectSetting::EffectFlag aeFlag) const;

    unsigned int QEffectCount() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0xa8); }
    EffectItem* QEffect(unsigned int i) const { return (*reinterpret_cast<EffectItem* const* const*>(reinterpret_cast<const char*>(this) + 0x98))[i]; }
};

class EnchantmentItem : public MagicItem
{
};

class ActiveEffect
{
public:

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QBoundItem() const { return ((QFlags() >> 8) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18

    template <class F>
    void ForEach(F& arFunctor)
    {
        ++ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = DataA.ibegin(), itEnd = DataA.iend(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::kContinue)
                break;
        }
        --ucIterating;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    template <class F>
    void ForEachActiveEffect(F& arFunctor)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
            pList->ForEach(arFunctor);
    }
};

class Actor
{
public:
    bool CanCastWornEnchantment(EnchantmentItem* apEnchantment);

    MagicTarget& QMagicTarget() { return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this) + 0x110); }
};

// Stops at the first active bound-item effect that conflicts with the effect to equip.
struct CanCastWornEnchantmentVisitor
{
    explicit CanCastWornEnchantmentVisitor(EffectItem* apToEquip) : pToEquip(apToEquip), bCanCast(true) {}

    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        ActiveEffect* pEffect = arspEffect.get();
        bCanCast = !(pEffect && pEffect->QBoundItem() && MagicSystem::CheckBoundItemEffects(pToEquip, pEffect->QEffect()));
        return bCanCast ? BSContainer::kContinue : BSContainer::kStop;
    }

    EffectItem* pToEquip;
    bool bCanCast;
};

// src: PC_PDB_2019 0x140e12560
bool Actor::CanCastWornEnchantment(EnchantmentItem* apEnchantment)
{
    bool bCanCast = true;
    if (apEnchantment && apEnchantment->GetCastingType() == MagicSystem::kConstantEffect
        && apEnchantment->HasEffect(EffectSetting::kBoundItem))
    {
        for (unsigned int i = 0; i < apEnchantment->QEffectCount() && bCanCast; ++i)
        {
            EffectItem* pItem = apEnchantment->QEffect(i);
            if (pItem)
            {
                CanCastWornEnchantmentVisitor kVisitor(pItem);
                QMagicTarget().ForEachActiveEffect(kVisitor);
                bCanCast = kVisitor.bCanCast;
            }
        }
    }
    return bCanCast;
}
}   // namespace ns_Actor_CanCastWornEnchantment

// @f4 0x140e126d0  game/ai/Actor_Magic.cpp:403
namespace ns_Actor_CanCastAllWornEnchantments {
struct Local8;
struct Localm18;

struct Local8
{
	unsigned char u0;
};

struct Localm18
{
	void* p0;
	unsigned __int64 u8;
};

unsigned __int64 ExtraDataList_GetInstanceData(unsigned __int64);
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_e732fd04(unsigned __int64, unsigned __int64, unsigned __int64, void*);

unsigned int Actor_CanCastAllWornEnchantments(unsigned __int64 auiArg0, unsigned __int64 apObject, unsigned __int64 apExtra)
{
	Localm18 kLocalm18;
	Local8 kLocal8;
	kLocal8.u0 = 1;
	unsigned __int64 v0;
	if (apExtra)
	{
	unsigned __int64 instanceData = ExtraDataList_GetInstanceData(apExtra);
	v0 = instanceData;
	}
	else
	{
	v0 = 0;
	}
	kLocalm18.p0 = &kLocal8;
	kLocalm18.u8 = auiArg0;
	TESEnchantableForm_ForEachEnchantingOnForm_lambda_e732fd04(apObject, apExtra, v0, &kLocalm18);
	return kLocal8.u0;
}
}   // namespace ns_Actor_CanCastAllWornEnchantments

// @f4 0x140e12740  game/ai/Actor_Magic.cpp:677
namespace ns_Actor_CheckEquipWornEnchantment {
class ExtraDataList;
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t cFormType; // 0x1a
};

class TBO_InstanceData;
struct BGSObjectInstance
{
    TESForm* pObject;  // 0x00
    TBO_InstanceData*           spInstanceData; // 0x08
};

struct Actor;

// What the callback receives.
struct Context
{
    Actor* object;
    BGSObjectInstance*   pair;
};

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_c33335fe(TESForm* form, void* value, void* extra, Context* context);

struct Actor
{
    void Actor_CheckEquipWornEnchantment(BGSObjectInstance* pair, void* value);
};

// Only forms of type 0x1d or 0x2b are passed on.
void Actor::Actor_CheckEquipWornEnchantment(BGSObjectInstance* arObject, void* apExtra)
{
    uint32_t type = arObject->pObject->cFormType;
    if (type == 0x1d || type == 0x2b)
    {
        Context context = { this, arObject };
        TESEnchantableForm_ForEachEnchantingOnForm_lambda_c33335fe(arObject->pObject, apExtra, arObject->spInstanceData, &context);
    }
}
}   // namespace ns_Actor_CheckEquipWornEnchantment

// @f4 0x140e12790  game/ai/Actor_Magic.cpp:742
namespace ns_Actor_RefreshEquippedActorValueCharge {
class TESForm;
class ActorValueInfo;
class ExtraDataList;
class BGSEquipSlot;
class BGSInventoryItem;
class EnchantmentItem;
class MagicItem;

namespace MagicSystem {
enum CastingSource { kLeftHand, kRightHand, kOther, kInstant };
}

class TESForm {
public:
  virtual void Unk00();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk05();
  virtual void Unk06();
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
  virtual bool IsBoundObject() const;
  char formData[0x20 - 8];
};

struct MagicItemMethods {
  void *methods[105];
  int (*GetCastingType)(const MagicItem *);
};
class MagicItem {
public:
  const MagicItemMethods *methods;
};
class EnchantmentItem : public MagicItem {};

class ExtraDataList {
public:
  float GetCurrentCharge() const throw();
  bool HasExtra(unsigned char) const throw();
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};

class BGSEquipIndex {
public:
  unsigned index;
};

class BGSEquipType {
public:
  static unsigned GetEquipSlotIndex(const BGSObjectInstance &,
                                    const BGSEquipSlot *) throw();
};

class TESEnchantableForm {
public:
  static EnchantmentItem *GetFormEnchanting(TESForm *,
                                            const ExtraDataList *) throw();
  static unsigned short GetFormBaseCharge(TESForm *,
                                          const ExtraDataList *) throw();
};

namespace MagicUtilities {
const ActorValueInfo *GetAssociatedResource(const MagicItem *,
                                            MagicSystem::CastingSource) throw();
}

class BGSInventoryItem {
public:
  static BGSInventoryItem &GetScratchItem() throw();
};

class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
  ~BSAutoReadLock() {
    if (lock)
      lock->UnlockRead();
  }
  BSReadWriteLock *lock;
};

class FindEquippedExtraFunctor {
public:
  FindEquippedExtraFunctor(const BGSObjectInstance &arObject,
                           unsigned auiSlotIndex)
      : object(arObject), uiSlotIndex(auiSlotIndex), pExtra(0) {}
  BGSObjectInstance object;
  unsigned uiSlotIndex;
  ExtraDataList *pExtra;
};

extern int BSTArray_ForEach_FindEquippedExtraFunctor(const void *self,
                         FindEquippedExtraFunctor &functor) throw();

class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArrayHeapAllocator items;
  BSTArrayBase itemsBase;
  char pad6c[0x78 - 0x6c];
  BSReadWriteLock lock;
};

struct ItemVisitor {
  BGSInventoryItem *scratch;
  FindEquippedExtraFunctor *functor;
};

class TESContainer {
public:
  void ForEachContainerObject(ItemVisitor &) throw();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &);
  virtual float GetPermanentActorValue(const ActorValueInfo &);
  virtual float GetBaseActorValue(const ActorValueInfo &);
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(int, const ActorValueInfo &, float);
  virtual float GetModifier(int, const ActorValueInfo &);
  virtual void RestoreActorValue(const ActorValueInfo &, float);
  virtual void SetActorValue(const ActorValueInfo &, float);
};

class TESObjectREFRBases : public TESForm {
public:
  char baseData[0x58 - 0x20];
};

class TESObjectREFR : public TESObjectREFRBases, public ActorValueOwner {
public:
  char refrData[0xf8 - 0x60];
  BGSInventoryList *inventoryList;
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex) const throw();
  TESContainer *HasContainer() const throw();
};

class Actor : public TESObjectREFR {
public:
  void DeleteModifiers(const ActorValueInfo &) throw();
  void SetSelectedSpell(MagicSystem::CastingSource, MagicItem *) throw();
  void RefreshEquippedActorValueCharge(const BGSObjectInstance &,
                                       BGSEquipIndex);
};

class PlayerCharacter : public Actor {
public:
  void ResetInsufficientChargeMessage(unsigned char) throw();
};

extern PlayerCharacter *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;

// src: PC_PDB_2019 0x140e12790
void Actor::RefreshEquippedActorValueCharge(const BGSObjectInstance &arObject,
                                            BGSEquipIndex aEquipIndex) {
  if (!arObject.object)
    return;
  if (this == TESObjectREFR_pPlayerRefr)
    pPlayer_2->ResetInsufficientChargeMessage(2);
  ExtraDataList *pExtra = 0;
  if (arObject.object->IsBoundObject()) {
    FindEquippedExtraFunctor visitor(
        arObject,
        BGSEquipType::GetEquipSlotIndex(arObject, GetEquipSlot(aEquipIndex)));
    BGSInventoryList *list = inventoryList;
    if (list) {
      BSAutoReadLock guard(&list->lock);
      BSTArray_ForEach_FindEquippedExtraFunctor(&list->items, visitor);
    } else if (TESContainer *container = HasContainer()) {
      ItemVisitor callback = {&BGSInventoryItem::GetScratchItem(), &visitor};
      container->ForEachContainerObject(callback);
    }
    pExtra = visitor.pExtra;
  }
  EnchantmentItem *pEnchantment =
      TESEnchantableForm::GetFormEnchanting(arObject.object, pExtra);
  if (pEnchantment && pEnchantment->methods->GetCastingType(pEnchantment)) {
    const ActorValueInfo *pResource = MagicUtilities::GetAssociatedResource(
        pEnchantment, MagicSystem::kRightHand);
    if (pResource) {
      DeleteModifiers(*pResource);
      float fCharge;
      if (!pExtra || (fCharge = pExtra->GetCurrentCharge(),
                      !pExtra->HasExtra(0x28)))
        fCharge = TESEnchantableForm::GetFormBaseCharge(arObject.object, pExtra);
      SetActorValue(*pResource, fCharge);
    }
    SetSelectedSpell(MagicSystem::kRightHand, pEnchantment);
  }
}
}   // namespace ns_Actor_RefreshEquippedActorValueCharge

// @f4 0x140e12980  game/ai/Actor_Magic.cpp:922
namespace ns_Actor_CastPermanentMagic {
// Actor::CastPermanentMagic  // src: PC_PDB_2019 0x140e12980

struct MagicCaster;
struct MagicItem;
struct Actor;

struct ActorVTable {
    char pad[0x3e0];
    MagicCaster* (*GetMagicCaster)(Actor* self, int type);
};

struct MagicCaster {};
struct MagicItem {};
struct SpellItem : MagicItem {};
struct TESBoundObject : TESForm {};
struct ExtraAliasInstanceArray {};
struct EnchantmentArray {};

struct SpellData {
    MagicItem** pSpellsA;
    char pad[0x10];
    unsigned int uiNumSpells;
};

struct TESActorBase {
    char pad[0xf0];
    SpellData* pSpellData;
};

struct TESRace {
    char pad[0x50];
    SpellData* pSpellData;
};

struct BGSSaveLoadGame {
    char pad[0x360];
    unsigned int iGlobalFlags;
};

struct BGSDefaultObjectManager {
    char pad[0xb0];
    TESForm* objectArray;
};

class TESObjectREFR;
struct CastPermanentMagicFunctor {
    MagicCaster* rCaster;
    void* pDesiredTarget;
    void* pSuccessCallback;
    unsigned char ucSingleInclusion;
    unsigned char ucSingleExclusion;
    unsigned char ucFlags;
};

struct CastAliasSpellVisitor {
    void* vftable;
    void* spellFunc;
    void** source;
};

struct InstanceDataVTable {
    char pad[0x38];
    EnchantmentArray* (*getEnchantments)(void* self);
};

struct InstanceData {
    InstanceDataVTable* vftable;
};

struct BSPointerHandleRef {
    BSPointerHandleRef() {}
    unsigned int iBits;
};

struct ActorCPMEvent {
    BSPointerHandleRef hevtSrc;
};

struct SmallSpellArray {
    unsigned int flags;
    char pad0[4];
    void* buffer;
    unsigned int count;

    MagicItem** begin() const
    {
        if (!count)
            return nullptr;
        return (flags & 0x80000000) ? (MagicItem**)&buffer : (MagicItem**)buffer;
    }

    MagicItem** end() const
    {
        if (!count)
            return nullptr;
        MagicItem** base = (flags & 0x80000000) ? (MagicItem**)&buffer : (MagicItem**)buffer;
        return base + count;
    }
};

class ExtraDataList;
struct Actor {
    ActorVTable* vftable;
    char pad0[0xf8];
    ExtraDataList* extraList;
    char pad1[8];
    char magicTargetBase[8];
    char pad2[0x160];
    char eventSource[8];
    char pad3[0x130];
    SmallSpellArray addedSpells;
    char pad5[0x4c];
    TESRace* pRace;
    char pad6[0x70];

    void CastPermanentMagic(bool abActorBase, bool abEvery);
    BSPointerHandleRef TESObjectREFR_GetHandle();
};

extern const unsigned char CastAliasSpellVisitor_vftable[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char SpellItem_RTTI_Type_Descriptor[];
extern Actor* TESObjectREFR_pPlayerRefr;                 // TESObjectREFR::pPlayerRefr
extern BGSSaveLoadGame* pSaveLoadGame;       // BGSSaveLoadGame::pSaveLoadGame

extern int CastPermanentMagicFunctor_operator_call(CastPermanentMagicFunctor* self, MagicItem* spell);
extern TESActorBase* Actor_GetActorBase(Actor* self);
extern ExtraAliasInstanceArray* ExtraDataList_GetExtraAliasInstanceArray(void* extraList);
extern void ExtraAliasInstanceArray_ForEachAlias(ExtraAliasInstanceArray* array, CastAliasSpellVisitor* visitor);
extern InstanceData* ExtraDataList_GetInstanceData(void* extraList);
extern TESBoundObject* TESObjectREFR_GetOriginalObjectReference(Actor* self);
extern void MagicTarget_Dispel_TESBoundObject(void* magicTarget, TESBoundObject* source, bool dispel);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_0143ac9f(EnchantmentArray* array, CastAliasSpellVisitor* visitor);
extern BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void* RTDynamicCast(void* object, int offset, const void* from, const void* to, int isReference);
extern void MagicCaster_CastAbility(MagicCaster* caster, MagicItem* spell, bool ability);
extern void BSTEventSource_ActorCPMEvent_Notify(void* eventSource, ActorCPMEvent* event);

void Actor::CastPermanentMagic(bool abActorBase, bool abEvery)
{
    CastPermanentMagicFunctor castPermanentMagic;
    CastAliasSpellVisitor visitor;
    MagicCaster* pcaster = vftable->GetMagicCaster(this, 3);

    if (pcaster != nullptr)
    {
        castPermanentMagic.rCaster = pcaster;
        castPermanentMagic.pDesiredTarget = this;
        castPermanentMagic.pSuccessCallback = nullptr;
        castPermanentMagic.ucSingleInclusion = 0xFF;
        castPermanentMagic.ucSingleExclusion = 0x0A;
        castPermanentMagic.ucFlags = static_cast<unsigned char>((castPermanentMagic.ucFlags & 0xF9) | 1);

        if (abActorBase)
        {
            TESActorBase* actorBase = Actor_GetActorBase(this);
            if (actorBase != nullptr && actorBase->pSpellData != nullptr)
            {
                unsigned int spellCount = actorBase->pSpellData->uiNumSpells;
                for (unsigned int i = 0; i < spellCount; ++i)
                {
                    if (CastPermanentMagicFunctor_operator_call(&castPermanentMagic, actorBase->pSpellData->pSpellsA[i]) != 1)
                        i = spellCount;
                }
            }
        }

        TESRace* race = this->pRace;
        if (race != nullptr && race->pSpellData != nullptr)
        {
            unsigned int raceSpellCount = race->pSpellData->uiNumSpells;
            for (unsigned int i = 0; i < raceSpellCount; ++i)
            {
                if (CastPermanentMagicFunctor_operator_call(&castPermanentMagic, race->pSpellData->pSpellsA[i]) != 1)
                    i = raceSpellCount;
            }
        }

        ExtraAliasInstanceArray* aliases = ExtraDataList_GetExtraAliasInstanceArray(this->extraList);
        if (aliases != nullptr)
        {
            visitor.vftable = (void*)CastAliasSpellVisitor_vftable;
            visitor.spellFunc = &castPermanentMagic;
            ExtraAliasInstanceArray_ForEachAlias(aliases, &visitor);
        }

        MagicItem** begin = this->addedSpells.begin();
        MagicItem** end = this->addedSpells.end();
        for (; begin != end; ++begin)
        {
            if (CastPermanentMagicFunctor_operator_call(&castPermanentMagic, *begin) != 1)
                break;
        }

        unsigned int globalFlags = pSaveLoadGame->iGlobalFlags;
        unsigned char shiftedFlags = static_cast<unsigned char>(globalFlags >> 1);
        if (this != TESObjectREFR_pPlayerRefr && (shiftedFlags & 1) == 0)
        {
            InstanceData* instanceData = ExtraDataList_GetInstanceData(this->extraList);
            if (instanceData != nullptr)
            {
                EnchantmentArray* enchantments = instanceData->vftable->getEnchantments(instanceData);
                if (enchantments != nullptr)
                {
                    TESBoundObject* psource = TESObjectREFR_GetOriginalObjectReference(this);
                    MagicTarget_Dispel_TESBoundObject(this->magicTargetBase, psource, true);

                    visitor.spellFunc = (void**)&pcaster;
                    visitor.source = (void**)&psource;
                    visitor.vftable = this;
                    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_0143ac9f(enchantments, &visitor);
                }
            }
        }
    }

    if (abEvery)
    {
        BGSDefaultObjectManager* objectManager = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        TESForm* form = objectManager->objectArray;
        if (form != nullptr && pcaster != nullptr)
        {
            void* spell = RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, SpellItem_RTTI_Type_Descriptor, 0);
            if (spell != nullptr)
                MagicCaster_CastAbility(pcaster, (MagicItem*)spell, true);
        }
    }

    ActorCPMEvent abEverya;
    abEverya.hevtSrc = TESObjectREFR_GetHandle();
    BSTEventSource_ActorCPMEvent_Notify(this->eventSource, &abEverya);
}
}   // namespace ns_Actor_CastPermanentMagic

// @f4 0x140e13370  game/ai/Actor_Magic.cpp:1214
namespace ns_Actor_UnloadPermanentMagic {
class Actor;
class BGSDefaultObjectManager;
class BGSInventoryItem;
class BSReadWriteLock;
class EnchantmentItem;
class ExtraDataList;
class MagicItem;
class TBO_InstanceData;
class TESActorBase;
extern class TESActorBase *Actor_GetActorBase(Actor const *self);
extern void MagicItem_Unload(MagicItem *self, bool);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BGSInventoryItem_IsEquipped_uint(BGSInventoryItem const *self, unsigned int auiStackID);
extern class TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList const *self);
extern class EnchantmentItem *ExtraDataList_GetEnchantment(ExtraDataList const *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
class TESWaterForm;
class NiAVObject;
class BGSVoiceType;
class BSFixedString;
template <class T> class NiPointer;
template <class T> class BSStringT;
enum COMMAND_REFUSAL_TYPE : int;
class TESObject : public TESForm {
public:
  virtual bool IsBoundAnimObject();
  virtual TESWaterForm *GetWaterType() const;
  virtual bool IsAutoCalc() const;
  virtual void SetAutoCalc(bool);
  virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
  virtual void UnClone3D(TESObjectREFR *a_requester);
  virtual bool IsMarker();
  virtual bool IsOcclusionMarker();
  virtual bool ReplaceModel();
  virtual unsigned IncRef();
  virtual unsigned DecRef();
  virtual NiAVObject *LoadGraphics(TESObjectREFR *a_ref);
};
class TESBoundObject : public TESObject {
public:
  virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *) const;
  virtual const TBO_InstanceData *GetBaseInstanceData() const;
  virtual bool GetAttachedMarkersVisible(NiAVObject *) const;
  virtual void SetAttachedMarkersVisible(NiAVObject *, bool) const;
  virtual bool QSupportsCountPerInstance() const;
  virtual void SetObjectVoiceType(BGSVoiceType *);
  virtual BGSVoiceType *GetObjectVoiceType() const;
  virtual BGSSoundDescriptorForm *GetSoundForTag(const BSFixedString &a_tag) const;
  virtual void Clone3D(TESObjectREFR *a_requester, NiPointer<NiAVObject> &a_obj3D);
  virtual bool ReplaceModel(const char *a_filename);
  virtual bool GetActivateText(TESObjectREFR *a_itemActivated, BSStringT<char> &a_resultString);
  virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *a_actor, bool a_owned, TESObjectREFR *,
                                                float a_moralityMult) const;
  virtual void HandleRemoveItemFromContainer(TESObjectREFR *);
  virtual void OnRemove3D(NiAVObject *);
  virtual void OnCheckModels();
  virtual void OnCopyReference();
  virtual void OnFinishScale();
};
class MagicItem : public TESBoundObject {
public:
  virtual int GetSpellType() const;
  virtual void SetSpellType(int);
  virtual int GetCastingType() const;
  virtual void SetCastingType(int);
  virtual int GetDelivery() const;
};
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct SpellData {
  SpellItem **spells;
  void *leveledSpells;
  void *shouts;
  unsigned numSpells;
  SpellItem *GetSpell(unsigned i) const { return i < numSpells ? spells[i] : 0; }
};
class TESActorBase {
public:
  unsigned char components[0xf0];
  SpellData *spellData;
};
class TESRace {
public:
  unsigned char components[0x50];
  SpellData *spellData;
};
template <class T> struct ArrayIterator {
  T *ptr;
  ArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  ArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArrayIterator &r) const { return ptr != r.ptr; }
};
template <class T> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator<T> begin() const {
    if (!size)
      return ArrayIterator<T>(0);
    return ArrayIterator<T>(static_cast<T *>(data));
  }
  ArrayIterator<T> end() const { return ArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size); }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual class BGSKeywordForm *GetKeywordData() const;
  virtual void DeleteKeywordData();
  virtual void CreateKeywordData();
  virtual class BGSBlockBashData *GetBlockBashData() const;
  virtual void DeleteBlockBashData();
  virtual void CreateBlockBashData();
  virtual ItemArray<EnchantmentItem *> *GetEnchantmentArray() const;
};
class BGSInventoryItem {
public:
  struct Stack {
    unsigned char stackData[24];
    ExtraDataList *extra;
    ExtraDataList *GetExtraData() const { return extra; }
  };
  TESForm *object;
  Stack *stackData;
};
class BSReadWriteLock {
  unsigned writerThread, lockCount;
};
struct BSReadLockGuard {
  BSReadWriteLock *lock;
  BSReadLockGuard(BSReadWriteLock &value) : lock(&value) { BSReadWriteLock_LockForRead(lock); }
  ~BSReadLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class BGSInventoryList {
public:
  unsigned char header[0x58];
  ItemArray<BGSInventoryItem> data;
  void *inventoryState;
  BSReadWriteLock lock;
};
class BGSDefaultObjectManager {
public:
  char header[0x20];
  TESForm *objects[364];
};
class Actor {
  unsigned char referenceData[0xf8];
  BGSInventoryList *pInventoryList;
  unsigned char actorData[0x2e8];
  MagicItem *pSelectedSpell[4];
  void *pCastPowerItems, *pSelectedPower;
  TESRace *pRace;

public:
  void UnloadPermanentMagic() throw();
};
inline bool IsPermanentSpell(SpellItem *spell) {
  unsigned type = spell->GetSpellType();
  return type == 1 || type == 4 || type == 10;
}

// src: PC_PDB_2019 0x140e13370
void Actor::UnloadPermanentMagic() throw() {
  for (unsigned i = 0;; ++i) {
    SpellData *data = Actor_GetActorBase(this)->spellData;
    SpellItem *spell = data ? data->GetSpell(i) : 0;
    if (!spell)
      break;
    if (IsPermanentSpell(spell))
      MagicItem_Unload(spell, true);
  }
  for (unsigned i = 0; i < 4; ++i) {
    if (pSelectedSpell[i])
      MagicItem_Unload(pSelectedSpell[i], true);
  }
  if (TESRace *race = pRace) {
    for (unsigned i = 0;; ++i) {
      SpellData *data = race->spellData;
      SpellItem *spell = data ? data->GetSpell(i) : 0;
      if (!spell)
        break;
      if (IsPermanentSpell(spell))
        MagicItem_Unload(spell, true);
    }
  }
  if (BGSInventoryList *inventory = pInventoryList) {
    BSReadLockGuard guard(inventory->lock);
    for (BGSInventoryItem &item : inventory->data) {
      if (!BGSInventoryItem_IsEquipped_uint(&item, 0))
        continue;
      const TBO_InstanceData *original = ExtraDataList_GetInstanceData(item.stackData->GetExtraData());
      ExtraDataList *extra = item.stackData->GetExtraData();
      TESEnchantableForm *enchantable = dynamic_cast<TESEnchantableForm *>(item.object);
      if (!enchantable)
        continue;
      const TBO_InstanceData *instance = original;
      if (!instance && extra)
        instance = ExtraDataList_GetInstanceData(extra);
      if (instance) {
        if (ItemArray<EnchantmentItem *> *array = instance->GetEnchantmentArray()) {
          for (EnchantmentItem *enchantment : *array) {
            if (enchantment && !enchantment->GetCastingType() && !enchantment->GetDelivery())
              MagicItem_Unload(enchantment, true);
          }
        }
      }
      EnchantmentItem *enchantment = enchantable->formEnchanting;
      if (!enchantment && extra)
        enchantment = ExtraDataList_GetEnchantment(extra);
      if (enchantment && !enchantment->GetCastingType() && !enchantment->GetDelivery())
        MagicItem_Unload(enchantment, true);
    }
  }
  if (TESForm *form = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[18]) {
    SpellItem *spell = dynamic_cast<SpellItem *>(form);
    if (spell && IsPermanentSpell(spell))
      MagicItem_Unload(spell, false);
  }
}
}   // namespace ns_Actor_UnloadPermanentMagic

// @f4 0x140e13670  game/ai/Actor_Magic.cpp:325
namespace ns_Actor_InterruptCast {
class Actor;
extern "C" void MagicCaster_InterruptCast(void* self, uint8_t flag);

extern "C" void Actor_InterruptCast(Actor* self, bool abRefund)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    uint64_t count = 4;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            MagicCaster_InterruptCast(obj, abRefund);
        }
        p += 8;
    } while (--count);
}
}   // namespace ns_Actor_InterruptCast

// @f4 0x140e136c0  game/ai/Actor_Magic.cpp:372
namespace ns_Actor_CheckCast {
class MagicItem;

namespace MagicSystem {
enum CannotCastReason {
    kOK = 0,
};
}  // namespace MagicSystem

class MagicCaster {
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
    virtual void Function9();
    virtual void Function10();
    virtual bool CheckCast(MagicItem* apSpell, bool abDualCast, float* apEffectStrength,
                           MagicSystem::CannotCastReason* apReason, bool abUseBaseValueForCost);
};

class ActorMagicCaster : public MagicCaster {};

class Actor {
public:
    virtual bool CheckCast(MagicItem* apSpell, bool abDualCast, MagicSystem::CannotCastReason* apReason);

    uint8_t unk008[0x3c0];
    ActorMagicCaster* pMagicCastersA[4];
};

// src: PC_PDB_2019 0x140e136c0
// Asks each of the actor's magic casters in turn whether the spell can be cast; stops at the first one that can cast it.
bool Actor::CheckCast(MagicItem* apSpell, bool abDualCast, MagicSystem::CannotCastReason* apReason) {
    bool bResult = false;
    bool bContinue = true;
    for (uint32_t i = 0; i < 4 && bContinue; ++i) {
        ActorMagicCaster* pCaster = pMagicCastersA[i];
        if (pCaster) {
            bResult = pCaster->CheckCast(apSpell, abDualCast, nullptr, apReason, false);
        }
        bContinue = !bResult;
    }
    return bResult;
}
}   // namespace ns_Actor_CheckCast

// @f4 0x140e13750  game/ai/Actor_Magic.cpp:2482
namespace ns_Actor_IsCasting {
struct Owner;

class ActorMagicCaster
{
public:
    virtual void Slot0();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual uint32_t GetIndex();     // 0xb0
    char pad[0x28 - 8];
    Owner* pCurrentSpell;           // 0x28
};

struct Actor
{
    char pad[0x3c8];
    ActorMagicCaster* slots[4];         // 0x3c8
    bool IsCasting(Owner* target);
};

bool Actor::IsCasting(Owner* apSpell)
{
    uint8_t mask = 0;
    bool keepGoing = true;
    for (uint32_t i = 0; i < 4 && keepGoing; ++i) {
        ActorMagicCaster* slot = slots[i];
        if (slot) {
            uint32_t index = slot->GetIndex();
            Owner* o = slot->pCurrentSpell;
            if (o && (!apSpell || o == apSpell))
                mask |= (uint8_t)(1 << index);
        }
        keepGoing = mask == 0;
    }
    return mask != 0;
}
}   // namespace ns_Actor_IsCasting

// @f4 0x140e137f0  game/ai/Actor_Magic.cpp:2495
namespace ns_Actor_WhoIsCasting {
namespace MagicSystem
{
    enum CastingSource
    {
        kLeftHand = 0,
        kRightHand = 1,
        kOther = 2,
        kInstant = 3
    };
}

class MagicItem;
// The casting interface whose current source this function reads.
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource(); // slot 22 (+0xb0)

    char pad_0008[0x20];
    MagicItem* pCurrentSpell; // 0x28
};

class ActorMagicCaster : public MagicCaster
{
};

// The actor's magic casters occupy the array at +0x3c8.
class Actor
{
public:
    char pad_0000[0x3c8];
    ActorMagicCaster* pMagicCastersA[4];
    unsigned char WhoIsCasting();
};

// src: PC_PDB_2019 0x140e137f0
unsigned char Actor::WhoIsCasting()
{
    unsigned char ucResult = 0;
    ActorMagicCaster** ppCaster = this->pMagicCastersA;
    unsigned int uiIndex = 0;
    unsigned int& riIndex = uiIndex; // Q14: increments via the reference alias
    for (; uiIndex < 4; ++ppCaster)
    {
        ActorMagicCaster* pCaster = *ppCaster;
        if (!pCaster)
        {
            ++riIndex;
            continue;
        }
        MagicSystem::CastingSource eSource = pCaster->GetCastingSource();
        if (pCaster->pCurrentSpell)
        {
            ucResult |= (unsigned char)(1 << eSource);
        }
        ++riIndex;
    }
    return ucResult;
}
}   // namespace ns_Actor_WhoIsCasting

// @f4 0x140e13870  game/ai/Actor_Magic.cpp:2567
namespace ns_Actor_ShouldRestoreActionPoints {
// The actor's state sub-object (its virtual table starts at +0x128).  src: reasoned name
class ActorState {
public:
    virtual void v0();  virtual void DoGetNumericID();  virtual void DoGetPathingLocation();  virtual void DoGetLocation();
    virtual void DoGetEulerAngles();  virtual void DoGetMovementSpeed();  virtual void DoGetAnimationSpeed();  virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();  virtual void DoGetMovementRotation();  virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter();
    virtual void DoCanRotate(); virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation();

    virtual bool Check();   // slot 0x1f
};

// The actor.  src: PC_PDB_2019 0x140e13870
class Actor {
public:
    // Whether the actor should regain action points.  src: PC_PDB_2019 0x140e13870
    bool ShouldRestoreActionPoints();
    bool IsOnMount() const;

    uint8_t m_pad000[0x128];
    ActorState m_state;   // +0x128
};

// The player character and the game's actor-settings object.  src: reasoned name
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" unsigned char* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

bool Actor::ShouldRestoreActionPoints()
{
    if (!((ActorState*)((char*)this + 0x128))->Check() || IsOnMount())
    {
        if (this != TESObjectREFR_pPlayerRefr || BSTSingletonSDMBase_pinstanceS_PlayerCamera[0x1a5] == 0)
            return true;
    }

    return false;
}
}   // namespace ns_Actor_ShouldRestoreActionPoints

// @f4 0x140e138d0  game/ai/Actor_Magic.cpp:2549
namespace ns_Actor_DualCastSpell {
class TESObjectREFR;
struct MagicItem {
    void** vtable;
};

struct Target_AIProcess_SetDualCasting;

class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESForm;
class BGSLocation;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
struct Actor {
    void** vtable;
    TESFileArray* SourceFiles;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    TESObjectCELL* pParentCell;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    TESBoundObject* data_pObjectReference;
    void* unk0E8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    void* unk108;
    void* unk110;
    void* pPostUpdateDispelList;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* mLock;
    void* pSinksA_pBuffer;
    void* unk288;
    void* unk290;
    void* pPendingRegistersA_pBuffer;
    void* unk2A0;
    void* unk2A8;
    void* pPendingUnregistersA_pBuffer;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    Target_AIProcess_SetDualCasting* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* unk340;
    void* unk348;
    void* AVStorage_ModifiersA_pBuffer;
    void* unk358;
    void* unk360;
    void* AVStorage_AVLock;
    BGSDialogueBranch* pExclusiveBranch;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* AddedSpellsA_ExtendedBuffer_Core_Buffer;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    MagicItem* widget;
    bool DualCastSpell(TESObjectREFR* arg);
};

bool Actor_GetCanDualCast(Actor* self);
void AIProcess_SetDualCasting(Target_AIProcess_SetDualCasting* target, uint8_t value);
bool MagicCaster_CastSpell(void* a, MagicItem* b, void* c, int d);

bool Actor::DualCastSpell(TESObjectREFR* apTarget)
{
    if (Actor_GetCanDualCast(this)) {
        if (pCurrentProcess) {
            if (this->widget) {
                if (!((bool (*)(MagicItem*))this->widget->vtable[0x398 / 8])(this->widget))
                    AIProcess_SetDualCasting(pCurrentProcess, 1);
            }
        }
        MagicItem* widget = this->widget;
        void* a = ((void* (*)(Actor*, int))vtable[0x3e0 / 8])(this, 0);
        bool result = MagicCaster_CastSpell(a, widget, apTarget, 0);
        if (pCurrentProcess) {
            if (this->widget) {
                if (!((bool (*)(MagicItem*))this->widget->vtable[0x398 / 8])(this->widget))
                    AIProcess_SetDualCasting(pCurrentProcess, result);
            }
        }
        return result;
    }
    return false;
}
}   // namespace ns_Actor_DualCastSpell

// @f4 0x140e139b0  game/ai/Actor_Magic.cpp:2505
namespace ns_Actor_SetDualCasting {
extern "C" void AIProcess_SetDualCasting(void* obj, bool flag);

struct Vtbl {
    uint8_t unk00[0x398];
    bool (__fastcall* fn398)(void*);
};

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
    uint8_t unk308[0xe0];
    void* ptr3e8;
};

extern "C" void Actor_SetDualCasting(Actor* self, bool abVal)
{
    if (self->pCurrentProcess == nullptr)
        return;
    void* p = self->ptr3e8;
    if (p == nullptr)
        return;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(p);
    if (vtbl->fn398(p))
        return;
    AIProcess_SetDualCasting(self->pCurrentProcess, abVal);
}
}   // namespace ns_Actor_SetDualCasting

// @f4 0x140e13a10  game/ai/Actor_Magic.cpp:2514
bool AIProcess_GetIsDualCasting(void* apObject);

bool Actor_GetIsDualCasting(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x300);
	if (pObject)
		return AIProcess_GetIsDualCasting(pObject);
	return false;
}

// @f4 0x140e13ba0  game/ai/Actor_Magic.cpp:3256
namespace ns_Actor_ApplySpell {
class SpellItem;
class TESBoundObject;
class Actor;
class MagicCaster;

// The virtual functions this function calls, at their offsets in each class's vtable.
struct SpellItemVtbl {
    char pad_000[0x338];
    int (*GetSpellType)(const SpellItem* self);   // MagicItem
};

struct MagicCasterVtbl {
    char pad_000[0x10];
    void (*CastSpellImmediate)(MagicCaster* self, SpellItem* apSpell, bool abNoHitEffectArt, Actor* apTarget,
                               float afEffectivenessMult, bool abHostileEffectivenessOnly, float afMagnitudeOverride,
                               Actor* apBlameActor);
};

struct ActorVtbl {
    char pad_000[0x3e0];
    MagicCaster* (*GetMagicCaster)(Actor* self, int aeSource);
};

class SpellItem {
public:
    SpellItemVtbl* vtbl;
};

class MagicCaster {
public:
    MagicCasterVtbl* vtbl;
};

class Actor {
public:
    ActorVtbl* vtbl;

    bool AddSpell(SpellItem* apSpell);
    void ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource);
};

extern float real_3f800000;   // the default effectiveness

// src: PC_PDB_2019 0x140e13ba0
void Actor::ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource)
{
    if (apSpell)
    {
        int eType = apSpell->vtbl->GetSpellType(apSpell);
        if (eType == 1 || eType == 4 || eType == 10)
        {
            AddSpell(apSpell);
            return;
        }
        MagicCaster* pCaster = vtbl->GetMagicCaster(this, 3);
        pCaster->vtbl->CastSpellImmediate(pCaster, apSpell, false, this, real_3f800000, false, 0.0f, 0);
    }
}
}   // namespace ns_Actor_ApplySpell

// @f4 0x140e13c50  game/ai/Actor_Magic.cpp:2718
namespace ns_Actor_HasCastableSpell {
struct Actor;
class MagicItem;

struct Actor
{
	char pad00[0x3e8];
	MagicItem* a3e8[1];
    unsigned char HasCastableSpell(unsigned int auiArg1);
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
	virtual unsigned int GetSpellType();
};

unsigned char Actor::HasCastableSpell(unsigned int aeWhichHand)
{
	MagicItem* v0 = a3e8[(int)((unsigned int)aeWhichHand)];
	if (v0)
	{
	unsigned int r0 = v0->GetSpellType();
	if ((unsigned int)r0 != 6)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_HasCastableSpell

// @f4 0x140e13c90  game/ai/Actor_Magic.cpp:2728
namespace ns_Actor_SetSelectedSpell {
class MagicItem;
extern "C" void Actor_SetSelectedPower(void* self, void* a);
extern "C" void* BGSEquipType_GetFormAsEquipType(void* self);
extern "C" void Actor_DoSetSelectedSpell(void* self, int a, void* b);

struct Actor {
    uint8_t unk00[0x3e8];
    void* unk3e8[1];
};

extern "C" void Actor_SetSelectedSpell(Actor* self, int aeWhichHand, MagicItem* apSelectedSpell)
{
    int idx = aeWhichHand;
    if (idx == 2) {
        Actor_SetSelectedPower(self, apSelectedSpell);
        return;
    }
    void* obj;
    if (apSelectedSpell != nullptr) {
        obj = apSelectedSpell;
    } else {
        obj = self->unk3e8[idx];
    }
    void* r = BGSEquipType_GetFormAsEquipType(obj);
    if (r != nullptr) {
        void* r2 = reinterpret_cast<BGSEquipType*>(r)->GetEquipSlot(0);
        if (r2 != nullptr) {
            if ((*(reinterpret_cast<uint8_t*>(r2) + 0x38) & 1) != 0) {
                Actor_DoSetSelectedSpell(self, MagicSystem::LEFT_HAND, apSelectedSpell);
                Actor_DoSetSelectedSpell(self, MagicSystem::RIGHT_HAND, apSelectedSpell);
                return;
            }
        }
    }
    Actor_DoSetSelectedSpell(self, idx, apSelectedSpell);
}
}   // namespace ns_Actor_SetSelectedSpell

// @f4 0x140e13d30  game/ai/Actor_Magic.cpp:2757
namespace ns_Actor_DeselectSpell {
class MagicItem;
// The object whose slots are searched.
class TESForm;
struct Actor
{
    unsigned char pad3e8[0x3e8];
    void* slots[4];        // 0x3e8
    unsigned char pad408[8];
    TESForm* pSelectedPower;         // 0x410
};

// The current holder, with a type byte.
struct Holder
{
    unsigned char pad1a[0x1a];
    unsigned char type;    // 0x1a
};

extern "C" void Actor_ClearFromEquippedItems(Actor* self, void* item);
extern "C" void MagicCaster_DeselectSpell(void* object);
extern "C" void MagicItem_Unload(void* item, bool release);

// Removes the item from the active slots and clears the current holder.
extern "C" void Actor_DeselectSpell(Actor* self, MagicItem* apSpell)
{
    if (apSpell == 0)
        return;

    bool found = false;
    for (uint32_t i = 0; i < 4; ++i)
    {
        if (self->slots[i] == apSpell)
        {
            found = true;
            self->slots[i] = 0;
            Actor_ClearFromEquippedItems(self, apSpell);

            void** vtable = *(void***)self;
            void* result = reinterpret_cast<void*(__fastcall*)(Actor*, uint32_t)>(
                vtable[0x3e0 / 8])(self, i);
            if (result != 0)
                MagicCaster_DeselectSpell(result);
        }
    }

    Holder* current = (Holder*)self->pSelectedPower;
    if (current == 0 || current->type != 0x19)
        current = 0;

    if ((void*)current == apSpell)
    {
        self->pSelectedPower = 0;
        MagicItem_Unload(apSpell, true);
    }
    else if (found)
    {
        MagicItem_Unload(apSpell, true);
    }
}
}   // namespace ns_Actor_DeselectSpell

// @f4 0x140e13f80  game/ai/Actor_Magic.cpp:2836
struct Actor_GetSelectedSpellPower_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: the form at 0x410 when it is of type 0x19, else NULL.
struct Actor_GetSelectedSpellPower_Owner
{
    Actor_GetSelectedSpellPower_Form* Actor_GetSelectedSpellPower() const;

    uint8_t             unk000[0x410];
    Actor_GetSelectedSpellPower_Form* form; // 0x410
};

Actor_GetSelectedSpellPower_Form* Actor_GetSelectedSpellPower_Owner::Actor_GetSelectedSpellPower() const
{
    Actor_GetSelectedSpellPower_Form* f = form;
    if (f && f->formType == 0x19)
        return f;
    return NULL;
}

// @f4 0x140e13fa0  game/ai/Actor_Magic.cpp:3353
namespace ns_Actor_IsImmune {
extern "C" float MagicUtilities_GetImmunityThreshold();
extern "C" float real_42c80000;

struct Actor {
    uint8_t unk00[0x58];
    void* vtable58;
};

struct Obj {
    uint8_t unk00[0x16f];
    uint8_t flags16f;
};

extern "C" int Actor_IsImmune(Actor* self, Obj* arDamageType)
{
    Obj* rbx = *reinterpret_cast<Obj**>(reinterpret_cast<uint8_t*>(arDamageType) + 0x20);
    if (rbx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(&self->vtable58);
        float result = reinterpret_cast<float(*)(void*, Obj*)>(vtbl[1])(&self->vtable58, rbx);
        if (rbx->flags16f & 1) {
            return result >= real_42c80000;
        }
        return result >= MagicUtilities_GetImmunityThreshold();
    }
    return 0;
}
}   // namespace ns_Actor_IsImmune

// @f4 0x140e14010  game/ai/Actor_Magic.cpp:3316
namespace ns_Actor_HandleMustStopTrigger {
struct Actor;

struct Frame {
    void* vtable;
    uint8_t pad8[0x20];
    void* bsFixed1;
    void* bsFixed2;
    uint32_t f38;
    uint8_t pad3c[0x4];
    uint8_t xmm[16];
    uint32_t f50;
    uint8_t pad54[0x4];
    uint32_t f58;
};

extern uint64_t BGSActionData_vftable;
extern uint64_t TESActionData_vftable;

void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void);
void* ActionInput_ctor(void*, uint32_t, void*, void*, void*, uint32_t);
void ActionInput_dtor(void*);
void TESActionData_DoIt(void*);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);

void Actor_HandleMustStopTrigger(Actor* this_)
{
    void* mgr = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    void* r9 = *(void**)((uint8_t*)mgr + 0x1c0);
    if (r9 == 0) return;
    Frame actionData;
    float zero = 0.0f;
    uint32_t eax = *(uint32_t*)&zero;
    ActionInput_ctor(&actionData, ActionInput::AP_TRY, this_, r9, 0, eax);
    BSFixedString_ctor(&actionData.bsFixed1);
    BSFixedString_ctor(&actionData.bsFixed2);
    __m128i z = _mm_setzero_si128();
    *(__m128i*)actionData.xmm = z;
    actionData.vtable = (void*)&TESActionData_vftable;
    actionData.f38 = 0;
    actionData.f50 = 0;
    actionData.f58 = 0;
    TESActionData_DoIt(&actionData);
    actionData.vtable = (void*)&BGSActionData_vftable;
    BSFixedString_dtor(&actionData.bsFixed2);
    BSFixedString_dtor(&actionData.bsFixed1);
    ActionInput_dtor(&actionData);
}
}   // namespace ns_Actor_HandleMustStopTrigger

// @f4 0x140e144b0  game/ai/Actor_Magic.cpp:3207
namespace ns_Actor_ReAddCasterLights {
extern "C" void ActorMagicCaster_ReAddLight(void* item, void* argument);

// The object keeps four notification slots starting at +0x3c8.
// src: reasoned name
struct Notifier {
    char pad0[0x3c8];
    void* slots[4];  // +0x3c8
};

// Forwards the argument to every installed slot.
// src: reasoned name
void NotifyAll(Notifier* self, void* arShadowSceneNode)
{
    void** slot = self->slots;
    uint64_t remaining = 4;
    do {
        if (*slot)
            ActorMagicCaster_ReAddLight(*slot, arShadowSceneNode);
        ++slot;
    } while (--remaining);
}
}   // namespace ns_Actor_ReAddCasterLights

// @f4 0x140e14500  game/ai/Actor_Magic.cpp:2940
namespace ns_Actor_ForEachSpell {
class Actor;
class AIProcess;
class SpellItem;

struct SpellData {
  SpellItem **spells;
  void *leveledSpells;
  void *shouts;
  unsigned numSpells;
  SpellItem *GetSpell(unsigned i) const {
    return i < numSpells ? spells[i] : 0;
  }
};
class TESSpellList {
public:
  void *vtable;
  SpellData *pSpellData;
  int GetSpellCount() const {
    return pSpellData ? pSpellData->numSpells : 0;
  }
  SpellItem *GetSpell(unsigned i) const {
    return pSpellData ? pSpellData->GetSpell(i) : 0;
  }
};
class TESActorBase { public: char components[0xe8]; TESSpellList spellList; };
class TESRace { public: char components[0x48]; TESSpellList spellList; };
template <class T> struct SmallSpellArray {
  unsigned capacity;
  union {
    T *heap;
    T local;
  };
  unsigned size;
  T *entries() { return capacity & 0x80000000 ? &local : heap; }
  T &operator[](unsigned i) { return entries()[i]; }
};

class AIProcess {
public:
  BSSimpleList<SpellItem *> *GetLeveledSpells(Actor *apActor,
                                              bool abIncludeDiseases) throw();
};

class Actor {
public:
  class ForEachSpellVisitor {
  public:
    virtual ~ForEachSpellVisitor();
    virtual int Visit(SpellItem *apSpell) throw();
  };
  char referenceData[0x300];
  AIProcess *pCurrentProcess;
  char actorData[0x3b0 - 0x308];
  SmallSpellArray<SpellItem *> AddedSpellsA;
  char magicData[0x418 - 0x3c8];
  TESRace *pRace;

  TESActorBase *GetActorBase() const throw();
  void ForEachSpell(ForEachSpellVisitor &arVisitor);
};
extern Actor *TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x140e14500
void Actor::ForEachSpell(ForEachSpellVisitor &arVisitor) {
  int eResult = 1;
  for (unsigned i = 0; i < AddedSpellsA.size && eResult == 1; ++i)
    eResult = arVisitor.Visit(AddedSpellsA[i]);
  TESActorBase *pbase = GetActorBase();
  int iCount = pbase->spellList.GetSpellCount();
  for (int i = 0; i < iCount && eResult == 1; ++i) {
    SpellItem *pspell = pbase->spellList.GetSpell(i);
    if (pspell)
      eResult = arVisitor.Visit(pspell);
  }
  TESRace *prace = pRace;
  if (prace) {
    int iCount = prace->spellList.GetSpellCount();
    for (int i = 0; i < iCount && eResult == 1; ++i) {
      SpellItem *pspell = prace->spellList.GetSpell(i);
      if (pspell)
        eResult = arVisitor.Visit(pspell);
    }
  }
  if (pCurrentProcess && this != TESObjectREFR_pPlayerRefr) {
    BSSimpleList<SpellItem *> *plist =
        pCurrentProcess->GetLeveledSpells(this, true);
    for (; plist && (plist->m_pkNext || plist->m_item) && eResult == 1;
         plist = plist->m_pkNext) {
      if (plist->m_item)
        eResult = arVisitor.Visit(plist->m_item);
    }
  }
}
}   // namespace ns_Actor_ForEachSpell

// @f4 0x140e146b0  game/ai/Actor_Magic.cpp:1291
namespace ns_Actor_HasSpell {
class Actor;
extern "C" void Actor_ForEachSpell(void* self, void* visitor);

// src: RTTI (class key)
class SpellItem;
struct HasSpellVisitor
{
    void* m_pArg;     // 0x08
    bool  m_bResult;  // 0x10

    HasSpellVisitor(void* arg) : m_pArg(arg), m_bResult(false) {}

    virtual void Visit();
};

// src: reasoned name
bool Actor_HasSpell(Actor* self, SpellItem* apSpell)
{
    HasSpellVisitor visitor(apSpell);
    Actor_ForEachSpell(self, &visitor);
    return visitor.m_bResult;
}
}   // namespace ns_Actor_HasSpell

// @f4 0x140e146f0  game/ai/Actor_Magic.cpp:2992
namespace ns_Actor_HandleCastingAudioVisuals {
extern "C" void* MagicItem_GetAVEffect(void* self);
extern "C" void ActorMagicCaster_AttachCastingArt_BGSArtObject(void* self, void* arg);
extern "C" void MagicCaster_PlaySound(void* self, void* arg);
extern "C" void ActorMagicCaster_AttachCastingArt(void* self);
extern "C" void ActorMagicCaster_DetachCastingArt(void* self, uint8_t arg);
extern "C" void* MagicCaster_GetSoundHandle(void* self, void* arg);
extern "C" void BSSoundHandle_Stop(void* self);

class TESObjectCELL;
struct Actor {
    uint8_t unk00[0xb8];
    TESObjectCELL* pParentCell;
    uint8_t unk_c0[0x328];
    void* unk_3e8;
};

extern "C" void Actor_HandleCastingAudioVisuals(Actor* self, int aeSource, bool abAttach, bool abFresh)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
    if (r == nullptr) {
        return;
    }
    if (self->pParentCell == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*, int)>(vtbl2[0x7c])(self, aeSource);
    if (rbx == nullptr) {
        return;
    }
    if (abAttach != 0) {
        void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3e8 + static_cast<int64_t>(aeSource) * 8);
        if (rdi == nullptr) {
            return;
        }
        if (abFresh != 0) {
            void* rax = MagicItem_GetAVEffect(rdi);
            if (rax != nullptr) {
                void* rax2 = MagicItem_GetAVEffect(rdi);
                ActorMagicCaster_AttachCastingArt_BGSArtObject(rbx, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax2) + 0x100));
            }
            MagicCaster_PlaySound(rbx, nullptr);
        } else {
            ActorMagicCaster_AttachCastingArt(rbx);
        }
    } else {
        ActorMagicCaster_DetachCastingArt(rbx, 1);
        void* rax = MagicCaster_GetSoundHandle(rbx, nullptr);
        BSSoundHandle_Stop(rax);
    }
}
}   // namespace ns_Actor_HandleCastingAudioVisuals

// @f4 0x140e149e0  game/ai/Actor_Magic.cpp:1739
namespace ns_Actor_AddTarget {
class TESBoundObject : public TESForm {};
template<int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};
template<class T, class H> class BSPointerHandle : public H {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle GetHandle();
    char referenceComponents[0xe0-0x30];
    TESBoundObject* pObjectReference;
    char loadedReferenceData[0x28];
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle&, NiPointer<TESObjectREFR>&);
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const ObjectRefHandle& handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};
class EffectSetting : public TESForm {
public:
    char settingComponents[0x50];
    struct EffectSettingData {
        unsigned iFlags;
        char effectParameters[0x6c];
        TESForm* pProjectileBase;
        bool IsFlagSet(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    } data;
};
class EffectItem {
public:
    bool IsHostile();
    char data[0x10];
    EffectSetting* pEffectSetting;
};
class MagicItem : public TESForm {
public:
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void slot78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void slot82();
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
    virtual void slot94();
    virtual void slot95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual unsigned GetSpellType() const;
    char magicComponents[0x90];
    int iHostileCount;
};
class Actor;
class MagicTarget {
public:
    struct AddTargetData {
        Actor* pCaster;
        MagicItem* pSpell;
        EffectItem* pEffectItem;
        TESBoundObject* pSource;
        void* pCallback;
        void* pResultsCollector;
        NiPoint3 ExplosionLocation;
        float fMagnitude;
        int eCastingSource;
        bool bAreaTarget, bDualCast;
    };
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData&);
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void slot172();
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual void slot190();
    virtual void slot191();
    virtual void slot192();
    virtual void slot193();
    virtual void slot194();
    virtual void slot195();
    virtual void slot196();
    virtual void slot197();
    virtual void slot198();
    virtual void slot199();
    virtual void slot200();
    virtual void slot201();
    virtual void slot202();
    virtual void slot203();
    virtual void slot204();
    virtual void slot205();
    virtual void slot206();
    virtual void slot207();
    virtual void slot208();
    virtual void slot209();
    virtual void slot210();
    virtual void slot211();
    virtual void slot212();
    virtual void slot213();
    virtual void slot214();
    virtual void slot215();
    virtual void slot216();
    virtual void slot217();
    virtual void slot218();
    virtual void slot219();
    virtual void slot220();
    virtual void slot221();
    virtual void slot222();
    virtual void slot223();
    virtual void slot224();
    virtual void slot225();
    virtual void slot226();
    virtual void slot227();
    virtual void slot228();
    virtual void slot229();
    virtual void slot230();
    virtual void slot231();
    virtual void slot232();
    virtual void slot233();
    virtual void slot234();
    virtual void slot235();
    virtual void slot236();
    virtual void slot237();
    virtual void slot238();
    virtual void slot239();
    virtual void slot240();
    virtual void slot241();
    virtual void slot242();
    virtual void slot243();
    virtual bool CheckValidTarget(TESObjectREFR&) const;
    virtual bool AddTarget(AddTargetData& arData) throw();
};
class EnchantmentItem : public MagicItem {
public:
    bool IsValidEnchantmentForWeapon() const;
};
extern bool AddTarget_IfGhostIgnoreSpell(Actor&, MagicItem&);
extern const BSFixedString& BSFixedString_QEmptyString();
namespace TESObjectREFR_Events {
    void SendHit(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&, unsigned, unsigned, const BSFixedString&);
}
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueAttackedBy(TaskQueueInterface*,Actor&,Actor&,const void*,EffectItem*);

// src: PC_PDB_2019 0x140e149e0
bool Actor::AddTarget(AddTargetData& arData) throw() {
    bool result = true;
    if (AddTarget_IfGhostIgnoreSpell(*this, *arData.pSpell)) result = false;
    else if (arData.pCaster && this != arData.pCaster && arData.pEffectItem->IsHostile() && !arData.pCaster->CheckValidTarget(*this)) result = false;
    if (result) {
        result = MagicTarget::AddTarget(arData);
        if (result) {
            unsigned type = arData.pSpell->GetSpellType();
            if (type != 1 && type != 4 && type != 10 && arData.pCaster && arData.pCaster->pObjectReference != pObjectReference &&
                arData.pEffectItem && !arData.pEffectItem->pEffectSetting->data.IsFlagSet(4)) {
                TESBoundObject* weapon = arData.pSource;
                if (!weapon || weapon->cFormType != 0x2b) weapon = 0;
                BSPointerHandleSmartPointer htarget(GetHandle());
                BSPointerHandleSmartPointer hcause(arData.pCaster->GetHandle());
                TESForm* projectile = arData.pEffectItem->pEffectSetting->data.pProjectileBase;
                unsigned projectileID = projectile ? projectile->iFormID : 0;
                unsigned sourceID = weapon ? weapon->iFormID : arData.pSpell->iFormID;
                TESObjectREFR_Events::SendHit(htarget,hcause,sourceID,projectileID,BSFixedString_QEmptyString());
                if (arData.pSpell->iHostileCount > 0 &&
                    (arData.pSpell->GetSpellType() != 6 || !static_cast<EnchantmentItem*>(arData.pSpell)->IsValidEnchantmentForWeapon() ||
                     (arData.pSource && arData.pSource->cFormType == 0x2c && arData.bAreaTarget)) &&
                    arData.pSpell->GetSpellType() != 7)
                    TaskQueueInterface_QueueAttackedBy(TaskQueueInterface_pInstance,*this,*arData.pCaster,0,arData.pEffectItem);
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_AddTarget

// @f4 0x140e14c30  game/ai/Actor_Magic.cpp:1657
namespace ns_Actor_GetWardState {
struct Part;
int AIProcess_GetWardState(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;

    int Actor_GetWardState();
};

// Hands the part on when there is one.
int Actor::Actor_GetWardState()
{
    if (pCurrentProcess)
        return AIProcess_GetWardState(pCurrentProcess);
    return MagicSystem::WS_NONE;
}
}   // namespace ns_Actor_GetWardState

// @f4 0x140e14c50  game/ai/Actor_Magic.cpp:1670
namespace ns_Actor_SetWardState {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;
    void SetWardState();
};

void AIProcess_SetWardState(Part* part);

// Passes the part on when there is one.
void Actor::SetWardState()
{
    if (pCurrentProcess)
        AIProcess_SetWardState(pCurrentProcess);
}
}   // namespace ns_Actor_SetWardState

// @f4 0x140e14c70  game/ai/Actor_Magic.cpp:1679
// A game object whose pointer at offset 0x300 selects an alternate value.
struct SelectableObject {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk2f0;
    uint64_t unk2f8;
    void* unk300;
};

// Returns the selected float when the pointer is valid. src: reasoned from tail-call target
extern "C" float AIProcess_GetMaxWardPower(void* selector);

// Returns the selector's value, or -1.0 when there is no selector.
float Actor_GetMaxWardPower(SelectableObject* object) {
    void* selector = object->unk300;
    if (selector != nullptr)
        return AIProcess_GetMaxWardPower(selector);
    return -1.0f;
}

// @f4 0x140e14c90  game/ai/Actor_Magic.cpp:1687
namespace ns_Actor_SetMaxWardPower {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;
    void SetMaxWardPower();
};

void AIProcess_SetMaxWardPower(Part* part);

// Passes the part on when there is one.
void Actor::SetMaxWardPower()
{
    if (pCurrentProcess)
        AIProcess_SetMaxWardPower(pCurrentProcess);
}
}   // namespace ns_Actor_SetMaxWardPower

// @f4 0x140e14cb0  game/ai/Actor_Magic.cpp:1693
namespace ns_Actor_GetMagicTarget {
// MagicTarget subobject of Actor  // src: PDB 1.10.155
struct MagicTarget
{
    char placeholder;
};

// Actor  // src: PDB 1.10.155
struct Actor
{
    char pad[0x110];
    MagicTarget magicTarget;
};

// Actor::GetMagicTarget  // src: PDB 1.10.155
MagicTarget* Actor_GetMagicTarget(Actor* thisActor)
{
    if (thisActor != nullptr)
        return &thisActor->magicTarget;
    return nullptr;
}
}   // namespace ns_Actor_GetMagicTarget

// @f4 0x140e14cd0  game/ai/Actor_Magic.cpp:1698
namespace ns_Actor_CanAddActiveEffect {
class Actor;
extern "C" int32_t Actor_GetProcessLevel(void* self);

extern "C" bool Actor_CanAddActiveEffect(const Actor* self)
{
    uintptr_t base = reinterpret_cast<uintptr_t>(self) - 0x110;
    void* obj = reinterpret_cast<void*>(base);
    if (Actor_GetProcessLevel(obj) != 0) {
        if (Actor_GetProcessLevel(obj) != 1) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_Actor_CanAddActiveEffect

// @f4 0x140e14d10  game/ai/Actor_Magic.cpp:1517
namespace ns_Actor_GetActiveEffectList {
struct Target;
void* AIProcess_GetActiveEffectList(Target* t);

struct Actor {
    char pad[0x1f0];
    Target* target;
};

void* Actor_GetActiveEffectList(Actor* self)
{
    Target* t = self->target;
    if (t)
        return AIProcess_GetActiveEffectList(t);
    return 0;
}
}   // namespace ns_Actor_GetActiveEffectList

// @f4 0x140e14d30  game/ai/Actor_Magic.cpp:2195
namespace ns_Actor_StartBeingSummoned {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class ActionInput
{
public:
    virtual ~ActionInput();
};

class BGSAction;

struct ActionPriority
{
    float value;
};

struct ActionDefaults
{
    BGSAction* GetDefaultAction() const { return *reinterpret_cast<BGSAction* const*>(reinterpret_cast<const uint8_t*>(this) + 0x2B0); }
};

// Stack image of a TESActionData (ActionInput, then the BGSActionData strings, then TESActionData fields).
class TESObjectREFR;
class TESIdleForm;
struct BGSActionData
{
    const void* const* vtable;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    uint32_t ePriority;
    uint32_t ActionData;
    const char* AnimEvent;
    const char* TargetAnimEvent;
    uint32_t iResult;
    uint32_t unk3C;
    TESIdleForm* pSequence;
    TESIdleForm* pAnimObjIdle;
    uint32_t uiSequenceIndex;
    uint32_t unk54;
    uint32_t uiFlags;
    uint32_t unk5C;
};

extern const void* const TESActionData_vftable[];
extern const void* const BGSActionData_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_ActorMediator;

void AIProcess_SetIsSummonedCreature(void* controller, bool enable);
ActionDefaults* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void ActionInput_ctor(BGSActionData* self, uint32_t type, void* source, BGSAction* action, void* target, ActionPriority priority);
void BSFixedString_ctor(const char** str);
bool ActorMediator_DoAction(void* processor, BGSActionData* action);

class Actor
{
public:
    void* GetController() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300); }

    void Actor_StartBeingSummoned();
    void Actor_BeginSummonBehavior();
};

// Queues the default action for this actor; falls back when it cannot be processed.
void Actor::Actor_StartBeingSummoned()
{
    void* controller = GetController();
    if (controller)
    {
        AIProcess_SetIsSummonedCreature(controller, true);
        BGSActionData actionData;
        BGSAction* action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->GetDefaultAction();
        ActionPriority priority = { 0.0f };
        ActionInput_ctor(&actionData, ::ActionInput::AP_TRY, this, action, 0, priority);
        BSFixedString_ctor(&actionData.AnimEvent);
        BSFixedString_ctor(&actionData.TargetAnimEvent);
        actionData.vtable = TESActionData_vftable;
        actionData.pSequence = 0;
        actionData.pAnimObjIdle = 0;
        actionData.iResult = 0;
        actionData.uiSequenceIndex = 0;
        actionData.uiFlags = 0;
        if (!ActorMediator_DoAction(BSTSingletonSDMBase_pinstanceS_ActorMediator, &actionData))
            Actor_BeginSummonBehavior();
        actionData.vtable = BGSActionData_vftable;
        reinterpret_cast<BSFixedString*>(&actionData.TargetAnimEvent)->~BSFixedString();
        reinterpret_cast<BSFixedString*>(&actionData.AnimEvent)->~BSFixedString();
        reinterpret_cast<ActionInput*>(&actionData)->ActionInput::~ActionInput();
    }
}
}   // namespace ns_Actor_StartBeingSummoned

// @f4 0x140e14e30  game/ai/Actor_Magic.cpp:2216
namespace ns_Actor_BeginSummonBehavior {
struct RefPart {
    void** vtable;
    uint32_t refCount;
};

class TESFileArray;
struct Actor {
    void* field00;
    TESFileArray* SourceFiles;
    void* field10;
    void* field18;
    RefPart part;
};

struct Lookup;
struct Source;

struct Owner {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
    void* field1a8;
    void* field1b0;
    void* field1b8;
    void* field1c0;
    void* field1c8;
    void* field1d0;
    void* field1d8;
    void* field1e0;
    void* field1e8;
    void* field1f0;
    void* field1f8;
    void* field200;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2a0;
    void* field2a8;
    void* field2b0;
    void* field2b8;
    void* field2c0;
    void* field2c8;
    void* field2d0;
    void* field2d8;
    void* field2e0;
    void* field2e8;
    void* field2f0;
    void* field2f8;
    Source* source;
};

Lookup* AIProcess_GetCommandingActor(Source* source, uint32_t* scratch);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(Lookup* lookup, Actor** result);
void Actor_InitCommandedActor(Owner* owner, Actor* entry, uint32_t mode);

void Actor_BeginSummonBehavior(Owner* self)
{
    uint32_t scratch;
    Lookup* lookup = AIProcess_GetCommandingActor(self->source, &scratch);
    Actor* spcommander = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(lookup, &spcommander);
    Actor* current = spcommander;
    if (current) {
        Actor_InitCommandedActor(self, current, 0);
        RefPart* part = &current->part;
        if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
            ((void (*)(RefPart*))part->vtable[1])(part);
    }
}
}   // namespace ns_Actor_BeginSummonBehavior

// @f4 0x140e14eb0  game/ai/Actor_Magic.cpp:2274
namespace ns_Actor_InitCommandedActor {
class ActiveEffect;
class Actor;
class TESPackage;


class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    enum { kSpell = 0x19 };

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class SpellItem : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return refCount & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    explicit BSUntypedPointerHandle(uint32_t rawValue) : value(rawValue) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    explicit BSPointerHandle(uint32_t rawValue) : handle(rawValue) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

typedef BSPointerHandle<Actor> ActorHandle;
extern const uint32_t BSUntypedPointerHandle_21_5_hNull;
extern Actor* TESObjectREFR_pPlayerRefr;

class AIProcess {
public:
    void SetCommandingActor(ActorHandle commander, Actor* commanded, ActiveEffect* commandEffect);
    const TESPackage* GetPackageThatIsRunning() const;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    char precedingObjects[0xb8];
    TESForm* commandedActorSpell;
};

class Actor : public TESObjectREFR {
public:
    void InitCommandedActor(Actor* commander, ActiveEffect* commandEffect);
    bool AddSpell(SpellItem* spell);
    void InitiateSummonCreatureDefendPackage(Actor* commander);

private:
    enum { kMiddleHigh = 1 };
    int Actor_GetProcessLevel() const;
    ActorHandle GetCommandingHandle()
    {
        if (GetRefCount() == 0)
            return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    bool IsInCombat() const
    {
        typedef bool (*IsInCombatFn)(const Actor*);
        return (*reinterpret_cast<const IsInCombatFn* const*>(this))[0x7f0 / sizeof(void*)](this);
    }

    char beforeProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140e14eb0
void Actor::InitCommandedActor(Actor* apCommander, ActiveEffect* apActiveEffect)
{
    if (!currentProcess || !apCommander || Actor_GetProcessLevel() > kMiddleHigh)
        return;

    currentProcess->SetCommandingActor(apCommander->GetCommandingHandle(), this, apActiveEffect);

    TESForm* spell = BGSDefaultObjectManager::QInstance().commandedActorSpell;
    if (spell && spell->cFormType == TESForm::kSpell)
        AddSpell(static_cast<SpellItem*>(spell));

    if (apCommander == TESObjectREFR_pPlayerRefr || !apCommander->currentProcess ||
        !apCommander->currentProcess->GetPackageThatIsRunning() || apCommander->IsInCombat())
        InitiateSummonCreatureDefendPackage(apCommander);
}
}   // namespace ns_Actor_InitCommandedActor

// @f4 0x140e151d0  game/ai/Actor_Magic.cpp:2356
namespace ns_Actor_CleanupCommandedActor {
class ActiveEffect;
struct SpellItem {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

struct ReturnedObject {
    uint8_t unk00[0xb8];
    SpellItem* unkB8;
};

class TESPackage;
struct AIProcess {
    uint8_t unk00[0x20];
    TESPackage* CurrentPackage_pPackage;
};

struct Actor {
    uint8_t unk00[0x2d0];
    uint32_t m_uFlags;
    uint8_t unk2d4[0x2c];
    AIProcess* pCurrentProcess;
    void CleanupCommandedActor(ActiveEffect* arg);
};

extern "C" {
    extern int BSUntypedPointerHandle_21_5_hNull;
}

void AIProcess_SetCommandingActor(AIProcess* sub, int* value, Actor* obj, void* arg);
ReturnedObject* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void Actor_RemoveSpell(Actor* obj, SpellItem* field);
void TESPackage_SetScriptPackage(void* target, int flags);

void Actor::CleanupCommandedActor(ActiveEffect* apActiveEffect)
{
    AIProcess* first = pCurrentProcess;
    if (first != 0) {
        int value = BSUntypedPointerHandle_21_5_hNull;
        AIProcess_SetCommandingActor(first, &value, this, apActiveEffect);
    }

    SpellItem* field = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->unkB8;
    if (field != 0 && field->cFormType == 0x19) {
        Actor_RemoveSpell(this, field);
    }

    AIProcess* second = pCurrentProcess;
    if (second != 0 && second->CurrentPackage_pPackage != 0) {
        TESPackage_SetScriptPackage(second->CurrentPackage_pPackage, 0);
    }

    m_uFlags |= 0x10000;
}
}   // namespace ns_Actor_CleanupCommandedActor

// @f4 0x140e154a0  game/ai/Actor_Magic.cpp:2407
namespace ns_Actor_InvalidateCommandedActorEffect {
struct Part;
void AIProcess_InvalidateCommandedActorEffect(Part* part);

// An object with an optional part at +0x1f0.  src: reasoned name
struct Actor {
    char unknown000[0x1f0];
    Part* part;

    void Actor_InvalidateCommandedActorEffect();
};

// Hands the part on when there is one.
void Actor::Actor_InvalidateCommandedActorEffect()
{
    if (part)
        AIProcess_InvalidateCommandedActorEffect(part);
}
}   // namespace ns_Actor_InvalidateCommandedActorEffect

// @f4 0x140e154c0  game/ai/Actor_Magic.cpp:787
// Always false (a trivial override).
bool Actor_RefreshItemCharge()
{
    return false;
}

// @f4 0x140e154d0  game/ai/Actor_Magic.cpp:3216
namespace ns_Actor_GetSoul {
extern "C" bool AIProcess_GetSoulTrapped(void* self);
extern "C" uint8_t Actor_IsNPC(void* self);
extern "C" uint16_t Actor_GetLevel(void* self);
extern "C" uint32_t MagicFormulas_GetActorSoulLevel(uint16_t a, uint8_t b);
extern "C" void TESSoulGem_GetSoulLevelValue(uint32_t value);

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
};

extern "C" void Actor_GetSoul(Actor* self)
{
    void* ptr = self->pCurrentProcess;
    uint32_t r;
    if (ptr != nullptr && !AIProcess_GetSoulTrapped(ptr)) {
        uint8_t b = Actor_IsNPC(self);
        uint16_t a = Actor_GetLevel(self);
        r = MagicFormulas_GetActorSoulLevel(a, b);
    } else {
        r = 0;
    }
    TESSoulGem_GetSoulLevelValue(r);
}
}   // namespace ns_Actor_GetSoul

// @f4 0x140e15540  game/ai/Actor_Magic.cpp:3224
namespace ns_Actor_GetSoulLevel {
extern "C" bool AIProcess_GetSoulTrapped(void* self);
extern "C" uint8_t Actor_IsNPC(void* self);
extern "C" uint16_t Actor_GetLevel(void* self);
extern "C" uint32_t MagicFormulas_GetActorSoulLevel(uint16_t a, uint8_t b);

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
};

extern "C" uint32_t Actor_GetSoulLevel(Actor* self)
{
    void* p = self->pCurrentProcess;
    if (p != nullptr && !AIProcess_GetSoulTrapped(p)) {
        uint8_t b = Actor_IsNPC(self);
        uint16_t a = Actor_GetLevel(self);
        return MagicFormulas_GetActorSoulLevel(a, b);
    }
    return SOUL_NONE;
}
}   // namespace ns_Actor_GetSoulLevel

// @f4 0x140e155a0  game/ai/Actor_Magic.cpp:3234
// Always false (a trivial override).
bool Actor_TrapSoul()
{
    return false;
}

// @f4 0x140e155b0  game/ai/Actor_Magic.cpp:3243
namespace ns_Actor_DispelAlteredStates {
struct Actor;

struct Member110_Object
{
	char data[0x10];
};

struct Actor
{
	char pad00[0x110];
	Member110_Object k110;
	unsigned char ucFlags;
    void DispelAlteredStates(unsigned int auiArg1);
};

void MagicTarget_Dispel_EffectArchetypes(void*, unsigned int, unsigned int);
unsigned char Actor_GetGhost(Actor*);

void Actor::DispelAlteredStates(unsigned int aeException)
{
	if ((ucFlags & 2))
	{
	if ((unsigned int)aeException != EffectArchetypes::INVISIBILITY)
	{
	MagicTarget_Dispel_EffectArchetypes(&k110, EffectArchetypes::INVISIBILITY, 0);
	}
	}
	unsigned char ghost = Actor_GetGhost(this);
	if ((unsigned char)ghost)
	{
	if ((unsigned int)aeException != EffectArchetypes::ETHEREALIZE)
	{
	MagicTarget_Dispel_EffectArchetypes(&k110, EffectArchetypes::ETHEREALIZE, 0);
	}
	}
}
}   // namespace ns_Actor_DispelAlteredStates

// @f4 0x140e15620  game/ai/Actor_Magic.cpp:3274
namespace ns_Actor_PostReanimate {
struct Actor;
struct Object2;
struct Object3;
struct BSAnimationGraphManager;
struct TBO_InstanceData;
struct Object6;
struct IAnimationGraphManagerHolder;

struct IAnimationGraphManagerHolder
{
    virtual void vf0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(void* f);
    virtual unsigned char GetAnimationGraphManagerImpl(void* f);
};

class AIProcess;
struct Actor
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual Object2* vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation();
    virtual void CreateMovementController();
    virtual void ShouldPivotToFaceCamera();
    virtual void GetSpeakingAnimArchType();
    virtual void KillImpl();
    virtual void DoReparentWeapon();
    virtual void DrinkPotion();
    virtual void CheckCast();
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount();
    virtual void QLastRiddenMount();
    virtual void CalculateCachedOwnerIsUndead();
    virtual void CalculateCachedOwnerIsNPC();
    virtual void SetSneaking();
    virtual void ResetHavokPhysics();
    uint8_t pad8[0x40];
    IAnimationGraphManagerHolder m48;
    uint8_t pad50[0xe4];
    int m134;
    uint8_t pad138[0x1c8];
    AIProcess* pCurrentProcess;
    void PostReanimate();
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    int m0;
};

struct BSAnimationGraphManager
{
    virtual void* vf0(int);
    int uiRefCount;
};

struct TBO_InstanceData
{
    virtual void* vf0(int);
    int uiRefCount;
};

struct Object6
{
    virtual void* vf0(int);
    int uiRefCount;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    TBO_InstanceData* m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    Object6* m8;
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
void BipedAnim_dtor(void*);
void BipedAnim_ClearDroppedWeapons(void*);
void BGSObjectInstance_ctor_TESForm(void*, void*, int);
void BGSEntryPoint_HandleEntryPoint(int, void*, void*, void*, void*);
void Actor_SetReanimated(void*, unsigned char);
void BSAnimationGraphManager_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor(void*, void*);
void Actor_ApplySpell(void*, void*, void*, int);
void AIProcess_InvalidateReanimateData(void*);
void* AIProcess_GetReanimateCaster(void*);
void* AIProcess_GetReanimateSpell(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void Actor::PostReanimate()
{
    void* pspell;
    StackObj40 spellInstance;
    StackObj30 targetInstance;
    BSAnimationGraphManager* removeRagdollFunctor;
    unsigned char tmp5;
    if (pCurrentProcess != 0)
    {
        void* result = AIProcess_GetReanimateCaster(pCurrentProcess);
        if (result != 0)
        {
            Actor_SetReanimated(this, 1);
            (&m134)[0] &= 0xfffffffe;
            Object2* result3 = vf162();
            Object3* value6 = result3->m0;
            if (result3->m0 != 0)
            {
                void* value4 = result3->m0;
                _InterlockedIncrement((long*)&result3->m0->m0);
                if (value4 != 0)
                {
                    BipedAnim_ClearDroppedWeapons(value4);
                }
                value6 = (Object3*)value4;
            }
            if (pCurrentProcess != 0)
            {
                void* value7 = pCurrentProcess;
                pspell = 0;
                void* result5 = AIProcess_GetReanimateCaster(value7);
                void* result6 = AIProcess_GetReanimateSpell(pCurrentProcess);
                BGSObjectInstance_ctor_TESForm(&spellInstance, result6, 0);
                BGSObjectInstance_ctor_TESForm(&targetInstance, this, 0);
                BGSEntryPoint_HandleEntryPoint(0x35, result5, &spellInstance, &targetInstance, &pspell);
                if (pspell != 0)
                {
                    Actor_ApplySpell(this, pspell, result5, 0);
                }
                AIProcess_InvalidateReanimateData(pCurrentProcess);
                ResetHavokPhysics();
                tmp5 = 0;
                removeRagdollFunctor = 0;
                unsigned char graphResult = m48.GetAnimationGraphManagerImpl(&removeRagdollFunctor);
                if (graphResult != 0)
                {
                    BSAnimationGraphManager_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor(removeRagdollFunctor, &tmp5);
                }
                BSAnimationGraphManager* pGraph = removeRagdollFunctor;
                if (pGraph != 0)
                {
                    if (_InterlockedDecrement((long*)&pGraph->uiRefCount) == 0)
                    {
                        pGraph->vf0(1);
                    }
                }
                TBO_InstanceData* pTmp3 = targetInstance.m8;
                if (pTmp3 != 0)
                {
                    if (_InterlockedDecrement((long*)&pTmp3->uiRefCount) == 0)
                    {
                        pTmp3->vf0(1);
                    }
                }
                Object6* pSpell = spellInstance.m8;
                if (pSpell != 0)
                {
                    if (_InterlockedDecrement((long*)&pSpell->uiRefCount) == 0)
                    {
                        pSpell->vf0(1);
                    }
                }
            }
            if (value6 != 0)
            {
                if (_InterlockedDecrement((long*)&value6->m0) == 0)
                {
                    BipedAnim_dtor(value6);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value6, 0);
                }
            }
        }
    }
}
}   // namespace ns_Actor_PostReanimate

// @f4 0x140e15820  game/ai/Actor_Magic.cpp:3072
namespace ns_Actor_SetWeaponMagicDrawn {
extern const char str_iMagicEquipped[];
extern void atexit_Actor_SetWeaponMagicDrawn_imagicEquipped();
extern unsigned __int64 TESObjectREFR_pPlayerRefr;
extern unsigned __int64 TaskQueueInterface_pInstance;
extern unsigned char imagicEquipped[];
extern unsigned S10_Actor_Magic;

void TaskQueueInterface_QueueAttachDetachCastingAudioVisuals(void* instance, void* actor, int source, bool drawn, bool flag);
void MagicCaster_InterruptCast(void* caster, bool interrupt);
void BSFixedString_ctor_char(void* dest, const char* text);
void atexit_atonexit(void (*fn)());
void IAnimationGraphManagerHolder_SetGraphVariable_int(void* holder, void* name, int value);
void AIProcess_ForEachEquippedItem_lambda_f9a0de36(void* process, unsigned char type, void* visitor);
void BGSInventoryList_SetCachedWeightDirty(void* inventory);
bool ActorState_SetWeaponMagicDrawn(void* state, bool drawn);

struct MagicCaster {};
struct BGSInventoryList {};
struct AIProcess {};
struct IAnimationGraphManagerHolder {};

struct Actor {
    char pad0[0x48];
    IAnimationGraphManagerHolder graphHolder;
    char pad1[0xaf];
    BGSInventoryList* inventory;
    char pad2[0x200];
    AIProcess* currentProcess;
    char pad3[0xc0];
    MagicCaster* magicCasters[4];
    void* selectedSpell[4];
};

struct EquippedItemVisitor {
    Actor** capturedActor;
};

bool Actor_SetWeaponMagicDrawn(Actor* self, bool abDrawn)
{
    Actor* actor = (Actor*)((char*)self - 0x128);
    bool drawnB;
    bool drawnA = false;
    if (actor->selectedSpell[0] != nullptr)
    {
        TaskQueueInterface_QueueAttachDetachCastingAudioVisuals((void*)TaskQueueInterface_pInstance, actor, MagicSystem::LEFT_HAND, abDrawn, true);
        if (!abDrawn)
        {
            MagicCaster* caster = actor->magicCasters[0];
            if (caster)
                MagicCaster_InterruptCast(caster, true);
        }
        drawnA = abDrawn;
    }
    int value = 1;
    drawnB = false;
    if (actor->selectedSpell[1] != nullptr)
    {
        TaskQueueInterface_QueueAttachDetachCastingAudioVisuals((void*)TaskQueueInterface_pInstance, actor, MagicSystem::RIGHT_HAND, abDrawn, true);
        if (!abDrawn)
        {
            MagicCaster* caster = actor->magicCasters[1];
            if (caster)
                MagicCaster_InterruptCast(caster, true);
        }
        drawnB = abDrawn;
    }
    unsigned guard = S10_Actor_Magic;
    if ((guard & 1) == 0)
    {
        S10_Actor_Magic = guard | 1;
        BSFixedString_ctor_char(imagicEquipped, str_iMagicEquipped);
        atexit_atonexit(atexit_Actor_SetWeaponMagicDrawn_imagicEquipped);
    }
    if (drawnA || drawnB)
        value = 1;
    else
        value = 0;
    IAnimationGraphManagerHolder_SetGraphVariable_int((char*)self - 0xe0, imagicEquipped, value);

    if (actor != (Actor*)TESObjectREFR_pPlayerRefr && abDrawn)
    {
        AIProcess* process = *(AIProcess**)((char*)self + 0x1d8);
        if (process)
        {
            Actor* captured = actor;
            EquippedItemVisitor visitor;
            visitor.capturedActor = &captured;
            AIProcess_ForEachEquippedItem_lambda_f9a0de36(process, 0x2b, &visitor);
        }
    }
    BGSInventoryList* inventory = *(BGSInventoryList**)((char*)self - 0x30);
    if (inventory)
        BGSInventoryList_SetCachedWeightDirty(inventory);
    return ActorState_SetWeaponMagicDrawn(self, abDrawn);
}
}   // namespace ns_Actor_SetWeaponMagicDrawn

// @f4 0x140e15990  game/ai/Actor_Magic.cpp:3332
namespace ns_Actor_HandleKillBlowRecharge {
class TESForm;
class TBO_InstanceData;
class TESBoundObject;
class MagicItem;
class ActorValueInfo;
class Actor;

namespace MagicSystem { enum CastingSource { kLeftHand = 0, kRightHand = 1 }; }

enum SOUL_LEVEL { kSoulNone = 0, kSoulPetty = 1, kSoulLesser = 2,
                  kSoulCommon = 3, kSoulGreater = 4, kSoulGrand = 5 };

class MagicFormulas {
public:
    static SOUL_LEVEL GetActorSoulLevel(unsigned int auiLevel, bool abIsNPC) throw();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kKillBlowRecharge = 0x4e };
    static bool HandleEntryPoint(ENTRY_POINT eEntryPoint, Actor* pActor, ...) throw();
};

namespace MagicUtilities {
    ActorValueInfo const* GetAssociatedResource(MagicItem const* apItem,
                                                MagicSystem::CastingSource aeSource) throw();
}

unsigned int GetConfiguredCategoryValue(unsigned int auiValue) throw();

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData) throw();
    struct RefCounted {
        void** m_vtbl;
        volatile long m_refCount;
    };
    TESForm* m_p00;
    RefCounted* m_pObject;
    ~BGSObjectInstance() throw() {
        RefCounted* obj = m_pObject;
        if (obj) {
            if (_InterlockedDecrement(&obj->m_refCount) == 0)
                ((void (*)(RefCounted*, int))obj->m_vtbl[0])(obj, 1);
        }
    }
};

class MagicTargetBase {
public:
    virtual ~MagicTargetBase() throw();
    virtual void unk08() throw() {}
    virtual void unk10() throw() {}
    virtual void unk18() throw() {}
    virtual void unk20() throw() {}
    virtual void unk28() throw() {}
    virtual void apply(int count, ActorValueInfo* resource, float scale) throw() {}
};

class Actor {
public:
    unsigned char pad00[0x58];
    MagicTargetBase magicTarget;

    bool IsNPC() throw();
    unsigned short GetLevel() const throw();

    void HandleKillBlowRecharge(Actor* apTarget, TESBoundObject* apItemUsed,
                                MagicItem* apEnchantment, MagicSystem::CastingSource aeWhichHand) throw();
};

// src: PC_PDB_2019 0x140e15990
void Actor::HandleKillBlowRecharge(Actor* apTarget, TESBoundObject* apItemUsed,
                                   MagicItem* apEnchantment, MagicSystem::CastingSource aeWhichHand) throw()
{
    if (!apTarget)
        return;

    float fsoulPct = 0.0f;
    BGSObjectInstance targetInstance((TESForm*)apTarget, 0);
    BGSObjectInstance itemInstance((TESForm*)apItemUsed, 0);

    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kKillBlowRecharge,
                                    this, &targetInstance, &itemInstance, &fsoulPct);

    ActorValueInfo const* resource = MagicUtilities::GetAssociatedResource(
        apEnchantment, aeWhichHand);

    if (fsoulPct > 0.0f && resource) {
        void** vtbl = *(void***)((char*)this + 0x58);
        bool isNPC = apTarget->IsNPC();
        unsigned short level = apTarget->GetLevel();
        SOUL_LEVEL soulLevel = MagicFormulas::GetActorSoulLevel(level, isNPC);
        typedef void (*ApplyFn)(void*, int, ActorValueInfo*, float);
        ((ApplyFn)vtbl[6])((char*)this + 0x58, 2, (ActorValueInfo*)resource,
                           (float)GetConfiguredCategoryValue((unsigned int)soulLevel) * fsoulPct);
    }
}
}   // namespace ns_Actor_HandleKillBlowRecharge

// @f4 0x140e15ad0  game/ai/Actor_Magic.cpp:2016
namespace ns_Actor_UpdateCastPowers {
// The engine's thread-local allocation guard.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// The saved allocation guard value.  src: reasoned name
struct ThreadFlagGuard { uint32_t m_saved; };

// One scheduled entry: a remaining time followed by the next entry.
// src: reasoned name
struct CastPowerItem
{
    uint8_t m_auGap00[8];
    float fTimeRemaining;       // 0x08
    uint8_t m_auGap0c[4];
    CastPowerItem* pNext;      // 0x10
};

// The holder whose first list starts at 0x408.  src: reasoned name
struct Actor
{
    uint8_t m_auGap000[0x408];
    CastPowerItem* pCastPowerItems;      // 0x408
    void UpdateCastPowers(float amount);
};

// src: reasoned name — advances the schedule times, dropping expired entries.
void Actor::UpdateCastPowers(float afElapsedTime)
{
    ThreadFlagGuard guard;
    guard.m_saved = etMemContextS;
    etMemContextS = 0x5c;

    CastPowerItem* prev = NULL;
    CastPowerItem* entry = pCastPowerItems;
    while (entry != NULL)
    {
        float time = entry->fTimeRemaining;
        if (!(time >= 0.0f))
        {
            CastPowerItem* removed = entry;
            entry = entry->pNext;
            if (prev != NULL)
                prev->pNext = entry;
            else
                pCastPowerItems = entry;

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(removed, false);
        }
        else
        {
            entry->fTimeRemaining = time - afElapsedTime;
            prev = entry;
            entry = entry->pNext;
        }
    }

    etMemContextS = guard.m_saved;
}
}   // namespace ns_Actor_UpdateCastPowers

// @f4 0x140e15bd0  game/ai/Actor_Magic.cpp:2058
namespace ns_Actor_DeleteCastPowers {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

struct MemoryScope
{
    explicit MemoryScope(uint32_t value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~MemoryScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

struct CastPowerItem
{
    char pad[0x10];
    CastPowerItem* pNext;   // 0x10
};

struct Actor
{
    char pad[0x408];
    CastPowerItem* pCastPowerItems;   // 0x408

    void Actor_DeleteCastPowers();
};

void Actor::Actor_DeleteCastPowers()
{
    MemoryScope scope(0x5c);
    while (pCastPowerItems)
    {
        CastPowerItem* node = pCastPowerItems;
        pCastPowerItems = node->pNext;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(node, false);
    }
}
}   // namespace ns_Actor_DeleteCastPowers

// @f4 0x140e15c90  game/ai/Actor_Magic.cpp:2655
namespace ns_Actor_DoSetSelectedSpell {
namespace MagicSystem { enum CastingSource : int; }
class MagicItem;
class MagicItemTraversalFunctor;
class MagicCaster {
public:
    void SelectSpell();
    void DeselectSpell();
    void PrepareCastingSounds(MagicItem*);
};
class Actor;
class MagicItem : public TESForm {
public:
    void Traverse(MagicItemTraversalFunctor&) const;
    void Unload(bool);
    void Preload();
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
template<class T, class Handle> class BSPointerHandle { public: unsigned int handle; };
template<int Bits, int Age> class BSUntypedPointerHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefrHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    RefrHandle GetHandle();
};
template<class T> class NiPointer;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefrHandle&, NiPointer<TESObjectREFR>&) throw();
template<class T> class NiPointer {
public:
    T* ptr;
    explicit NiPointer(const RefrHandle& handle) : ptr(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
    ~NiPointer() { if (ptr) ptr->DecRef(); }
};
namespace TESObjectREFR_Events {
    void SendEquip(const NiPointer<TESObjectREFR>&, unsigned int, unsigned short, unsigned int, bool) throw();
}
class MagicItemTraversalFunctor {
public:
    const void* vtable;
    SETTING_VALUE result;
};
extern const char StopStartEquipabilityFunctor_vftable[];
struct StopStartEquipabilityFunctor : MagicItemTraversalFunctor {
    Actor* actor;
    bool starting;
    StopStartEquipabilityFunctor(Actor* owner, bool start) {
        memset(&result, 0, sizeof(result));
        vtable = StopStartEquipabilityFunctor_vftable;
        actor = owner;
        starting = start;
    }
};

struct ActorDispatch {
    void* preceding[124];
    MagicCaster* (*GetMagicCaster)(Actor*, MagicSystem::CastingSource);
};
class Actor : public TESObjectREFR {
    char actorData[0x3c8 - sizeof(TESObjectREFR)];
    MagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];

public:
    void ClearFromEquippedItems(TESForm*);
protected:
    void DoSetSelectedSpell(MagicSystem::CastingSource aeWhichHand, MagicItem* apSelectedSpell);
};

// src: PC_PDB_2019 0x140e15c90
void Actor::DoSetSelectedSpell(MagicSystem::CastingSource aeWhichHand, MagicItem* apSelectedSpell)
{
    MagicItem*& selected = pSelectedSpell[aeWhichHand];
    if (selected == apSelectedSpell)
        return;
    if (selected) {
        unsigned int formID = selected->iFormID;
        NiPointer<TESObjectREFR> reference(GetHandle());
        TESObjectREFR_Events::SendEquip(reference, formID, 0, 0, false);
    }
    MagicCaster* caster = (*reinterpret_cast<ActorDispatch**>(this))->GetMagicCaster(this, aeWhichHand);
    if (selected) {
        bool usedElsewhere = false;
        for (int hand = 0; !usedElsewhere && hand < 4; ++hand)
            usedElsewhere = hand != aeWhichHand && selected == pSelectedSpell[hand];
        if (!usedElsewhere) {
            StopStartEquipabilityFunctor stop(this, false);
            selected->Traverse(stop);
        }
        if (caster)
            caster->DeselectSpell();
        selected->Unload(true);
    }
    if (!apSelectedSpell)
        ClearFromEquippedItems(selected);
    selected = apSelectedSpell;
    if (apSelectedSpell) {
        StopStartEquipabilityFunctor start(this, true);
        apSelectedSpell->Traverse(start);
        if (caster)
            caster->SelectSpell();
        selected->Preload();
        unsigned int formID = selected->iFormID;
        NiPointer<TESObjectREFR> reference(GetHandle());
        TESObjectREFR_Events::SendEquip(reference, formID, 0, 0, true);
    }
    if (caster && apSelectedSpell)
        caster->PrepareCastingSounds(apSelectedSpell);
}
}   // namespace ns_Actor_DoSetSelectedSpell

// @f4 0x140e15ee0  game/ai/AIProcess.h:1380
namespace ns_Actor_Magic_lambda_e6936b44_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Magic_lambda_e6936b44_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_e6936b44_operator_call

// @f4 0x140e15f10  game/ai/AIProcess.h:1395
namespace ns_Actor_Magic_lambda_443a6c42_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Magic_lambda_443a6c42_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_443a6c42_operator_call

// @f4 0x140e15f60  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// Actor_Magic_lambda_b6bbf88c_operator_call: notify the optional object, then report success.
int Actor_Magic_lambda_b6bbf88c_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140e15f90  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int Actor_Magic_lambda_b6bbf88c_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140e15fc0  game/ai/Actor_Magic.cpp:98
namespace ns_SoulsTrapped_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S3_Actor_Magic;
extern EventSource evtSource_Actor_Magic;
void atexit_SoulsTrapped_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* SoulsTrapped_QEventSource()
{
	if (!(S3_Actor_Magic & 1))
	{
		S3_Actor_Magic |= 1;
		evtSource_Actor_Magic.kLock.owningThread = 0;
		evtSource_Actor_Magic.kLock.lockCount = 0;
		(void)evtSource_Actor_Magic.kLock;
		InitArray(&evtSource_Actor_Magic.kSinks);
		InitArray(&evtSource_Actor_Magic.kPendingRegister);
		InitArray(&evtSource_Actor_Magic.kPendingUnregister);
		evtSource_Actor_Magic.ucNotifying = 0;
		atexit_atonexit(atexit_SoulsTrapped_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_Actor_Magic;
}
}   // namespace ns_SoulsTrapped_QEventSource

// @f4 0x140e16060  game/ai/Actor_Magic.cpp:115
namespace ns_SoulsTrapped_NotifyOfSoulTrapped {
char* SoulsTrapped_QEventSource();
void BSTEventSource_SoulsTrapped_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SoulsTrapped_NotifyOfSoulTrapped(char* apCaster, char* apVictim)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (apCaster != 0) {
        if (apVictim != 0) {
            out1.f0 = apCaster;
            out1.f8 = apVictim;
            char* result1 = SoulsTrapped_QEventSource();
            BSTEventSource_SoulsTrapped_Event_Notify(result1, &out1);
        }
    }
}
}   // namespace ns_SoulsTrapped_NotifyOfSoulTrapped

// @f4 0x140e160a0  game/ai/Actor_Magic.cpp:125
namespace ns_SpellsLearned_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S4_Actor_Magic;
extern EventSource evtSource_Actor_Magic_2;
void atexit_SpellsLearned_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* SpellsLearned_QEventSource()
{
	if (!(S4_Actor_Magic & 1))
	{
		S4_Actor_Magic |= 1;
		evtSource_Actor_Magic_2.kLock.owningThread = 0;
		evtSource_Actor_Magic_2.kLock.lockCount = 0;
		(void)evtSource_Actor_Magic_2.kLock;
		InitArray(&evtSource_Actor_Magic_2.kSinks);
		InitArray(&evtSource_Actor_Magic_2.kPendingRegister);
		InitArray(&evtSource_Actor_Magic_2.kPendingUnregister);
		evtSource_Actor_Magic_2.ucNotifying = 0;
		atexit_atonexit(atexit_SpellsLearned_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_Actor_Magic_2;
}
}   // namespace ns_SpellsLearned_QEventSource

// @f4 0x140e16140  game/ai/Actor_Magic.cpp:142
namespace ns_SpellsLearned_NotifyOfSpellLearned {
struct Manager;

Manager* SpellsLearned_QEventSource();
void BSTEventSource_SpellsLearned_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void SpellsLearned_NotifyOfSpellLearned()
{
    Scratch scratch;
    BSTEventSource_SpellsLearned_Event_Notify(SpellsLearned_QEventSource(), &scratch);
}
}   // namespace ns_SpellsLearned_NotifyOfSpellLearned

// @f4 0x140e16190  game/ai/Actor_Magic.cpp:409
namespace ns_Actor_Magic_lambda_e732fd04_operator_call {
typedef uint64_t (*MemberCallback_1b)(uint64_t);
typedef uint64_t (*MemberCallback_2b)(uint64_t);
uint64_t Actor_CanCastWornEnchantment(uint64_t, uint64_t);

uint64_t Actor_Magic_lambda_e732fd04_operator_call(uint64_t self, uint64_t apEnch)
{
    if (!(apEnch == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(apEnch);
        const uint64_t callResult271 = (*reinterpret_cast<const MemberCallback_1b*>(value211 + 0x348))(apEnch);
        if (!(static_cast<uint32_t>(callResult271) != 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(apEnch);
            const uint64_t callResult431 = (*reinterpret_cast<const MemberCallback_2b*>(value371 + 0x358))(apEnch);
            if (!(static_cast<uint32_t>(callResult431) != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t callResult601 = Actor_CanCastWornEnchantment(value531, apEnch);
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(self);
                *reinterpret_cast<uint8_t*>(value651) = static_cast<uint8_t>(callResult601);
            }
        }
    }
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value801 = *reinterpret_cast<const uint8_t*>(value701);
    return static_cast<uint8_t>(value801 != static_cast<uint8_t>(0));
}
}   // namespace ns_Actor_Magic_lambda_e732fd04_operator_call

// @f4 0x140e16200  game/ai/Actor_Magic.cpp:451
namespace ns_GetEnchantmentFromInventoryItem {
class ExtraDataList;
class TESForm;
struct ObjectInstance
{
    TESForm* object;            // 0x00
    void* instanceData;         // 0x08
};
struct InventoryStack
{
    uint64_t unk00, unk08, unk10;
    ExtraDataList* extraData;   // 0x18
};

class EnchantmentItem;
class TESEnchantableForm
{
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* form, const ExtraDataList* extraData);
};

// Used by Actor::GetCurrentWeaponEnchantment for the equipped stack of the weapon.
EnchantmentItem* GetEnchantmentFromInventoryItem(const ObjectInstance& arItem, const InventoryStack& arStack)
{
    return TESEnchantableForm::GetFormEnchanting(arItem.object, arStack.extraData);
}
}   // namespace ns_GetEnchantmentFromInventoryItem

// @f4 0x140e16220  game/ai/Actor_Magic.cpp:457
namespace ns_GetPoisonFromInventoryItem {
class AlchemyItem;
class ExtraDataList;
AlchemyItem* GetAppliedPoison(const ExtraDataList*);
struct Entry { unsigned char unknown[0x18]; ExtraDataList* extra; };

AlchemyItem* GetPoisonFromInventoryItem(void*, const Entry* arStack)
{
    return GetAppliedPoison(arStack->extra);
}
}   // namespace ns_GetPoisonFromInventoryItem

// @f4 0x140e163b0  game/ai/Actor_Magic.cpp:684
namespace ns_Actor_Magic_lambda_c33335fe_operator_call {
extern "C" void MagicCaster_CastWornEnchantment(void* a, void* b, void* c, int d);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" int Actor_Magic_lambda_c33335fe_operator_call(Cls* self, void* apEnch)
{
    if (apEnch != nullptr) {
        void* p = self->unk00;
        void* vtable = *reinterpret_cast<void**>(p);
        typedef void* (*Fn)(void*, int);
        void* result = reinterpret_cast<Fn>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x3e0))(p, 3);
        void* r8 = *reinterpret_cast<void**>(self->unk08);
        MagicCaster_CastWornEnchantment(result, apEnch, r8, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_c33335fe_operator_call

// @f4 0x140e16430  game/ai/Actor_Magic.cpp:827
namespace ns_Actor_Magic_lambda_ffd50bfc_operator_call {

// src: reasoned names for the spell casting and delivery checks.
namespace MagicSystem {
enum CastingType { kConstantEffect };
enum Delivery { kSelf };
}

// src: RTTI, with casting and delivery slots inferred from the worn enchantment checks.
class MagicItem {
public:
    // The primary virtual table includes inherited entries.
    virtual void UnmappedVirtual00();
    virtual void UnmappedVirtual01();
    virtual void UnmappedVirtual02();
    virtual void UnmappedVirtual03();
    virtual void UnmappedVirtual04();
    virtual void UnmappedVirtual05();
    virtual void UnmappedVirtual06();
    virtual void UnmappedVirtual07();
    virtual void UnmappedVirtual08();
    virtual void UnmappedVirtual09();
    virtual void UnmappedVirtual0A();
    virtual void UnmappedVirtual0B();
    virtual void UnmappedVirtual0C();
    virtual void UnmappedVirtual0D();
    virtual void UnmappedVirtual0E();
    virtual void UnmappedVirtual0F();
    virtual void UnmappedVirtual10();
    virtual void UnmappedVirtual11();
    virtual void UnmappedVirtual12();
    virtual void UnmappedVirtual13();
    virtual void UnmappedVirtual14();
    virtual void UnmappedVirtual15();
    virtual void UnmappedVirtual16();
    virtual void UnmappedVirtual17();
    virtual void UnmappedVirtual18();
    virtual void UnmappedVirtual19();
    virtual void UnmappedVirtual1A();
    virtual void UnmappedVirtual1B();
    virtual void UnmappedVirtual1C();
    virtual void UnmappedVirtual1D();
    virtual void UnmappedVirtual1E();
    virtual void UnmappedVirtual1F();
    virtual void UnmappedVirtual20();
    virtual void UnmappedVirtual21();
    virtual void UnmappedVirtual22();
    virtual void UnmappedVirtual23();
    virtual void UnmappedVirtual24();
    virtual void UnmappedVirtual25();
    virtual void UnmappedVirtual26();
    virtual void UnmappedVirtual27();
    virtual void UnmappedVirtual28();
    virtual void UnmappedVirtual29();
    virtual void UnmappedVirtual2A();
    virtual void UnmappedVirtual2B();
    virtual void UnmappedVirtual2C();
    virtual void UnmappedVirtual2D();
    virtual void UnmappedVirtual2E();
    virtual void UnmappedVirtual2F();
    virtual void UnmappedVirtual30();
    virtual void UnmappedVirtual31();
    virtual void UnmappedVirtual32();
    virtual void UnmappedVirtual33();
    virtual void UnmappedVirtual34();
    virtual void UnmappedVirtual35();
    virtual void UnmappedVirtual36();
    virtual void UnmappedVirtual37();
    virtual void UnmappedVirtual38();
    virtual void UnmappedVirtual39();
    virtual void UnmappedVirtual3A();
    virtual void UnmappedVirtual3B();
    virtual void UnmappedVirtual3C();
    virtual void UnmappedVirtual3D();
    virtual void UnmappedVirtual3E();
    virtual void UnmappedVirtual3F();
    virtual void UnmappedVirtual40();
    virtual void UnmappedVirtual41();
    virtual void UnmappedVirtual42();
    virtual void UnmappedVirtual43();
    virtual void UnmappedVirtual44();
    virtual void UnmappedVirtual45();
    virtual void UnmappedVirtual46();
    virtual void UnmappedVirtual47();
    virtual void UnmappedVirtual48();
    virtual void UnmappedVirtual49();
    virtual void UnmappedVirtual4A();
    virtual void UnmappedVirtual4B();
    virtual void UnmappedVirtual4C();
    virtual void UnmappedVirtual4D();
    virtual void UnmappedVirtual4E();
    virtual void UnmappedVirtual4F();
    virtual void UnmappedVirtual50();
    virtual void UnmappedVirtual51();
    virtual void UnmappedVirtual52();
    virtual void UnmappedVirtual53();
    virtual void UnmappedVirtual54();
    virtual void UnmappedVirtual55();
    virtual void UnmappedVirtual56();
    virtual void UnmappedVirtual57();
    virtual void UnmappedVirtual58();
    virtual void UnmappedVirtual59();
    virtual void UnmappedVirtual5A();
    virtual void UnmappedVirtual5B();
    virtual void UnmappedVirtual5C();
    virtual void UnmappedVirtual5D();
    virtual void UnmappedVirtual5E();
    virtual void UnmappedVirtual5F();
    virtual void UnmappedVirtual60();
    virtual void UnmappedVirtual61();
    virtual void UnmappedVirtual62();
    virtual void UnmappedVirtual63();
    virtual void UnmappedVirtual64();
    virtual void UnmappedVirtual65();
    virtual void UnmappedVirtual66();
    virtual void UnmappedVirtual67();
    virtual void UnmappedVirtual68();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetDelivery(MagicSystem::Delivery delivery);
    virtual MagicSystem::Delivery GetDelivery() const;
};

// src: RTTI.
class EnchantmentItem : public MagicItem {};

// src: PC_PDB_2019 0x140c6b9b0
class MagicTarget {
public:
    bool IsSpellTarget(MagicItem* spell);
};

// src: PC_PDB_2019 0x140e12560
class Actor : public TESObjectREFR, public MagicTarget {
public:
    bool CanCastWornEnchantment(EnchantmentItem* enchantment);
};

// src: PC_PDB_2019 0x140c63450
class MagicCaster {
public:
    void CastWornEnchantment(MagicItem* spell, TESBoundObject* source, bool worn);
};

// src: RTTI and the array storage layout.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    TESBoundObject** data;
    uint32_t capacity;
};

// src: reasoned name for the list of objects whose enchantments were applied.
struct WornEnchantmentObjects : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized()
    {
        const uint32_t oldCapacity = capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, oldCapacity, sizeof(*data));
    }
};

// src: reasoned name for the shared state used to apply enchantments.
struct WornEnchantmentContext {
    Actor* actor;
    MagicCaster* caster;
    WornEnchantmentObjects appliedObjects;
};

// src: container visitor result from symbol names.
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// src: reasoned name for the captures used when applying a worn enchantment.
struct ApplyWornEnchantment {
    WornEnchantmentContext& context;
    TESBoundObject*& object;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnch) const;
};

// src: PC_PDB_2019 0x140e16430
BSContainer::ForEachResult ApplyWornEnchantment::operator()(EnchantmentItem* apEnch) const
{
    if (!apEnch || apEnch->GetCastingType() != MagicSystem::kConstantEffect ||
        apEnch->GetDelivery() != MagicSystem::kSelf || context.actor->IsSpellTarget(apEnch)) {
        return BSContainer::kContinue;
    }

    TESBoundObject* source = object;
    uint32_t found = UINT32_MAX;
    const uint32_t count = context.appliedObjects.size;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i) {
        if (context.appliedObjects.data[i] == source) {
            found = i;
        }
    }

    if (found == UINT32_MAX && context.actor->CanCastWornEnchantment(apEnch)) {
        context.caster->CastWornEnchantment(apEnch, object, true);

        TESBoundObject* addedObject = object;
        WornEnchantmentObjects& objects = context.appliedObjects;
        new (&objects.data[objects.AddUninitialized()]) TESBoundObject*(addedObject);
    }

    return BSContainer::kContinue;
}
}   // namespace ns_Actor_Magic_lambda_ffd50bfc_operator_call

// @f4 0x140e16590  game/ai/Actor_Magic.cpp:971
namespace ns_Actor_Magic_lambda_0143ac9f_operator_call {
uint64_t Actor_CanCastWornEnchantment(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t MagicCaster_CastWornEnchantment(uint64_t, uint64_t, uint64_t, uint8_t);

uint32_t Actor_Magic_lambda_0143ac9f_operator_call(uint64_t self, uint64_t apEnch, uint64_t arg3, uint64_t arg4)
{
    if (apEnch == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = Actor_CanCastWornEnchantment(value1, apEnch, arg3, arg4);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
    MagicCaster_CastWornEnchantment(value6, apEnch, value5, 1);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_0143ac9f_operator_call

// @f4 0x140e165f0  game/ai/Actor_Magic.cpp:1013
namespace ns_Actor_Magic_lambda_91def568_operator_call {
struct Actor { virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void v50(); virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();  virtual int IsDead(); virtual void GetStartingLocation(); virtual int IsUnconscious(); };
struct Caps {
    bool* found;
    bool Actor_Magic_lambda_91def568_operator_call(Actor* a);
};
bool Caps::Actor_Magic_lambda_91def568_operator_call(Actor* apEnch) {
    if (apEnch && !apEnch->IsDead() && !apEnch->IsUnconscious()) *found = true;
    return !*found;
}
}   // namespace ns_Actor_Magic_lambda_91def568_operator_call

// @f4 0x140e16650  game/ai/Actor_Magic.cpp:1044
namespace ns_Actor_Magic_lambda_656e4340_operator_call {
extern "C" void MagicItem_Preload(void* self);

struct VTable {
    uint64_t unk_field_1[105];
    uint32_t (__fastcall* func348)(void* self);
    uint64_t unk_field_2;
    uint32_t (__fastcall* func358)(void* self);
};

struct Object {
    VTable* vtable;
};

extern "C" int32_t Actor_Magic_lambda_656e4340_operator_call(void* unused, Object* apEnch)
{
    if (apEnch != nullptr) {
        if (apEnch->vtable->func348(apEnch) == 0) {
            if (apEnch->vtable->func358(apEnch) == 0) {
                MagicItem_Preload(apEnch);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_656e4340_operator_call

// @f4 0x140e166a0  game/ai/Actor_Magic.cpp:1044
namespace ns_Actor_Magic_lambda_656e4340_helper_func_cdecl {
extern "C" void MagicItem_Preload(void* self);

struct Cls {
    uint8_t unk00[0x348];
    int (__fastcall* vfn348)(Cls*);
    uint8_t unk350[0x08];
    int (__fastcall* vfn358)(Cls*);
};

extern "C" int Actor_Magic_lambda_656e4340_helper_func_cdecl(Cls* apEnch)
{
    if (apEnch != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(apEnch);
        if (((int (__fastcall*)(Cls*))vtbl[0x348 / 8])(apEnch) == 0) {
            vtbl = *reinterpret_cast<void***>(apEnch);
            if (((int (__fastcall*)(Cls*))vtbl[0x358 / 8])(apEnch) == 0) {
                MagicItem_Preload(apEnch);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_656e4340_helper_func_cdecl

// @f4 0x140e16700  game/ai/Actor_Magic.cpp:1069
namespace ns_Actor_Magic_lambda_d7f70a92_operator_call {
extern "C" void MagicItem_Unload(void* self, uint8_t flag);

struct VTable {
    uint64_t unk_field_1[105];
    int32_t (__fastcall* func348)(void* self);
    uint64_t unk_field_2;
    int32_t (__fastcall* func358)(void* self);
};

struct Object {
    VTable* vtable;
};

extern "C" int32_t Actor_Magic_lambda_d7f70a92_operator_call(void* self, Object* apEnch)
{
    if (apEnch != nullptr) {
        if (apEnch->vtable->func348(apEnch) == 0) {
            if (apEnch->vtable->func358(apEnch) == 0) {
                MagicItem_Unload(apEnch, 1);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_d7f70a92_operator_call

// @f4 0x140e16750  game/ai/Actor_Magic.cpp:1069
namespace ns_Actor_Magic_lambda_d7f70a92_helper_func_cdecl {
// Drops one reference from the object once it is no longer used.  src: reasoned name
void MagicItem_Unload(void* self, bool release);

struct EnchantmentItem;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x348 / 8];
    int (*isBusy)(EnchantmentItem*);      // +0x348
    void* pad350;
    int (*isLocked)(EnchantmentItem*);    // +0x358
};

struct EnchantmentItem {
    ObjectVTable* vtable;  // +0x00
};

int Actor_Magic_lambda_d7f70a92_helper_func_cdecl(EnchantmentItem* apEnch)
{
    if (apEnch && apEnch->vtable->isBusy(apEnch) == 0 && apEnch->vtable->isLocked(apEnch) == 0)
        MagicItem_Unload(apEnch, true);

    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_d7f70a92_helper_func_cdecl

// @f4 0x140e167b0  game/ai/Actor_Magic.cpp:1307
namespace ns_AddSpellPermanentMagicSuccessCallback {
extern "C" void BGSInfectionEvent_ctor(void* out, void* a, void* b);
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" void BGSStoryEventManager_AddEvent(void* self, uint32_t id, void* ptr);
extern "C" uint32_t BGSInfectionEvent_uiIndex;

struct Cls {
    void** vtable;
};

extern "C" void AddSpellPermanentMagicSuccessCallback(Cls* arSpell, void* apTarget)
{
    void** vt = arSpell->vtable;
    typedef int (*Fn)(Cls*);
    int result = reinterpret_cast<Fn>(vt[0x338 / 8])(arSpell);
    if (result == 1) {
        uint8_t infectionEvent[0x10];
        BGSInfectionEvent_ctor(infectionEvent, apTarget, arSpell);
        void* mgr = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
        BGSStoryEventManager_AddEvent(mgr, BGSInfectionEvent_uiIndex, infectionEvent);
    }
}
}   // namespace ns_AddSpellPermanentMagicSuccessCallback

// @f4 0x140e16810  game/ai/Actor_Magic.cpp:1709
namespace ns_AddTarget_IfGhostIgnoreSpell {
struct MagicItem;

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
    virtual int GetSpellType();
    virtual void SetCastingType();
    virtual int GetCastingType();
};

extern void* TESObjectREFR_pPlayerRefr;
unsigned char MagicItem_IsPermanent(void*);
unsigned char Actor_GetGhost(void*, void*);

bool AddTarget_IfGhostIgnoreSpell(void* arActor, MagicItem* arSpell)
{
    unsigned char result = Actor_GetGhost(arActor, arSpell);
    if (result != 0)
    {
        int result2 = arSpell->GetSpellType();
        if (result2 == 6)
        {
            int result3 = arSpell->GetCastingType();
            if (result3 == 0)
            {
                return false;
            }
        }
        uint32_t value7;
        if (arActor == TESObjectREFR_pPlayerRefr)
        {
            unsigned char result4 = MagicItem_IsPermanent(arSpell);
            value7 = (result4 == 0);
        }
        else
        {
            int result5 = arSpell->GetSpellType();
            value7 = (result5 != 4);
        }
        if (value7 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AddTarget_IfGhostIgnoreSpell

// @f4 0x140e168a0  game/ai/Actor_Magic.cpp:2075
inline uint32_t QuerySelectionMode(void *object) {
  typedef uint32_t (*Query)(void *);
  return reinterpret_cast<Query>((*static_cast<void ***>(object))[107])(object);
}

// src: reasoned predicate selecting the unconditional or virtual mode cases.
bool MatchesRequestedSelectionMode(void *object, uint32_t mode) {
  if (mode == 0x15 ||
      (mode == 0x16 && QuerySelectionMode(object) == 2) ||
      (mode == 0x18 && QuerySelectionMode(object) == 0) ||
      (mode == 0x17 && QuerySelectionMode(object) == 1))
    return true;
  return false;
}

// @f4 0x140e16900  game/ai/Actor_Magic.cpp:2645
namespace ns_StartStopEquipAbilities {
// src: RTTI
class Actor;
// src: RTTI
class MagicItemTraversalFunctor;

// src: PC_PDB_2019 0x1400793b0
class MagicItem {
public:
    void Traverse(MagicItemTraversalFunctor& functor) const;  // src: PC_PDB_2019 0x1400793b0
};

// Virtual table of the stop/start equip ability functor.
extern void* StopStartEquipabilityFunctor_vftable;

struct EquipAbilityFunctor {
    EquipAbilityFunctor(Actor* actor, bool start)
    {
        unk08 = 0;
        unk0C = 0;
        vftable = &StopStartEquipabilityFunctor_vftable;
        target = actor;
        starting = start;
    }

    void* vftable;
    uint32_t unk08;
    uint32_t unk0C;
    Actor* target;
    bool starting;
};

// src: PC_PDB_2019 0x140e16900
void StartStopEquipAbilities(Actor& arTarget, MagicItem& arSpell, bool abStart)
{
    EquipAbilityFunctor functor(&arTarget, abStart);
    arSpell.Traverse(reinterpret_cast<MagicItemTraversalFunctor&>(functor));
}
}   // namespace ns_StartStopEquipAbilities

// @f4 0x140e16940  game/ai/Actor_Magic.cpp:3048
namespace ns_DrawSheathMagicHelper {
struct SlotObject;
struct SlotManager;
struct SlotOwner;

void MagicCaster_InterruptCast(SlotObject* object, bool enable) throw();
void TaskQueueInterface_QueueAttachDetachCastingAudioVisuals(SlotManager* manager, SlotOwner* owner, int32_t slot, bool keep, bool notify) throw();

extern SlotManager* TaskQueueInterface_pInstance;

struct SlotOwner {
    bool DrawSheathMagicHelper(int32_t slot, bool keep) throw();

    uint64_t unk00;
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
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    SlotObject* objects[4];
    void* entries[5];
};

// Tells the manager about a slot that is in use and, unless it is kept or is slot 4, switches the slot's object on.
bool SlotOwner::DrawSheathMagicHelper(int32_t aeSource, bool abDrawn) throw()
{
    if (entries[aeSource]) {
        TaskQueueInterface_QueueAttachDetachCastingAudioVisuals(TaskQueueInterface_pInstance, this, aeSource, abDrawn, true);
        if (!abDrawn && aeSource != MagicSystem::CASTING_SOURCE_COUNT) {
            SlotObject* object = objects[aeSource];
            if (object) {
                MagicCaster_InterruptCast(object, true);
            }
        }
        return abDrawn;
    }
    return false;
}
}   // namespace ns_DrawSheathMagicHelper

// @f4 0x140e169e0  game/ai/Actor_Magic.cpp:3085
namespace ns_Actor_Magic_lambda_de079bdf_operator_call {
struct Object;
struct Arg1;
class Actor;

struct Object
{
	Actor* p0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

class Actor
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
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void V161();
	virtual void V162();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual void GetHeading();
	virtual void SetAvoidanceDisabled();
	virtual void DrawWeaponMagicHands();
	virtual void SetPosition();
	virtual void KillDying();
	virtual void Resurrect();
	virtual void PutActorInChairBedQuick();
	virtual void PutActorOnMountQuick();
	virtual void Update();
	virtual void UpdateNoAI();
	virtual void UpdateMotionDrivenState();
	virtual void UpdateCharacterControllerSimulationSettings();
	virtual void PotentiallyFixRagdollState();
	virtual void UpdateNonRenderSafe();
	virtual void ShouldHandleEquipNow();
	virtual void SetCrimeGoldValue();
	virtual void ModCrimeGoldValue();
	virtual void RemoveCrimeGoldValue();
	virtual void GetCrimeGoldValue();
	virtual void GoToPrison();
	virtual void ServePrisonTime();
	virtual void PayFine();
	virtual void GetCurrentEyeLevel();
	virtual void SetInDialoguewithPlayer();
	virtual void GetCannibal();
	virtual void SetCannibal();
	virtual void GetVampireFeed();
	virtual void SetVampireFeed();
	virtual void InitiateVampireFeedPackage();
	virtual void InitiateCannibalPackage();
	virtual void GetEyeHeading();
	virtual void GetEyeAngles();
	virtual void GetEyeVector();
	virtual void SetRefraction();
	virtual void GetAcrobatics();
	virtual void Get3DUpdateFlag();
	virtual void DropObject();
	virtual void PickUpObject();
	virtual void AttachArrow();
	virtual void DetachArrow();
	virtual void ReloadWeapon(Arg1*, unsigned int);
};

unsigned int Actor_Magic_lambda_de079bdf_operator_call(Object* apThis, Arg1* arEquippedWeapon)
{
	apThis->p0->ReloadWeapon(arEquippedWeapon, arEquippedWeapon->u18);
	return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_de079bdf_operator_call

// @f4 0x140e16a20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_Magic_lambda_513e1de4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Magic_lambda_513e1de4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Actor_Magic_lambda_513e1de4_operator_call

// @f4 0x140e16aa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_Magic_lambda_97a22e13_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);

bool Actor_Magic_lambda_97a22e13_operator_call(uint32_t* self, void** aHandle)
{
    void* v = *aHandle;
    if (v != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, v, *self);
    }
    return false;
}
}   // namespace ns_Actor_Magic_lambda_97a22e13_operator_call

// @f4 0x140e16b20  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Magic_lambda_1004fc11_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140e16bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Magic_lambda_1673c755_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Actor_Magic_lambda_1673c755_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Actor_Magic_lambda_1673c755_operator_call

// @f4 0x140e16bd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Magic_lambda_1673c755_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_Magic_lambda_1673c755_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_Actor_Magic_lambda_1673c755_helper_func_cdecl

// @f4 0x140e16c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Magic_lambda_b74b25ca_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Magic_lambda_b74b25ca_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_Magic_lambda_b74b25ca_operator_call

// @f4 0x140e16c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Magic_lambda_b74b25ca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Magic_lambda_b74b25ca_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_Magic_lambda_b74b25ca_helper_func_cdecl

// @f4 0x140e16cf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Magic_lambda_49054c6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Magic_lambda_49054c6e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_Magic_lambda_49054c6e_operator_call

// @f4 0x140e16d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Magic_lambda_49054c6e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Magic_lambda_49054c6e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_Magic_lambda_49054c6e_helper_func_cdecl

// @f4 0x140e16dc0  game/ai/AIProcess.h:1441
namespace ns_Actor_Magic_lambda_4a8c7ae9_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Actor_Magic_lambda_4a8c7ae9_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_4a8c7ae9_operator_call

// @f4 0x140e16e00  game/ai/AIProcess.h:1453
namespace ns_Actor_Magic_lambda_5c3dfe35_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Actor_Magic_lambda_5c3dfe35_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_5c3dfe35_operator_call

// @f4 0x140e16e80  shared/tesforms/world/TESObjectREFR.h:1062
uint64_t BGSInventoryItem_IsEquipped_uint(uint64_t, uint32_t);
uint64_t BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor(uint64_t, uint64_t);

uint32_t Actor_Magic_lambda_b12e2cbe_operator_call(uint64_t self, uint64_t arItem)
{
    const uint64_t callResult1 = BGSInventoryItem_IsEquipped_uint(arItem, 0);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arItem);
        if (!(value4 != value3)) {
            BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor(arItem, value2);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
            return static_cast<uint32_t>(value6 == static_cast<uint64_t>(0));
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
        return static_cast<uint32_t>(value5 == static_cast<uint64_t>(0));
    }
    return 1;
}

// @f4 0x140e16f70  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_Actor_Magic_lambda_8b17b3ff_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

struct FindEquippedExtraFunctor;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    BSContainer::ForEachResult ForEachStack(FindEquippedExtraFunctor& arFunctor);   // BGSInventoryItem::ForEachStack<FindEquippedExtraFunctor>

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Finds the stack of an equipped object (the object first).  src: PC_PDB_2019 (FindEquippedExtraFunctor)
struct FindEquippedExtraFunctor
{
    TESBoundObject* pObject;
};

// The user functor: looks through the stacks of the item when it is the object FindEquippedExtraFunctor wants.
struct FindEquippedExtraVisitor
{
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        FindEquippedExtraFunctor& rFind = rFunctor;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == rFind.pObject)
        {
            arItem.ForEachStack(rFind);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    FindEquippedExtraFunctor& rFunctor;
};

// The lambda of TESContainer::ForEachContainerObject used in Actor_Magic.cpp: loads a base container entry into the
// scratch item and hands it to the functor.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult Actor_Magic_lambda_8b17b3ff_operator_call(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    FindEquippedExtraFunctor& rFunctor;
};

BSContainer::ForEachResult ContainerObjectLambda::Actor_Magic_lambda_8b17b3ff_operator_call(const ContainerObject* apContObj) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apContObj)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apContObj->uiCount;
        rItem.pObject = apContObj->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        const FindEquippedExtraVisitor kVisitor = { rFunctor };
        eResult = kVisitor(rScratchItem);
    }
    return eResult;
}
}   // namespace ns_Actor_Magic_lambda_8b17b3ff_operator_call

// @f4 0x140e16fe0  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_Actor_Magic_lambda_a16fca6a_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int DispelWornItemEnchantsVisitor_operator_call(void*, void*);
int Actor_Magic_lambda_a16fca6a_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return DispelWornItemEnchantsVisitor_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_a16fca6a_operator_call

// @f4 0x140e17040  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_Actor_Magic_lambda_29703125_operator_call {
// Stand-in declarations for engine types referenced by this lambda.
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESEnchantableForm;

struct ExtraDataHolder {
    unsigned char padding[0x18];
    ExtraDataList* extraData;
    ExtraDataList* GetExtraData() const { return extraData; }
};

struct EnchantTarget {
    TESEnchantableForm* form;
    ExtraDataHolder* holder;
    ExtraDataList* GetExtraData() const { return holder->extraData; }
};

struct EnchantingVisitor {
};

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(TESEnchantableForm* form, ExtraDataList* extra,
                   TBO_InstanceData* instance, EnchantingVisitor* visitor);

bool HasIndexedStackActivity(const void* object, unsigned int index);

struct OuterLambda;

int Actor_Magic_lambda_29703125_operator_call(OuterLambda* self, EnchantTarget* arItem) {
    if (HasIndexedStackActivity(arItem, 0)) {
        TBO_InstanceData* instance = arItem->GetExtraData()->GetInstanceData();
        EnchantingVisitor visitor;
        TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(arItem->form, arItem->GetExtraData(), instance, &visitor);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_29703125_operator_call

// @f4 0x140e170a0  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_Actor_Magic_lambda_434d2c2d_operator_call {
// The ownership test.  src: traced callee
extern "C" bool BGSInventoryItem_IsEquipped_uint(void* obj, uint32_t idx);

// The bound-object getter.  src: traced callee
extern "C" void* ExtraDataList_GetInstanceData(void* p);

// The enchantment application.  src: traced callee
extern "C" void TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(void* a1, void* a2, void* a3, void* a4);

// The object held by the owner.  src: reasoned name
struct Node {
    uint8_t m_pad000[0x18];
    void* m_pField18;   // +0x18
};

// The owner.  src: reasoned name
struct Obj {
    void* m_pField0;    // +0x00
    Node* m_pField8;    // +0x08
};

// Applies the enchantment when the owner holds the object.  src: reasoned name
int Actor_Magic_lambda_434d2c2d_operator_call(void* self, Obj* arItem)
{
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0))
    {
        void* arg = arItem->m_pField8->m_pField18;
        void* r = ExtraDataList_GetInstanceData(arg);
        void* out;
        TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(arItem->m_pField0, arItem->m_pField8->m_pField18, r, &out);
    }

    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_434d2c2d_operator_call

// @f4 0x140e17100  game/ai/AIProcess.h:1453
namespace ns_Actor_Magic_lambda_f9a0de36_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
class Actor;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

struct Type2_0
{
	Actor* p0;
};

class Actor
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
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void V161();
	virtual void V162();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual void GetHeading();
	virtual void SetAvoidanceDisabled();
	virtual void DrawWeaponMagicHands();
	virtual void SetPosition();
	virtual void KillDying();
	virtual void Resurrect();
	virtual void PutActorInChairBedQuick();
	virtual void PutActorOnMountQuick();
	virtual void Update();
	virtual void UpdateNoAI();
	virtual void UpdateMotionDrivenState();
	virtual void UpdateCharacterControllerSimulationSettings();
	virtual void PotentiallyFixRagdollState();
	virtual void UpdateNonRenderSafe();
	virtual void ShouldHandleEquipNow();
	virtual void SetCrimeGoldValue();
	virtual void ModCrimeGoldValue();
	virtual void RemoveCrimeGoldValue();
	virtual void GetCrimeGoldValue();
	virtual void GoToPrison();
	virtual void ServePrisonTime();
	virtual void PayFine();
	virtual void GetCurrentEyeLevel();
	virtual void SetInDialoguewithPlayer();
	virtual void GetCannibal();
	virtual void SetCannibal();
	virtual void GetVampireFeed();
	virtual void SetVampireFeed();
	virtual void InitiateVampireFeedPackage();
	virtual void InitiateCannibalPackage();
	virtual void GetEyeHeading();
	virtual void GetEyeAngles();
	virtual void GetEyeVector();
	virtual void SetRefraction();
	virtual void GetAcrobatics();
	virtual void Get3DUpdateFlag();
	virtual void DropObject();
	virtual void PickUpObject();
	virtual void AttachArrow();
	virtual void DetachArrow();
	virtual void ReloadWeapon(Arg1*, unsigned int);
};

unsigned int Actor_Magic_lambda_f9a0de36_operator_call(Object* apThis, Arg1* arEquippedItem)
{
	apThis->p0->p0->ReloadWeapon(arEquippedItem, arEquippedItem->u18);
	return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_f9a0de36_operator_call

// @f4 0x140e17150  game/ai/AIProcess.h:1441
namespace ns_Actor_Magic_lambda_b99b719f_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void*** receiver; };
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int Actor_Magic_lambda_b99b719f_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_b99b719f_operator_call

// @f4 0x140e171f0  game/ai/AIProcess.h:1441
namespace ns_Actor_Magic_lambda_794956d3_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
struct Type4_8;
struct Type5_0;
class Actor;

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Arg1
{
	Type3_0* p0;
	char pad08[0x10];
	unsigned int u18;
};

struct Type2_0
{
	unsigned char u0;
};

struct Type3_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Type4_8
{
	Type5_0* p0;
};

struct Type5_0
{
	Actor* p0;
};

class Actor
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
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void V161();
	virtual void V162();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual void GetHeading();
	virtual void SetAvoidanceDisabled();
	virtual void DrawWeaponMagicHands();
	virtual void SetPosition();
	virtual void KillDying();
	virtual void Resurrect();
	virtual void PutActorInChairBedQuick();
	virtual void PutActorOnMountQuick();
	virtual void Update();
	virtual void UpdateNoAI();
	virtual void UpdateMotionDrivenState();
	virtual void UpdateCharacterControllerSimulationSettings();
	virtual void PotentiallyFixRagdollState();
	virtual void UpdateNonRenderSafe();
	virtual void ShouldHandleEquipNow();
	virtual void SetCrimeGoldValue();
	virtual void ModCrimeGoldValue();
	virtual void RemoveCrimeGoldValue();
	virtual void GetCrimeGoldValue();
	virtual void GoToPrison();
	virtual void ServePrisonTime();
	virtual void PayFine();
	virtual void GetCurrentEyeLevel();
	virtual void SetInDialoguewithPlayer();
	virtual void GetCannibal();
	virtual void SetCannibal();
	virtual void GetVampireFeed();
	virtual void SetVampireFeed();
	virtual void InitiateVampireFeedPackage();
	virtual void InitiateCannibalPackage();
	virtual void GetEyeHeading();
	virtual void GetEyeAngles();
	virtual void GetEyeVector();
	virtual void SetRefraction();
	virtual void GetAcrobatics();
	virtual void Get3DUpdateFlag();
	virtual void DropObject();
	virtual void PickUpObject();
	virtual void AttachArrow();
	virtual void DetachArrow();
	virtual void ReloadWeapon(Arg1*, unsigned int, Type3_0*);
};

unsigned int Actor_Magic_lambda_794956d3_operator_call(Object* apThis, Arg1* arEquippedItem)
{
	Type3_0* v0 = arEquippedItem->p0;
	if (arEquippedItem->p0->u1a == (unsigned char)apThis->p0->u0)
	{
	apThis->p8->p0->p0->ReloadWeapon(arEquippedItem, arEquippedItem->u18, v0);
	}
	return BSContainer::Continue;
}
}   // namespace ns_Actor_Magic_lambda_794956d3_operator_call

// @f4 0x140e172e0  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_SoulsTrapped_Event_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}

// @f4 0x140e17330  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_SoulsTrapped_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_SoulsTrapped_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_SoulsTrapped_Event

// @f4 0x140e17380  bscore/bstarrayalg.h:197
namespace ns_Find_SpellsLearned_Event_ArrayEqualFunctor {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::GetItemIndex(void* const& arValue, uint32_t aiStartIndex) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_SpellsLearned_Event_ArrayEqualFunctor

// @f4 0x140e173d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_SpellsLearned_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_SpellsLearned(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_SpellsLearned_Event

// @f4 0x140e17420  bscore/bstarrayalg.h:197
uint32_t Find_SpellItem(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x140e17480  bscore/bstarrayalg.h:220
typedef uint64_t Elem;
struct SmallArr {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            Elem* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(SmallArr* arr, const uint64_t* key) {
    return arr->Find(key);
}

// @f4 0x140e174e0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CanCastWornEnchantmentVisitor {
struct EffectItem;

// One active effect held by a smart pointer.  // src: PDB 1.10.155
struct ActiveEffect
{
    ActiveEffect* vtbl;
    char pad08[0x48];
    EffectItem* pEffect;   // +0x50
    char pad58[0x2C];
    union
    {
        volatile unsigned int uiFlags;  // +0x84
        struct
        {
            unsigned int padFlagsLow : 8;
            unsigned int bBoundItemEffect : 1;  // bit 8 of uiFlags
            unsigned int padFlagsHigh : 23;
        };
    };
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct ActiveEffectSmartPtr
{
    ActiveEffect* pPtr;
};

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ActiveEffectArray
{
    ActiveEffectSmartPtr* pBuffer;  // +0x00
    unsigned __int64 reserved;      // +0x08
    unsigned int iSize;             // +0x10
};

// Visitor that decides whether a worn enchantment can still be cast.  // src: PDB 1.10.155
struct CanCastWornEnchantmentVisitor
{
    EffectItem* pToEquip;  // +0x00
    bool bCanCast;         // +0x08
};

// BSContainer::ForEachResult (BSVisit::BSVisitControl)  // src: PDB 1.10.155
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};

extern "C"
{
    // MagicSystem::CheckBoundItemEffects  // src: PDB 1.10.155
    bool MagicSystem_CheckBoundItemEffects(EffectItem* apEffectToEquip, EffectItem* apEffect);
}

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<CanCastWornEnchantmentVisitor>
// src: PC_PDB_2019 0x140e174e0
ForEachResult BSTArray_ForEach_CanCastWornEnchantmentVisitor(ActiveEffectArray* this_, CanCastWornEnchantmentVisitor& functor)
{
    ActiveEffectSmartPtr* pBuffer;
    if (this_->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = this_->pBuffer;

    ActiveEffectSmartPtr* end;
    if (this_->iSize == 0)
        end = nullptr;
    else
        end = this_->pBuffer + this_->iSize;

    if (pBuffer != end)
    {
        ForEachResult result;
        do
        {
            ActiveEffect* pEffect = pBuffer->pPtr;
            functor.bCanCast = pEffect == nullptr
                || (static_cast<unsigned char>(pEffect->uiFlags >> 8) & 1) == 0
                || !MagicSystem_CheckBoundItemEffects(functor.pToEquip, pEffect->pEffect);
            result = functor.bCanCast ? kContinue : kStop;
            if (result != kContinue)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return kContinue;
}
}   // namespace ns_BSTArray_ForEach_CanCastWornEnchantmentVisitor

// @f4 0x140e17590  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_CanCastWornEnchantmentVisitor {
class TESObjectREFR;

void BSTArray_ForEach_CanCastWornEnchantmentVisitor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_CanCastWornEnchantmentVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_CanCastWornEnchantmentVisitor()
{
    unk18++;
    BSTArray_ForEach_CanCastWornEnchantmentVisitor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_CanCastWornEnchantmentVisitor

// @f4 0x140e175b0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CheckSummonedActorEffect {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int CheckSummonedActorEffect_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_CheckSummonedActorEffect(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = CheckSummonedActorEffect_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CheckSummonedActorEffect

// @f4 0x140e17620  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_CheckSummonedActorEffect {
class TESObjectREFR;

void BSTArray_ForEach_CheckSummonedActorEffect(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_CheckSummonedActorEffect();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_CheckSummonedActorEffect()
{
    unk18++;
    BSTArray_ForEach_CheckSummonedActorEffect(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_CheckSummonedActorEffect

// @f4 0x140e17640  bscore/BSTArray.h:700
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_0143ac9f {
class MagicItem;
class TESBoundObject;
class EnchantmentItem;

class Actor
{
public:
    bool CanCastWornEnchantment(EnchantmentItem* apEnchantment);
};

class MagicCaster
{
public:
    void CastWornEnchantment(MagicItem* apItem, TESBoundObject* apTarget, bool abFlag);
};

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct CastWornFunctor
{
    Actor* actor;
    MagicCaster** caster;
    TESBoundObject** target;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment && actor->CanCastWornEnchantment(apEnchantment))
            (*caster)->CastWornEnchantment((MagicItem*)apEnchantment, *target, true);
        return BSContainer::kContinue;
    }
};

struct EnchantmentArray
{
    EnchantmentItem** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    EnchantmentItem** begin() { return size == 0 ? 0 : data; }
    EnchantmentItem** end() { return size == 0 ? 0 : data + size; }

    BSContainer::ForEachResult BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_0143ac9f(const CastWornFunctor& functor);
};

// src: PC_PDB_2019 0x140e17640
BSContainer::ForEachResult EnchantmentArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_0143ac9f(const CastWornFunctor& functor)
    {
        EnchantmentItem** it = begin();
        EnchantmentItem** last = end();
        for (; it != last; ++it)
        {
            if (functor(*it) == BSContainer::kStop)
                break;
        }
        return BSContainer::kContinue;
    }
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_0143ac9f

// @f4 0x140e176d0  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_656e4340 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class EnchantmentItem
{
public:
    void** vtable;
};

typedef int (*EnchantmentPredicate)(EnchantmentItem*);
extern void MagicItem_Preload(EnchantmentItem* item);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct PreloadEnchantmentsFunctor
{
    BSContainer::ForEachResult operator()(EnchantmentItem* item) const
    {
        if (item)
        {
            if (!(*reinterpret_cast<EnchantmentPredicate**>(item))[0x348 / 8](item))
            {
                if (!(*reinterpret_cast<EnchantmentPredicate**>(item))[0x358 / 8](item))
                    MagicItem_Preload(item);
            }
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e176d0
template <>
template <>
BSContainer::ForEachResult BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>::ForEach<PreloadEnchantmentsFunctor>(const PreloadEnchantmentsFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_656e4340

// @f4 0x140e17750  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_91def568 {
struct EnchantmentItem
{
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4e();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk52();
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
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int Check348();
    virtual void SetDelivery();
    virtual int Check358();
};

struct Visitor
{
    bool* found;
};

struct List
{
    EnchantmentItem** data;       // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    EnchantmentItem** begin() { return size == 0 ? 0 : data; }
    EnchantmentItem** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_91def568(List* list, Visitor* functor)
{
    EnchantmentItem** it = list->begin();
    EnchantmentItem** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        EnchantmentItem* ref = *it;
        if (ref && !ref->Check348() && !ref->Check358())
            *functor->found = true;
        result = *functor->found == false;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_91def568

// @f4 0x140e17800  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_29703125 {
struct Intermediate
{
    uint8_t unk00[0x18];
    void* unk18;
};

struct ElementPair
{
    void* first;
    Intermediate* second;
};

struct PairArray
{
    ElementPair* data;
    uint8_t unk08[8];
    uint32_t count;
};

bool BGSInventoryItem_IsEquipped_uint(void* item, int arg);
void* ExtraDataList_GetInstanceData(void* target);
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(void* first, void* target, void* result, void* local);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_29703125(PairArray* array)
{
    ElementPair* end = 0;
    ElementPair* begin = end;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair* pair = begin; pair != end; ++pair)
    {
        if (BGSInventoryItem_IsEquipped_uint(pair, 0))
        {
            Intermediate* pSecond = pair->second;
            void* pTarget = pSecond->unk18;
            void* result = ExtraDataList_GetInstanceData(pTarget);
            uint32_t local;
            TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(pair->first, pair->second->unk18, result, &local);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_29703125

// @f4 0x140e17880  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_29703125 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_29703125(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_29703125(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_29703125 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_29703125(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_29703125(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_29703125

// @f4 0x140e178d0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_794956d3 {
// addr: 0x140e178d0
// src: reasoned from PC_PDB_2019 0x140e178d0, BSTArray of EquippedItem ForEach with an equip lambda

struct TESForm {
    char pad00[0x1a];
    unsigned char formType;
};

struct LocalEquippedItem {
    TESForm* item;
    char pad08[0x10];
    unsigned int equipIndex;
    char pad1c[0xc];
};

struct Equipper {
    virtual void Fn00();
};

struct EquipFunctor {
    unsigned char* formType;
    Equipper*** target;
};

struct EquippedItemArray {
    LocalEquippedItem* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

typedef void (*EquipCall)(Equipper*, LocalEquippedItem*, unsigned int);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_794956d3(EquippedItemArray* self, EquipFunctor& functor)
{
    LocalEquippedItem* it = 0;
    if (self->size) it = self->data;
    LocalEquippedItem* end = 0;
    if (self->size) end = self->data + self->size;
    for (; it != end; ++it) {
        if (it->item->formType == *functor.formType) {
            Equipper* obj = **functor.target;
            EquipCall fn = (EquipCall)(*(void***)obj)[0x778 / 8];
            fn(obj, it, it->equipIndex);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_794956d3

// @f4 0x140e17960  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9b0fc83f {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_c73d6c71_lambda_1431b975(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9b0fc83f(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_c73d6c71_lambda_1431b975(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9b0fc83f

// @f4 0x140e179e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe {
struct FindEquippedWeaponMagicItemFunctor
{
    void*    key;   // 0x00
    uint8_t  unk08[0x10];
    void*    pFoundMagic; // 0x18
};

struct BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Entry
{
    bool BGSInventoryItem_IsEquipped_uint(int32_t mode);
    void BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor(FindEquippedWeaponMagicItemFunctor* target);

    void*    key;   // 0x00
    uint64_t unk08;
};

enum BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Result
{
    kStop = 0,
    kContinue = 1
};

// The visitor: merges matching active entries into the target, and stops once the target is filled.
struct BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Visitor
{
    FindEquippedWeaponMagicItemFunctor* target;

    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Result operator()(BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Entry* entry) const
    {
        if (entry->BGSInventoryItem_IsEquipped_uint(0))
        {
            FindEquippedWeaponMagicItemFunctor* t = target;
            if (entry->key == t->key)
                entry->BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor(t);
            return t->pFoundMagic == NULL ? kContinue : kStop;
        }
        return kContinue;
    }
};

// Reasoned: an array of entries visited in order.
struct BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Array
{
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Entry* data;  // 0x00
    uint64_t             unk08;
    uint32_t             size;  // 0x10

    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Result BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Visitor& visitor);
};

BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Result BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Visitor& functor)
{
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Entry* it = size == 0 ? NULL : data;
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Entry* end = size == 0 ? NULL : data + size;
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe_Result result = kContinue;
    for (; it != end; ++it)
    {
        result = functor(it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe

// @f4 0x140e17a90  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_b12e2cbe {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_b12e2cbe(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_b12e2cbe(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b12e2cbe

// @f4 0x140e17ae0  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_d7f70a92 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class MagicItem
{
public:
    void Unload(bool abUnload);
    void** vtable;
};

typedef int (*MagicItemPredicate)(MagicItem*);
extern void MagicItem_Unload(MagicItem* item, bool abUnload);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct UnloadMagicItemsFunctor
{
    BSContainer::ForEachResult operator()(MagicItem* item) const
    {
        if (item)
        {
            if (!(*reinterpret_cast<MagicItemPredicate**>(item))[0x348 / 8](item))
            {
                if (!(*reinterpret_cast<MagicItemPredicate**>(item))[0x358 / 8](item))
                    MagicItem_Unload(item, true);
            }
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e17ae0
template <>
template <>
BSContainer::ForEachResult BSTArray<MagicItem*, BSTArrayHeapAllocator>::ForEach<UnloadMagicItemsFunctor>(const UnloadMagicItemsFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_d7f70a92

// @f4 0x140e17b60  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_c33335fe {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class EnchantmentItem
{
public:
    void** vtable;
};

class MagicCaster
{
public:
    void** vtable;
};

class TESBoundObject
{
public:
    void* data;
};

typedef MagicCaster* (*MagicCasterVFunc)(MagicCaster*, int);

extern void MagicCaster_CastWornEnchantment(MagicCaster* caster, EnchantmentItem* item, TESBoundObject* object, bool abUnk);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct CastWornEnchantmentsFunctor
{
    MagicCaster* caster;
    TESBoundObject** object;

    BSContainer::ForEachResult operator()(EnchantmentItem* item) const
    {
        if (item)
        {
            MagicCasterVFunc* vtable = *reinterpret_cast<MagicCasterVFunc**>(caster);
            MagicCaster* result = vtable[0x3e0 / 8](caster, 3);
            MagicCaster_CastWornEnchantment(result, item, *object, false);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e17b60
template <>
template <>
BSContainer::ForEachResult BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>::ForEach<CastWornEnchantmentsFunctor>(const CastWornEnchantmentsFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_c33335fe

// @f4 0x140e17bf0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a16fca6a {
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_a16fca6a6410193e689a996a95c7f097> >
// src: PC_PDB_2019 0x140e17bf0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TBO_InstanceData;
class TESBoundObject;
class TESForm;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad[0x18];
        ExtraDataList* pExtra; // +0x18
    };
    bool IsEquipped(unsigned int auiStackIndex) const;
    TESForm* pObject;
    Stack* pStackData;
};

class MagicTarget
{
public:
    void Dispel(TESBoundObject* apObject, bool abForce);
};

struct InnerLambda
{
    InnerLambda(bool* p) : pbFound(p) {}
    bool* pbFound;
};

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_91def568(TESForm* apForm, ExtraDataList* apExtra, TBO_InstanceData* apInstance, const InnerLambda& arFunctor); // TESEnchantableForm::ForEachEnchantingOnForm<...>

struct Captures
{
    MagicTarget* pTarget;
    bool bForce;
};

struct Lambda
{
    Captures* pCaptures;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.IsEquipped(0))
        {
            Captures* pc = pCaptures;
            bool bFound = false;
            const ExtraDataList* pExtra = arItem.pStackData->pExtra;
            TBO_InstanceData* pInstance = pExtra->GetInstanceData();
            ExtraDataList* pExtra2 = arItem.pStackData->pExtra;
            InnerLambda inner(&bFound);
            TESEnchantableForm_ForEachEnchantingOnForm_lambda_91def568(arItem.pObject, pExtra2, pInstance, inner);
            if (bFound)
                pc->pTarget->Dispel((TESBoundObject*)arItem.pObject, pc->bForce);
        }
        return BSContainer::kContinue;
    }
};

template <class T> class Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult Array<BGSInventoryItem>::ForEach<Lambda>(const Lambda&) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a16fca6a

// @f4 0x140e17ca0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_a16fca6a {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_a16fca6a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a16fca6a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a16fca6a on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_a16fca6a(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a16fca6a(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_a16fca6a

// @f4 0x140e17cf0  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e732fd04 {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

// EnchantmentItem's vtable is large; only these two slots are read here.  // src: PDB 1.10.155
class EnchantmentItem {
public:
    virtual void vf00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf05(); virtual void vf06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf32(); virtual void vf33();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType();
    virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void vf4e(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void vf52(); virtual void IncRef();
    virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void vf5e(); virtual void vf5f();
    virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D();
    virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale(); virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int GetCastingType();
    virtual void SetDelivery();
    virtual int GetDelivery();
};

struct CastFunctor {
    bool* retval;
    void* actor;
};

struct EnchantmentArray {
    EnchantmentItem** items;
    void* allocator;
    uint32_t count;

    EnchantmentItem** first() const {
        if (count == 0)
            return nullptr;
        return items;
    }
    EnchantmentItem** last() const {
        if (count == 0)
            return nullptr;
        return items + count;
    }
};

bool Actor_CanCastWornEnchantment(void* actor, EnchantmentItem* item);  // Actor::CanCastWornEnchantment

BSContainer::ForEachResult BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e732fd04(const EnchantmentArray* array, const CastFunctor* functor)
{
    EnchantmentItem** begin = array->first();
    EnchantmentItem** end = array->last();

    if (begin != end) {
        BSContainer::ForEachResult result;
        do {
            EnchantmentItem* item;
            if (((unsigned long long)begin & 1) == 0)
                item = *begin;
            else
                item = *begin;
            if (item && item->GetCastingType() == 0 && item->GetDelivery() == 0)
                *functor->retval = Actor_CanCastWornEnchantment(functor->actor, item);

            result = *functor->retval ? BSContainer::Continue : BSContainer::Stop;
            if (result != BSContainer::Continue)
                break;
            ++begin;
        } while (begin != end);
        return result;
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e732fd04

// @f4 0x140e17db0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_434d2c2d {
class TESBoundObject;
class TBO_InstanceData;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size) first = static_cast<T*>(data);
        return first;
    }
    T* end()
    {
        T* last = nullptr;
        if (size) last = static_cast<T*>(data) + size;
        return last;
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x18];
        BSTSmartPointer<ExtraDataList> extra;  // 18
    };

    TESBoundObject* object;  // 00
    BSTSmartPointer<Stack> stackData;        // 08
};

bool HasIndexedStackActivity(const void* item, uint32_t stackIndex);
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(TESBoundObject* object, ExtraDataList* extra, TBO_InstanceData* instance, uint32_t* result);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_434d2c2d(BSTArray<BGSInventoryItem>& items)
{
    for (BGSInventoryItem& item : items) {
        if (HasIndexedStackActivity(&item, 0)) {
            TBO_InstanceData* instance = item.stackData->extra->GetInstanceData();
            uint32_t result;
            TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(item.object, item.stackData->extra.get(), instance, &result);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_434d2c2d

// @f4 0x140e17e30  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_434d2c2d {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_434d2c2d(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_434d2c2d(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_434d2c2d on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_434d2c2d(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_434d2c2d(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_434d2c2d

// @f4 0x140e17e80  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SpellItem_8_CastPermanentMagicFunctor {
// Runs a check on every object in a small array, stopping at the first one that does not return 1.

struct SmallArray {
    uint32_t capacity;  // +0x00, top bit set when the items are stored inline
    uint32_t pad;
    void* data;         // +0x08, the items themselves when inline
    uint32_t size;      // +0x10

    uint32_t IsInline() const { return capacity >> 31; }
    void** Data() { return IsInline() ? (void**)&data : (void**)data; }
    void** begin() { return size == 0 ? 0 : Data(); }
    void** end() { return size == 0 ? 0 : Data() + size; }
};

int CastPermanentMagicFunctor_operator_call(void* context, void* object);

int BSTArray_ForEach_SpellItem_8_CastPermanentMagicFunctor(SmallArray* array, void* functor)
{
    void** it = array->begin();
    void** last = array->end();
    int result = 1;
    for (; it != last; ++it) {
        result = CastPermanentMagicFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SpellItem_8_CastPermanentMagicFunctor

// @f4 0x140e17f10  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_SpellItem {
// Forward declarations
class CastPermanentMagicFunctor;
class SpellItem;

// SpellItemArray: BSTArray<SpellItem*, BSTArrayHeapAllocator> layout  src: PDB 1.10.155
class SpellItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SpellItem** begin() const
    {
        SpellItem** p = nullptr;
        if (size != 0) {
            p = static_cast<SpellItem**>(data);
        }
        return p;
    }

    SpellItem** end() const
    {
        SpellItem** p = nullptr;
        if (size != 0) {
            p = static_cast<SpellItem**>(data) + size;
        }
        return p;
    }
};

int __fastcall CastPermanentMagicFunctor_operator_call(CastPermanentMagicFunctor* pFunctor, SpellItem* pItem);

// BSTArray<SpellItem*, BSTArrayHeapAllocator>::ForEach<CastPermanentMagicFunctor>  // src: PDB 1.10.155
int __fastcall BSTArray_ForEach_SpellItem(SpellItemArray* pArray,
                             CastPermanentMagicFunctor* functor)
{
    int result = 1;
    for (SpellItem** it = pArray->begin(), **itEnd = pArray->end(); it != itEnd; ++it)
    {
        result = CastPermanentMagicFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SpellItem

// @f4 0x140e17f80  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindEquippedExtraFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        bool IsEquippedInSlot(unsigned int auiSlot) const { return (usFlags & (1 << auiSlot)) != 0; }

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint16_t usFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

class TBO_InstanceData;
class TESForm;

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (class and field names)
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// src: PC_PDB_2019 (class and field names)
struct BGSInventoryEquipSlotIndex {
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (class and field names)
class FindEquippedExtraFunctor {
public:
    BSContainer::ForEachResult VisitStack(const BGSInventoryItem::Stack& arStack)
    {
        const TBO_InstanceData* pWanted = Object.pInstanceData;
        if (arStack.pExtra->GetInstanceData() == pWanted && arStack.IsEquippedInSlot(SlotIndex.uiIndex)) {
            pExtra = arStack.pExtra;
        }
        return pExtra ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arItem.pObject == reinterpret_cast<TESBoundObject*>(Object.pObject)) {
            BSContainer::ForEachResult eStackResult = BSContainer::Continue;
            BGSInventoryItem::Stack* pStack = arItem.pStackData;
            while (eStackResult == BSContainer::Continue) {
                if (!pStack) {
                    break;
                }
                eStackResult = VisitStack(*pStack);
                pStack = pStack->pNextStack;
            }
            result = BSContainer::Stop;
        }
        return result;
    }

    BGSObjectInstance Object;
    BGSInventoryEquipSlotIndex SlotIndex;
    const ExtraDataList* pExtra;
};

// src: PC_PDB_2019 0x140e17f80
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(FindEquippedExtraFunctor&) const;
}   // namespace ns_BSTArray_ForEach_FindEquippedExtraFunctor

// @f4 0x140e18050  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_FindEquippedExtraFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_FindEquippedExtraFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindEquippedExtraFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindEquippedExtraFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_FindEquippedExtraFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindEquippedExtraFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_FindEquippedExtraFunctor

// @f4 0x140e180a0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_CanCastWornEnchantmentVisitor {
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

void BSTArray_ForEach_CanCastWornEnchantmentVisitor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_CanCastWornEnchantmentVisitor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_CanCastWornEnchantmentVisitor

// @f4 0x140e180e0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_CheckSummonedActorEffect {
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

void BSTArray_ForEach_CheckSummonedActorEffect(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_CheckSummonedActorEffect(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_CheckSummonedActorEffect

// @f4 0x140e18120  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c73d6c71_lambda_1431b975 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_c73d6c71_lambda_1431b975(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_c73d6c71_lambda_1431b975(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c73d6c71_lambda_1431b975

// @f4 0x140e181f0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_49856243 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

class TESBoundObject;
struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t BGSInventoryList_IsQuestObjectFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->i_count;
        target->field_00 = record->pObj;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = BGSInventoryList_IsQuestObjectFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_49856243(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_49856243

// @f4 0x140e18280  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_8b17b3ff {
namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TBO_InstanceData;
class TESBoundObject;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class ContainerItemExtra;
struct ContainerObject {
    int32_t iCount;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

struct InventoryStack {
    void* pVftable;
    uint32_t uiRefCount;
    uint32_t uiPad0C;
    InventoryStack* spNextStack;
    ExtraDataList* spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
};

struct InventoryItem {
    TESBoundObject* pObject;
    InventoryStack* spStackData;
};

struct FindEquippedExtraFunctor {
    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
    uint32_t uiSlotIndex;
    uint32_t uiPad14;
    ExtraDataList* pExtra;
};

struct ForEachContainerLambda {
    InventoryItem* pItem;
    FindEquippedExtraFunctor* pFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apObj) const {
        BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
        if (apObj) {
            uint32_t uiCount = static_cast<uint32_t>(apObj->iCount);
            InventoryItem* pCurItem = pItem;
            pCurItem->pObject = apObj->pObj;
            InventoryStack* pStack = pCurItem->spStackData;
            if (pStack) {
                if (uiCount < 1u) {
                    uiCount = 1u;
                }
                pStack->uiCount = uiCount;
            }

            FindEquippedExtraFunctor* pData = pFunctor;
            InventoryItem* pItemPtr = pItem;
            eResult = BSContainer::CONTINUE;
            if (pItemPtr->pObject == pData->pObject) {
                InventoryStack* pIter = pItemPtr->spStackData;
                do {
                    if (!pIter) {
                        break;
                    }
                    TBO_InstanceData* pWanted = pData->pInstanceData;
                    if (pIter->spExtra->GetInstanceData() == pWanted) {
                        if ((pIter->usFlags & (1u << pData->uiSlotIndex)) != 0) {
                            pData->pExtra = pIter->spExtra;
                        }
                    }
                    pIter = pIter->spNextStack;
                } while (!pData->pExtra);
                eResult = BSContainer::STOP;
            }
        }
        return eResult;
    }
};


class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);
};

// src: PC_PDB_2019 0x140e18280
template <>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerLambda>(const ForEachContainerLambda& arFunc) {
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    for (uint32_t uiIndex = 0; uiIndex < uiNumContainerObjects; ++uiIndex) {
        eResult = arFunc(pContainerObjectsA[uiIndex]);
        if (eResult != BSContainer::CONTINUE) {
            uiIndex = uiNumContainerObjects;
        }
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_8b17b3ff

// @f4 0x140e18390  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];
extern void MagicItem_Preload(uint64_t);
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_656e4340(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(uint64_t apForm,int64_t apExtra,int64_t *apData,uint64_t arFunc)
{
  int value1;
  int64_t rTDynamicCast;
  int64_t value3;
  int64_t *value4;

  rTDynamicCast = (int64_t)__RTDynamicCast((void *)(apForm), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESEnchantableForm_RTTI_Type_Descriptor), (int)(0));
  if (rTDynamicCast == 0) {
    return;
  }
  if (((apData != (int64_t *)0x0) ||
      ((apExtra != 0 && (apData = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(apExtra)), apData != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*apData + 0x38)))((uint64_t)(apData)), value3 != 0)) {
    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_656e4340((uint64_t)(value3), (uint64_t)(arFunc));
  }
  value4 = *(int64_t **)(rTDynamicCast + 8);
  if (value4 == (int64_t *)0x0) {
    if (apExtra == 0) {
      return;
    }
    value4 = (int64_t *)ExtraDataList_GetEnchantment((uint64_t)(apExtra));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 0) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 0)) {
    MagicItem_Preload((uint64_t)(value4));
  }
  return;
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340

// @f4 0x140e18460  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_91def568 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_91def568(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_91def568(uint64_t apForm,int64_t apExtra,int64_t *apData,uint64_t *arFunc)
{
  int value1;
  int64_t rTDynamicCast;
  int64_t value3;
  int64_t *value4;

  rTDynamicCast = (int64_t)__RTDynamicCast((void *)(apForm), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESEnchantableForm_RTTI_Type_Descriptor), (int)(0));
  if (rTDynamicCast == 0) {
    return;
  }
  if (((apData != (int64_t *)0x0) ||
      ((apExtra != 0 && (apData = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(apExtra)), apData != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*apData + 0x38)))((uint64_t)(apData)), value3 != 0)) {
    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_91def568((uint64_t)(value3), (uint64_t)(arFunc));
  }
  value4 = *(int64_t **)(rTDynamicCast + 8);
  if (value4 == (int64_t *)0x0) {
    if (apExtra == 0) {
      return;
    }
    value4 = (int64_t *)ExtraDataList_GetEnchantment((uint64_t)(apExtra));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 0) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 0)) {
    *(uint8_t *)*arFunc = 1;
  }
  return;
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_91def568

// @f4 0x140e18530  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];
extern void MagicItem_Unload(uint64_t, uint8_t);
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_d7f70a92(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(uint64_t apForm,int64_t apExtra,int64_t *apData,uint64_t arFunc)
{
  int value1;
  int64_t rTDynamicCast;
  int64_t value3;
  int64_t *value4;

  rTDynamicCast = (int64_t)__RTDynamicCast((void *)(apForm), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESEnchantableForm_RTTI_Type_Descriptor), (int)(0));
  if (rTDynamicCast == 0) {
    return;
  }
  if (((apData != (int64_t *)0x0) ||
      ((apExtra != 0 && (apData = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(apExtra)), apData != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*apData + 0x38)))((uint64_t)(apData)), value3 != 0)) {
    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_d7f70a92((uint64_t)(value3), (uint64_t)(arFunc));
  }
  value4 = *(int64_t **)(rTDynamicCast + 8);
  if (value4 == (int64_t *)0x0) {
    if (apExtra == 0) {
      return;
    }
    value4 = (int64_t *)ExtraDataList_GetEnchantment((uint64_t)(apExtra));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if (value1 == 0) {
    value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358)))((uint64_t)(value4)));
    if (value1 == 0) {
      MagicItem_Unload((uint64_t)(value4), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92

// @f4 0x140e18610  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_c33335fe {
typedef uint64_t (*Callback1R)(uint64_t);
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern void MagicCaster_CastWornEnchantment(uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_c33335fe(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_c33335fe(uint64_t apForm,int64_t apExtra,int64_t *apData,uint64_t *arFunc)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;

  value1 = (int64_t)__RTDynamicCast((void *)(apForm), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESEnchantableForm_RTTI_Type_Descriptor), (int)(0));
  if (value1 == 0) {
    return;
  }
  if (((apData != (int64_t *)0x0) ||
      ((apExtra != 0 && (apData = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(apExtra)), apData != (int64_t *)0x0)))
      ) && (value2 = ((Callback1R)(*(uint64_t *)(*apData + 0x38)))((uint64_t)(apData)), value2 != 0)) {
    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_c33335fe((uint64_t)(value2), (uint64_t)(arFunc));
  }
  value1 = *(int64_t *)(value1 + 8);
  if (value1 == 0) {
    if (apExtra == 0) {
      return;
    }
    value1 = ExtraDataList_GetEnchantment((uint64_t)(apExtra));
    if (value1 == 0) {
      return;
    }
  }
  value3 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*arFunc + 0x3e0)))((uint64_t)((int64_t *)*arFunc), (uint64_t)(3));
  MagicCaster_CastWornEnchantment((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(*(uint64_t *)arFunc[1]), (uint64_t)(0));
  return;
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_c33335fe

// @f4 0x140e186e0  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_e732fd04 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern uint64_t Actor_CanCastWornEnchantment(uint64_t, uint64_t);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e732fd04(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_e732fd04(uint64_t apForm,int64_t apExtra,int64_t *apData,uint64_t *arFunc)
{
  uint8_t value1;
  int value2;
  int64_t rTDynamicCast;
  int64_t value4;
  int64_t *value5;

  rTDynamicCast = (int64_t)__RTDynamicCast((void *)(apForm), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESEnchantableForm_RTTI_Type_Descriptor), (int)(0));
  if (rTDynamicCast == 0) {
    return;
  }
  if (((apData != (int64_t *)0x0) ||
      ((apExtra != 0 && (apData = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(apExtra)), apData != (int64_t *)0x0)))
      ) && (value4 = ((Callback1R)(*(uint64_t *)(*apData + 0x38)))((uint64_t)(apData)), value4 != 0)) {
    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e732fd04((uint64_t)(value4), (uint64_t)(arFunc));
  }
  value5 = *(int64_t **)(rTDynamicCast + 8);
  if (value5 == (int64_t *)0x0) {
    if (apExtra == 0) {
      return;
    }
    value5 = (int64_t *)ExtraDataList_GetEnchantment((uint64_t)(apExtra));
    if (value5 == (int64_t *)0x0) {
      return;
    }
  }
  value2 = (int32_t)(((Callback1R)(*(uint64_t *)(*value5 + 0x348)))((uint64_t)(value5)));
  if ((value2 == 0) && (value2 = (int32_t)(((Callback1R)(*(uint64_t *)(*value5 + 0x358))))((uint64_t)(value5)), value2 == 0)) {
    value1 = (uint8_t)Actor_CanCastWornEnchantment((uint64_t)(arFunc[1]), (uint64_t)(value5));
    *(uint8_t *)*arFunc = value1;
  }
  return;
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_e732fd04

// @f4 0x140e188b0  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_DispelWornItemEnchantsVisitor {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a16fca6a(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

class BGSInventoryList;
struct TESObjectREFR
{
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;
};

extern "C" void TESObjectREFR_ForEachEquippedItem_DispelWornItemEnchantsVisitor(TESObjectREFR* self, void* arFunctor)
{
    void* p = self->pInventoryList;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = arFunctor;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a16fca6a((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_DispelWornItemEnchantsVisitor

// @f4 0x140e18900  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedWeaponMagicItemFunctor {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

class BGSInventoryList;
struct TESObjectREFR
{
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;
};

extern "C" void TESObjectREFR_ForEachEquippedItem_FindEquippedWeaponMagicItemFunctor(TESObjectREFR* self, void* arFunctor)
{
    void* p = self->pInventoryList;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = arFunctor;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedWeaponMagicItemFunctor

// @f4 0x140e18ab0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_de079bdf {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_f9a0de36(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_de079bdf(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_f9a0de36(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_de079bdf

// @f4 0x140e18bb0  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_CheckCastMagicCasterVisitor {
class ActorMagicCaster
{
public:
    virtual void unknown000();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual bool CheckCast(uint64_t key, uint8_t flag, uint32_t third, uint64_t value, uint8_t fifth);
};

struct Actor
{
    uint8_t unknown000[0x3c8];
    ActorMagicCaster* handlers[4];
};

struct CheckCastMagicCasterVisitor
{
    uint64_t pSpell;
    uint8_t bCastOK;
    uint8_t bDualCast;
    uint8_t unknown00a[0x6];
    uint64_t pReason;
};

void Actor_ForEachMagicCaster_CheckCastMagicCasterVisitor(Actor* object, CheckCastMagicCasterVisitor* visitor)
{
    bool proceed = true;
    for (uint32_t index = 0; index < 4; ++index)
    {
        if (!proceed)
            break;
        ActorMagicCaster* handler = object->handlers[index];
        if (handler)
        {
            uint64_t value = visitor->pReason;
            bool ok = handler->CheckCast(visitor->pSpell, visitor->bDualCast, 0, value, 0);
            visitor->bCastOK = ok;
        }
        proceed = (visitor->bCastOK == 0);
    }
}
}   // namespace ns_Actor_ForEachMagicCaster_CheckCastMagicCasterVisitor

// @f4 0x140e18c30  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_InterruptCastMagicCasterVisitor {
extern "C" void MagicCaster_InterruptCast(void* self, uint8_t value);

extern "C" void Actor_ForEachMagicCaster_InterruptCastMagicCasterVisitor(void* self, uint8_t* visitor)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    uint64_t count = 4;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            MagicCaster_InterruptCast(obj, *visitor);
        }
        p += 8;
    } while (--count);
}
}   // namespace ns_Actor_ForEachMagicCaster_InterruptCastMagicCasterVisitor

// @f4 0x140e18c80  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_IsCastingMagicCasterVisitor {
class MagicItem;

// src: RTTI
class MagicCaster
{
public:
    virtual ~MagicCaster();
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
    // src: reasoned name. Slot 22: ActorMagicCaster returns its casting source (left hand, right hand, voice,
    // instant), the base returns 0; the result picks the visitor's caster bit.
    virtual uint32_t GetCastingSource() const;

    char m_pad[0x20];
    MagicItem* pCurrentSpell;  // +0x28
    uint32_t eState;           // +0x30
};

// src: RTTI
class ActorMagicCaster : public MagicCaster
{
};

// src: PC_PDB_2019 (layout in the pack)
class IsCastingMagicCasterVisitor
{
public:
    // src: reasoned name. Notes which casting sources are casting (pSpell, if set) and asks to go on while
    // all casters are wanted or none was found yet.
    bool operator()(MagicCaster* caster)
    {
        if (caster)
        {
            uint32_t source = caster->GetCastingSource();
            MagicItem* spell = caster->pCurrentSpell;
            if (spell && (!bIgnoreReadyState || caster->eState != 3) && (!pSpell || spell == pSpell))
                ucCastersCasting |= 1 << source;
        }
        return bFindAllCasters || !ucCastersCasting;
    }

    MagicItem* pSpell;              // +0x0
    bool bIgnoreReadyState;         // +0x8
    bool bFindAllCasters;           // +0x9
    unsigned char ucCastersCasting; // +0xa
};

// src: PC_PDB_2019
class Actor
{
public:
    template <class T>
    void ForEachMagicCaster(T& visitor);

    char m_pad[0x3c8];
    ActorMagicCaster* pMagicCastersA[4];  // +0x3c8
};

// src: PC_PDB_2019 0x140e18c80
template <class T>
void Actor::ForEachMagicCaster(T& visitor)
{
    bool bContinue = true;
    for (uint32_t i = 0; i < 4 && bContinue; ++i)
        bContinue = visitor(pMagicCastersA[i]);
}

template void Actor::ForEachMagicCaster<IsCastingMagicCasterVisitor>(IsCastingMagicCasterVisitor& visitor);
}   // namespace ns_Actor_ForEachMagicCaster_IsCastingMagicCasterVisitor

// @f4 0x140e18d20  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_ReAddCasterLightsVisitor {
extern "C" void ActorMagicCaster_ReAddLight(void* self, void* arg);

extern "C" void Actor_ForEachMagicCaster_ReAddCasterLightsVisitor(void* self, void** visitor)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    uint64_t count = 4;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            ActorMagicCaster_ReAddLight(obj, *visitor);
        }
        p += 8;
    } while (--count);
}
}   // namespace ns_Actor_ForEachMagicCaster_ReAddCasterLightsVisitor

// @f4 0x140e18d70  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_UpdateMagicCasterVisitor {
class ActorMagicCaster
{
public:
    virtual void Slot0();
    virtual void SetValue(float value);
};

class Actor
{
public:
    void Actor_ForEachMagicCaster_UpdateMagicCasterVisitor(const float* value);

    char pad00[0x3c8];
    ActorMagicCaster* children[4];   // 0x3c8
};

void Actor::Actor_ForEachMagicCaster_UpdateMagicCasterVisitor(const float* visitor)
{
    for (int i = 0; i < 4; ++i)
    {
        if (children[i])
            children[i]->SetValue(*visitor);
    }
}
}   // namespace ns_Actor_ForEachMagicCaster_UpdateMagicCasterVisitor

// @f4 0x140e18dc0  shared/formcomponents/TESSpellList.h:117
namespace ns_TESSpellList_ForEachSpellItem_CastPermanentMagicFunctor {
int CastPermanentMagicFunctor_operator_call(void* a, void* b);

struct Node;

class TESFileArray;
struct SpellItem {
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
};

struct SpellData {
    SpellItem** pSpellsA;
    uint8_t unk08[0x10];
    uint32_t uiNumSpells;
};

struct TESSpellList {
    void* unk00;
    SpellData* pSpellData;
    void ForEachSpellItem(void* target);
};

void TESSpellList::ForEachSpellItem(void* arVisitor)
{
    SpellData* list = pSpellData;
    if (list == 0)
        return;

    uint32_t count = list->uiNumSpells;
    uint32_t index = 0;
    if (count != 0) {
        do {
            int result = CastPermanentMagicFunctor_operator_call(arVisitor, pSpellData->pSpellsA[index]);
            index = (result != 1) ? count : index;
            ++index;
        } while (index < count);
    }
}
}   // namespace ns_TESSpellList_ForEachSpellItem_CastPermanentMagicFunctor

// @f4 0x140e18e30  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_FindEquippedExtraFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : this->data; }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* ExtraDataList_GetInstanceData();
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Finds the extra data of the equipped stack with one instance.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindEquippedExtraFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        TBO_InstanceData* wanted = instance;
        if (stack.extra->ExtraDataList_GetInstanceData() == wanted && (stack.flags & (1 << flagBit)) != 0) {
            found = stack.extra;
        }
        return found == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESBoundObject* object;
    TBO_InstanceData* instance;  // src: reasoned (+0x8)
    uint32_t flagBit;            // src: reasoned (+0x10)
    ExtraDataList* found;        // src: reasoned (+0x18)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindEquippedExtraFunctor>(FindEquippedExtraFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_FindEquippedExtraFunctor

// @f4 0x140e18ea0  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor {
struct Stack {
    char pad0[0x10];
    Stack* spNextStack;
    void* spExtra;
    char pad1[0x4];
    uint16_t usFlags;
};

struct FindEquippedWeaponMagicItemFunctor {
    void* Object_pObject;
    void* Object_spInstanceData;
    uint32_t SlotIndex;
    void* pFoundMagic;
    void* (*fn)(FindEquippedWeaponMagicItemFunctor*, Stack*);
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

void* ExtraDataList_GetInstanceData(void* p);

int BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor(BGSInventoryItem* self, FindEquippedWeaponMagicItemFunctor* arFunctor)
{
    int result = 1;
    Stack* node = self->spStackData;
    do {
        if (!node)
            break;
        void* target = arFunctor->Object_spInstanceData;
        if (ExtraDataList_GetInstanceData(node->spExtra) == target && (node->usFlags & (1 << arFunctor->SlotIndex)))
            arFunctor->pFoundMagic = arFunctor->fn(arFunctor, node);
        node = node->spNextStack;
        result = arFunctor->pFoundMagic == 0;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor

// @f4 0x140e18f20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_SoulsTrapped_Event_ArrayEqualFunctor {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SoulsTrapped::Event>*, BSTEventSink<SoulsTrapped::Event>*>: tells whether two items are the same.
struct BSTEventSinkSoulsTrapped_EventEqualFunctor {
    bool operator()(const BSTEventSinkSoulsTrapped_Event* a, const BSTEventSinkSoulsTrapped_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSoulsTrapped_EventPtrArray& arArray, BSTEventSinkSoulsTrapped_Event*& arValue, BSTEventSinkSoulsTrapped_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkSoulsTrapped_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_SoulsTrapped_Event_ArrayEqualFunctor

// @f4 0x140e18f80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_SoulsTrapped_Event {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSoulsTrapped_EventPtrArray& arArray, BSTEventSinkSoulsTrapped_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSoulsTrapped_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_SoulsTrapped_Event

// @f4 0x140e18fe0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_SpellsLearned_Event_ArrayEqualFunctor {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SpellsLearned::Event>*, BSTEventSink<SpellsLearned::Event>*>: tells whether two items are the same.
struct BSTEventSinkSpellsLearned_EventEqualFunctor {
    bool operator()(const BSTEventSinkSpellsLearned_Event* a, const BSTEventSinkSpellsLearned_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSpellsLearned_EventPtrArray& arArray, BSTEventSinkSpellsLearned_Event*& arValue, BSTEventSinkSpellsLearned_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkSpellsLearned_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_SpellsLearned_Event_ArrayEqualFunctor

// @f4 0x140e19040  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_SpellsLearned_Event {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpellsLearned_EventPtrArray& arArray, BSTEventSinkSpellsLearned_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpellsLearned_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_SpellsLearned_Event

// @f4 0x140e190a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140e190c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140e19160  bscore/bstevent.h:126
namespace ns_BSTEventSource_SoulsTrapped_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E19160 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E19160();
};

// Starts unlocked with empty lists.
LockedLists140E19160::LockedLists140E19160() : flag(false)
{
}
}   // namespace ns_BSTEventSource_SoulsTrapped_Event_ctor

// @f4 0x140e191d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_SpellsLearned_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E191D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E191D0();
};

// Starts unlocked with empty lists.
LockedLists140E191D0::LockedLists140E191D0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_SpellsLearned_Event_ctor

// @f4 0x140e19350  game/ai/Actor_Magic.cpp:705
namespace ns_FindEquippedExtraFunctor_ctor {
// Initialises the base object.  src: reasoned name
extern "C" void BGSObjectInstance_ctor(void* aSelf, void* a2);

// The value passed by value.  src: reasoned name
struct BGSInventoryEquipSlotIndex
{
    int uiSlotIndex;
};

// The object being initialised.  src: reasoned name
class ExtraDataList;
struct FindEquippedExtraFunctor
{
    char pad000[0x10];
    int SlotIndex;    // 0x10
    char pad014[0x04];
    ExtraDataList* pExtra;  // 0x18
};

// Initialises the object.  src: reasoned name
FindEquippedExtraFunctor* FindEquippedExtraFunctor_ctor(FindEquippedExtraFunctor* self, void* arObject, BGSInventoryEquipSlotIndex aSlotIndex)
{
    BGSObjectInstance_ctor(self, arObject);
    self->SlotIndex = aSlotIndex.uiSlotIndex;
    self->pExtra = NULL;
    return self;
}
}   // namespace ns_FindEquippedExtraFunctor_ctor

// @f4 0x140e19380  game/ai/Actor_Magic.cpp:465
namespace ns_FindEquippedWeaponMagicItemFunctor_ctor {
// A 32-bit id passed by value.
struct BGSInventoryEquipSlotIndex
{
    int32_t uiSlotIndex;
};

struct FindEquippedWeaponMagicItemFunctor;
void BGSObjectInstance_ctor(FindEquippedWeaponMagicItemFunctor* object, void* a, BGSInventoryEquipSlotIndex b, void* c); // base constructor

struct FindEquippedWeaponMagicItemFunctor
{
    FindEquippedWeaponMagicItemFunctor* FindEquippedWeaponMagicItemFunctor_ctor(void* a, BGSInventoryEquipSlotIndex b, void* c); // constructor

    uint8_t unk00[0x10];
    BGSInventoryEquipSlotIndex SlotIndex; // 0x10
    void*   pFoundMagic; // 0x18
    void*   CheckFn; // 0x20
};

FindEquippedWeaponMagicItemFunctor* FindEquippedWeaponMagicItemFunctor::FindEquippedWeaponMagicItemFunctor_ctor(void* arObject, BGSInventoryEquipSlotIndex aSlotIndex, void* apCheckFn)
{
    BGSObjectInstance_ctor(this, arObject, aSlotIndex, apCheckFn);
    pFoundMagic = NULL;
    CheckFn = apCheckFn;
    SlotIndex = aSlotIndex;
    return this;
}
}   // namespace ns_FindEquippedWeaponMagicItemFunctor_ctor

// @f4 0x140e19480  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSoulsTrapped_EventPtrArray::BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140e194c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSpellsLearned_EventPtrArray::BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140e19580
namespace ns_BSTEventSource_SoulsTrapped_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_SoulsTrapped_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_SoulsTrapped_Event_dtor

// @f4 0x140e19620
namespace ns_BSTEventSource_SpellsLearned_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_SpellsLearned_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_SpellsLearned_Event_dtor

// @f4 0x140e198b0  game/ai/Actor_Magic.cpp:384
namespace ns_CanCastWornEnchantmentVisitor_operator_call {
// Test whether the owner's link passes the target filter, caching the answer on the owner.
bool MagicSystem_CheckBoundItemEffects(void* first, void* second);

struct FilterTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* link;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t unk80;
    uint32_t reservedBits : 8;
    uint32_t enabled : 1;
    uint32_t otherBits : 23;
};

struct LinkOwner {
    void* entry;
    uint8_t cachedResult;
};

int CanCastWornEnchantmentVisitor_operator_call(LinkOwner* owner, FilterTarget** arspEffect)
{
    FilterTarget* p = *arspEffect;
    int result = (p && ((bool)p->enabled) && MagicSystem_CheckBoundItemEffects(owner->entry, p->link)) ? 0 : 1;
    uint8_t answer = (uint8_t)result;
    owner->cachedResult = answer;
    return answer != 0;
}
}   // namespace ns_CanCastWornEnchantmentVisitor_operator_call

// @f4 0x140e19900  game/ai/Actor_Magic.cpp:868
namespace ns_CastAliasSpellVisitor_operator_call {
// addr: 0x140e19900
// src: PC_PDB_2019 0x140e19900
// src: public symbol name, PC_PDB_2019 0x140e19900

// scatter table entry keyed by reference alias
struct AliasEntry
{
    void* pKey;
    void* pValue;
    AliasEntry* pNext;
};

extern AliasEntry* BGSRefAlias_AllSpellArraysMap_pTable;
extern unsigned int BGSRefAlias_AllSpellArraysMap_uiSize;
extern AliasEntry* BGSRefAlias_AllSpellArraysMap_pTerminator;

// alias spell list lookup
void* BGSRefAlias_QAliasSpellArray(void* apAlias);

// BSTArray<SpellItem*>::ForEach<CastPermanentMagicFunctor>
void BSTArray_ForEach_SpellItem(void* apSpells, void* apFunctor);

// alias to spell list map
struct AliasSpellMap
{
    static AliasEntry* Find(void* apKey)
    {
        AliasEntry* pTable = BGSRefAlias_AllSpellArraysMap_pTable;
        if (!pTable)
            return 0;
        AliasEntry* pEntry = &pTable[(unsigned int)((unsigned long long)apKey >> 3) & (unsigned long long)(BGSRefAlias_AllSpellArraysMap_uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        AliasEntry* pSentinel = BGSRefAlias_AllSpellArraysMap_pTerminator;
        while (pEntry && pEntry->pKey != apKey)
        {
            pEntry = pEntry->pNext;
            if (!pEntry)
                break;
            if (pEntry == pSentinel)
                pEntry = 0;
        }
        return pEntry;
    }
};

// CastAliasSpellVisitor
struct LocalCastAliasSpellVisitor
{
    void* pActor;
    void* pFunctor;

    // operator()
    int CastAliasSpellVisitor_operator_call(void* arRefAlias);
};

int LocalCastAliasSpellVisitor::CastAliasSpellVisitor_operator_call(void* arRefAlias)
{
    AliasEntry* pEntry = AliasSpellMap::Find(arRefAlias);
    if (pEntry && pEntry->pValue)
    {
        BSTArray_ForEach_SpellItem(BGSRefAlias_QAliasSpellArray(arRefAlias), pFunctor);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CastAliasSpellVisitor_operator_call

// @f4 0x140e19990  game/ai/Actor_Magic.cpp:352
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t, uint64_t, uint8_t) = 0;
};

bool CheckCastMagicCasterVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(arg1 + 0x9);
        const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult481 = reinterpret_cast<DispatchInterface_30*>(arg2)->Invoke(value291, static_cast<uint32_t>(value241), 0, value171, 0);
        *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(callResult481);
    }
    const uint8_t value571 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    return value571 == static_cast<uint8_t>(0);
}

// @f4 0x140e199e0  game/ai/Actor_Magic.cpp:2230
namespace ns_CheckSummonedActorEffect_operator_call {
// addr: 0x140e199e0
// src: Fallout 4 PC_PDB_2019 0x140e199e0 (anonymous namespace CheckSummonedActorEffect::operator())

struct EffectSetting {
    char pad00[0xd0];
    int32_t archetype;
};

struct BSPointerHandle {
    uint32_t m_handle;
};

extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;

struct LocalActiveEffect {
    char pad00[0xb0];
    BSPointerHandle hCaster;
};

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalActor {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSTSmartPointer {
    LocalActiveEffect* m_pObject;
};


// ActiveEffect::QEffectSetting
EffectSetting* ActiveEffect_QEffectSetting(LocalActiveEffect* effect) throw();
// EffectArchetypes::GetAssociatedFormType
int EffectArchetypes_GetAssociatedFormType(int32_t archetype) throw();
// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& handle, LocalActor*& out) throw();
// ActiveEffect::Dispel
void ActiveEffect_Dispel(LocalActiveEffect* effect, bool force) throw();

enum ForEachResult {
    kContinue,
    kStop
};

struct LocalCheckSummonedActorEffect {
    LocalActiveEffect* pFoundEffect;
    LocalActor* pSummonedActor;
    bool bDispel;

    ForEachResult operator()(const BSTSmartPointer& arspEffect) throw();
};

ForEachResult LocalCheckSummonedActorEffect::operator()(const BSTSmartPointer& arspEffect) throw()
{
    if (arspEffect.m_pObject && EffectArchetypes_GetAssociatedFormType(ActiveEffect_QEffectSetting(arspEffect.m_pObject)->archetype) == 0x2d) {
        BSPointerHandle hsummonedActor = arspEffect.m_pObject ? BSPointerHandle(arspEffect.m_pObject->hCaster) : BSPointerHandle(BSUntypedPointerHandle_21_5_hNull);
        LocalActor* pActor = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hsummonedActor, pActor);
        NiPointer<LocalActor> psummonedActor;
        psummonedActor.m_pObject = pActor;
        if (psummonedActor.m_pObject == pSummonedActor) {
            if (bDispel) {
                ActiveEffect_Dispel(arspEffect.m_pObject, true);
            }
            pFoundEffect = arspEffect.m_pObject;
        }
    }
    return static_cast<ForEachResult>(pFoundEffect == 0);
}
}   // namespace ns_CheckSummonedActorEffect_operator_call

// @f4 0x140e19ac0  game/ai/Actor_Magic.cpp:895
namespace ns_DispelAliasSpellVisitor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSRefAlias;
class MagicItem;
class ActiveEffect;
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;    // the invalid actor handle

// src: PC_PDB_2019 (MagicTarget::Dispel)
class MagicTarget
{
public:
    bool Dispel(const MagicItem* apSpell, BSPointerHandle<Actor> aCaster, ActiveEffect* apEffect);
};

// src: PC_PDB_2019 (Actor; its MagicTarget base sits at 0x110)
class Actor
{
public:
    char cBase[0x110];
    MagicTarget kMagicTarget;
};

template <class T>
struct SpellList
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0C;
    unsigned int uiSize;
};

SpellList<MagicItem*>* BGSRefAlias_QAliasSpellArray(const BGSRefAlias& arRefAlias);   // the spells an alias adds

// The scatter table behind BSTHashMap.  src: modding community (layout)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    unsigned long long uiHashPolicy;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiFreeIndex;
    Entry* pSentinel;
    unsigned long long uiAllocatorPad;
    Entry* pEntries;

    Entry* Find(const Key& aKey) const
    {
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[(unsigned int)((unsigned long long)aKey >> 3) & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }
};

struct AliasSpellData;
extern BSTHashMap<const BGSRefAlias*, AliasSpellData*> BGSRefAlias_AllSpellArraysMap;   // spells added by each alias

namespace
{
    class DispelAliasSpellVisitor
    {
    public:
        virtual ~DispelAliasSpellVisitor();
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);

        Actor* pActor;
    };

    // Removes the spells an alias gave the actor.
    // src: PC_PDB_2019 0x140e19ac0
    BSContainer::ForEachResult DispelAliasSpellVisitor::operator()(const BGSRefAlias& arRefAlias)
    {
        const BGSRefAlias* pAlias = &arRefAlias;
        BSTHashMap<const BGSRefAlias*, AliasSpellData*>::Entry* pEntry = BGSRefAlias_AllSpellArraysMap.Find(pAlias);
        if (pEntry && pEntry->value && pActor)
        {
            const unsigned int uiCount = BGSRefAlias_QAliasSpellArray(arRefAlias)->uiSize;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                pActor->kMagicTarget.Dispel(BGSRefAlias_QAliasSpellArray(arRefAlias)->pData[i], BSUntypedPointerHandle_21_5_hNull, 0);
            }
        }
        return BSContainer::Continue;
    }
}
}   // namespace ns_DispelAliasSpellVisitor_operator_call

// @f4 0x140e19be0  game/ai/Actor_Magic.cpp:2585
namespace ns_DispelFirstOnlyFunctor_operator_call {
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Member110_Type1_10
{
	char data[0x8];
};

struct Type1_10
{
	char pad00[0x110];
	Member110_Type1_10 k110;
};

void MagicTarget_Dispel_EffectItem(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

unsigned int DispelFirstOnlyFunctor_operator_call(Object* apThis, unsigned __int64 apEffect)
{
	MagicTarget_Dispel_EffectItem(&apThis->p10->k110, apEffect, apThis->u18, 0, 1);
	return BSContainer::Continue;
}
}   // namespace ns_DispelFirstOnlyFunctor_operator_call

// @f4 0x140e19c10  game/ai/Actor_Magic.cpp:1008
namespace ns_DispelWornItemEnchantsVisitor_operator_call {
// Smart-pointer-like handle to the node's key object.
struct KeyPtr {
    void* p;
    operator void*() const { return p; }
};

struct Node {
    char pad[0x18];
    KeyPtr key;     // 0x18
};

struct Item {
    void* context;  // 0x00
    Node* node;     // 0x08
};

// Functor passed to the search; sets *flag when something is found.
struct FlagRef {
    FlagRef(bool* f) : flag(f) {}
    bool* flag;
};

extern void* ExtraDataList_GetInstanceData(void* key);
extern void TESEnchantableForm_ForEachEnchantingOnForm_lambda_91def568(void* context, void* key, void* other, const FlagRef& ref);
extern void MagicTarget_Dispel_TESBoundObject(void* a, void* b, uint32_t c);

struct Closure {
    void* target;
    bool enable;

    int DispelWornItemEnchantsVisitor_operator_call(Item* item);
};

int Closure::DispelWornItemEnchantsVisitor_operator_call(Item* item)
{
    bool found = false;
    void* other = ExtraDataList_GetInstanceData(item->node->key);
    void* key = item->node->key;
    TESEnchantableForm_ForEachEnchantingOnForm_lambda_91def568(item->context, key, other, FlagRef(&found));
    if (found)
        MagicTarget_Dispel_TESBoundObject(target, item->context, enable);
    return BSContainer::Continue;
}
}   // namespace ns_DispelWornItemEnchantsVisitor_operator_call

// @f4 0x140e19cb0  game/ai/Actor_Magic.cpp:717
// One node of a hash table chain as seen by the lookup helpers: the key
// compared here lives at offset zero.
struct HashLookupResult {
    void* key;
};

void BGSInventoryItem_ForEachStack_FindEquippedExtraFunctor(HashLookupResult* entry, HashLookupResult* query);

// Compares the keys of two lookup results. When they agree, the query result
// is completed from the other entry; a mismatch leaves the query untouched.
int FindEquippedExtraFunctor_operator_call_Actor_Magic(HashLookupResult* query, HashLookupResult* entry)
{
    if (entry->key == query->key)
    {
        BGSInventoryItem_ForEachStack_FindEquippedExtraFunctor(entry, query);
        return 0;
    }
    return 1;
}

// @f4 0x140e19ce0  game/ai/Actor_Magic.cpp:709
namespace ns_FindEquippedExtraFunctor_operator_call_Stack {
struct TESForm;
struct OwnerForm;
OwnerForm* ExtraDataList_GetInstanceData(TESForm* form);

struct FormItem {
    uint8_t unk00[0x18];
    TESForm* form;
    uint32_t unk20;
    uint16_t flags;
};

struct OwnedFormFinder {
    bool FindEquippedExtraFunctor_operator_call_Stack(FormItem* item);

    uint64_t unk00;
    OwnerForm* owner;
    uint32_t flag;
    uint32_t unk14;
    TESForm* found;
};

// Remembers item's form when it belongs to the owner and has the flag; continues while nothing is found.
bool OwnedFormFinder::FindEquippedExtraFunctor_operator_call_Stack(FormItem* arStack) {
    OwnerForm* expected = owner;
    if (ExtraDataList_GetInstanceData(arStack->form) == expected && (arStack->flags & (1 << flag))) {
        found = arStack->form;
    }
    return found == 0;
}
}   // namespace ns_FindEquippedExtraFunctor_operator_call_Stack

// @f4 0x140e19d40  game/ai/Actor_Magic.cpp:469
namespace ns_FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic {
struct FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic_Object {
    void* first;
    char unknown8[0x10];
    void* pending;

    bool FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic(FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic_Object* other);
};

void BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor(FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic_Object* other, FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic_Object* owner);

// Lets the other object merge when it shares the first pointer, then reports whether nothing is pending.
bool FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic_Object::FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic(FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic_Object* arEquippedItem)
{
    if (arEquippedItem->first == first) {
        BGSInventoryItem_ForEachStack_FindEquippedWeaponMagicItemFunctor(arEquippedItem, this);
    }
    return pending == 0;
}
}   // namespace ns_FindEquippedWeaponMagicItemFunctor_operator_call_Actor_Magic

// @f4 0x140e19d70  game/ai/Actor_Magic.cpp:477
namespace ns_FindEquippedWeaponMagicItemFunctor_operator_call_Stack {
extern "C" void* ExtraDataList_GetInstanceData(void* self);

struct Cls {
    uint8_t unk00[8];
    void* f08;
    uint32_t f10;
    uint8_t unk14[4];
    void* f18;
    void* (*f20)(Cls*, void*);
};

struct Cls_arg {
    uint8_t unk00[0x18];
    void* f18;
    uint8_t unk20[4];
    uint16_t f24;
};

extern "C" bool FindEquippedWeaponMagicItemFunctor_operator_call_Stack(Cls* self, Cls_arg* arStack)
{
    void* rbx = self->f08;
    void* rax = ExtraDataList_GetInstanceData(arStack->f18);
    if (rax == rbx) {
        uint32_t r8d = self->f10;
        uint16_t eax = arStack->f24;
        if ((eax & (1U << r8d)) != 0) {
            void* result = self->f20(self, arStack);
            self->f18 = result;
        }
    }
    return self->f18 == nullptr;
}
}   // namespace ns_FindEquippedWeaponMagicItemFunctor_operator_call_Stack

// @f4 0x140e19dd0  game/ai/Actor_Magic.cpp:1276
struct HasSpellVisitor_operator_call_Item;

struct HasSpellVisitor_operator_call_Visitor {
    uint8_t base[8];
    HasSpellVisitor_operator_call_Item* target;
    bool found;
};

// Visitor callback: records whether the item is the target and asks to continue while it has not been found.
int HasSpellVisitor_operator_call(HasSpellVisitor_operator_call_Visitor* visitor, HasSpellVisitor_operator_call_Item* item)
{
    bool found = item == visitor->target;
    visitor->found = found;
    return !found;
}

// @f4 0x140e19df0  game/ai/Actor_Magic.cpp:310
namespace ns_InterruptCastMagicCasterVisitor_operator_call {
extern "C" {
    void MagicCaster_InterruptCast(void* param_rcx, uint8_t param_rdx);
}

struct TargetObject {
    uint8_t unk00;
};

uint8_t InterruptCastMagicCasterVisitor_operator_call(TargetObject* self, void* apCaster) {
    if (apCaster != nullptr) {
        MagicCaster_InterruptCast(apCaster, self->unk00);
    }

    return 1;
}
}   // namespace ns_InterruptCastMagicCasterVisitor_operator_call

// @f4 0x140e19e10  game/ai/Actor_Magic.cpp:2452
namespace ns_IsCastingMagicCasterVisitor_operator_call {
struct SlotOwner;

struct ActorMagicCaster {
    virtual void unk00();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual int  GetCastingSource();
};

struct SlotOwner_Target {
    uint8_t unk00[0x28];
    void*   unk28;
    int     unk30;
};

struct SlotState {
    void*   unk00;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t dirtyMask;
};

bool IsCastingMagicCasterVisitor_operator_call(SlotState* state, SlotOwner_Target* apCaster)
{
    if (apCaster != 0) {
        ActorMagicCaster* owner = (ActorMagicCaster*)apCaster;
        int index = owner->GetCastingSource();

        void* targetSlot = apCaster->unk28;
        if (targetSlot != 0) {
            if (state->flagA == 0 || apCaster->unk30 != 3) {
                void* current = state->unk00;
                if (current == 0 || targetSlot == current) {
                    state->dirtyMask |= (uint8_t)(1 << index);
                }
            }
        }
    }

    if (state->flagB == 0 && state->dirtyMask != 0)
        return false;
    return true;
}
}   // namespace ns_IsCastingMagicCasterVisitor_operator_call

// @f4 0x140e19e90  game/ai/Actor_Magic.cpp:1041
namespace ns_PreloadWornItemEnchantsVisitor_operator_call {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void* ExtraDataList_GetInstanceData(void*, Object*);
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(void*, void*, void*, void*);

int PreloadWornItemEnchantsVisitor_operator_call(void* apThis, Object* arItem)
{
    __int64 tmp;
    auto t1 = arItem->m8->m18;
    TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(arItem->m0, arItem->m8->m18, (ExtraDataList_GetInstanceData(t1, arItem)), &tmp);
    return BSContainer::Continue;
}
}   // namespace ns_PreloadWornItemEnchantsVisitor_operator_call

// @f4 0x140e19ed0  game/ai/Actor_Magic.cpp:3193
namespace ns_ReAddCasterLightsVisitor_operator_call {
extern "C" {
    void ActorMagicCaster_ReAddLight(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk00;
};

uint8_t ReAddCasterLightsVisitor_operator_call(TargetObject* self, void* apCaster) {
    if (apCaster != nullptr) {
        ActorMagicCaster_ReAddLight(apCaster, self->unk00);
    }

    return 1;
}
}   // namespace ns_ReAddCasterLightsVisitor_operator_call

// @f4 0x140e19ef0  game/ai/Actor_Magic.cpp:2610
namespace ns_StopStartEquipabilityFunctor_operator_call {
// Stand-in declarations for the types this function needs; include/ does not define them yet.

namespace BSContainer
{
enum ForEachResult
{
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

class Actor;
class MagicItem;
class EffectSetting;

// src: PC_PDB_2019 (MagicItemTraversalFunctor)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : uiIndex(0), uiCount(0) {}

    virtual BSContainer::ForEachResult operator()(class EffectItem* apEffect) = 0;

    unsigned int uiIndex;   // 0x08
    unsigned int uiCount;   // 0x0c
};

// src: PC_PDB_2019 (MagicItem), the member this function uses
class MagicItem
{
public:
    void Traverse(MagicItemTraversalFunctor& arFunctor) const;
};

// src: PC_PDB_2019 (EffectSetting), the field this function uses
class EffectSetting
{
public:
    unsigned char pad000[0x148];
    MagicItem* pEquipAbility;   // 0x148
};

// src: PC_PDB_2019 (EffectItem)
class EffectItem
{
public:
    unsigned char data[0x10];        // 0x00: EffectItemData
    EffectSetting* pEffectSetting;   // 0x10
    float fRawCost;                  // 0x18
};

// src: PC_PDB_2019 (MagicCaster), the member this function uses
class MagicCaster
{
public:
    void CastAbility(MagicItem* apAbility, bool abSkipConditions);
};

namespace MagicSystem
{
enum CastingSource
{
    CS_LEFT_HAND = 0,
    CS_RIGHT_HAND = 1,
    CS_OTHER = 2,
    CS_INSTANT = 3
};
}

// src: PC_PDB_2019 (Actor), up to the virtual this function uses
class Actor
{
public:
    virtual void Unused000();
    virtual void Unused001();
    virtual void Unused002();
    virtual void Unused003();
    virtual void Unused004();
    virtual void Unused005();
    virtual void Unused006();
    virtual void Unused007();
    virtual void Unused008();
    virtual void Unused009();
    virtual void Unused00a();
    virtual void Unused00b();
    virtual void Unused00c();
    virtual void Unused00d();
    virtual void Unused00e();
    virtual void Unused00f();
    virtual void Unused010();
    virtual void Unused011();
    virtual void Unused012();
    virtual void Unused013();
    virtual void Unused014();
    virtual void Unused015();
    virtual void Unused016();
    virtual void Unused017();
    virtual void Unused018();
    virtual void Unused019();
    virtual void Unused01a();
    virtual void Unused01b();
    virtual void Unused01c();
    virtual void Unused01d();
    virtual void Unused01e();
    virtual void Unused01f();
    virtual void Unused020();
    virtual void Unused021();
    virtual void Unused022();
    virtual void Unused023();
    virtual void Unused024();
    virtual void Unused025();
    virtual void Unused026();
    virtual void Unused027();
    virtual void Unused028();
    virtual void Unused029();
    virtual void Unused02a();
    virtual void Unused02b();
    virtual void Unused02c();
    virtual void Unused02d();
    virtual void Unused02e();
    virtual void Unused02f();
    virtual void Unused030();
    virtual void Unused031();
    virtual void Unused032();
    virtual void Unused033();
    virtual void Unused034();
    virtual void Unused035();
    virtual void Unused036();
    virtual void Unused037();
    virtual void Unused038();
    virtual void Unused039();
    virtual void Unused03a();
    virtual void Unused03b();
    virtual void Unused03c();
    virtual void Unused03d();
    virtual void Unused03e();
    virtual void Unused03f();
    virtual void Unused040();
    virtual void Unused041();
    virtual void Unused042();
    virtual void Unused043();
    virtual void Unused044();
    virtual void Unused045();
    virtual void Unused046();
    virtual void Unused047();
    virtual void Unused048();
    virtual void Unused049();
    virtual void Unused04a();
    virtual void Unused04b();
    virtual void Unused04c();
    virtual void Unused04d();
    virtual void Unused04e();
    virtual void Unused04f();
    virtual void Unused050();
    virtual void Unused051();
    virtual void Unused052();
    virtual void Unused053();
    virtual void Unused054();
    virtual void Unused055();
    virtual void Unused056();
    virtual void Unused057();
    virtual void Unused058();
    virtual void Unused059();
    virtual void Unused05a();
    virtual void Unused05b();
    virtual void Unused05c();
    virtual void Unused05d();
    virtual void Unused05e();
    virtual void Unused05f();
    virtual void Unused060();
    virtual void Unused061();
    virtual void Unused062();
    virtual void Unused063();
    virtual void Unused064();
    virtual void Unused065();
    virtual void Unused066();
    virtual void Unused067();
    virtual void Unused068();
    virtual void Unused069();
    virtual void Unused06a();
    virtual void Unused06b();
    virtual void Unused06c();
    virtual void Unused06d();
    virtual void Unused06e();
    virtual void Unused06f();
    virtual void Unused070();
    virtual void Unused071();
    virtual void Unused072();
    virtual void Unused073();
    virtual void Unused074();
    virtual void Unused075();
    virtual void Unused076();
    virtual void Unused077();
    virtual void Unused078();
    virtual void Unused079();
    virtual void Unused07a();
    virtual void Unused07b();
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);   // 0x3e0
};

namespace
{
// Dispels the first active effect of an ability on an actor.
class DispelFirstOnlyFunctor : public MagicItemTraversalFunctor
{
public:
    DispelFirstOnlyFunctor(Actor* apActor, MagicItem* apAbility) : pActor(apActor), pAbility(apAbility) {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);

    Actor* pActor;          // 0x10
    MagicItem* pAbility;    // 0x18
};

// Starts or stops the equip abilities of an item's effects on an actor.
class StopStartEquipabilityFunctor : public MagicItemTraversalFunctor
{
public:
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);

    Actor* pActor;   // 0x10
    bool bStart;     // 0x18
};

// src: PC_PDB_2019 0x140e19ef0 (Game/AI/Actor_Magic.cpp)
BSContainer::ForEachResult StopStartEquipabilityFunctor::operator()(EffectItem* apEffect)
{
    if (apEffect->pEffectSetting->pEquipAbility)
    {
        if (bStart)
        {
            MagicCaster* pCaster = pActor->GetMagicCaster(MagicSystem::CS_INSTANT);
            pCaster->CastAbility(apEffect->pEffectSetting->pEquipAbility, false);
        }
        else
        {
            MagicItem* pAbility = apEffect->pEffectSetting->pEquipAbility;
            DispelFirstOnlyFunctor functor(pActor, pAbility);
            pAbility->Traverse(functor);
        }
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}
}   // namespace ns_StopStartEquipabilityFunctor_operator_call

// @f4 0x140e19f80  game/ai/Actor_Magic.cpp:1066
namespace ns_UnloadWornItemEnchantsVisitor_operator_call {
class TBO_InstanceData;
struct ExtraDataList {
  TBO_InstanceData* GetInstanceData() const;
};

extern void TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t UnloadWornItemEnchantsVisitor_operator_call(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint64_t buffer10;
  ExtraDataList* list = (ExtraDataList*)*(uint64_t *)(argument2[1] + 0x18);

  value1 = (uint64_t)list->GetInstanceData();
  TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92((uint64_t)(*argument2), (uint64_t)(*(uint64_t *)(argument2[1] + 0x18)), (uint64_t)(value1), (uint64_t)(&buffer10));
  return BSContainer::Continue;
}
}   // namespace ns_UnloadWornItemEnchantsVisitor_operator_call

// @f4 0x140e19fc0  game/ai/Actor_Magic.cpp:1432
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint8_t UpdateMagicCasterVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const float value1 = *reinterpret_cast<const float*>(arg1);
    reinterpret_cast<DispatchInterface_13*>(arg2)->Invoke(value1);
    return 1;
}

// @f4 0x140e19fe0
namespace ns_CastAliasSpellVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVCastAliasSpellVisitor@?A0x90e80477@@; in an anonymous namespace in the original)
class CastAliasSpellVisitor : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~CastAliasSpellVisitor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of CastAliasSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* CastAliasSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->CastAliasSpellVisitor::~CastAliasSpellVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CastAliasSpellVisitor_scalar_deleting_dtor

// @f4 0x140e1a030
namespace ns_DispelAliasSpellVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVDispelAliasSpellVisitor@?A0x90e80477@@; in an anonymous namespace in the original)
class DispelAliasSpellVisitor : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~DispelAliasSpellVisitor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of DispelAliasSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* DispelAliasSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->DispelAliasSpellVisitor::~DispelAliasSpellVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_DispelAliasSpellVisitor_scalar_deleting_dtor

// @f4 0x140e1a080
namespace ns_DispelFirstOnlyFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVDispelFirstOnlyFunctor@?A0x90e80477@@; in an anonymous namespace in the original)
class DispelFirstOnlyFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~DispelFirstOnlyFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of DispelFirstOnlyFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* DispelFirstOnlyFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->DispelFirstOnlyFunctor::~DispelFirstOnlyFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_DispelFirstOnlyFunctor_scalar_deleting_dtor

// @f4 0x140e1a0d0
namespace ns_Actor_ForEachSpellVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachSpellVisitor@Actor@@)
class Actor {
public:
    class ForEachSpellVisitor {
    public:
        virtual ~ForEachSpellVisitor() {}

        void* ScalarDeletingDestructor(unsigned int flags);
    };
};

// src: RTTI (slot 0 of Actor::ForEachSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* Actor::ForEachSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->Actor::ForEachSpellVisitor::~ForEachSpellVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_Actor_ForEachSpellVisitor_scalar_deleting_dtor

// @f4 0x140e1a120
namespace ns_HasSpellVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachSpellVisitor@Actor@@)
class Actor {
public:
    class ForEachSpellVisitor {
    public:
        virtual ~ForEachSpellVisitor() {}
    };
};

// src: RTTI (.?AVHasSpellVisitor@@)
class HasSpellVisitor : public Actor::ForEachSpellVisitor {
public:
    virtual ~HasSpellVisitor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of HasSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* HasSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->HasSpellVisitor::~HasSpellVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_HasSpellVisitor_scalar_deleting_dtor

// @f4 0x140e1a170
namespace ns_StopStartEquipabilityFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MagicItemTraversalFunctor, vtable slot 0 is its scalar deleting destructor)
class MagicItemTraversalFunctor
{
public:
	virtual ~MagicItemTraversalFunctor() {}

	void* StopStartEquipabilityFunctor_scalar_deleting_dtor(unsigned int flags);
};

void* MagicItemTraversalFunctor::StopStartEquipabilityFunctor_scalar_deleting_dtor(unsigned int flags)
{
	this->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_StopStartEquipabilityFunctor_scalar_deleting_dtor

// @f4 0x140e1a1c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_Add

// @f4 0x140e1a220  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_Add

// @f4 0x140e1a280  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SoulsTrapped {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSoulsTrapped_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSoulsTrapped_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_SoulsTrapped

// @f4 0x140e1a2c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SpellsLearned {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSpellsLearned_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSpellsLearned_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_SpellsLearned

// @f4 0x140e1a300  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSoulsTrapped_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140e1a330  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSpellsLearned_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_SpellsLearned_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140e1a370  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SoulsTrapped {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_SoulsTrapped()
{
}
}   // namespace ns_BSTArray_DestructItems_SoulsTrapped

// @f4 0x140e1a380  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_SpellsLearned()
{
}

// @f4 0x140e1a390  game/ai/Actor_Magic.cpp:160
// Reasoned: a node in a tree; its depth counting itself (parent at 0x10).
struct CastPowerItem_GetCount_Node
{
    int32_t CastPowerItem_GetCount() const;

    uint8_t             unk00[0x10];
    CastPowerItem_GetCount_Node* parent; // 0x10
};

int32_t CastPowerItem_GetCount_Node::CastPowerItem_GetCount() const
{
    int32_t depth = 1;
    for (const CastPowerItem_GetCount_Node* node = parent; node; node = node->parent)
        ++depth;
    return depth;
}

// @f4 0x140e1a3b0  shared/formcomponents/TESSpellList.h:106
uint64_t TESSpellList_GetSpellItem(uint64_t self, uint64_t auiIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x18);
        if (!(static_cast<uint32_t>(auiIndex) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 8));
            return value4;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x140e1a3d0  bscore/BSSimpleList.inl:46
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool BSSimpleList_SpellItem_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x140e1a3f0  shared/magic/SpellItem.h:83
struct SpellItem_IsPCStartSpell_Data
{
    uint32_t unk00;
    uint32_t flags; // 0x04
};

// Reasoned: bit 17 of the flags of the data from virtual 0x400.
class SpellItem_IsPCStartSpell_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();    virtual SpellItem_IsPCStartSpell_Data* GetData(); // 0x400

    uint32_t SpellItem_IsPCStartSpell();
};

uint32_t SpellItem_IsPCStartSpell_Object::SpellItem_IsPCStartSpell()
{
    return (GetData()->flags >> 17) & 1;
}

// @f4 0x140e1a410  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSoulsTrapped_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkSoulsTrapped_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_SoulsTrapped_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e1a440  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_SpellsLearned {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSpellsLearned_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkSpellsLearned_Event*));
}
}   // namespace ns_BSTArray_MoveItems_SpellsLearned

// @f4 0x140e1a470  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x8);
}

// @f4 0x140e1a4b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ActorCPMEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorCPMEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorCPMEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_Notify

// @f4 0x140e1a7b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_SoulsTrapped_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_SoulsTrapped_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_SoulsTrapped_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_SoulsTrapped_Event_Notify

// @f4 0x140e1aab0  bscore/bstevent.h:207
namespace ns_BSTEventSource_SpellsLearned_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_SpellsLearned_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_SpellsLearned_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_SpellsLearned_Event_Notify

// @f4 0x140e1adb0  shared/ai/ActorValue.h:191
struct Ret {
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QABSORB_CHANCE() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x0); }

// @f4 0x140e1add0  shared/tesforms/character/BGSRefAlias.h:262
namespace ns_BGSRefAlias_QAliasSpellArray {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry
{
    unsigned long long key;
    unsigned long long value;
    HashEntry* next;
};

struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap BGSRefAlias_AllSpellArraysMap;

unsigned long long BGSRefAlias_QAliasSpellArray(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllSpellArraysMap.GetAt(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_QAliasSpellArray

// @f4 0x140e1ae30  game/ai/Actor_Magic.cpp:347
namespace ns_CheckCastMagicCasterVisitor_QCastOK {
struct CheckCastMagicCasterVisitor {
    uint64_t pSpell;
    uint8_t bCastOK;
    unsigned int QCastOK();
};

unsigned int CheckCastMagicCasterVisitor::QCastOK() {
    return bCastOK;
}
}   // namespace ns_CheckCastMagicCasterVisitor_QCastOK

// @f4 0x140e1ae40  game/ai/Actor_Magic.cpp:2442
namespace ns_IsCastingMagicCasterVisitor_QCastersCasting {
struct IsCastingMagicCasterVisitor {
    uint64_t pSpell;
    uint16_t unk08;
    uint8_t ucCastersCasting;
    unsigned int QCastersCasting();
};

unsigned int IsCastingMagicCasterVisitor::QCastersCasting() {
    return ucCastersCasting;
}
}   // namespace ns_IsCastingMagicCasterVisitor_QCastersCasting

// @f4 0x140e1ae50  shared/magic/EffectSetting.h:440
namespace ns_EffectSetting_QEquipAbility {
class SpellItem;
struct EffectSetting {
    char m_pad_0x0[0x148];
    SpellItem* data_pEquipAbility;
    SpellItem* QEquipAbility();
};

SpellItem* EffectSetting::QEquipAbility() { return data_pEquipAbility; }
}   // namespace ns_EffectSetting_QEquipAbility

// @f4 0x140e1ae60  game/ai/Actor_Magic.cpp:728
namespace ns_FindEquippedExtraFunctor_QExtra {
class ExtraDataList;
struct FindEquippedExtraFunctor {
    uint64_t Object_pObject;
    uint64_t Object_spInstanceData;
    uint64_t unk10;
    ExtraDataList* pExtra;
    const ExtraDataList* QExtra();
};

const ExtraDataList* FindEquippedExtraFunctor::QExtra() {
    return pExtra;
}
}   // namespace ns_FindEquippedExtraFunctor_QExtra

// @f4 0x140e1ae70  game/ai/Actor_Magic.cpp:1269
namespace ns_HasSpellVisitor_QFound {
struct HasSpellVisitor {
    uint64_t unk00;
    uint64_t pSearch;
    uint8_t bFound;
    unsigned int QFound();
};

unsigned int HasSpellVisitor::QFound() {
    return bFound;
}
}   // namespace ns_HasSpellVisitor_QFound

// @f4 0x140e1ae80  shared/events/BGSMiscEvents.h:270
// mov eax, dword ptr [rip -> BGSCureEvent_uiIndex]. // src: reasoned name

extern "C" { extern int BGSCureEvent_uiIndex; }

int BGSCureEvent_QIndex(void)
{
    return BGSCureEvent_uiIndex;
}

// @f4 0x140e1ae90  shared/events/BGSMiscEvents.h:254
// mov eax, dword ptr [rip -> BGSInfectionEvent_uiIndex]. // src: reasoned name

extern "C" { extern int BGSInfectionEvent_uiIndex; }

int BGSInfectionEvent_QIndex(void)
{
    return BGSInfectionEvent_uiIndex;
}

// @f4 0x140e1aea0  shared/events/BGSMiscEvents.h:287
// mov eax, dword ptr [rip -> BGSNewVoicePowerEvent_uiIndex]. // src: reasoned name

extern "C" { extern int BGSNewVoicePowerEvent_uiIndex; }

int BGSNewVoicePowerEvent_QIndex(void)
{
    return BGSNewVoicePowerEvent_uiIndex;
}

// @f4 0x140e1aeb0  game/ai/Actor_Magic.cpp:2438
namespace ns_IsCastingMagicCasterVisitor_QIsCasting {
struct IsCastingMagicCasterVisitor
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char bIgnoreReadyState;
    unsigned char bFindAllCasters;
    unsigned char ucCastersCasting;
    bool QIsCasting(unsigned char mask) const;
};
bool IsCastingMagicCasterVisitor::QIsCasting(unsigned char aucCasters) const
{
    return (ucCastersCasting & aucCasters) != 0;
}
}   // namespace ns_IsCastingMagicCasterVisitor_QIsCasting

// @f4 0x140e1aec0  shared/magic/IngredientItem.h:118
namespace ns_IngredientItem_QKnownEffectFlags {
// IngredientItem_QKnownEffectFlags: returns the 16-bit value at +0x180.
// src: reasoned (name unknown)
struct IngredientItem {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t PreviewTransform_pTransform;  // 58
    uint64_t SoundTagComponent;  // 60
    uint64_t unk68;  // 68
    uint64_t strFullName;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t pKeywordsA;  // 88
    uint64_t unk90;  // 90
    uint64_t listOfEffects_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pAVEffectSetting;  // B8
    uint64_t unkC0;  // C0
    uint64_t spPreloadedItem;  // C8
    uint64_t unkD0;  // D0
    uint64_t cModel;  // D8
    uint64_t pTexturesA;  // E0
    uint64_t pMaterialsA;  // E8
    uint64_t pAddonsA;  // F0
    uint64_t unkF8;  // F8
    uint64_t pSwapForm;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t TextureName;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t pEquipSlot;  // 138
    uint64_t unk140;  // 140
    uint64_t pData;  // 148
    uint64_t unk150;  // 150
    uint64_t pPickupSound;  // 158
    uint64_t pPutdownSound;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t data;  // 178
    uint16_t gamedata_usKnownEffectFlags;  // 180

    uint16_t IngredientItem_QKnownEffectFlags();
};

uint16_t IngredientItem::IngredientItem_QKnownEffectFlags()
{
    return gamedata_usKnownEffectFlags;
}
}   // namespace ns_IngredientItem_QKnownEffectFlags

// @f4 0x140e1aed0  game/ai/Actor_Magic.cpp:484
namespace ns_FindEquippedWeaponMagicItemFunctor_QMagicFound {
class MagicItem;
struct FindEquippedWeaponMagicItemFunctor {
    uint64_t Object_pObject;
    uint64_t Object_spInstanceData;
    uint64_t unk10;
    void* pFoundMagic;
    void* QMagicFound();
};

void* FindEquippedWeaponMagicItemFunctor::QMagicFound() {
    return pFoundMagic;
}
}   // namespace ns_FindEquippedWeaponMagicItemFunctor_QMagicFound

// @f4 0x140e1aee0  shared/formcomponents/TESSpellList.h:72
namespace ns_TESSpellList_QSpellCount {
struct TESSpellList {
    char m_pad_0x0[0x8];
    char* pSpellData;
    int QSpellCount();
};

int TESSpellList::QSpellCount() { return pSpellData ? *(int*)(pSpellData + 0x18) : 0; }
}   // namespace ns_TESSpellList_QSpellCount

// @f4 0x140e1aef0  bscore/bstevent.h:131
namespace ns_BSTEventSource_SoulsTrapped_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_SoulsTrapped_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_SoulsTrapped_Event_RegisterSink

// @f4 0x140e1b0a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_SpellsLearned_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_SpellsLearned_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_SpellsLearned_Event_RegisterSink

// @f4 0x140e1b250  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_SoulsTrapped {
void BSTArray_RemoveFast_SoulsTrapped(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_SoulsTrapped

// @f4 0x140e1b2b0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_SpellsLearned {
void BSTArray_RemoveFast_SpellsLearned(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_SpellsLearned

// @f4 0x140e1b310  bscore/BSTArray.inl:1146
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_RemoveFast {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8(uint8_t* fields, uint32_t aiIndex, uint32_t aiHowMany) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - aiIndex - aiHowMany;
    uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, aiIndex, from, moved, 0x8);
    entries->size -= aiHowMany;
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_RemoveFast

// @f4 0x140e1b370  game/ai/Actor_Magic.cpp:174
namespace ns_CastPowerItem_SaveGame {
class SpellItem : public TESForm
{
};

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    template <class T>
    void SaveData(T aValue)
    {
        uint32_t uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPosition;
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

public:
    void* unk00;
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint64_t Header[2];
    TESForm* pForm;
};

struct CastPowerItem
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    SpellItem* pPower;
    float fTimeRemaining;
    CastPowerItem* pNext;
};

// src: PC_PDB_2019 0x140e1b370
void CastPowerItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    for (const CastPowerItem* pItem = this; pItem; pItem = pItem->pNext)
    {
        apSaveGameBuffer->SaveFormID(pPower, 0);
        apSaveGameBuffer->SaveData(fTimeRemaining);
    }
}
}   // namespace ns_CastPowerItem_SaveGame

// @f4 0x140e1b450  bscore/bstevent.h:166
namespace ns_BSTEventSource_SoulsTrapped_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_SoulsTrapped(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_SoulsTrapped(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_SoulsTrapped_Event_UnregisterSink

// @f4 0x140e1b5f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_SpellsLearned_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_SpellsLearned(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_SpellsLearned(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_SpellsLearned_Event_UnregisterSink

// @f4 0x142aa71d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Magic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Magic();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Magic() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Magic);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Magic

// @f4 0x142aa7200  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Magic()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa7210  bsresource/BSResourceEntryDB.h:534
union TransformPair
{
    uint64_t packed;
    float components[2];
};

struct TransformRow
{
    TransformPair xy;
    TransformPair zTranslation;
};

struct Transform
{
    TransformRow xRow;
    TransformRow yRow;
    TransformRow zRow;
};

extern Transform Scaleform_Render_Matrix3x4_float_Identity;

void init_Scaleform_Render_Matrix3x4_float_Identity_Actor_Magic()
{
    Transform& transform = Scaleform_Render_Matrix3x4_float_Identity;
    transform.xRow.xy.packed = 0;
    transform.yRow.xy.packed = 0;
    transform.zRow.zTranslation.packed = 0;
    transform.xRow.xy.components[0] = 1.0f;
    transform.yRow.xy.components[1] = 1.0f;
    transform.zRow.zTranslation.components[0] = 1.0f;
    transform.xRow.zTranslation.packed = 0;
    transform.yRow.zTranslation.packed = 0;
    transform.zRow.xy.packed = 0;
}

// @f4 0x142aa7260  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic

// @f4 0x142aa7270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic

// @f4 0x142aa7280  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic

// @f4 0x142aa7290  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic

// @f4 0x142aa72a0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor_Magic {
void atexit_BSAttachTechniques_AttachTechniqueM_Actor_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Actor_Magic()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Actor_Magic);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor_Magic

// @f4 0x142aa72b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Actor_Magic {
extern float DEG_1_Actor_Magic;
extern float real_41700000;
extern float DEG_15_Actor_Magic;

void init_DEG_15_Actor_Magic()
{
	DEG_15_Actor_Magic = real_41700000 * DEG_1_Actor_Magic;
}
}   // namespace ns_init_DEG_15_Actor_Magic

// @f4 0x142aa72d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Actor_Magic {
extern float DEG_TO_RAD_Actor_Magic;
extern float DEG_1_Actor_Magic;

void init_DEG_1_Actor_Magic()
{
    DEG_1_Actor_Magic = DEG_TO_RAD_Actor_Magic;
}
}   // namespace ns_init_DEG_1_Actor_Magic

// @f4 0x142aa72f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Actor_Magic[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Magic()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Actor_Magic, 0);
}

// @f4 0x142aa7300  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Magic {
extern float fHk2BSScaleSC_Actor_Magic;
extern float fBS2HkScaleSC_Actor_Magic;

float init_bhkConvert_fBS2HkScaleSC_Actor_Magic()
{
    fBS2HkScaleSC_Actor_Magic = 1.0f / fHk2BSScaleSC_Actor_Magic;
    return 1.0f / fHk2BSScaleSC_Actor_Magic;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Magic

// @f4 0x142aa7320  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Magic {
extern float DEG_15_Actor_Magic;
extern float fMaxAngleToConsiderForwardC_Actor_Magic;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Magic()
{
    fMaxAngleToConsiderForwardC_Actor_Magic = DEG_15_Actor_Magic;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Magic

// @f4 0x142aa7340  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Magic {
extern float DEG_15_Actor_Magic;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Magic;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Magic()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Magic = DEG_15_Actor_Magic;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Magic

// @f4 0x142aa7360  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Actor_Magic {
extern float DEG_1_Actor_Magic;
extern float fSmallAngleS_Actor_Magic;

void init_Movement_Constants_fSmallAngleS_Actor_Magic()
{
    fSmallAngleS_Actor_Magic = DEG_1_Actor_Magic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Actor_Magic

// @f4 0x142aa7380  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Magic {
extern float DEG_1_Actor_Magic;
extern float fSmallAngleSpeedS_Actor_Magic;

void init_Movement_Constants_fSmallAngleSpeedS_Actor_Magic()
{
    fSmallAngleSpeedS_Actor_Magic = DEG_1_Actor_Magic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Magic

// @f4 0x142aa73a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_Magic {
extern float fBS2HkScaleSC_Actor_Magic;
extern float vBS2HkScaleSC_Actor_Magic;
extern float vBS2HkScaleSC_m128_f32_1_Actor_Magic;
extern float vBS2HkScaleSC_m128_f32_2_Actor_Magic;

void init_bhkConvert_vBS2HkScaleSC_Actor_Magic()
{
	vBS2HkScaleSC_Actor_Magic = fBS2HkScaleSC_Actor_Magic;
	vBS2HkScaleSC_m128_f32_1_Actor_Magic = fBS2HkScaleSC_Actor_Magic;
	vBS2HkScaleSC_m128_f32_2_Actor_Magic = fBS2HkScaleSC_Actor_Magic;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_Magic

// @f4 0x142aa73d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Magic {
extern float fHk2BSScaleSC_Actor_Magic;
extern float vHk2BSScaleSC_Actor_Magic;
extern float vHk2BSScaleSC_m128_f32_1_Actor_Magic;
extern float vHk2BSScaleSC_m128_f32_2_Actor_Magic;

void init_bhkConvert_vHk2BSScaleSC_Actor_Magic()
{
	vHk2BSScaleSC_Actor_Magic = fHk2BSScaleSC_Actor_Magic;
	vHk2BSScaleSC_m128_f32_1_Actor_Magic = fHk2BSScaleSC_Actor_Magic;
	vHk2BSScaleSC_m128_f32_2_Actor_Magic = fHk2BSScaleSC_Actor_Magic;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Magic

// @f4 0x142bded80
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

// @f4 0x142bdede0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Magic

// @f4 0x142bdedf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Magic

// @f4 0x142bdee00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Magic

// @f4 0x142bdee10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Magic

// @f4 0x142bdee20
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Actor_Magic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_Actor_Magic;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_Actor_Magic() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_Actor_Magic); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Actor_Magic

// @f4 0x142bdee30
namespace ns_atexit_SoulsTrapped_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_SoulsTrapped(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_Magic;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_Magic;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_Magic;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_SoulsTrapped(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_SoulsTrapped_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_Magic);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_Magic);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_Magic);
}
}   // namespace ns_atexit_SoulsTrapped_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdef20
namespace ns_atexit_SpellsLearned_anonymous_namespace_QEventSource_evtSource {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

extern ArrayStorage evtSource_pPendingUnregistersA_pBuffer_Actor_Magic_2;
extern uint32_t evtSource_pPendingUnregistersA_iSize_Actor_Magic;
extern ArrayStorage evtSource_pPendingRegistersA_pBuffer_Actor_Magic_2;
extern uint32_t evtSource_pPendingRegistersA_iSize_Actor_Magic;
extern ArrayStorage evtSource_pSinksA_pBuffer_Actor_Magic_2;
extern uint32_t evtSource_pSinksA_iSize_Actor_Magic;

void BSTArray_DestructItems_SpellsLearned(ArrayStorage* storage, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

inline void DestroyArray(ArrayStorage& storage, uint32_t& count)
{
    if (storage.entries)
    {
        BSTArray_DestructItems_SpellsLearned(&storage, 0, count);
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    BSTArrayHeapAllocator_dtor(&storage);
}

void atexit_SpellsLearned_anonymous_namespace_QEventSource_evtSource()
{
    DestroyArray(evtSource_pPendingUnregistersA_pBuffer_Actor_Magic_2, evtSource_pPendingUnregistersA_iSize_Actor_Magic);
    DestroyArray(evtSource_pPendingRegistersA_pBuffer_Actor_Magic_2, evtSource_pPendingRegistersA_iSize_Actor_Magic);
    DestroyArray(evtSource_pSinksA_pBuffer_Actor_Magic_2, evtSource_pSinksA_iSize_Actor_Magic);
}
}   // namespace ns_atexit_SpellsLearned_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdf010
namespace ns_atexit_Actor_SetWeaponMagicDrawn_imagicEquipped {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char imagicEquipped;
void BSFixedString_dtor(void *object);

void atexit_Actor_SetWeaponMagicDrawn_imagicEquipped() { BSFixedString_dtor(&imagicEquipped); }
}   // namespace ns_atexit_Actor_SetWeaponMagicDrawn_imagicEquipped
