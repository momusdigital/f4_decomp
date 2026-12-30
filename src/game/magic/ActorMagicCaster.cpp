// Functions of game/magic/ActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSSoundHandle.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "shared/Collector.h"
#include "shared/FixedString.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "MagicTarget.h"
#include "NiObjectNET.h"
#include "BSTSingletonImplicit.h"
#include "shared/Form.h"
#include "fields/ActorMagicCaster.h"
#include "types/NiNode.h"
#include "types/TESRace.h"
#include "types/bhkWorld.h"
#include "types/WeaponEnchantmentController.h"
#include "types/BSLight.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/MagicCaster.h"
#include "types/NiControllerManager.h"
#include "shared/IAnimationStreamWrite.h"
#include "types/SimpleAnimationGraphManagerHolder.h"
#include "types/BGSAction.h"
#include "types/NiRTTI.h"
#include "AIProcess.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BSAudioManager.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/BGSKeyword.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/MagicSystem.h"

// @f4 0x140c52310  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ActorMagicCaster_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140c52330  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool ActorMagicCaster_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::ActorMagicCaster_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140c52370  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ActorMagicCaster_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140c52380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMagicCaster_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorMagicCaster_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorMagicCaster_lambda_3917b636_operator_call

// @f4 0x140c523d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMagicCaster_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMagicCaster_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMagicCaster_lambda_4b841932_operator_call

// @f4 0x140c52420  game/magic/ActorMagicCaster.cpp:321
namespace ns_ActorMagicCaster_ctor {
class Actor;
struct ActorMagicCaster;

struct ActorMagicCaster
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    void* me8; // +0xe8
    int mf0; // +0xf0
    int mf4; // +0xf4
    int mf8; // +0xf8
};

extern unsigned char RefAttachTechniqueInput_vftable[];
extern unsigned char ActorMagicCaster_vftable_MagicCaster[];
extern unsigned char ActorMagicCaster_vftable_SimpleAnimationGraphManagerHolder[];
extern unsigned char ActorMagicCaster_vftable_BSTEventSink[];
void SimpleAnimationGraphManagerHolder_ctor(void*);
void MagicCaster_ctor(void*, void*, int);
void BSFixedString_ctor(void*);

void* ActorMagicCaster_ctor(ActorMagicCaster* apArg1, Actor* apCasterActor, int aeCastingSource)
{
    MagicCaster_ctor(apArg1, apCasterActor, aeCastingSource);
    SimpleAnimationGraphManagerHolder_ctor(&apArg1->m48);
    apArg1->m0 = ActorMagicCaster_vftable_MagicCaster;
    apArg1->m48 = ActorMagicCaster_vftable_SimpleAnimationGraphManagerHolder;
    apArg1->m60 = ActorMagicCaster_vftable_BSTEventSink;
    (&apArg1->m70)[0] = 0;
    (&apArg1->m78)[0] = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m68 = RefAttachTechniqueInput_vftable;
    BSFixedString_ctor(&apArg1->ma8);
    apArg1->mb0 = 0;
    apArg1->mb8 = apCasterActor;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->mf4 = aeCastingSource;
    apArg1->mf8 = 0;
    return apArg1;
}
}   // namespace ns_ActorMagicCaster_ctor

// @f4 0x140c526a0  game/magic/ActorMagicCaster.cpp:1362
namespace ns_ActorMagicCaster_RequestCastImpl {
struct Actor;
struct MagicItem;

enum CannotCastReason // src: PDB 1.10.155
{
    CannotCast_None = 0
};

extern "C" {
extern unsigned char gSourceActionMap_0_eInterruptAction[];

void SourceActionMap_DoAction(Actor* actor, unsigned int action);
void MagicCaster_SetCurrentSpell(void* self, MagicItem* spell);
void MagicCaster_FinishCast(void* self);
bool Actor_SetWantCasting(Actor* actor, int source, bool want);
}

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl
{
    void* pad0[0x58 / 8];
    bool (__fastcall *CheckCast)(void* self, MagicItem* spell, bool dual, MagicItem* unused, CannotCastReason* reason, bool flag);
    void* pad1[1];
    Actor* (__fastcall *GetCasterAsActor)(void* self);
    void* pad2[9];
    bool (__fastcall *GetIsDualCasting)(void* self);
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster
{
    ActorMagicCasterVtbl* vtable;      // 0x00
    char pad0[0x20];                   // 0x08
    MagicItem* pCurrentSpell;          // 0x28
    char pad1[0x88];                   // 0x30
    Actor* pCasterActor;               // 0xb8
    char pad2[0x34];                   // 0xc0
    int eCastingSource;                // 0xf4
    unsigned int uiFlags;              // 0xf8
};

// Action recorded for each casting source. // src: PDB 1.10.155
struct SourceActionMap
{
    unsigned int eInterruptAction;     // 0x00
    char pad0[0x0c];                   // 0x04
};

// ActorMagicCaster::RequestCastImpl // src: PDB 1.10.155
void ActorMagicCaster_RequestCastImpl(ActorMagicCaster* self)
{
    ActorMagicCasterVtbl* vtable = self->vtable;
    MagicItem* spell = self->pCurrentSpell;
    CannotCastReason reason = CannotCast_None;
    bool secondaryFlag = false;

    if (!vtable->CheckCast(self, spell, vtable->GetIsDualCasting(self), nullptr, &reason, secondaryFlag))
    {
        int source = self->eCastingSource;
        Actor* caster = self->vtable->GetCasterAsActor(self);
        if ((unsigned int)(source - 3) > 1)
        {
            SourceActionMap* map = (SourceActionMap*)gSourceActionMap_0_eInterruptAction;
            unsigned int action = map[source].eInterruptAction;
            if (action != 0x18a)
                SourceActionMap_DoAction(caster, action);
        }
        MagicCaster_SetCurrentSpell(self, nullptr);
        self->uiFlags &= 0xfffffffcu;
    }
    else
    {
        Actor* caster = self->pCasterActor;
        if (caster == nullptr || !Actor_SetWantCasting(caster, self->eCastingSource, true))
            MagicCaster_FinishCast(self);
    }
}
}   // namespace ns_ActorMagicCaster_RequestCastImpl

// @f4 0x140c52780  game/magic/ActorMagicCaster.cpp:339
namespace ns_ActorMagicCaster_StartChargeImpl {
class MagicItem;class BGSArtObject;class BGSArtObjectCloneTask;namespace MagicSystem{enum CannotCastReason{UnknownReason};enum CastingSource{SourceUnknown=-1};}
enum DEFAULT_OBJECT{NoDefaultObject=394};
namespace SourceActionMap{bool DoAction(TESObjectREFR*,DEFAULT_OBJECT);}
extern DEFAULT_OBJECT gSourceActionMap[][4];
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer{public:T* pPtr;};
template<unsigned int A,unsigned int B>class BSUntypedPointerHandle{public:unsigned int value;};
// src: modding community, CommonLibF4 MagicCaster virtual interface
class MagicCaster{
public:virtual ~MagicCaster();virtual void Update();virtual void CastSpellImmediate(MagicItem*,bool,TESObjectREFR*,float,bool,float,Actor*);virtual void FindTouchTarget();virtual void RequestCastImpl();virtual bool StartChargeImpl();virtual void StartReadyImpl();virtual void StartCastImpl();virtual void FinishCastImpl();virtual void InterruptCastImpl();virtual void SpellCast();virtual bool CheckCast(MagicItem*,bool,float*,MagicSystem::CannotCastReason*,bool);virtual TESObjectREFR* GetCasterStatsObject()const;virtual Actor* GetCasterAsActor()const;
 BSTArray<BSSoundHandle,BSTArrayHeapAllocator> hSounds;BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDesiredTarget;MagicItem* pCurrentSpell;unsigned int eState;float fCastingTimer,fCurrentSpellCost,fMagnitudeOverride,fNextTargetUpdate,fProjectileTimer;
 void FinishCast();void StartReady();void InterruptCast(bool);
};
class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder:public IAnimationGraphManagerHolder{public:BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;};
struct RefAttachTechniqueInput{unsigned char attachTechniqueInput[32];TESObjectREFR* pObject;TESRace* pRace;bhkWorld* pHavokWorld;unsigned int uiCollisionGroup;BSFixedString TechniqueSuffix;};
class ActorMagicCaster:public MagicCaster,public SimpleAnimationGraphManagerHolder,public BSTEventSink<BSAnimationGraphEvent>{
public:RefAttachTechniqueInput CastingArtData;NiPointer<BGSArtObjectCloneTask> spCloneTask;Actor* pCasterActor;NiNode* pMagicNode;NiPointer<BSLight> spLight;void(*pfInterruptHandler)();BGSLoadGameSubBuffer LoadGameSubBuffer;BGSArtObject* pWaitingForCastingArt;WeaponEnchantmentController* pWeaponEnchantmentController;float fCostCharged;MagicSystem::CastingSource eCastingSource;unsigned int uiFlags;
 virtual bool StartChargeImpl();
};
// src: PC_PDB_2019 0x140c52780
bool ActorMagicCaster::StartChargeImpl(){
 if(!pCurrentSpell){FinishCast();return false;}
 MagicSystem::CastingSource source=eCastingSource;fCostCharged=0;
 Actor* actor=GetCasterAsActor();bool acted=false;
 if(source!=3&&source!=4){DEFAULT_OBJECT action=gSourceActionMap[source][0];if(action!=NoDefaultObject)acted=SourceActionMap::DoAction(actor,action);}
 bool shouldInterrupt=!acted;
 if(fCastingTimer<=0){fNextTargetUpdate=0;fCastingTimer=0;StartReady();shouldInterrupt=false;}
 if(shouldInterrupt)InterruptCast(false);
 return acted;
}
}   // namespace ns_ActorMagicCaster_StartChargeImpl

// @f4 0x140c52850  game/magic/ActorMagicCaster.cpp:407
namespace ns_ActorMagicCaster_StartReadyImpl {
// src: reasoned layout from this function: the caster's actor (slot 105 gives its state)
class MagicItem {
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void v078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void v082();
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
    virtual void v094();
    virtual void v095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int32_t GetCastingType();
};

// src: reasoned layout from this function: 16-byte entries indexed by the caster's slot (the first field an ID)
struct CasterSlotEntry {
    uint32_t id;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};
extern CasterSlotEntry gSourceActionMap_0_eReadyAction[];   // the per-slot table

class MagicItem;

// src: RTTI (.?AVActorMagicCaster@@, a MagicCaster); fields from this function; slot 13 gives the current spell
class ActorMagicCaster {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual MagicItem* v13();

    uint8_t unk08[0x20];
    MagicItem* actor;   // 28
    uint8_t unk30[0xc4];
    int32_t slot;              // F4
};

void MagicCaster_FinishCast(ActorMagicCaster* caster);   // the step without an actor
void MagicCaster_StartCast(ActorMagicCaster* caster);   // the interrupt step
bool SourceActionMap_DoAction(MagicItem* spell, uint32_t id);  // whether the spell continues for the slot's ID

// src: RTTI (slot 6 of ActorMagicCaster's vtable); the function's name is not known. Without an actor runs
// MagicCaster_FinishCast; for an actor in state 2, for slots 3 and 4, for a slot whose table ID is 0x18A, or when the current
// spell does not continue, runs MagicCaster_StartCast.
void ActorMagicCaster_StartReadyImpl(ActorMagicCaster* caster)
{
    if (!caster->actor) {
        MagicCaster_FinishCast(caster);
        return;
    }
    if (caster->actor->GetCastingType() == 2) {
        MagicCaster_StartCast(caster);
        return;
    }
    int32_t slot = caster->slot;
    MagicItem* spell = caster->v13();
    uint32_t id;
    if (static_cast<uint32_t>(slot - 3) <= 1 || (id = gSourceActionMap_0_eReadyAction[slot].id) == 0x18a || !SourceActionMap_DoAction(spell, id)) {
        MagicCaster_StartCast(caster);
    }
}
}   // namespace ns_ActorMagicCaster_StartReadyImpl

// @f4 0x140c528f0  game/magic/ActorMagicCaster.cpp:428
namespace ns_ActorMagicCaster_StartCastImpl {
class Target;
class Subject;

struct StateInfo
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t startId;
    uint32_t stopId;
};

extern StateInfo gSourceActionMap[];

bool SourceActionMap_DoAction(Subject* subject, uint32_t id);

class ActorMagicCaster
{
public:
    virtual ~ActorMagicCaster();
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
    virtual bool Start(Target* target, bool flag, void* data, uint32_t* result, bool force);
    virtual void Slot12();
    virtual Subject* GetSubject();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual bool GetStartFlag();

    void MagicCaster_FinishCast();
    void MagicCaster_InterruptCast(bool started);
    void MagicCaster_SetCurrentSpell(bool started);
    void ActorMagicCaster_StartCastImpl();

    uint8_t pad08[0x20];
    Target* target;
    uint8_t pad30[0xc4];
    int32_t state;
    uint32_t uiFlags;
};

// Starts the controller on its target; reports the state's start or stop id to the subject and records the result.
void ActorMagicCaster::ActorMagicCaster_StartCastImpl()
{
    Target* current = target;
    if (!current) {
        MagicCaster_FinishCast();
        return;
    }
    uint32_t ereason = MagicSystem::NOCAST_OK;
    bool started = Start(current, GetStartFlag(), 0, &ereason, false);
    int32_t currentState = state;
    if (started) {
        Subject* subject = GetSubject();
        if (currentState == 3 || currentState == 4 || gSourceActionMap[currentState].startId == 0x18a ||
            !SourceActionMap_DoAction(subject, gSourceActionMap[currentState].startId))
            MagicCaster_InterruptCast(true);
    } else {
        Subject* subject = GetSubject();
        if (currentState != 3 && currentState != 4 && gSourceActionMap[currentState].stopId != 0x18a)
            SourceActionMap_DoAction(subject, gSourceActionMap[currentState].stopId);
        MagicCaster_SetCurrentSpell(false);
        uiFlags &= ~3u;
    }
}
}   // namespace ns_ActorMagicCaster_StartCastImpl

// @f4 0x140c52b10  game/magic/ActorMagicCaster.cpp:1382
namespace ns_ActorMagicCaster_FinishCastImpl {
// Finishes a cast: when the caster has an actor, tells it to stop casting from this caster's source and to stop
// dual casting; then clears the two low flag bits and the value at +0xF0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (Actor)
class Actor
{
public:
    void Actor_SetWantCasting(uint32_t source, bool casting);   // sets whether the actor casts from a source
    void SetDualCasting(bool dualCasting);                 // sets whether the actor dual casts
};


// src: RTTI (ActorMagicCaster; SimpleAnimationGraphManagerHolder at +0x48, BSTEventSink at +0x60)
class ActorMagicCaster : public MagicCaster
{
public:
    void FinishCastImpl();

    unsigned char unknown048[0x70];
    Actor* actor;           // 0B8
    unsigned char unknown0C0[0x30];
    float fCostCharged;       // 0F0
    uint32_t source;        // 0F4
    uint32_t flags;         // 0F8
};

void ActorMagicCaster::FinishCastImpl()
{
    if (actor)
    {
        actor->Actor_SetWantCasting(source, false);
        actor->SetDualCasting(false);
    }
    flags &= ~3u;
    fCostCharged = 0.0f;
}
}   // namespace ns_ActorMagicCaster_FinishCastImpl

// @f4 0x140c52b60  game/magic/ActorMagicCaster.cpp:1400
namespace ns_ActorMagicCaster_GetCasterAsActor {
class Actor;
struct ActorMagicCaster {
    uint8_t pad0[0xb8];
    void* field;
};

void* ActorMagicCaster_GetCasterAsActor(const ActorMagicCaster* obj)
{
    return obj->field;
}
}   // namespace ns_ActorMagicCaster_GetCasterAsActor

// @f4 0x140c52b70  game/magic/ActorMagicCaster.cpp:520
namespace ns_ActorMagicCaster_GetMagicNode {
class BSFixedString;
const BSFixedString& GetMagicCastingNodeName(uint32_t index);

class NiNode
{
public:
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual NiNode* GetNode();
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void d5() {}
    virtual void d6() {}
    virtual void d7() {}
    virtual void d8() {}
    virtual void d9() {}
    virtual void d10() {}
    virtual void d11() {}
    virtual void d12() {}
    virtual void d13() {}
    virtual void d14() {}
    virtual void d15() {}
    virtual void d16() {}
    virtual void d17() {}
    virtual void d18() {}
    virtual void d19() {}
    virtual void d20() {}
    virtual void d21() {}
    virtual void d22() {}
    virtual void d23() {}
    virtual void d24() {}
    virtual void d25() {}
    virtual void d26() {}
    virtual void d27() {}
    virtual void d28() {}
    virtual void d29() {}
    virtual void d30() {}
    virtual void d31() {}
    virtual void d32() {}
    virtual void d33() {}
    virtual void d34() {}
    virtual void d35() {}
    virtual void d36() {}
    virtual void d37() {}
    virtual void d38() {}
    virtual void d39() {}
    virtual void d40() {}
    virtual void d41() {}
    virtual void d42() {}
    virtual void d43() {}
    virtual void d44() {}
    virtual void d45() {}
    virtual void d46() {}
    virtual void d47() {}
    virtual void d48() {}
    virtual void d49() {}
    virtual void d50() {}
    virtual void d51() {}
    virtual void d52() {}
    virtual void d53() {}
    virtual void d54() {}
    virtual void d55() {}
    virtual void d56() {}
    virtual void d57() {}
    virtual void d58() {}
    virtual void d59() {}
    virtual void d60() {}
    virtual void d61() {}
    virtual void d62() {}
    virtual void d63() {}
    virtual void d64() {}
    virtual void d65() {}
    virtual void d66() {}
    virtual void d67() {}
    virtual void d68() {}
    virtual void d69() {}
    virtual void d70() {}
    virtual void d71() {}
    virtual void d72() {}
    virtual void d73() {}
    virtual void d74() {}
    virtual void d75() {}
    virtual void d76() {}
    virtual void d77() {}
    virtual void d78() {}
    virtual void d79() {}
    virtual void d80() {}
    virtual void d81() {}
    virtual void d82() {}
    virtual void d83() {}
    virtual void d84() {}
    virtual void d85() {}
    virtual void d86() {}
    virtual void d87() {}
    virtual void d88() {}
    virtual void d89() {}
    virtual void d90() {}
    virtual void d91() {}
    virtual void d92() {}
    virtual void d93() {}
    virtual void d94() {}
    virtual void d95() {}
    virtual void d96() {}
    virtual void d97() {}
    virtual void d98() {}
    virtual void d99() {}
    virtual void d100() {}
    virtual void d101() {}
    virtual void d102() {}
    virtual void d103() {}
    virtual void d104() {}
    virtual void d105() {}
    virtual void d106() {}
    virtual void d107() {}
    virtual void d108() {}
    virtual void d109() {}
    virtual void d110() {}
    virtual void d111() {}
    virtual void d112() {}
    virtual void d113() {}
    virtual void d114() {}
    virtual void d115() {}
    virtual void d116() {}
    virtual void d117() {}
    virtual void d118() {}
    virtual void d119() {}
    virtual void d120() {}
    virtual void d121() {}
    virtual void d122() {}
    virtual void d123() {}
    virtual void d124() {}
    virtual void d125() {}
    virtual void d126() {}
    virtual void d127() {}
    virtual void d128() {}
    virtual void d129() {}
    virtual void d130() {}
    virtual void d131() {}
    virtual void d132() {}
    virtual void d133() {}
    virtual void d134() {}
    virtual void d135() {}
    virtual void d136() {}
    virtual void d137() {}
    virtual void d138() {}
    virtual void* Get458(bool flag);
    virtual NiNode* Get460();
    virtual bool Get468();
    virtual bool Get470();
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

NiNode* BSUtilities_GetObjectByName(void* a, const BSFixedString& name, bool create, bool recurse);

// src: RTTI (class name)
struct ActorMagicCaster
{
    void* vtable;
    char pad[0xb8 - 8];
    TESObjectREFR* actor;      // 0xb8
    NiNode* node;    // 0xc0
    char pad2[0xf4 - 0xc8];
    uint32_t index;              // 0xf4

    NiNode* GetMagicNode();
};

NiNode* ActorMagicCaster::GetMagicNode()
{
    if (node)
        return node;
    if (!actor->Get460())
        return 0;
    bool flag;
    if (actor == TESObjectREFR_pPlayerRefr)
        flag = !actor->Get470();
    else
        flag = false;
    const BSFixedString& name = GetMagicCastingNodeName(index);
    bool create = true;
    NiNode* found = BSUtilities_GetObjectByName(actor->Get458(flag), name, create, create);
    node = found ? found->GetNode() : 0;
    return node;
}
}   // namespace ns_ActorMagicCaster_GetMagicNode

// @f4 0x140c52c40  game/magic/ActorMagicCaster.cpp:538
namespace ns_ActorMagicCaster_ClearMagicNode {
// ActorMagicCaster_ClearMagicNode: clears the pointer at +0xC0.
// src: reasoned (name unknown)
struct ActorMagicCaster {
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
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    void*    value;  // C0

    void ActorMagicCaster_ClearMagicNode();
};

void ActorMagicCaster::ActorMagicCaster_ClearMagicNode()
{
    value = 0;
}
}   // namespace ns_ActorMagicCaster_ClearMagicNode

// @f4 0x140c53110  game/magic/ActorMagicCaster.cpp:1192
namespace ns_ActorMagicCaster_SpellCast {
namespace EffectArchetypes {
    enum ArchetypeID {
        kNone = -1,
        kInvisibility = 11,
        kEtherealize = 41
    };
}

namespace MagicSystem {
    enum CastingSource {
        kLeftHand = 0
    };
}

// src: RTTI
class Actor;
// src: RTTI
class ActorValueInfo;
// src: RTTI
class EffectSetting;
// src: RTTI
// src: RTTI
class TESImageSpaceModifier;

// src: RTTI
class TESBoundObject {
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
    virtual int GetSpellType() const;
    virtual void SetCastingType(); virtual void v105(); virtual void SetDelivery();
    virtual int GetCastingType() const;
    virtual void IsValidDelivery(); virtual void GetFixedCastDuration(); virtual void GetRange(); virtual void IgnoreResistance(); virtual void IgnoreLOS();
    virtual bool IgnoresResourceCost() const;

    char pad08[0xc];
    uint32_t formID;
};

// src: PC_PDB_2019 0x140078da0
class MagicItem : public TESBoundObject {
public:
    float GetCost(Actor* actor) const;  // src: PC_PDB_2019 0x140078da0
    bool HasEffect(EffectArchetypes::ArchetypeID archetype) const;  // src: PC_PDB_2019 0x140078a30
    EffectSetting* GetAVEffect();  // src: PC_PDB_2019 0x140078040
};

class SpellItem : public MagicItem {
};

// src: RTTI
class EffectSetting {
public:
    char pad000[0x150];
    TESImageSpaceModifier* imageSpaceModifier;
};

// src: RTTI
class ActorValueOwner {
public:
    virtual void slot0();
    virtual void GetActorValue();
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue(int modifier, const ActorValueInfo& info, float delta);
};

struct Handle {
    unsigned int value;
};

// src: RTTI
class TESObjectREFR {
public:
    virtual void slot0();
    Handle GetHandle();

    char pad08[0x50];
};

// src: PC_PDB_2019 0x140e118e0
class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    void AddCastPower(SpellItem* spell);  // src: PC_PDB_2019 0x140e118e0
    void DispelAlteredStates(EffectArchetypes::ArchetypeID archetype);  // src: PC_PDB_2019 0x140e155b0
    void RemoveCastScroll(TESBoundObject* scroll, MagicSystem::CastingSource source);  // src: PC_PDB_2019 0x140e12550
};

namespace MagicUtilities {
    bool UsesResourceOnRelease(const MagicItem* item, MagicSystem::CastingSource source);
    const ActorValueInfo* GetAssociatedResource(const MagicItem* item, MagicSystem::CastingSource source);
}

// src: PC_PDB_2019 0x140666140
class MagicFormulas {
public:
    static float CalcDualCastCost(ActorValueOwner* owner, float cost);  // src: PC_PDB_2019 0x140666140
};

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier* modifier, float strength, NiAVObject* target);  // src: PC_PDB_2019 0x140396a70
};

class NiRefObject {
public:
    virtual void slot0();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct Reference {
    char pad00[0x20];
    NiRefObject handleRef;
};

struct CasterPtr;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int*, CasterPtr&);

struct CasterPtr {
    CasterPtr(const Handle& handle) : object(0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle.value, *this);
    }
    ~CasterPtr()
    {
        if (object) {
            NiRefObject* counted = &object->handleRef;
            if ((_InterlockedDecrement(&counted->m_uiRefCount) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    Reference* object;
};

void TESObjectREFR_Events_SendSpellCast(const CasterPtr&, uint32_t) throw();
extern Actor* TESObjectREFR_pPlayerRefr;

// src: RTTI
class MagicCaster {
public:
    virtual void slot0(); virtual void Update(); virtual void CastSpellImmediate(); virtual void FindTouchTarget(); virtual void RequestCastImpl();
    virtual void StartChargeImpl(); virtual void StartReadyImpl(); virtual void StartCastImpl(); virtual void FinishCastImpl(); virtual void InterruptCastImpl();
    virtual void SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem* apSpell);
    virtual void CheckCast(); virtual void GetCasterStatsObject(); virtual void GetCasterAsActor(); virtual void GetCasterObjectReference(); virtual void GetMagicNode();
    virtual void ClearMagicNode(); virtual void SetCurrentSpellImpl(); virtual void SelectSpellImpl(); virtual void DeselectSpellImpl(); virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge(); virtual void GetCastingSource();
    virtual bool IsDualCasting() const;

    char pad08[0x20];
    MagicItem* currentSpell;
};

// src: RTTI
class ActorMagicCaster : public MagicCaster {
public:
    virtual void SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem* apSpell);

    char pad30[0x88];
    Actor* pCasterActor;
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;
};

// src: PC_PDB_2019 0x140c53110
void ActorMagicCaster::SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem* apSpell)
{
    if (pCasterActor && abSuccess) {
        if (!apSpell) {
            apSpell = currentSpell;
        }
        if (apSpell) {
            int type = apSpell->GetSpellType();
            if (type == 2 || type == 3) {
                pCasterActor->AddCastPower(static_cast<SpellItem*>(apSpell));
            }
            if (!apSpell->IgnoresResourceCost()
                && !(type == 6 && apSpell->GetCastingType() == 1 && auiTargetCount == 0)
                && MagicUtilities::UsesResourceOnRelease(apSpell, eCastingSource)) {
                float cost = apSpell->GetCost(pCasterActor);
                if (IsDualCasting()) {
                    cost = MagicFormulas::CalcDualCastCost(pCasterActor, cost);
                }
                const ActorValueInfo* resource = MagicUtilities::GetAssociatedResource(apSpell, eCastingSource);
                if (resource && cost > 0.0f) {
                    pCasterActor->ModActorValue(2, *resource, -cost);
                }
            }
            EffectArchetypes::ArchetypeID archetype = EffectArchetypes::kInvisibility;
            if (!apSpell->HasEffect(EffectArchetypes::kInvisibility)) {
                archetype = apSpell->HasEffect(EffectArchetypes::kEtherealize) ? EffectArchetypes::kEtherealize : EffectArchetypes::kNone;
            }
            pCasterActor->DispelAlteredStates(archetype);
            if (pCasterActor == TESObjectREFR_pPlayerRefr) {
                EffectSetting* effect = apSpell->GetAVEffect();
                if (effect && effect->imageSpaceModifier) {
                    ImageSpaceModifierInstanceForm::TriggerIfNotActive(effect->imageSpaceModifier, 1.0f, 0);
                }
            }
            if (type == 13) {
                pCasterActor->RemoveCastScroll(apSpell, eCastingSource);
            }
            CasterPtr spcasterActor(pCasterActor->GetHandle());
            TESObjectREFR_Events_SendSpellCast(spcasterActor, apSpell->formID);
        }
    }
}
}   // namespace ns_ActorMagicCaster_SpellCast

// @f4 0x140c537d0  game/magic/ActorMagicCaster.cpp:499
namespace ns_ActorMagicCaster_FailCast {
enum DEFAULT_OBJECT { DO_COUNT = 0x18a };

class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT, CASTING_SOURCE_COUNT };
}

namespace SourceActionMap {
bool DoAction(Actor* apActor, DEFAULT_OBJECT aeAction);
}

// gSourceActionMap from its first eInterruptAction (0xC in) on: a row of four actions for each casting source.
extern const DEFAULT_OBJECT DAT_143786494[][4];


class ActorMagicCaster : public MagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    void FailCast(MagicSystem::CannotCastReason);
    void InterruptCastingAnimation();

    char pad48[0xAC];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
    unsigned int uiFlags;                        // 0xF8
};

inline void ActorMagicCaster::InterruptCastingAnimation()
{
    const int source = eCastingSource;
    Actor* pactor = GetCasterAsActor();
    if (source != MagicSystem::INSTANT && source != MagicSystem::CASTING_SOURCE_COUNT) {
        DEFAULT_OBJECT eaction = DAT_143786494[source][0];
        if (eaction != DO_COUNT) {
            SourceActionMap::DoAction(pactor, eaction);
        }
    }
}

// src: PC_PDB_2019 0x140c537d0
void ActorMagicCaster::FailCast(MagicSystem::CannotCastReason)
{
    InterruptCastingAnimation();
    SetCurrentSpell(NULL);
    uiFlags &= ~(DUAL_CAST | SKIP_CHECK_CAST);
}
}   // namespace ns_ActorMagicCaster_FailCast

// @f4 0x140c53840  game/magic/ActorMagicCaster.cpp:1662
namespace ns_ActorMagicCaster_GetCastingSource {
namespace MagicSystem {
enum CastingSource : int;
}

class ActorMagicCaster
{
public:
    virtual MagicSystem::CastingSource GetCastingSource() const;

    char pad08[0xEC];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// src: PC_PDB_2019 0x140c53840
MagicSystem::CastingSource ActorMagicCaster::GetCastingSource() const
{
    return eCastingSource;
}
}   // namespace ns_ActorMagicCaster_GetCastingSource

// @f4 0x140c53850  game/magic/ActorMagicCaster.cpp:1669
namespace ns_ActorMagicCaster_GetIsDualCasting {
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).
class ActorMagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    virtual bool GetIsDualCasting() const;

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }

    char pad08[0xF0];
    unsigned int uiFlags;   // 0xF8
};

// src: PC_PDB_2019 0x140c53850
bool ActorMagicCaster::GetIsDualCasting() const
{
    return IsFlagSet(DUAL_CAST);
}
}   // namespace ns_ActorMagicCaster_GetIsDualCasting

// @f4 0x140c53860  game/magic/ActorMagicCaster.cpp:1675
namespace ns_ActorMagicCaster_SetDualCasting {
class ActorMagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    virtual void SetDualCasting(bool abValue);

    void SetFlag(Flags aeFlag, bool abValue)
    {
        if (abValue) {
            uiFlags |= aeFlag;
        } else {
            uiFlags &= ~aeFlag;
        }
    }

    char pad08[0xF0];
    unsigned int uiFlags;   // 0xF8
};

// src: PC_PDB_2019 0x140c53860
void ActorMagicCaster::SetDualCasting(bool abValue)
{
    SetFlag(DUAL_CAST, abValue);
}
}   // namespace ns_ActorMagicCaster_SetDualCasting

// @f4 0x140c53880  game/magic/ActorMagicCaster.cpp:614
namespace ns_ActorMagicCaster_AttachCastingArt_BGSArtObject {
class BGSArtObject;
class ActorMagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    void AttachCastingArt(BGSArtObject* apCastingArt);
    void AttachEnchantmentVisuals();

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    void SetFlag(Flags aeFlag, bool abValue)
    {
        if (abValue) {
            uiFlags |= aeFlag;
        } else {
            uiFlags &= ~aeFlag;
        }
    }

    char pad00[0xE0];
    BGSArtObject* pWaitingForCastingArt;   // 0xE0
    char padE8[0x10];
    unsigned int uiFlags;                  // 0xF8
};

// Asks for the casting art; the caster attaches it once its copy is loaded.
// src: PC_PDB_2019 0x140c53880
void ActorMagicCaster::AttachCastingArt(BGSArtObject* apCastingArt)
{
    if (!IsFlagSet(CASTING_ART_ATTACHED)) {
        pWaitingForCastingArt = apCastingArt;
        SetFlag(START_CLONE_TASK, true);
        AttachEnchantmentVisuals();
    }
}
}   // namespace ns_ActorMagicCaster_AttachCastingArt_BGSArtObject

// @f4 0x140c538b0  game/magic/ActorMagicCaster.cpp:738
namespace ns_ActorMagicCaster_AttachCastingArt {
// src: PC_PDB_2019 0x140c538b0 (declaration types; members are read and written at byte offsets)

bool BGSAttachTechniques_AttachItem(uint8_t*);
bool bhkWorld_EnableCollision(uint8_t*, bool, bool, bool);
uint8_t* TESObjectCELL_GetbhkWorld(uint8_t*);
void ActorMagicCaster_AttachEnchantmentVisuals(uint8_t*);
void ActorMagicCaster_AttachLight(uint8_t*);

void ActorMagicCaster_AttachCastingArt(uint8_t* self)
{
    uint8_t* v0;
    uint8_t* getbhkWorld;
    if (((uint8_t)((uint8_t)(((fields::ActorMagicCaster *)self)->uiFlags >> (uint8_t)0x3) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if ((*(uint64_t *)&((fields::ActorMagicCaster *)self)->CastingArtData_spAttaching_m_pObject != (uint64_t)0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ActorMagicCaster *)self)->pCasterActor + 0xb8) != (uint64_t)0)) {
                getbhkWorld = TESObjectCELL_GetbhkWorld((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ActorMagicCaster *)self)->pCasterActor + 0xb8));
                v0 = getbhkWorld;
            } else {
                v0 = 0;
            }
            *(uint64_t *)&((fields::ActorMagicCaster *)self)->CastingArtData_pHavokWorld = (uint64_t)v0;
            BGSAttachTechniques_AttachItem((self + 0x68));
            ActorMagicCaster_AttachLight(self);
            if ((*(uint64_t *)&((fields::ActorMagicCaster *)self)->CastingArtData_pHavokWorld != (uint64_t)0)) {
                bhkWorld_EnableCollision((uint8_t*)*(uint64_t *)&((fields::ActorMagicCaster *)self)->CastingArtData_spAttaching_m_pObject, true, true, false);
            }
            ActorMagicCaster_AttachEnchantmentVisuals(self);
            ((fields::ActorMagicCaster *)self)->uiFlags = (((fields::ActorMagicCaster *)self)->uiFlags | 8);
        }
    }
}
}   // namespace ns_ActorMagicCaster_AttachCastingArt

// @f4 0x140c53940  game/magic/ActorMagicCaster.cpp:761
namespace ns_ActorMagicCaster_DetachCastingArt {
struct ActorMagicCaster;
class BGSArtObjectCloneTask;

struct Member48_Object
{
	char data[0x20];
};

class RefAttachTechniqueInput
{
public:
	virtual void V0();
	virtual void Clear();
	char data[0x40];
};

struct ActorMagicCaster
{
	char pad00[0x48];
	Member48_Object k48;
	RefAttachTechniqueInput k68;
	BGSArtObjectCloneTask* pb0;
	char padb8[0x40];
	unsigned int uf8;
    void DetachCastingArt(bool auiArg1);
};

class BGSArtObjectCloneTask
{

public:
	virtual void V0(unsigned int);
	char pad08[0x28];
	volatile long u30;
};

extern unsigned __int64 pIOManager_2;
void ActorMagicCaster_DetachLight();
void BGSAttachTechniques_DetachItem(void*);
void SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(void*);
void IAnimationGraphManagerHolder_ClearAnimationGraphManager(void*);
void ActorMagicCaster_DetachEnchantmentVisuals(ActorMagicCaster*);
void IOManager_TryCancelTask(unsigned __int64, BGSArtObjectCloneTask*, unsigned int);

void ActorMagicCaster::DetachCastingArt(bool abClearData)
{
	if (((unsigned char)(uf8 >> 3) & 1))
	{
	ActorMagicCaster_DetachLight();
	BGSAttachTechniques_DetachItem(&k68);
	uf8 = uf8 & 0xfffffff7;
	}
	if ((unsigned char)((unsigned char)abClearData))
	{
	k68.Clear();
	SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(&k48);
	IAnimationGraphManagerHolder_ClearAnimationGraphManager(&k48);
	}
	ActorMagicCaster_DetachEnchantmentVisuals(this);
	BGSArtObjectCloneTask* pb02 = pb0;
	if (pb02)
	{
	IOManager_TryCancelTask(pIOManager_2, pb02, 0);
	}
	BGSArtObjectCloneTask* pb03 = pb0;
	if (pb03)
	{
	pb0 = 0;
	if (!_InterlockedDecrement(&pb03->u30))
	{
	pb03->V0(1);
	}
	}
}
}   // namespace ns_ActorMagicCaster_DetachCastingArt

// @f4 0x140c539f0  game/magic/ActorMagicCaster.cpp:1337
namespace ns_ActorMagicCaster_AdjustLight {
// src: PC_PDB_2019 0x140c539f0

struct NiAVObjectLike {
    char pad0[0xa0];
    NiPoint3 localTranslate;
};

struct BSLightLike {
    char pad0[0xb8];
    NiAVObjectLike* pNode;
};

class ActorMagicCaster {
public:
    void AdjustLight(NiPoint3 const& arAdjustPos);

private:
    char pad0[0xc8];
    BSLightLike* spLight;
};

void ActorMagicCaster::AdjustLight(NiPoint3 const& arAdjustPos)
{
    if (spLight) {
        NiAVObjectLike* pNode = spLight->pNode;
        if (pNode) {
            NiPoint3 const& src = pNode->localTranslate;
            NiPoint3 t;
            t.x = src.x - arAdjustPos.x;
            t.y = src.y - arAdjustPos.y;
            t.z = src.z - arAdjustPos.z;
            pNode->localTranslate = t;
        }
    }
}
}   // namespace ns_ActorMagicCaster_AdjustLight

// @f4 0x140c53a50  game/magic/ActorMagicCaster.cpp:568
namespace ns_ActorMagicCaster_AttachEnchantmentVisuals {
extern unsigned __int64 TESObjectREFR_pPlayerRefr;
extern unsigned int BGSEquipIndex_DEFAULT;

struct Actor;
struct MagicItemTable;
struct MagicItem;
struct ActorValueOwner;
struct TESObjectREFR;
struct ActorMagicCaster;
struct ActorValueInfo;
struct TESEffectShader;
struct BGSReferenceEffect;
struct EffectSetting;

struct MagicItemTable
{
    unsigned char reserved[0x338];
    int (__fastcall *GetSpellType)(MagicItem* item);
    unsigned char reserved340[0x348 - 0x340];
    int (__fastcall *IsEnchantment)(MagicItem* item);
};

struct MagicItem
{
    MagicItemTable* table;
};

struct ActorValueOwner
{
    virtual void slot0();
    virtual float GetValue(const ActorValueInfo* resource);
};

struct TESObjectREFR
{
    virtual void slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot5();
    virtual void slot6();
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
    virtual void slot50();
    virtual void slot51();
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
    virtual void slot76();
    virtual void slot77();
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
    virtual void slot112();
    virtual void slot113();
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
    virtual void slot139();
    virtual void slot140();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible();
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
    virtual void* GetBiped(bool firstPerson);
    unsigned char reserved[0x58 - 0x08];
};

struct Actor : TESObjectREFR, ActorValueOwner
{
    unsigned char reserved60[0x300 - 0x60];
    union
    {
        AIProcess* process;
        AIProcess* pCurrentProcess;
    };
    unsigned char reserved308[0x3E8 - 0x308];
    MagicItem* equippedItems[4];
};

struct TESEffectShader
{
    unsigned char reserved[0xEB];
    unsigned char flags;
};

struct BGSReferenceEffect
{
    unsigned char reserved[0x28];
    TESEffectShader* tData_pEffectShader;
};

struct EffectSetting
{
    unsigned char reserved[0xB0];
    TESEffectShader* pEnchantEffect;
    unsigned char reservedB8[0x140 - 0xB8];
    BGSReferenceEffect* pEnchantVisuals;
};

// src: PC_PDB_2019 0x140c53a50
struct ActorMagicCaster
{
    unsigned char reserved00[0xB8];
    Actor* pCasterActor;
    unsigned char reservedC0[0xE8 - 0xC0];
    void* pWeaponEnchantmentController;
    unsigned char reservedF0[0xF4 - 0xF0];
    int eCastingSource;
    unsigned char reservedF8[0x100 - 0xF8];

    void AttachEnchantmentVisuals();
};

void* operator_new(size_t size);
const void* MagicItem_GetAVEffect(MagicItem* item);
float MagicItem_GetCost(MagicItem* item, Actor* actor);
const ActorValueInfo* MagicUtilities_GetAssociatedResource(MagicItem* item, int castingSource);
void ReferenceEffect_InstantiateHitEffects(void* controller, void* list);
void* WeaponEnchantmentController_ctor(void* memory, ActorMagicCaster* owner, Actor* actor, MagicItem* item);
void* AIProcess_GetWeaponBone(void* process, Actor* actor, void* equipObject, unsigned int equipIndex);
void* AIProcess_GetTorchBone(void* process, void* equipObject);
void BSShaderUtil_EnableBloodDecalGeometry(void* object, bool enable);
void BSShaderUtil_SetWeaponBloodAmount(void* object, float amount);

void ActorMagicCaster::AttachEnchantmentVisuals()
{
    if (pWeaponEnchantmentController)
        return;

    MagicItem* item = pCasterActor->equippedItems[eCastingSource];
    if (!item)
        return;
    if (item->table->GetSpellType(item) != 6)
        return;
    if (!item->table->IsEnchantment(item))
        return;

    const ActorValueInfo* resource = MagicUtilities_GetAssociatedResource(item, eCastingSource);
    if (resource)
    {
        if (!(pCasterActor->GetValue(resource) >= MagicItem_GetCost(item, pCasterActor)))
            return;
    }

    void* memory = operator_new(0x40);
    if (memory)
        memory = WeaponEnchantmentController_ctor(memory, this, pCasterActor, item);
    pWeaponEnchantmentController = memory;

    EffectSetting* effect = (EffectSetting*)MagicItem_GetAVEffect(item);
    BGSReferenceEffect* record = effect->pEnchantVisuals;
    TESEffectShader* shader = record ? record->tData_pEffectShader : effect->pEnchantEffect;
    if (shader)
    {
        TESEffectShader* shaderAgain = record ? record->tData_pEffectShader : effect->pEnchantEffect;
        if (shaderAgain->flags & 1)
        {
            void* equipObject = pCasterActor->GetBiped(pCasterActor == (Actor*)TESObjectREFR_pPlayerRefr && !pCasterActor->Is3rdPersonVisible());
            void* bone;
            if (eCastingSource == 1)
            {
                void* process = pCasterActor->pCurrentProcess;
                bone = AIProcess_GetWeaponBone(process, pCasterActor, equipObject, BGSEquipIndex_DEFAULT);
            }
            else
            {
                void* process = pCasterActor->process;
                bone = AIProcess_GetTorchBone(process, equipObject);
            }
            BSShaderUtil_EnableBloodDecalGeometry(bone, true);
            BSShaderUtil_SetWeaponBloodAmount(bone, 0.0f);
        }
    }

    ReferenceEffect_InstantiateHitEffects(pWeaponEnchantmentController, nullptr);
}
}   // namespace ns_ActorMagicCaster_AttachEnchantmentVisuals

// @f4 0x140c53d50  game/magic/ActorMagicCaster.cpp:927
namespace ns_ActorMagicCaster_SwitchCastingNode {
// Casting-art attachment data; offsets follow the class layout from the PDB.
struct AttachTechniqueInput
{
    void** vftable;
    void* spRoot;
    void* spAttaching;
    unsigned int uiAttachPoint;
    char pad1[4];
    void* pObject;
    void* pRace;
    void* pHavokWorld;
    unsigned int uiCollisionGroup;
    char pad2[4];
    __int64 techniqueSuffix;
};

struct ArtObjectCloneTask
{
    void** vftable;
    char pad0[0x28];
    volatile long refCount; // +0x30
};

// ActorMagicCaster  // src: PDB 1.10.155
class Actor;
struct ActorMagicCaster
{
    void** vftable;
    char basePad[0x60];
    AttachTechniqueInput castingArtData; // +0x68
    ArtObjectCloneTask* cloneTask;       // +0xb0
    Actor* casterActor;                   // +0xb8
    char pad3[0x34];
    unsigned int castingSource; // +0xf4
    unsigned int flags;         // +0xf8

    bool isLightAttached() const { return ((flags >> 3) & 1u) != 0; }
    void SwitchCastingNode();
};

extern "C" {
extern unsigned __int64 TESObjectREFR_pPlayerRefr;
extern unsigned __int64 TaskQueueInterface_pInstance;
extern unsigned __int64 pIOManager_2;

void BGSAttachTechniques_DetachItem(AttachTechniqueInput* input);
void ActorMagicCaster_DetachEnchantmentVisuals(ActorMagicCaster* self);
void ActorMagicCaster_DetachLight(ActorMagicCaster* self);
void BSAttachTechniques_AttachTechniqueInput_SetRoot(AttachTechniqueInput* input, void* node);
void TaskQueueInterface_QueueAttachDetachCastingAudioVisuals(void* instance, void* actor, unsigned int source, bool attach, bool immediate);
void IOManager_TryCancelTask(void* manager, ArtObjectCloneTask* task, void* unused);
void BSShaderUtil_InvalidateRenderPasses(void* object);
}

// ActorMagicCaster::SwitchCastingNode  // src: PDB 1.10.155
void ActorMagicCaster::SwitchCastingNode()
{
    ActorMagicCaster* self = this;
    if (self->casterActor != (void*)TESObjectREFR_pPlayerRefr)
        return;

    unsigned char attached;
    if (self->castingArtData.spRoot == nullptr || self->castingArtData.spAttaching == nullptr)
    {
        attached = false;
    }
    else
    {
        attached = true;
        if (self->isLightAttached())
        {
            ActorMagicCaster_DetachLight(self);
            BGSAttachTechniques_DetachItem(&self->castingArtData);
            self->flags &= ~8u;
        }
        ActorMagicCaster_DetachEnchantmentVisuals(self);

        ArtObjectCloneTask* task = self->cloneTask;
        if (task != nullptr)
            IOManager_TryCancelTask((void*)pIOManager_2, task, nullptr);

        task = self->cloneTask;
        if (task != nullptr)
        {
            self->cloneTask = nullptr;
            unsigned int newRefCount = _InterlockedDecrement(&task->refCount);
            if (newRefCount == 0)
            {
                void (__fastcall* destructor)(ArtObjectCloneTask*, int) =
                    (void (__fastcall*)(ArtObjectCloneTask*, int))task->vftable[0];
                destructor(task, 1);
            }
        }

        BSShaderUtil_InvalidateRenderPasses(self->castingArtData.spAttaching);
    }

    ((void(__fastcall*)(ActorMagicCaster*))self->vftable[0x80 / 8])(self); // ClearMagicNode
    if (attached)
    {
        void* node = ((void* (__fastcall*)(ActorMagicCaster*))self->vftable[0x78 / 8])(self); // GetMagicNode
        BSAttachTechniques_AttachTechniqueInput_SetRoot(&self->castingArtData, node);
        TaskQueueInterface_QueueAttachDetachCastingAudioVisuals((void*)TaskQueueInterface_pInstance, self->casterActor, self->castingSource, true, false);
    }
}
}   // namespace ns_ActorMagicCaster_SwitchCastingNode

// @f4 0x140c53e60  game/magic/ActorMagicCaster.cpp:1407
namespace ns_ActorMagicCaster_SelectSpellImpl {
namespace MagicSystem {
enum CastingSource : int;
}

enum WEAPON_STATE { WEAPON_SHEATHED, WEAPON_WANT_TO_DRAW, WEAPON_DRAWING, WEAPON_DRAWN, WEAPON_WANT_TO_SHEATH, WEAPON_SHEATHING, WEAPON_STATE_COUNT };

class Actor;
extern Actor* DAT_1459d6fd0;   // TESObjectREFR::pPlayerRefr

class Actor
{
public:
    bool QIsPlayer() const { return this == DAT_1459d6fd0; }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }
    bool GetWeaponMagicDrawn() const { return GetWeaponState() >= WEAPON_DRAWN; }

    char pad00[0x134];
    unsigned int bReanimating : 1;   // 0x134 (the second word of its ActorState base)
    unsigned int nWeaponState : 3;
};

class UI
{
public:
    bool QMenuMode() const { return uiMenuMode > 0; }

    char pad00[0x1E0];
    unsigned int uiMenuMode;   // 0x1E0
};

extern UI* DAT_1458d0898;   // the UI singleton
class TaskQueueInterface
{
public:
    void QueueAttachDetachCastingAudioVisuals(Actor* apActor, MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
};

extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface::pInstance
class ActorMagicCaster
{
public:
    virtual void SelectSpellImpl();

    char pad08[0xB0];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// Shows the spell in the caster's hand, unless the hands are down or the player is in a menu.
// src: PC_PDB_2019 0x140c53e60
void ActorMagicCaster::SelectSpellImpl()
{
    if (pCasterActor->GetWeaponMagicDrawn() && (!pCasterActor->QIsPlayer() || !DAT_1458d0898->QMenuMode())) {
        DAT_145ac64f0->QueueAttachDetachCastingAudioVisuals(pCasterActor, eCastingSource, true, true);
    }
}
}   // namespace ns_ActorMagicCaster_SelectSpellImpl

// @f4 0x140c53ec0  game/magic/ActorMagicCaster.cpp:1416
namespace ns_ActorMagicCaster_DeselectSpellImpl {
namespace MagicSystem {
enum CastingSource : int;
}

class Actor
{
public:
    void HandleCastingAudioVisuals(MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
};

class TaskQueueInterface
{
public:
    void QueueAttachDetachCastingAudioVisuals(Actor* apActor, MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
};

extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface::pInstance
class BGSSaveLoadGame
{
public:
    bool IsGlobalFlagSet(unsigned int auiFlag) const { return (iGlobalFlags & auiFlag) != 0; }

    char pad00[0x360];
    unsigned int iGlobalFlags;   // 0x360
};

extern BGSSaveLoadGame* DAT_145a73360;   // pSaveLoadGame

class ActorMagicCaster
{
public:
    virtual void DeselectSpellImpl();

    char pad08[0xB0];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// src: PC_PDB_2019 0x140c53ec0
void ActorMagicCaster::DeselectSpellImpl()
{
    if (!DAT_145a73360->IsGlobalFlagSet(0x2)) {
        DAT_145ac64f0->QueueAttachDetachCastingAudioVisuals(pCasterActor, eCastingSource, false, true);
    } else {
        pCasterActor->HandleCastingAudioVisuals(eCastingSource, false, true);
    }
}
}   // namespace ns_ActorMagicCaster_DeselectSpellImpl

// @f4 0x140c53f30  game/magic/ActorMagicCaster.cpp:796
namespace ns_ActorMagicCaster_SetCurrentSpellImpl {
class MagicItem;

namespace MagicSystem {
enum CastingSource : int;
enum Delivery { SELF, TOUCH, AIMED, TARGET_ACTOR, TARGET_LOCATION, DELIVERY_COUNT };
}

// MagicItem::GetDelivery, slot 107.
inline MagicSystem::Delivery GetDelivery(MagicItem* apSpell) { return (*reinterpret_cast<MagicSystem::Delivery (***)(MagicItem*)>(apSpell))[107](apSpell); }

template <unsigned int N>
class BSTSmallArrayHeapAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    __forceinline const T* QBuffer() const { return uiUsingInternalBuffer ? InternalA : pExternal; }
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    unsigned int uiAllocSize : 31;   // 0x0
    unsigned int uiUsingInternalBuffer : 1;
    union {
        T InternalA[2];   // 0x8
        T* pExternal;
    };
    unsigned int uiSize;   // 0x10
};

namespace {
class ReticuleController
{
public:
    void Add(MagicSystem::CastingSource aeNewSource);
    void Remove(MagicSystem::CastingSource aeSource);

    BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4> > DataA;   // 0x0
};
}

extern ReticuleController DAT_143786528;   // reticuleController

inline void ReticuleController::Remove(MagicSystem::CastingSource aeSource)
{
    const unsigned int uisize = DataA.uiSize;
    int iindex = -1;
    for (unsigned int i = 0; i < uisize && iindex == -1; ++i) {
        if (DataA.QBuffer()[i] == aeSource) {
            iindex = i;
        }
    }
    if (static_cast<unsigned int>(iindex) < uisize) {
        DataA.Remove(iindex, 1);
    }
}

class Actor;
extern Actor* DAT_1459d6fd0;   // TESObjectREFR::pPlayerRefr

class ActorMagicCaster
{
public:
    virtual void SetCurrentSpellImpl(MagicItem* apSpell);

    char pad08[0xB0];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// The player's reticule follows the spells that are cast at a place.
// src: PC_PDB_2019 0x140c53f30
void ActorMagicCaster::SetCurrentSpellImpl(MagicItem* apSpell)
{
    if (pCasterActor && pCasterActor == DAT_1459d6fd0) {
        if (apSpell && GetDelivery(apSpell) == MagicSystem::TARGET_LOCATION) {
            DAT_143786528.Add(eCastingSource);
        } else {
            DAT_143786528.Remove(eCastingSource);
        }
    }
}
}   // namespace ns_ActorMagicCaster_SetCurrentSpellImpl

// @f4 0x140c54010  game/magic/ActorMagicCaster.cpp:1347
namespace ns_ActorMagicCaster_SetSkipCheckCast {
// ActorMagicCaster is not in the shared headers yet; declare only what this
// function needs. The class name comes from the game's type information.
// src: RTTI
class ActorMagicCaster {
public:
    virtual void SetSkipCheckCast();

    uint64_t hSounds_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pCurrentSpell;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t spAnimationGraphManager_pPtr;
    uint64_t spLoadingTask_m_pObject;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t CastingArtData_spRoot_m_pObject;
    uint64_t CastingArtData_spAttaching_m_pObject;
    uint64_t unk80;
    uint64_t CastingArtData_pObject;
    uint64_t CastingArtData_pRace;
    uint64_t CastingArtData_pHavokWorld;
    uint64_t unkA0;
    uint64_t CastingArtData_TechniqueSuffix_pData;
    uint64_t spCloneTask_m_pObject;
    uint64_t pCasterActor;
    uint64_t pMagicNode;
    uint64_t spLight_m_pObject;
    uint64_t pfInterruptHandler;
    uint64_t LoadGameSubBuffer_Buffer_pBuffer;
    uint64_t pWaitingForCastingArt;
    uint64_t pWeaponEnchantmentController;
    uint64_t unkF0;
    unsigned int flags;  // 0xF8
};

static_assert(offsetof(ActorMagicCaster, flags) == 0xF8, "flags offset");

// Sets bit 1 of the caster flags.
void ActorMagicCaster::SetSkipCheckCast() {
    flags |= 2;
}
}   // namespace ns_ActorMagicCaster_SetSkipCheckCast

// @f4 0x140c54020  game/magic/ActorMagicCaster.cpp:1517
// One row of the id table: a 16-byte record whose first word is the id.
// src: reasoned name
struct IdTableEntry {
    int32_t id;        // +0x00
    char pad04[0x0c];
};

// A 16-byte-strided table of ids.  src: reasoned name
extern "C" IdTableEntry gSourceActionMap_0_eReleaseAction[];

// The object holding the table index.  src: reasoned name
struct TableHolder {
    char pad000[0x0f4];
    int32_t index;  // +0x0f4
};

extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void);

// Resolves the holder's index through the id table, then returns the entry of
// the object's array that the id selects.  src: reasoned name
void* GetIndexedValue(TableHolder* self)
{
    int32_t id = gSourceActionMap_0_eReleaseAction[self->index].id;

    if (id != 0x18a)
        return *(void**)((char*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() + 0x20 + id * 8);

    return NULL;
}

// @f4 0x140c54070  game/magic/ActorMagicCaster.cpp:1529
namespace ns_ActorMagicCaster_GetReleaseEvent {
extern const unsigned char str_empty[];  // literal the shared empty string is built from
extern unsigned char BSFixedString_QEmptyString_empty[];        // shared empty BSFixedString
extern unsigned BSFixedString_QEmptyString_local_static_guard;               // its one-time-initialization guard
extern unsigned char FixedStrings_strLeftSpellRelease[];        // left-hand spell release event name
extern unsigned char FixedStrings_strRightSpellRelease[];        // right-hand spell release event name

extern void BSFixedString_ctor_char(__int64, __int64);  // BSFixedString::BSFixedString(const char*)
extern void atexit_atonexit(__int64);           // atexit
extern void atexit_BSFixedString_QEmptyString_empty();                  // destructor registered for the empty string

// ActorMagicCaster fields through the casting source. // src: PDB 1.10.155
struct ActorMagicCaster
{
    unsigned char reserved[0xf4];
    unsigned int eCastingSource;
    void* GetReleaseEvent() const;
};

// ActorMagicCaster::GetReleaseEvent  // src: PDB 1.10.155
// Returns the release event name for the current casting hand; the shared
// empty string covers the remaining casting sources.
void* ActorMagicCaster::GetReleaseEvent() const
{
    unsigned int source = eCastingSource;
    switch (source)
    {
    case 0:
        return FixedStrings_strLeftSpellRelease;
    case 1:
        return FixedStrings_strRightSpellRelease;
    default:
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char((__int64)BSFixedString_QEmptyString_empty, (__int64)str_empty);
            atexit_atonexit((__int64)&atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }
}
}   // namespace ns_ActorMagicCaster_GetReleaseEvent

// @f4 0x140c540e0  game/magic/ActorMagicCaster.cpp:1544
namespace ns_ActorMagicCaster_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


// src: PC_PDB_2019
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (the form version kept in the header)
    uint8_t GetVersion() const { return ucVersion; }

    uint8_t Header[0x08];       // 18 BGSSaveLoadFormHeader
    uint8_t ucVersion;          // 20 (in the header)
    uint8_t pad21[0x28 - 0x21];
    TESForm* pForm;             // 28
};

class BGSArtObject;


// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager


// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};


// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 25

    uint8_t pad08[0x48 - 0x08];
};

// src: PC_PDB_2019
class BGSArtObjectCloneTask;
class Actor;
class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t CastingArtData[0xb0 - 0x68];        // 68 RefAttachTechniqueInput
    BGSArtObjectCloneTask* spCloneTask;                          // b0 NiPointer<BGSArtObjectCloneTask>
    Actor* pCasterActor;                         // b8 Actor*
    NiNode* pMagicNode;                           // c0 NiNode*
    BSLight* spLight;                              // c8 NiPointer<BSLight>
    void* pfInterruptHandler;                   // d0
    void* LoadGameSubBuffer;                    // d8 BGSLoadGameSubBuffer
    BGSArtObject* pWaitingForCastingArt;        // e0
    WeaponEnchantmentController* pWeaponEnchantmentController;         // e8
    float fCostCharged;                         // f0
    uint32_t eCastingSource;                    // f4 MagicSystem::CastingSource
    uint32_t uiFlags;                           // f8
};

// src: PC_PDB_2019 0x140c540e0
void ActorMagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    MagicCaster::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fCostCharged);
    apSaveGameBuffer->SaveFormID((const TESForm*)pWaitingForCastingArt, 0);
    apSaveGameBuffer->Write(uiFlags);
    {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        SaveAnimationGraphManager(*saveStream, pSaveLoadGame->GetSaveAnimationGraphs());
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
}
}   // namespace ns_ActorMagicCaster_SaveGame

// @f4 0x140c54210  game/magic/ActorMagicCaster.cpp:1564
namespace ns_ActorMagicCaster_LoadGame {

extern MemoryManager MemoryManager_Instance_cbuffer;     // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class BGSArtObject : public TESForm
{
};



// src: PC_PDB_2019
class BGSLoadGameSubBuffer
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (frees the buffer, inlined)
    void FreeBuffer()
    {
        char* p = pBuffer;
        MemoryManagerAccess::Get().Deallocate(p, false);
        pBuffer = 0;
    }

    char* pBuffer;      // 00
};



// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class MagicItem;
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 26

    uint8_t pad08[0x28 - 0x08];
    MagicItem* pCurrentSpell;            // 28 (the spell being cast; tested for null in LoadGame)
    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class BGSArtObjectCloneTask;
class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t CastingArtData[0xb0 - 0x68];        // 68 RefAttachTechniqueInput
    BGSArtObjectCloneTask* spCloneTask;                          // b0 NiPointer<BGSArtObjectCloneTask>
    Actor* pCasterActor;                         // b8 Actor*
    NiNode* pMagicNode;                           // c0 NiNode*
    BSLight* spLight;                              // c8 NiPointer<BSLight>
    void* pfInterruptHandler;                   // d0
    BGSLoadGameSubBuffer LoadGameSubBuffer;     // d8
    BGSArtObject* pWaitingForCastingArt;        // e0
    WeaponEnchantmentController* pWeaponEnchantmentController;         // e8
    float fCostCharged;                         // f0
    uint32_t eCastingSource;                    // f4 MagicSystem::CastingSource
    uint32_t uiFlags;                           // f8
};

// src: PC_PDB_2019 0x140c54210
void ActorMagicCaster::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x5c);
    MagicCaster::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fCostCharged, sizeof(float), sizeof(float));
    uint32_t uiformID = 0;
    apLoadGameBuffer->LoadFormID(uiformID);
    pWaitingForCastingArt = dynamic_cast<BGSArtObject*>(TESForm::GetFormByNumericID(uiformID));
    apLoadGameBuffer->LoadDataEndian(&uiFlags, sizeof(uiFlags), sizeof(uiFlags));
    if (pCurrentSpell && eCastingSource <= 1)
        uiFlags |= 0x10;
    else
        uiFlags &= ~0x10;
    uiFlags &= ~0x20;
    LoadGameSubBuffer.FreeBuffer();
    LoadGameSubBuffer.LoadGame(apLoadGameBuffer);
    scope.Restore();
}
}   // namespace ns_ActorMagicCaster_LoadGame

// @f4 0x140c54350  game/magic/ActorMagicCaster.cpp:1584
namespace ns_ActorMagicCaster_FinishLoadGame {
struct ActorMagicCaster;
struct Object2;

class MagicItem;
struct ActorMagicCaster
{
    uint8_t pad0[0x28];
    MagicItem* pCurrentSpell;
    uint8_t pad30[0x88];
    Object2* pCasterActor;
    uint8_t padc0[0x34];
    int eCastingSource;
    unsigned int uiFlags;
};

struct Object2
{
    uint8_t pad0[0x134];
    int m134;
};

extern "C" void MagicCaster_FinishLoadGame(void*);
extern "C" void MagicCaster_PrepareCastingSounds(void*, void*);
extern "C" void Actor_HandleCastingAudioVisuals(void*, int, bool, unsigned char);

void UISaveLoadStaticData_Revert(void* apLoadGameBuffer);

void ActorMagicCaster_FinishLoadGame(ActorMagicCaster* apThis)
{
    MagicCaster_FinishLoadGame(apThis);
    if (apThis->pCurrentSpell == 0)
    {
        MagicCaster_PrepareCastingSounds(apThis, ((void**)apThis->pCasterActor)[(__int64)apThis->eCastingSource + 125]);
    }
    apThis->uiFlags &= -9;
    Actor_HandleCastingAudioVisuals(apThis->pCasterActor, apThis->eCastingSource, ((int)((unsigned int)apThis->pCasterActor->m134 >> 1) & 7) >= 3, 1);
}
}   // namespace ns_ActorMagicCaster_FinishLoadGame

// @f4 0x140c543c0  game/magic/ActorMagicCaster.cpp:302
namespace ns_ActorMagicCaster_SaveReticuleController {
// src: reasoned name

extern unsigned char reticuleController[];
void* ReticuleController_SaveGame(void*, void*);

void* ActorMagicCaster_SaveReticuleController(char* apSaveGameBuffer)
{
    return ReticuleController_SaveGame(reticuleController, apSaveGameBuffer);
}
}   // namespace ns_ActorMagicCaster_SaveReticuleController

// @f4 0x140c543e0  game/magic/ActorMagicCaster.cpp:306
namespace ns_ActorMagicCaster_LoadReticuleController {
// src: reasoned name

extern unsigned char reticuleController[];
void* ReticuleController_LoadGame(void*, void*);

void* ActorMagicCaster_LoadReticuleController(char* apLoadGameBuffer)
{
    return ReticuleController_LoadGame(reticuleController, apLoadGameBuffer);
}
}   // namespace ns_ActorMagicCaster_LoadReticuleController

// @f4 0x140c54400  game/magic/ActorMagicCaster.cpp:1304
void ShadowSceneNode_AddLight_BSLight(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorMagicCaster_ReAddLight(char* self, char* arShadowSceneNode)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xC8));
    if (value1 != 0) {
        ShadowSceneNode_AddLight_BSLight(arShadowSceneNode, value1);
    }
}

// @f4 0x140c54420  game/magic/ActorMagicCaster.cpp:1651
namespace ns_ActorMagicCaster_PrepareSound {
class MagicItem;
struct Slots
{
    char pad[0x3e8];
    void* slot[4];
};

struct ActorMagicCaster
{
    char pad0[0xb8];
    Slots* slots;
    char pad1[0xf4 - 0xc0];
    int index;

    void* PrepareSound(void* a, void* b);
};

void* MagicCaster_PrepareSound(ActorMagicCaster* self, void* a, void* b);

void* ActorMagicCaster::PrepareSound(void* aeID, void* apSpell)
{
    if (!apSpell)
    {
        Slots* s = slots;
        if (s && (unsigned)index <= 3)
            apSpell = s->slot[index];
    }
    return MagicCaster_PrepareSound(this, aeID, apSpell);
}
}   // namespace ns_ActorMagicCaster_PrepareSound

// @f4 0x140c54450  game/magic/ActorMagicCaster.cpp:513
namespace ns_ActorMagicCaster_InterruptCastingAnimation {
struct ModeTarget;

// Mode table entry; only the action id is used here.
struct ModeEntry
{
    uint32_t actionId;
    uint8_t entryData[0xc];
};

extern ModeEntry gSourceActionMap_0_eInterruptAction[];

// Object with a current mode index; slot 13 returns the object the mode's action applies to.
class ActorMagicCaster
{
public:
    virtual void Slot00();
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
    virtual void Slot11();
    virtual void Slot12();
    virtual ModeTarget* GetTarget();

    uint8_t data08[0xec];
    int mode;  // 0xf4
public:
    void InterruptCastingAnimation();
};

void SourceActionMap_DoAction(ModeTarget* target, uint32_t actionId);

// Applies the current mode's action to the target, except for modes 3 and 4 and the 0x18a action.
void ActorMagicCaster::InterruptCastingAnimation()
{
    int mode = this->mode;
    ModeTarget* target = GetTarget();
    if (mode != 3 && mode != 4)
    {
        uint32_t actionId = gSourceActionMap_0_eInterruptAction[mode].actionId;
        if (actionId != 0x18a)
            SourceActionMap_DoAction(target, actionId);
    }
}
}   // namespace ns_ActorMagicCaster_InterruptCastingAnimation

// @f4 0x140c544a0  game/magic/ActorMagicCaster.cpp:381
namespace ns_ActorMagicCaster_StartCastingAnimations {
// addr: 0x140c544a0
// src: RTTI, PC_PDB_2019 0x140c544a0
struct LocalActor;

struct CastingSourceEntry
{
    int iEvent;
    int iPad[3];
};

extern CastingSourceEntry gSourceActionMap[];

bool SourceActionMap_DoAction(LocalActor* pActor, int iEvent);

class MagicItem;
struct MagicCaster
{
    virtual void v0();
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
    virtual LocalActor* GetCasterAsActor();


    char pad08[0x20];
    MagicItem* pCurrentSpell;
};

void MagicCaster_FinishCast(MagicCaster* pCaster);

struct ActorMagicCaster : MagicCaster
{
    char pad30[0xc4];
    int eCastingSource;
    bool ActorMagicCaster_StartCastingAnimations();
};

inline bool PlayCastingEvent(LocalActor* pActor, int eSource)
{
    bool bResult = false;
    if (eSource != 3 && eSource != 4)
    {
        int iEvent = gSourceActionMap[eSource].iEvent;
        if (iEvent != 0x18a)
        {
            bResult = SourceActionMap_DoAction(pActor, iEvent);
        }
    }
    return bResult;
}

bool ActorMagicCaster::ActorMagicCaster_StartCastingAnimations()
{
    bool bResult = false;
    if (pCurrentSpell != 0)
    {
        int eSource = eCastingSource;
        bResult = PlayCastingEvent(GetCasterAsActor(), eSource);
    }
    else
    {
        MagicCaster_FinishCast(this);
    }
    return bResult;
}
}   // namespace ns_ActorMagicCaster_StartCastingAnimations

// @f4 0x140c54510  game/magic/ActorMagicCaster.cpp:1282
namespace ns_ActorMagicCaster_AttachLight {
// addr: 0x140c54510
// src: public symbol name, PC_PDB_2019 0x140c54510

struct Actor;
struct LocalMagicItem;
struct NiLight;
struct BSLight;
struct LocalTESObjectLIGH;
struct LocalShadowSceneNode;

// A light as tracked by the shadow scene node. // src: PDB 1.10.155
struct BSLight
{
    virtual ~BSLight() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // 0x08
};

// Smart pointer to a reference-counted object. // src: PDB 1.10.155
template <typename T>
struct NiPointer
{
    T* m_pObject; // 0x00
};

// An effect setting's data block, as far as the light pointer goes. // src: PDB 1.10.155
struct EffectSetting
{
    char pad0[0x98];
    LocalTESObjectLIGH* pLight; // 0x98

    LocalTESObjectLIGH* GetLight() const { return pLight; }
};

// The subset of the Actor fields used here. // src: PDB 1.10.155
struct Actor
{
    char pad0[0x3e8];
    LocalMagicItem* pSelectedSpell[2]; // 0x3e8
};

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl
{
    void* pad0[0x68 / 8];
    Actor* (__fastcall *GetCasterAsActor)(void* self); // 0x68
    void* pad1[1];                                     // 0x70
    NiNode* (__fastcall *GetMagicNode)(void* self);    // 0x78
};

enum PROCESS_TYPE // src: PDB 1.10.155
{
    PROCESS_TYPE_HIGH = 0
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster
{
    ActorMagicCasterVtbl* vtable;  // 0x00
    char pad0[0xc8 - 0x08];
    NiPointer<BSLight> spLight;    // 0xc8
    char pad1[0xf4 - 0xd0];
    int eCastingSource;            // 0xf4

protected:
    void ActorMagicCaster_AttachLight(); // src: PC_PDB_2019 0x140c54510
};

// MagicItem::GetAVEffect // src: PC_PDB_2019 0x140078040
EffectSetting* MagicItem_GetAVEffect(LocalMagicItem* item);
// TESObjectLIGH::GenDynamic // src: PC_PDB_2019 0x140320a60
NiLight* TESObjectLIGH_GenDynamic(LocalTESObjectLIGH* light, Actor* caster, NiNode* attachNode,
                       bool a4, bool a5, bool a6, void* artObject, float a8, bool a9);
// Actor::GetCurrentProcessType // src: PC_PDB_2019 0x140d73dd0
int Actor_GetCurrentProcessType(Actor* actor);
// ShadowSceneNode::GetQueuedLight // src: PC_PDB_2019 0x142811790
BSLight* ShadowSceneNode_GetQueuedLight(LocalShadowSceneNode* scene, NiLight* light);

extern LocalShadowSceneNode* BSShaderManager_St;

// src: PC_PDB_2019 0x140c54510
void ActorMagicCaster::ActorMagicCaster_AttachLight()
{
    Actor* caster = this->vtable->GetCasterAsActor(this);
    if (Actor_GetCurrentProcessType(caster) == PROCESS_TYPE_HIGH)
    {
        int castingSource = this->eCastingSource;
        LocalMagicItem* spell = this->vtable->GetCasterAsActor(this)->pSelectedSpell[castingSource];
        LocalTESObjectLIGH* light = spell != nullptr ? MagicItem_GetAVEffect(spell)->GetLight() : nullptr;
        if (light != nullptr)
        {
            NiNode* magicNode = this->vtable->GetMagicNode(this);
            Actor* casterActor = this->vtable->GetCasterAsActor(this);
            NiLight* created = TESObjectLIGH_GenDynamic(light, casterActor, magicNode, true, true, true, nullptr, 0.0f, false);
            BSLight* queuedLight = ShadowSceneNode_GetQueuedLight(BSShaderManager_St, created);
            BSLight* previous = this->spLight.m_pObject;
            if (previous != queuedLight)
            {
                if (queuedLight != nullptr)
                    _InterlockedIncrement(&queuedLight->m_uiRefCount);
                this->spLight.m_pObject = queuedLight;
                if (previous != nullptr)
                {
                    uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&previous->m_uiRefCount);
                    if (newRefCount == 0)
                        previous->DeleteThis();
                }
            }
        }
    }
}
}   // namespace ns_ActorMagicCaster_AttachLight

// @f4 0x140c54620  game/magic/ActorMagicCaster.cpp:1313
namespace ns_ActorMagicCaster_DetachLight {
struct ActorMagicCaster;
struct Object2;
struct Object3;
struct Object4;
struct NiNode;

struct ActorMagicCaster
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
    void DetachLight();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void unk0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
    uint8_t padc[0xac];
    Object4* mb8; // +0xb8
};

struct Object4
{
    uint8_t pad0[0x28];
    NiNode* m28; // +0x28
};

struct NiNode
{
    virtual void unk0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unk1e0();
    virtual void* unk1e8(void*);
};


extern void* BSShaderManager_St;
void* ShadowSceneNode_RemoveLight_NiPointer(void*, Object2*);

void ActorMagicCaster::DetachLight()
{
    Object2* sub = (Object2*)&mc8;
    if (sub->m0 != 0)
    {
        ShadowSceneNode_RemoveLight_NiPointer(BSShaderManager_St, sub);
        if (sub->m0->mb8 != 0 && sub->m0->mb8->m28 != 0)
        {
            sub->m0->mb8->m28->unk1e8(sub->m0->mb8);
        }
        if (sub->m0 != 0)
        {
            Object3* value4 = sub->m0;
            sub->m0 = 0;
            if (_InterlockedDecrement((long*)&value4->m_uiRefCount) == 0)
            {
                value4->DeleteThis();
                return;
            }
        }
    }
}
}   // namespace ns_ActorMagicCaster_DetachLight

// @f4 0x140c54690  game/magic/ActorMagicCaster.cpp:1500
namespace ns_ActorMagicCaster_AdjustActiveEffect {

struct Actor
{
    char pad0[0x58];
    ActorValueOwner actorValueOwner;
};

struct ActorMagicCaster;
struct MagicItem;

struct MagicItemVTable
{
    char pad0[0x358];
    int (__fastcall* GetDelivery)(MagicItem* pItem);
};

struct MagicItem
{
    MagicItemVTable* vtable;
};

struct ActorMagicCasterVTable
{
    char pad0[0xb8];
    bool (__fastcall* GetIsDualCasting)(ActorMagicCaster* pCaster);
};

struct ActorMagicCaster
{
    ActorMagicCasterVTable* vtable;
    char pad8[0x20];
    MagicItem* pCurrentSpell;
    char pad30[0x88];
    Actor* pCasterActor;
};

struct ActiveEffect
{
    char pad0[0x48];
    MagicItem* pSpell;
};

extern "C" void MagicCaster_AdjustActiveEffect(ActorMagicCaster* pCaster, ActiveEffect* pEffect, float afStrength, bool abHostileOnly);
extern "C" float MagicItem_GetCost(MagicItem* pSpell, Actor* pCasterActor);
extern "C" float MagicFormulas_CalcDualCastingEffectivenessMult(ActorValueOwner* pOwner, float cost);

// ActorMagicCaster_AdjustActiveEffect: ActorMagicCaster::AdjustActiveEffect  // src: PDB 1.10.155
void ActorMagicCaster_AdjustActiveEffect(ActorMagicCaster* pCaster, ActiveEffect* apActiveEffect, float afEffectStrength, bool abAdjustOnlyHostileEffectiveness)
{
    MagicCaster_AdjustActiveEffect(pCaster, apActiveEffect, afEffectStrength, abAdjustOnlyHostileEffectiveness);

    MagicItem* pCurrentSpell = pCaster->pCurrentSpell;
    if (pCurrentSpell != nullptr && pCurrentSpell->vtable->GetDelivery(pCurrentSpell) != 2 &&
        pCaster->vtable->GetIsDualCasting(pCaster))
    {
        Actor* pCasterActor = pCaster->pCasterActor;
        ActorValueOwner* pOwner;
        if (pCasterActor != nullptr)
            pOwner = &pCasterActor->actorValueOwner;
        else
            pOwner = nullptr;

        float cost = MagicItem_GetCost(apActiveEffect->pSpell, pCasterActor);
        float mult = MagicFormulas_CalcDualCastingEffectivenessMult(pOwner, cost);
        MagicCaster_AdjustActiveEffect(pCaster, apActiveEffect, mult, false);
    }
}
}   // namespace ns_ActorMagicCaster_AdjustActiveEffect

// @f4 0x140c54720  game/magic/ActorMagicCaster.cpp:1643
namespace ns_ActorMagicCaster_GetCasterStatsObject {
class TESObjectREFR;
struct ActorMagicCaster {
    uint8_t pad0[0xb8];
    void* field;
};

void* ActorMagicCaster_GetCasterStatsObject(const ActorMagicCaster* obj)
{
    return obj->field;
}
}   // namespace ns_ActorMagicCaster_GetCasterStatsObject

// @f4 0x140c54730  game/magic/ActorMagicCaster.cpp:548
namespace ns_ActorMagicCaster_GetThirdPersonMagicNode {
// GetThirdPersonMagicNode -- ActorMagicCaster::GetThirdPersonMagicNode (PDB 1.10.155)

class BSFixedString;
class NiAVObject;
class PlayerCharacter;
class ActorMagicCaster;

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;

const BSFixedString& GetMagicCastingNodeName(unsigned int);

struct BSUtilities
{
    static NiAVObject* GetObjectByName(NiAVObject* parent, const BSFixedString& name, bool first, bool second);
};

class ActorMagicCaster
{
public:
    NiAVObject* GetThirdPersonMagicNode();
};

NiAVObject* ActorMagicCaster::GetThirdPersonMagicNode()
{
    if (*(PlayerCharacter**)(this + 0xb8) != TESObjectREFR_pPlayerRefr)
    {
        return ((NiAVObject* (*)(ActorMagicCaster*))(*(void***)this)[0x78 / 8])(this);
    }

    const BSFixedString& name = GetMagicCastingNodeName(*(unsigned int*)(this + 0xf4));
    PlayerCharacter* owner = *(PlayerCharacter**)(this + 0xb8);
    NiAVObject* parent = ((NiAVObject* (*)(PlayerCharacter*, int))(*(void***)owner)[0x458 / 8])(owner, 0);
    NiAVObject* node = BSUtilities::GetObjectByName(parent, name, true, true);
    if (node)
    {
        return ((NiAVObject* (*)(NiAVObject*))(*(void***)node)[0x20 / 8])(node);
    }
    return 0;
}
}   // namespace ns_ActorMagicCaster_GetThirdPersonMagicNode

// @f4 0x140c547c0  game/magic/ActorMagicCaster.cpp:1433
namespace ns_ActorMagicCaster_PostChangeAnimationManager {
// A reference-counted object: the deleting call is vtable slot 0, the count 0x08.  src: reasoned name
class BSAnimationGraphManager
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00

    uint32_t uiRefCount;  // 0x08
};

// The argument block the method fills.  src: reasoned name
struct TargetBlock
{
    void* m_pObject;  // 0x00
};

extern "C" void BSAnimationGraphManager_AddDependentManager(BSAnimationGraphManager* pObject, TargetBlock* pBlock, bool bFlag);
extern "C" void BSAnimationGraphManager_RemoveDependentManager(BSAnimationGraphManager* pObject, TargetBlock* pBlock);

// The source the result is fetched from.  src: reasoned name
class IAnimationGraphManagerHolder
{
public:
    virtual void Unknown00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetResult(BSAnimationGraphManager** ppResult, TargetBlock* pBlock);  // 0x20
};

// The object holding the result source.  src: reasoned name
struct SourceHolder
{
    uint8_t m_uiUnk000[0x48];
    IAnimationGraphManagerHolder m_kSource;  // 0x48
};

// The object this method belongs to.  src: reasoned name
struct MethodOwner
{
    uint8_t m_uiUnk000[0x70];
    SourceHolder* m_pHolder;  // 0x70
};

// Drops the reference the lookup handed back.  src: reasoned name
inline void ReleaseResult(BSAnimationGraphManager* pResult)
{
    if (pResult != NULL)
    {
        if (_InterlockedDecrement((long*)&pResult->uiRefCount) == 0)
            pResult->DeleteThis(1);
    }
}

// Looks the result up through the holder and passes it to both blocks.  src: reasoned name
void ApplyResultToBlocks(MethodOwner* pThis, TargetBlock* arspNewAnimGraphMgr, TargetBlock* arspOldAnimGraphMgr)
{
    BSAnimationGraphManager* pResult = NULL;
    SourceHolder* pHolder = pThis->m_pHolder;
    if (pHolder != NULL && pHolder->m_kSource.GetResult(&pResult, arspOldAnimGraphMgr))
    {
        if (arspNewAnimGraphMgr->m_pObject != NULL)
            BSAnimationGraphManager_AddDependentManager(pResult, arspNewAnimGraphMgr, true);
        if (arspOldAnimGraphMgr->m_pObject != NULL)
            BSAnimationGraphManager_RemoveDependentManager(pResult, arspOldAnimGraphMgr);
    }

    ReleaseResult(pResult);
}
}   // namespace ns_ActorMagicCaster_PostChangeAnimationManager

// @f4 0x140c54850  game/magic/ActorMagicCaster.cpp:1448
uint64_t BShkbAnimationGraph_SetVariableImpl_bool(uint64_t, uint64_t, bool);

extern unsigned char FixedStrings_strRightGraphName[];
extern unsigned char FixedStrings_strLeftGraphName[];

uint8_t ActorMagicCaster_InitializeAnimationGraphVariables(uint64_t self, uint64_t aspNewGraph)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0xac);
    if (value1 > 1) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(aspNewGraph);
    BShkbAnimationGraph_SetVariableImpl_bool(value2, reinterpret_cast<uintptr_t>(FixedStrings_strRightGraphName), value1 == 1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(self + 0xac);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(aspNewGraph);
    BShkbAnimationGraph_SetVariableImpl_bool(value5, reinterpret_cast<uintptr_t>(FixedStrings_strLeftGraphName), value4 == 0);
    return 1;
}

// @f4 0x140c548b0  game/magic/ActorMagicCaster.cpp:1462
extern const unsigned char BSAnimationGraphChannel_vftable[];
extern const unsigned char BSTAnimationGraphDataChannel_Actor_float_ActorWardHealthChannel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned char FixedStrings_strWardStrengthC[];

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void* MemoryManager_Allocate(void* cbuffer, unsigned __int64 size, unsigned int alignment, bool inPlace);
void BSFixedString_ctor_2(void* self, const void* source);
void BSTArray_Add_ActorWardHealthChannel(void* array, void* channel);

struct AnimationGraphDataChannel
{
    const void* vftable;      // 0x00
    unsigned uiRefCount;      // 0x08
    unsigned pad0c;           // 0x0c
    FixedString ChannelName;  // 0x10
    union
    {
        float fValue;
        unsigned iValue;
    } value;                  // 0x18
    int pad1c;                // 0x1c
    void* rotObject;          // 0x20
};                            // 0x28

struct ActorMagicCaster
{
    char pad[0x68];
    struct
    {
        const void* vftable;
        void* m_pObject;
    } spRoot;

    bool CreateAnimationChannels(void* arChannelA);
};

extern __declspec(thread) unsigned etMemContextS;

// Saves the thread-local memory context on construction.
struct Marker
{
    unsigned saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5c; }
};

bool ActorMagicCaster::CreateAnimationChannels(void* arChannelA)  // src: PC_PDB_2019 0x140c548b0
{
    void* destination = arChannelA;
    Marker marker;

    if (spRoot.m_pObject != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        AnimationGraphDataChannel* channel =
            (AnimationGraphDataChannel*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
        if (channel != nullptr)
        {
            void* root = spRoot.m_pObject;
            channel->uiRefCount = 0;
            channel->vftable = BSAnimationGraphChannel_vftable;
            BSFixedString_ctor_2(&channel->ChannelName, FixedStrings_strWardStrengthC);
            channel->value.fValue = 0.0f;
            channel->vftable = BSTAnimationGraphDataChannel_Actor_float_ActorWardHealthChannel_vftable;
            channel->rotObject = root;
            channel->value.iValue = 0;
        }
        else
        {
            channel = nullptr;
        }
        BSTArray_Add_ActorWardHealthChannel(destination, channel);
    }
    etMemContextS = marker.saved;
    return true;
}

// @f4 0x140c549b0  game/magic/ActorMagicCaster.cpp:1602
namespace ns_ActorMagicCaster_SetupAnimEventSinks {
struct Object;
struct ActorMagicCaster;
struct BShkbAnimationGraph;

struct Object
{
    BShkbAnimationGraph* m0; // +0x0
};

struct ActorMagicCaster
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void*, void*, void*);

bool ActorMagicCaster_SetupAnimEventSinks(ActorMagicCaster* apThis, Object* aspNewGraph)
{
    if (aspNewGraph->m0 != 0)
    {
        if (((uint8_t*)apThis - 0x48) != 0)
        {
            BSTEventSource_BSAnimationGraphEvent_RegisterSink(&aspNewGraph->m0->m68, &apThis->m18, aspNewGraph->m0);
            return true;
        }
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(&aspNewGraph->m0->m68, 0, aspNewGraph->m0);
        return true;
    }
    return false;
}
}   // namespace ns_ActorMagicCaster_SetupAnimEventSinks

// @f4 0x140c54a00  game/magic/ActorMagicCaster.cpp:1684
namespace ns_ActorMagicCaster_ModifyInitialAnimationStateImpl {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);

class Base_BGSLoadGameBuffer_ctor
{
public:
    Base_BGSLoadGameBuffer_ctor() throw();
    virtual void b0();
    char data[0x20];
};

class Member_BGSLoadFormData_ctor
{
public:
    Member_BGSLoadFormData_ctor() throw();
    char data[0x28];
};

class BGSLoadFormBuffer : public Base_BGSLoadGameBuffer_ctor, public Member_BGSLoadFormData_ctor
{
public:
    BGSLoadFormBuffer() throw() {}
    virtual void b0();
};

class AnimationStreamLoadGame
{
public:
    AnimationStreamLoadGame(BGSLoadFormBuffer* b) throw() : buffer(b) {}
    virtual void s0();
    BGSLoadFormBuffer* buffer;
};

void BGSLoadGameBuffer_dtor(BGSLoadFormBuffer* self) throw();
class BGSLoadGameSubBuffer;
void BGSLoadGameSubBuffer_CreateLoadFormData(BGSLoadGameSubBuffer* target, BGSLoadFormBuffer* buffer, int flag);
void AnimationStreamLoadGame_dtor(AnimationStreamLoadGame* stream) throw();
class ActorMagicCaster;
void IAnimationGraphManagerHolder_LoadAnimationGraphManager(ActorMagicCaster* self, AnimationStreamLoadGame* stream);

class BGSLoadGameSubBuffer
{
public:
    void Free()
    {
        void* memory = data;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
        data = 0;
    }
    void* data;
};

class ActorMagicCaster
{
public:
    virtual void v0();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void ModifyInitialAnimationStateImpl();

    char pad08[0x90 - 0x08];
    BGSLoadGameSubBuffer loader;    // 0x90
};

void ActorMagicCaster::ModifyInitialAnimationStateImpl()
{
    BGSLoadGameSubBuffer* l = &loader;
    if (l->data)
    {
        BGSLoadFormBuffer lfb;
        BGSLoadGameSubBuffer_CreateLoadFormData(l, &lfb, 0);
        AnimationStreamLoadGame loadStream(&lfb);
        IAnimationGraphManagerHolder_LoadAnimationGraphManager(this, &loadStream);
        l->Free();
        AnimationStreamLoadGame_dtor(&loadStream);
        BGSLoadGameBuffer_dtor(&lfb);
    }
}
}   // namespace ns_ActorMagicCaster_ModifyInitialAnimationStateImpl

// @f4 0x140c54ae0  game/magic/ActorMagicCaster.cpp:1618
namespace ns_ActorMagicCaster_ProcessEvent {
typedef uint64_t vfunc_t(...);

namespace BSISoundDescriptor {
struct ExtraResolutionData;
}
namespace BGSAnimSoundStateManager { BSFixedString const & QStopTag(); }
uint32_t ActorMagicCaster_ProcessEvent(uint8_t *self,uint8_t *a1, uint8_t *a2);

extern int64_t FixedStrings_strImod;
extern int64_t FixedStrings_strRimod;
extern int64_t TESObjectREFR_pPlayerRefr;

uint64_t BSAudioManager_QInstance();

struct SoundHandle {
    uint32_t id;
    bool flag0;
    bool flag1;
    SoundHandle() : id(0xffffffff), flag0(false), flag1(false) {}
};

uint32_t ActorMagicCaster_ProcessEvent(uint8_t *self,uint8_t *arEventC, uint8_t *a2)
{
    uint32_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *instance;
    char *v5;
    float v6;

    v2 = ((uint8_t *)&(BGSAnimSoundStateManager::QStopTag()));
    if ((*(int64_t *)v2 == *(int64_t *)(arEventC + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(arEventC + 0x10)))->QLength(), v1 != 0)) {
        v3 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t * *)&((fields::ActorMagicCaster *)self)->spLoadingTask_m_pObject + 0x460)))(*(int64_t * *)&((fields::ActorMagicCaster *)self)->spLoadingTask_m_pObject);
        if (!((v3 == (uint8_t *)0x0) || (*(int64_t *)&((fields::ActorMagicCaster *)self)->spLoadingTask_m_pObject == TESObjectREFR_pPlayerRefr))) {
            instance = (uint8_t *)BSAudioManager_QInstance();
            v6 = ((BSAudioManager *)(instance))->GetListenerDistance(*(NiPoint3 const *)((uint8_t *)(v3 + 0xa0)));
        }
        else {
            v6 = 0.0f;
        }
        SoundHandle handle;
        v5 = ((char *)(((BSFixedString *)((uint8_t *)(arEventC + 0x10)))->QString()));
        instance = (uint8_t *)BSAudioManager_QInstance();
        ((BSAudioManager *)(instance))->GetSoundHandleByName(*(BSSoundHandle *)((uint8_t *)&handle), (char const *)(v5), v6, 0x10, (BSISoundDescriptor::ExtraResolutionData *)((uint8_t *)0x0));
        ((BSSoundHandle *)((uint8_t *)&handle))->SetObjectToFollow((NiAVObject *)(v3));
        ((BSSoundHandle *)((uint8_t *)&handle))->Play();
        return Continue;
    }
    if ((FixedStrings_strImod == *(int64_t *)(arEventC + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(arEventC + 0x10)))->QLength(), v1 != 0)) {
        ImageSpaceModifierInstanceForm::Trigger(*(BSFixedString const *)((uint8_t *)(arEventC + 0x10)));
        return Continue;
    }
    if ((FixedStrings_strRimod == *(int64_t *)(arEventC + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(arEventC + 0x10)))->QLength(), v1 != 0)) {
        ImageSpaceModifierInstanceForm::Stop(*(BSFixedString const *)((uint8_t *)(arEventC + 0x10)));
    }
    return Continue;
}
}   // namespace ns_ActorMagicCaster_ProcessEvent

// @f4 0x140c54c30  game/magic/ActorMagicCaster.cpp:1474
namespace ns_ActorMagicCaster_GetCastingString {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* data;
};

extern BSFixedString FixedStrings_strMagicLeft;
extern BSFixedString FixedStrings_strMagicRight;
extern BSFixedString FixedStrings_strMagicOther;

class ActorMagicCaster
{
public:
    char pad00[0xf4];
    int castingSource;          // 0xf4

    // src: PC_PDB_2019 0x140c54c30
    bool GetCastingString(BSFixedString& arCastingString);
};

bool ActorMagicCaster::GetCastingString(BSFixedString& arCastingString)
{
    switch (castingSource)
    {
    case 0:
        arCastingString = FixedStrings_strMagicLeft;
        return true;
    case 1:
        arCastingString = FixedStrings_strMagicRight;
        return true;
    case 2:
        arCastingString = FixedStrings_strMagicOther;
        return true;
    }
    return false;
}
}   // namespace ns_ActorMagicCaster_GetCastingString

// @f4 0x140c54ca0  game/magic/ActorMagicCaster.cpp:628
namespace ns_ActorMagicCaster_CheckAttachCastingArt {
class TESRace;
class bhkWorld;
class TESObjectCELL;
class MagicItem;
class Actor;
class NiNode;
class TESObjectREFR;
class BGSArtObject;
class IOManager;
namespace MagicSystem {
enum CannotCastReason;
}
class NiNode : public NiAVObject {};
class MagicCaster {
public:
  virtual ~MagicCaster();
  virtual void Update(float afDelta);
  virtual void CastSpellImmediate(MagicItem *apSpell, bool abLoadCast,
                                  TESObjectREFR *apDesiredTarget,
                                  float afEffectivenessMult,
                                  bool abAdjustOnlyHostileEffectiveness,
                                  float afMagnitudeOverride, Actor *__formal);
  virtual MagicTarget *FindTouchTarget();
  virtual void RequestCastImpl();
  virtual bool StartChargeImpl();
  virtual void StartReadyImpl();
  virtual void StartCastImpl();
  virtual void FinishCastImpl();
  virtual void InterruptCastImpl(bool __formal);
  virtual void SpellCast(bool, unsigned int, MagicItem *);
  virtual bool CheckCast(MagicItem *, bool, float *,
                         MagicSystem::CannotCastReason *, bool);
  virtual TESObjectREFR *GetCasterStatsObject() const;
  virtual Actor *GetCasterAsActor() const;
  virtual TESObjectREFR *GetCasterObjectReference(Actor **appCasterActor) const;
  virtual NiNode *GetMagicNode();
  char castingState[0x48 - 8];
};
class CFilter {
public:
  unsigned short filterBits, group;
  CFilter(const CFilter &other);
};
class Actor {
public:
  char form[0xb8];
  TESObjectCELL *pParentCell;
  char actorState[0x3e8 - 0xc0];
  MagicItem *pSelectedSpell[4];
  char spellData[16];
  TESRace *pRace;
  CFilter GetCollisionFilter() const;
};
class IOTask {
public:
  virtual ~IOTask();
  char taskState[0x30 - 8];
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
};
class BGSArtObjectCloneTask : public IOTask {
public:
  char resources[0xc0 - 0x38];
  NiNode *spClone;
};
class IAnimationGraphManagerHolder {};
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
  char graphState[0x18];
};
struct RefAttachTechniqueInput {
  char attachData[0x18];
  int castingSource;
  TESObjectREFR* pObject;
  TESRace *pRace;
  bhkWorld *pHavokWorld;
  unsigned uiCollisionGroup;
  BSFixedString TechniqueSuffix;
};
struct CastingFlags {
  unsigned bits;
  bool Test(unsigned n) const { return ((bits >> n) & 1) != 0; }
  void Clear(unsigned n) { bits &= ~(1u << n); }
};
template <class T> struct NiPointer {
  T *ptr;
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  __forceinline NiPointer &operator=(T *next) {
    if (ptr != next) {
      T *previous = ptr;
      ptr = next;
      if (next)
        next->IncRefCount();
      if (previous && !_InterlockedDecrement(&previous->refCount))
        delete previous;
    }
    return *this;
  }
};
class ActorMagicCaster : public MagicCaster {
public:
  SimpleAnimationGraphManagerHolder graph;
  void *eventSink;
  RefAttachTechniqueInput CastingArtData;
  NiPointer<BGSArtObjectCloneTask> spCloneTask;
  Actor *pCasterActor;
  char handlers[0xe0 - 0xc0];
  BGSArtObject *pWaitingForCastingArt;
  char chargeState[12];
  int eCastingSource;
  CastingFlags uiFlags;
  void CheckAttachCastingArt();
};
extern IOManager *pIOManager_2;
extern BSFixedString FixedStrings_strMagicLeft, FixedStrings_strMagicRight, FixedStrings_strMagicOther;
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern bool MagicItem_IsLoaded(MagicItem *self) throw();
extern void SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(SimpleAnimationGraphManagerHolder *self) throw();
extern bool IOManager_TryCancelTask(IOManager *self, class IOTask *apTask,
                          void *apTaskOwner) throw();
extern void BGSArtObjectCloneTask_Create(void *arspCloneTask,
                          class BGSArtObject *apArtObject) throw();
extern bool BGSArtObjectCloneTask_PollAvailableState(BGSArtObjectCloneTask const *self) throw();
extern bool
SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask(SimpleAnimationGraphManagerHolder const *self) throw();
extern class BSFixedString &
BSFixedString_operator_assign(BSFixedString *self, class BSFixedString const &aRhs) throw();
extern void NiObjectNET_SetName(NiObjectNET *self,
                          class BSFixedString &&amName) throw();
extern bool SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject(SimpleAnimationGraphManagerHolder *self,
                          class NiAVObject &ar3DForInfo,
                          int aePriority) throw();
extern bool
SimpleAnimationGraphManagerHolder_IsAnimationLoadingComplete(SimpleAnimationGraphManagerHolder const *self) throw();
extern bool IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(IAnimationGraphManagerHolder *self,
                          class NiAVObject &arNodeToAnimate,
                          bool abMapBonesC) throw();
extern void BSAttachTechniques_AttachTechniqueInput_SetAttaching(void *self, class NiAVObject *apAttaching) throw();
extern void BSAttachTechniques_AttachTechniqueInput_SetRoot(void *self, class NiNode *apRoot) throw();
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();
extern void ActorMagicCaster_AttachCastingArt(ActorMagicCaster *self) throw();
extern void ActorMagicCaster_InterruptCastingAnimation(ActorMagicCaster *self) throw();

// src: PC_PDB_2019 0x140c54ca0
void ActorMagicCaster::CheckAttachCastingArt() {
  if (uiFlags.Test(3) || !pWaitingForCastingArt)
    return;
  MagicItem *spell = pCasterActor->pSelectedSpell[eCastingSource];
  if (spell) {
    if (!MagicItem_IsLoaded(spell))
      return;
    NiNode *root = GetMagicNode();
    if (!root)
      return;
    if (uiFlags.Test(2)) {
      SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(&graph);
      if (spCloneTask) {
        IOManager_TryCancelTask(pIOManager_2, spCloneTask, 0);
        spCloneTask = 0;
      }
      BGSArtObjectCloneTask_Create(&spCloneTask, pWaitingForCastingArt);
      uiFlags.Clear(2);
    }
    CastingArtData.castingSource = eCastingSource;
    CastingArtData.pRace = pCasterActor->pRace;
    if (!spCloneTask || !BGSArtObjectCloneTask_PollAvailableState(spCloneTask))
      return;
    if (!SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask(&graph)) {
      NiNode *clone = spCloneTask->spClone;
      if (clone)
        clone->IncRefCount();
      BSFixedString name;
      BSFixedString_ctor(&name);
      switch (eCastingSource) {
      case 0:
        BSFixedString_operator_assign(&name, FixedStrings_strMagicLeft);
        break;
      case 1:
        BSFixedString_operator_assign(&name, FixedStrings_strMagicRight);
        break;
      case 2:
        BSFixedString_operator_assign(&name, FixedStrings_strMagicOther);
        break;
      }
      NiObjectNET_SetName(clone, static_cast<BSFixedString &&>(name));
      bool attach = true;
      if (clone)
        attach = !SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject(&graph, *clone, IO_TASK_PRIORITY_CRITICAL);
      BSFixedString_dtor(&name);
      if (clone)
        clone->DecRefCount();
      if (!attach)
        return;
    } else {
      if (!SimpleAnimationGraphManagerHolder_IsAnimationLoadingComplete(&graph))
        return;
      NiNode *clone = spCloneTask->spClone;
      if (clone) {
        clone->IncRefCount();
        IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(&graph, *clone, true);
        clone->DecRefCount();
      }
    }
    NiNode *clone = spCloneTask->spClone;
    if (clone)
      clone->IncRefCount();
    BSAttachTechniques_AttachTechniqueInput_SetAttaching(&CastingArtData, clone);
    BSAttachTechniques_AttachTechniqueInput_SetRoot(&CastingArtData, root);
    CastingArtData.pHavokWorld = pCasterActor->pParentCell
                                     ? TESObjectCELL_GetbhkWorld(pCasterActor->pParentCell)
                                     : 0;
    CastingArtData.uiCollisionGroup = pCasterActor->GetCollisionFilter().group;
    ActorMagicCaster_AttachCastingArt(this);
    SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(&graph);
    pWaitingForCastingArt = 0;
    spCloneTask = 0;
    if (uiFlags.Test(5)) {
      ActorMagicCaster_InterruptCastingAnimation(this);
      uiFlags.Clear(5);
    }
    uiFlags.Clear(4);
    if (clone)
      clone->DecRefCount();
  } else {

    SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(&graph);
    pWaitingForCastingArt = 0;
    if (spCloneTask)
      IOManager_TryCancelTask(pIOManager_2, spCloneTask, 0);
    spCloneTask = 0;
  }
}
}   // namespace ns_ActorMagicCaster_CheckAttachCastingArt

// @f4 0x140c55060  game/ai/AIProcess.h:1380
namespace ns_ActorMagicCaster_lambda_fe35fb0f_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t ActorMagicCaster_lambda_fe35fb0f_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_ActorMagicCaster_lambda_fe35fb0f_operator_call

// @f4 0x140c55090  game/ai/AIProcess.h:1395
namespace ns_ActorMagicCaster_lambda_019470d1_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t ActorMagicCaster_lambda_019470d1_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_ActorMagicCaster_lambda_019470d1_operator_call

// @f4 0x140c550b0  game/magic/ActorMagicCaster.cpp:114
namespace ns_SourceActionMap_DoAction {
class TESFile;

enum DEFAULT_OBJECT : int; // src: PC_PDB_2019



// src: modding community default object manager layout
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    // src: reasoned name for the default object lookup
    TESForm* GetObject(DEFAULT_OBJECT object) const { return objects[static_cast<int>(object)]; }

private:
    TESForm* objects[394];
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

private:
    const char* data;
};

// src: PC_PDB_2019 0x14016a990
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        kRequired = 2 // src: reasoned name for the priority used by casting
    };

    struct Data
    {
        float value; // src: reasoned name for the scalar action argument
    };

    virtual ~ActionInput() throw();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw();

private:
    ACTIONPRIORITY priority;
    uint32_t sourceHandle;
    uint32_t targetHandle;
    BGSAction* action;
    Data data;
};

// src: RTTI
class ActionOutput
{
public:
    ActionOutput() throw() : result(0) {}

    int GetResult() const { return result; } // src: reasoned name for the action outcome

private:
    BSFixedString eventName;
    BSFixedString targetEventName;
    int result;
};

// src: PC_PDB_2019 0x140013c70
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw()
        : ActionInput(priority, source, action, target, data), actionState(_mm_setzero_si128())
    {
    }

    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;

private:
    __m128i actionState;
};

// src: PC_PDB_2019 0x140013d50
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw()
        : BGSActionData(priority, source, action, target, data),
          actionFlags(0), actionTime(0)
    {
    }

    virtual ~TESActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();

private:
    unsigned int actionFlags;
    unsigned int actionContext;
    unsigned int actionTime;
};

namespace SourceActionMap
{
    bool DoAction(TESObjectREFR* apCaster, DEFAULT_OBJECT aeAction);
}

// src: PC_PDB_2019 0x140c550b0
bool SourceActionMap::DoAction(TESObjectREFR* apCaster, DEFAULT_OBJECT aeAction)
{
    bool success = false;
    const BGSDefaultObjectManager& manager = BGSDefaultObjectManager::QInstance();
    BGSAction* action = static_cast<BGSAction*>(manager.GetObject(aeAction));
    if (action)
    {
        ActionInput::Data data = {0.0f};
        TESActionData actionData(ActionInput::kRequired, apCaster, action, 0, data);
        success = actionData.DoIt() && actionData.GetResult() == 0;
    }
    return success;
}
}   // namespace ns_SourceActionMap_DoAction

// @f4 0x140c55280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMagicCaster_lambda_0410d75b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorMagicCaster_lambda_0410d75b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorMagicCaster_lambda_0410d75b_operator_call

// @f4 0x140c55300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMagicCaster_lambda_07e7c2e4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorMagicCaster_lambda_07e7c2e4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorMagicCaster_lambda_07e7c2e4_operator_call

// @f4 0x140c55380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMagicCaster_lambda_30171d0c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorMagicCaster_lambda_30171d0c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorMagicCaster_lambda_30171d0c_operator_call

// @f4 0x140c55410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMagicCaster_lambda_98a307a3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMagicCaster_lambda_98a307a3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMagicCaster_lambda_98a307a3_operator_call

// @f4 0x140c55460  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMagicCaster_lambda_98a307a3_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c554e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMagicCaster_lambda_df640886_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorMagicCaster_lambda_df640886_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorMagicCaster_lambda_df640886_operator_call

// @f4 0x140c55500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMagicCaster_lambda_df640886_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorMagicCaster_lambda_df640886_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_ActorMagicCaster_lambda_df640886_helper_func_cdecl

// @f4 0x140c55550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMagicCaster_lambda_631f4358_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMagicCaster_lambda_631f4358_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMagicCaster_lambda_631f4358_operator_call

// @f4 0x140c555a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMagicCaster_lambda_631f4358_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMagicCaster_lambda_631f4358_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMagicCaster_lambda_631f4358_helper_func_cdecl

// @f4 0x140c55660  game/ai/AIProcess.h:1441
namespace ns_ActorMagicCaster_lambda_d762b856_operator_call {
// src: modding community (LocalTESForm, formType at 0x1A)
struct LocalTESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, LocalTESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t ActorMagicCaster_lambda_d762b856_operator_call(const FormTypeFilter* filter, LocalTESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ActorMagicCaster_lambda_d762b856_operator_call

// @f4 0x140c556a0  game/ai/AIProcess.h:1453
namespace ns_ActorMagicCaster_lambda_2c86464a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ActorMagicCaster_lambda_2c86464a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ActorMagicCaster_lambda_2c86464a_operator_call

// @f4 0x140c556e0  game/ai/AIProcess.h:1441
namespace ns_ActorMagicCaster_lambda_321ee459_operator_call {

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

uint32_t ActorMagicCaster_lambda_321ee459_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ActorMagicCaster_lambda_321ee459_operator_call

// @f4 0x140c55730  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorWardHealthChannel {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_ActorWardHealthChannel(ObjectPointerArray* array, ReferencedObject* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ActorWardHealthChannel

// @f4 0x140c55810  bscore/bstarrayalg.h:197
namespace ns_Find_MagicSystem_CastingSource_ArrayEqualFunctor {
struct SearchValue
{
    uint32_t value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint32_t count;
};

int Find_MagicSystem_CastingSource_ArrayEqualFunctor(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        uint32_t* entries;
        if (arArray->unknown000 & 0x80000000)
            entries = (uint32_t*)&arArray->data;
        else
            entries = (uint32_t*)arArray->data;
        if (entries[aiStartIndex] == arValue->value)
            result = aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_MagicSystem_CastingSource_ArrayEqualFunctor

// @f4 0x140c55870  bscore/bstarrayalg.h:220
namespace ns_Find_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator(SearchArray* arArray, const uint32_t& arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (arArray->flags & 0x80000000u)
            entries = arArray->localEntries;
        else
            entries = arArray->heapEntries;
        if (entries[i] == arValue)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator

// @f4 0x140c558d0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ClearControllerEnchantmentEffectsVisitor {
// Gamebryo's RTTI record: the class name and the base class's record.
struct NiRTTI {
    const char* name;       // +0x00
    const NiRTTI* base;     // +0x08
};

// The RTTI record every element is tested against.
extern NiRTTI ReferenceEffect_ms_RTTI;

// One element of the array: an object with a vtable whose third virtual returns its RTTI.
class Entry {
public:
    virtual ~Entry();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI();    // vtable + 0x10

    void* unk08;      // +0x08
    void* unk10;      // +0x10
    void* pCell;      // +0x18
    void* unk20;      // +0x20
    void* unk28;      // +0x28
    void* unk30;      // +0x30
};

// BSTArray<Entry*>: the heap block followed by the shared element count.
class EntryArray {
public:
    Entry** begin() const { return base.size == 0 ? 0 : (Entry**)allocator.data; }
    Entry** end() const { return base.size == 0 ? 0 : (Entry**)allocator.data + base.size; }

    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

int BSTArray_ForEach_ClearControllerEnchantmentEffectsVisitor(EntryArray* array, void** functor)
{
    Entry** it = array->begin();
    Entry** last = array->end();
    while (it != last) {
        Entry* entry = *it;
        if (!entry) {
            ++it;
            continue;
        }
        const NiRTTI* rtti = entry->GetRTTI();
        if (!rtti) {
            ++it;
            continue;
        }
        do {
            if (rtti == &ReferenceEffect_ms_RTTI) {
                if (entry->unk30 == *functor)
                    entry->unk30 = 0;
                break;
            }
            rtti = rtti->base;
        } while (rtti);
        ++it;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ClearControllerEnchantmentEffectsVisitor

// @f4 0x140c559f0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSArtObject {
class BGSArtObject : public TESForm
{
public:
	virtual ~BGSArtObject();
};

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_BGSArtObject(void* a_stream, BGSArtObject** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<BGSArtObject*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSArtObject

// @f4 0x140c55a70  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorWardHealthChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class ActorWardHealthChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorWardHealthChannel_ctor

// @f4 0x140c55ad0  bscore/BSTArray.inl:43
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_ctor

// @f4 0x140c55b00  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_MagicSystem_CastingSource_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_MagicSystem_CastingSource_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_MagicSystem_CastingSource_1_ctor

// @f4 0x140c55b90  bsanimation/BSAnimationGraphChannel.h:33
namespace ns_BSAnimationGraphChannel_ctor {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aRhs);

    const char* pData;   // 0x0
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 0x0
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted
{
public:
    BSAnimationGraphChannel(const BSFixedString& arChannelName);
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(const bool) = 0;
    virtual void ResetImpl() = 0;

    const BSFixedString ChannelName;   // 0x10
    unsigned int iValue;               // 0x18
};

// src: PC_PDB_2019 0x140c55b90
BSAnimationGraphChannel::BSAnimationGraphChannel(const BSFixedString& arChannelName)
    : ChannelName(arChannelName), iValue(0)
{
}
}   // namespace ns_BSAnimationGraphChannel_ctor

// @f4 0x140c55be0  shared/misc/BGSAttachTechniques.h:41
namespace ns_RefAttachTechniqueInput_ctor {
// The vtable of the technique input.  src: RTTI (??_7RefAttachTechniqueInput@@6B@)
extern "C" char RefAttachTechniqueInput_vftable[];

// Constructs a fixed string object in place.  src: reasoned name
extern "C" void BSFixedString_ctor(void* string);

// A technique input object built around a fixed string.  src: reasoned name
class NiNode;
class NiAVObject;
class TESObjectREFR;
class TESRace;
class bhkWorld;
struct RefAttachTechniqueInput {
    void* vtable;       // +0x00
    NiNode* link08;       // +0x08
    NiAVObject* link10;       // +0x10
    uint32_t value18;   // +0x18
    uint32_t pad1c;     // +0x1c
    TESObjectREFR* link20;       // +0x20
    TESRace* link28;       // +0x28
    bhkWorld* link30;       // +0x30
    uint32_t value38;   // +0x38
    uint32_t pad3c;     // +0x3c
    void* name;         // +0x40
};

// Initialises the input object and its fixed string.  src: reasoned name
RefAttachTechniqueInput* BuildTechniqueInput(RefAttachTechniqueInput* self)
{
    self->link08 = NULL;
    self->link10 = NULL;
    self->value18 = 0;
    self->vtable = RefAttachTechniqueInput_vftable;
    self->link20 = NULL;
    self->link28 = NULL;
    self->link30 = NULL;
    self->value38 = 0;
    BSFixedString_ctor(&self->name);
    return self;
}
}   // namespace ns_RefAttachTechniqueInput_ctor

// @f4 0x140c55c30  game/magic/ActorMagicCaster.cpp:232
namespace ns_ReticuleController_ctor {
void BSTArrayBase_ctor(BSTArrayBase* array);

// A small container with an embedded array subobject at +0x10.
// src: reasoned name (container with an embedded array subobject)
struct Target {
    int32_t field00;
    uint64_t unk08;
    BSTArrayBase array10;
    void* ptr18;

    Target();
};

Target::Target() {
    field00 = 0x80000000;
    BSTArrayBase_ctor(&array10);
    ptr18 = nullptr;
}
}   // namespace ns_ReticuleController_ctor

// @f4 0x140c55c80  bscore/BSTArray.inl:155
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_dtor

// @f4 0x140c55cc0
namespace ns_BSTSmallArray_MagicSystem_CastingSource_1_dtor {
// Small-buffer array block: one item inline (flag bit 31 set) or a heap block.
struct SmallArrayAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void* heapData;
        uint64_t localData;
    };  // 0x08

    void* data() { return (capacityAndFlags & 0x80000000) ? &localData : heapData; }
};

// BSTSmallArray: the block, then the element count.
struct SmallArray : SmallArrayAllocator, BSTArrayBase
{
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);

// Destructor body: frees the block if there is one, then tears down the count.
void BSTSmallArray_MagicSystem_CastingSource_1_dtor(SmallArray* array)
{
    if (array->data())
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTSmallArray_MagicSystem_CastingSource_1_dtor

// @f4 0x140c55d40  game/magic/MagicUtilities.h:94
namespace ns_MagicItemDataCollector_dtor {
// src: RTTI (MagicItemDataCollector : MagicItemTraversalFunctor). Destructor: frees the collected-data array, then
// the base part (vtable only).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

// src: RTTI (MagicItemTraversalFunctor)
class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}

    char unk08[0x10 - 0x08];
};

struct DataArray
{
    ~DataArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: RTTI (MagicItemDataCollector)
class MagicItemDataCollector : public MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemDataCollector();

    DataArray data;   // 10
};

MagicItemDataCollector::~MagicItemDataCollector()
{
}
}   // namespace ns_MagicItemDataCollector_dtor

// @f4 0x140c55da0
// src: reasoned name. A part embedded at +0x40 that is handled first.
class EmbeddedPart330 {
public:
    void BSFixedString_dtor();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwner330 {
public:
    void BSAttachTechniques_AttachTechniqueInput_dtor();  // handles the object itself
    void RefAttachTechniqueInput_dtor();

    char unk000[0x40];
    EmbeddedPart330 part;  // 330
};

// Handles the part at +0x40, then the object.
void PartOwner330::RefAttachTechniqueInput_dtor()
{
    part.BSFixedString_dtor();
    BSAttachTechniques_AttachTechniqueInput_dtor();
}

// @f4 0x140c55dc0
namespace ns_ReticuleController_dtor {
struct ReticuleController
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(ReticuleController* object);
void BSTArrayBase_dtor(uint32_t* value);

void ReticuleController_dtor(ReticuleController* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_ReticuleController_dtor

// @f4 0x140c55e70  game/magic/ActorMagicCaster.cpp:208
namespace ns_ClearControllerEnchantmentEffectsVisitor_operator_call {
struct EventNode {
    void* unk00;
    EventNode* next;
};

extern EventNode ReferenceEffect_ms_RTTI;

class GameEvent {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual EventNode* GetChain();

    uint8_t unk08[0x28];
    void* owner;
};

struct OwnerSink {
    uint32_t ClearControllerEnchantmentEffectsVisitor_operator_call(GameEvent* event);

    void* owner;
};

// Clears the event owner when the event chain contains the watched node.
uint32_t OwnerSink::ClearControllerEnchantmentEffectsVisitor_operator_call(GameEvent* apEffect) {
    if (apEffect) {
        for (EventNode* node = apEffect->GetChain(); node; node = node->next) {
            if (node == &ReferenceEffect_ms_RTTI) {
                if (apEffect->owner != owner) {
                    return BSContainer::Continue;
                }
                apEffect->owner = 0;
                return BSContainer::Continue;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ClearControllerEnchantmentEffectsVisitor_operator_call

// @f4 0x140c55ee0
namespace ns_ActorMagicCaster_vector_deleting_dtor {
struct ActorMagicCasterPrimaryBase {
    virtual ~ActorMagicCasterPrimaryBase();
    char pad[0x40];
};

struct ActorMagicCasterSecondaryBase {
    virtual ~ActorMagicCasterSecondaryBase();
};

class ActorMagicCaster : public ActorMagicCasterPrimaryBase, public ActorMagicCasterSecondaryBase {
public:
    // src: RTTI 0x140c55ee0
    virtual ~ActorMagicCaster();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ActorMagicCaster>();
}   // namespace ns_ActorMagicCaster_vector_deleting_dtor

// @f4 0x140c55eec
namespace ns_ActorMagicCaster_vector_deleting_dtor_2 {
class MagicItem;
class TESObjectREFR;
class BSAnimationGraphManager;
struct BSAnimationGraphEvent;

// src: RTTI ActorMagicCaster primary base and animation holder.
// Only their combined extent before the event sink is known.
// src: reasoned member names from casting, targeting and animation operations.
class CasterAndAnimationState
{
public:
    virtual ~CasterAndAnimationState();

    MagicItem* currentSpell;
    TESObjectREFR* desiredTarget;
    NiPoint3 targetLocation;
    unsigned int castingState;
    float castingTimer;
    float currentSpellCost;
    float magnitudeOverride;
    float nextTargetUpdate;
    void* castingSounds;
    void* castingArt;
    BSAnimationGraphManager* graphManager;
    void* animationChannels;
    unsigned int graphFlags;
    unsigned int castingFlags;
};

static_assert(sizeof(CasterAndAnimationState) == 0x60, "Event sink offset");

// src: PC_PDB_2019 0x140c55eec (unverified function name conflicts with RTTI)
// src: RTTI ActorMagicCaster secondary deleting destructor
class ActorMagicCaster : public CasterAndAnimationState, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ActorMagicCaster();
};

// The event sink shares the complete object's virtual destructor.
ActorMagicCaster::~ActorMagicCaster()
{
}
}   // namespace ns_ActorMagicCaster_vector_deleting_dtor_2

// @f4 0x140c55f00
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWardHealthChannel {
// src: PC_PDB_2019 0x140c55f00
// Byte-identical twin of the verified 0x140de6cc0 (scalar deleting destructor
// of BSAnimationGraphChannel). Body transcribed from the target disassembly.

class BSFixedString
{
public:
    ~BSFixedString() throw();
};

class MemoryManager
{
public:
    void Deallocate(void* pData, bool align) throw();
protected:
    static void UpdateInitState(char* pData, unsigned int* pState) throw();
    friend void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWardHealthChannel(void*, unsigned int);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern "C" char BSAnimationGraphChannel_vftable[];   // ??_7BSAnimationGraphChannel@@6B@

// src: PC_PDB_2019 0x140c55f00
void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWardHealthChannel(void* p, unsigned int flags)
{
    void** self = (void**)p;
    *self = BSAnimationGraphChannel_vftable;
    ((BSFixedString*)((char*)p + 0x10))->~BSFixedString();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    return p;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWardHealthChannel

// @f4 0x140c55f70
namespace ns_ActorMagicCaster_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ActorMagicCaster;

void ActorMagicCaster_dtor(ActorMagicCaster* object);  // ActorMagicCaster's destructor

// src: RTTI (slot 0 of ActorMagicCaster's vtable, .?AVActorMagicCaster@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorMagicCaster* object, unsigned int flags)
{
    ActorMagicCaster_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorMagicCaster_scalar_deleting_dtor

// @f4 0x140c55fd0
namespace ns_BSAttachTechniques_AttachTechniqueInput_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAttachTechniques {
    struct AttachTechniqueInput;
}

void BSAttachTechniques_AttachTechniqueInput_dtor(BSAttachTechniques::AttachTechniqueInput* object);  // BSAttachTechniques::AttachTechniqueInput's destructor

// src: RTTI (slot 0 of BSAttachTechniques::AttachTechniqueInput's vtable, .?AUAttachTechniqueInput@BSAttachTechniques@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAttachTechniques::AttachTechniqueInput* object, unsigned int flags)
{
    BSAttachTechniques_AttachTechniqueInput_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_scalar_deleting_dtor

// @f4 0x140c56030
namespace ns_BSAnimationGraphChannel_scalar_deleting_dtor {
struct BSAnimationGraphChannel;

struct BSAnimationGraphChannel
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* BSAnimationGraphChannel_scalar_deleting_dtor(BSAnimationGraphChannel* apArg1, int apArg2)
{
    apArg1->m0 = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(&apArg1->m10, apArg2);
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
}   // namespace ns_BSAnimationGraphChannel_scalar_deleting_dtor

// @f4 0x140c560a0
namespace ns_MagicItemDataCollector_scalar_deleting_dtor {
struct MagicItemDataCollector;

struct MagicItemDataCollector
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* ProjectileEffectList_pBuffer; // +0x10
    uint8_t pad18[0x8];
    int ProjectileEffectList_iSize; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MagicItemTraversalFunctor_vftable[];
extern unsigned char MagicItemDataCollector_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* MagicItemDataCollector_scalar_deleting_dtor(MagicItemDataCollector* apArg1, int apArg2)
{
    apArg1->m0 = MagicItemDataCollector_vftable;
    if ((&apArg1->ProjectileEffectList_pBuffer)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ProjectileEffectList_pBuffer, apArg2);
        apArg1->ProjectileEffectList_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ProjectileEffectList_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->ProjectileEffectList_pBuffer);
    apArg1->m0 = MagicItemTraversalFunctor_vftable;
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
}   // namespace ns_MagicItemDataCollector_scalar_deleting_dtor

// @f4 0x140c56140
namespace ns_RefAttachTechniqueInput_scalar_deleting_dtor {
struct RefAttachTechniqueInput;

struct RefAttachTechniqueInput
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);
void* BSAttachTechniques_AttachTechniqueInput_dtor(void*);

void* RefAttachTechniqueInput_scalar_deleting_dtor(RefAttachTechniqueInput* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m40, apArg2);
    BSAttachTechniques_AttachTechniqueInput_dtor(apArg1);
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
}   // namespace ns_RefAttachTechniqueInput_scalar_deleting_dtor

// @f4 0x140c561c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140c561c0 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140c561c0::BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add

// @f4 0x140c56240  game/magic/ActorMagicCaster.cpp:238
namespace ns_ReticuleController_Add {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }
    uint32_t* GetData() throw() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct ReticuleController : public BSTSmallArrayHeapAllocator<4>
{
    BSTArrayBase base;          // 0x10

    void ReticuleController_Add(uint32_t value);
};

void ReticuleController::ReticuleController_Add(uint32_t aeNewSource)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
        if (((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[i] == aeNewSource)
            found = i;
    if (found >= base.size)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(uint32_t));
        if (index != 0xffffffff)
        {
            uint32_t* p = &((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[index];
            if (p)
                *p = aeNewSource;
        }
    }
}
}   // namespace ns_ReticuleController_Add

// @f4 0x140c562f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140c56330  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MagicSystem {
// The allocator functor's vtable for a four-element small array.
// src: RTTI (??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$03@@@@6B@)
extern "C" char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];

// The small-array allocator: a capacity-and-flags word, a count and the heap block.
struct SmallArrayAllocator {
    uint32_t capacityAndFlags;  // +0x00
    uint32_t size;              // +0x04
    void* data;                 // +0x08
};

// The small array: the allocator followed by the shared array base.  src: reasoned name
struct SmallArray {
    SmallArrayAllocator allocator;  // +0x00
    BSTArrayBase base;              // +0x10
};

// The stack allocator functor handed to the array.  src: reasoned name
struct AllocatorFunctor {
    void* vtable;     // +0x00
    void* allocator;  // +0x08
};

// Appends one four-byte element and returns its index, or -1 when the array is full.
uint32_t BSTArray_AddUninitialized_MagicSystem(SmallArray* self)
{
    uint32_t capacity = self->allocator.capacityAndFlags;

    AllocatorFunctor functor;
    functor.allocator = self;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable;

    return self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity & 0x7fffffff, 4);
}
}   // namespace ns_BSTArray_AddUninitialized_MagicSystem

// @f4 0x140c56370  game/magic/ActorMagicCaster.cpp:265
struct TimedInlineWordArray {
  uint32_t capacityFlags;
  union Storage {
    const uint32_t *heap;
    uint32_t inlineValues[2];
  } storage;
  BSTArrayBase elements;
  uint64_t nextTick;
  const uint32_t *Data() const {
    return capacityFlags & 0x80000000 ? storage.inlineValues : storage.heap;
  }
};
// src: reasoned — accepts a matching first key at most once per 200 system
// ticks.
bool AcceptTimedFirstKey(TimedInlineWordArray *object, uint32_t key) {
  if (object->elements.size && object->Data()[0] == key &&
      GetTickCount64() >= object->nextTick) {
    object->nextTick = GetTickCount64() + 200;
    return true;
  }
  return false;
}

// @f4 0x140c563c0  bscore/BSTArray.inl:1188
// BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c563c0 {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140c563c0 {
    void BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear(bool a_freeMemory);

    SmallArrayAllocator_140c563c0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140c563c0::BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}

// @f4 0x140c56410  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MagicSystem {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_MagicSystem()
{
}
}   // namespace ns_BSTArray_DestructItems_MagicSystem

// @f4 0x140c56420  bsshader/BSLight.h:240
class NiLight;


// src: PC_PDB_2019 0x140c56420
NiLight* BSLight::GetLight() const
{
    return spLight;
}

// @f4 0x140c56430  game/magic/ActorMagicCaster.h:140
namespace ns_ActorMagicCaster_IsFlagSet {
class ActorMagicCaster
{
public:
    bool IsFlagSet(unsigned int auiFlag) const;

    char pad00[0xF8];
    unsigned int uiFlags;   // 0xF8
};

// src: PC_PDB_2019 0x140c56430
bool ActorMagicCaster::IsFlagSet(unsigned int auiFlag) const
{
    return (uiFlags & auiFlag) != 0;
}
}   // namespace ns_ActorMagicCaster_IsFlagSet

// @f4 0x140c56440  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsKindOf_ActorMagicCaster {

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const;
};

// src: PC_PDB_2019 0x140c56440
bool BSTempEffect::IsKindOf(const NiRTTI* pkRTTI) const
{
    for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->m_pkBaseRTTI) {
        if (pkTmp == pkRTTI) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSTempEffect_IsKindOf_ActorMagicCaster

// @f4 0x140c56480  shared/tempeffects/BSTempEffect.h:121

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    static bool IsKindOf(const NiRTTI* pkRTTI, const BSTempEffect* pkObject);
};

// src: PC_PDB_2019 0x140c56480
bool BSTempEffect::IsKindOf(const NiRTTI* pkRTTI, const BSTempEffect* pkObject)
{
    if (pkObject) {
        for (const NiRTTI* pkCurrent = pkObject->GetRTTI(); pkCurrent; pkCurrent = pkCurrent->m_pkBaseRTTI) {
            if (pkCurrent == pkRTTI) {
                return true;
            }
        }
    }
    return false;
}

// @f4 0x140c564c0  game/magic/ActorMagicCaster.cpp:280
namespace ns_ReticuleController_LoadGame {
class BGSLoadGameBuffer;
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
bool BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize(void*, uint32_t);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void ReticuleController_LoadGame(void* pThis, BGSLoadGameBuffer* apLoadGameBuffer) {
    char* self = (char*)pThis;
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize(self, count);

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t* arr = (*(uint32_t*)self & 0x80000000) ? (uint32_t*)(self + 8) : *(uint32_t**)(self + 8);
        uint32_t val;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &val, 4, 4);
        arr[i] = val;
    }
}
}   // namespace ns_ReticuleController_LoadGame

// @f4 0x140c56550  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_MagicSystem {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_140c56550 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void BSTArray_MoveItems_MagicSystem(Array_140c56550* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, aiDestIndex, aiSrcIndex, aiCount, 4);
}
}   // namespace ns_BSTArray_MoveItems_MagicSystem

// @f4 0x140c56590  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWardHealthChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorWardHealthChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWardHealthChannel(Object* object, uint8_t abAllowEventQueuesC)
{
    float result;
    ActorWardHealthChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->unknown020, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWardHealthChannel

// @f4 0x140c56710  bscore/BSTArray.inl:1040
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Remove {
extern "C" void BSTArrayBase_MoveItems(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Cls_140c56710 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t size;
};

extern "C" void BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Remove(Cls_140c56710* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t size = self->size;
    if (aiHowMany == size) {
        void* data;
        if (self->flags & 0x80000000U) {
            data = &self->unk08;
        } else {
            data = *reinterpret_cast<void**>(&self->unk08);
        }
        if (data != nullptr) {
            self->size = 0;
        }
        return;
    }
    uint32_t remaining = size - aiIndex - aiHowMany;
    void* data;
    if (self->flags & 0x80000000U) {
        data = &self->unk08;
    } else {
        data = *reinterpret_cast<void**>(&self->unk08);
    }
    BSTArrayBase_MoveItems(&self->size, data, aiIndex, aiIndex + aiHowMany, remaining, 4);
    self->size -= aiHowMany;
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Remove

// @f4 0x140c56800  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorWardHealthChannel {
class Actor;

class ActorWardHealthChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorWardHealthChannel(BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorWardHealthChannel

// @f4 0x140c56810  game/magic/ActorMagicCaster.cpp:274
namespace ns_ReticuleController_SaveGame {
// src: PC_PDB_2019 (BGSSaveGameBuffer, 24 bytes: the buffer at 0x8, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(unsigned int auiValue) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* Buffer;                      // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;          // 0x10
    unsigned int iBufferPosition;      // 0x14
};

namespace
{
    // src: PC_PDB_2019 (ReticuleController: a small array of form ids (local storage while bit 31 of the capacity is set))
    class ReticuleController
    {
    public:
        void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

        // The id count; a controller that was never created has none.
        unsigned int QSize() const { return this ? uiSize : 0; }

        unsigned int uiCapacityAndFlags;   // 0x00
        unsigned int uiPad04;
        unsigned int* pHeapData;           // 0x08
        unsigned int uiSize;               // 0x10
    };

    // Saves the controller's form ids: their count, then each one.
    // src: PC_PDB_2019 0x140c56810
    void ReticuleController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
    {
        const unsigned int uiCount = QSize();
        apSaveGameBuffer->SaveVariableSizedValue(uiCount);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            const unsigned int* pIds = (uiCapacityAndFlags & 0x80000000) ? reinterpret_cast<const unsigned int*>(&pHeapData) : pHeapData;
            const unsigned int uiFormID = pIds[i];
            apSaveGameBuffer->SaveData(uiFormID);
        }
    }
}
}   // namespace ns_ReticuleController_SaveGame

// @f4 0x140c56920  bsmain/BSAttachTechniques.h:54
namespace ns_BSAttachTechniques_AttachTechniqueInput_SetRoot {


namespace BSAttachTechniques {
struct AttachTechniqueInput
{
    void SetRoot(NiNode* apRoot);

    char pad00[0x8];
    NiPointer<NiNode> spRoot;   // 0x8
};
}

// The first count and the last are those of a temporary pointer to the new root.
// src: PC_PDB_2019 0x140c56920
void BSAttachTechniques::AttachTechniqueInput::SetRoot(NiNode* apRoot)
{
    if (apRoot) {
        apRoot->IncRefCount();
    }
    spRoot = apRoot;
    if (apRoot) {
        apRoot->DecRefCount();
    }
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_SetRoot

// @f4 0x140c56980  bscore/BSTArray.inl:380
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize {
struct MagicSystem_CastingSource;  // MagicSystem::CastingSource

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>
struct MagicSystem_CastingSourceArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool MagicSystem_CastingSourceArraySmall4::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = Allocate(aiNewSize, 4  /* sizeof(MagicSystem::CastingSource) */);
            } else {
                result = Reallocate(aiNewSize, size, 0, 0, 4  /* sizeof(MagicSystem::CastingSource) */);
            }
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize

// @f4 0x140c56a30  shared/magic/MagicItem.h:387
namespace ns_MagicItem_UsesProjectile {
namespace MagicSystem {
enum Delivery { SELF, TOUCH, AIMED, TARGET_ACTOR, TARGET_LOCATION, DELIVERY_COUNT };
}

class MagicItem
{
public:
    // Slot 107.
    MagicSystem::Delivery GetDelivery() const { return (*reinterpret_cast<MagicSystem::Delivery (***)(const MagicItem*)>(const_cast<MagicItem*>(this)))[107](this); }
    bool UsesProjectile() const;
};

// src: PC_PDB_2019 0x140c56a30
bool MagicItem::UsesProjectile() const
{
    return GetDelivery() == MagicSystem::AIMED;
}
}   // namespace ns_MagicItem_UsesProjectile

// @f4 0x142a944c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster

// @f4 0x142a944f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorMagicCaster()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a94500  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a94550  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster

// @f4 0x142a94560  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster

// @f4 0x142a94570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster

// @f4 0x142a94580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster

// @f4 0x142a94590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster

// @f4 0x142a945a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster

// @f4 0x142a945b0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster {
void atexit_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster

// @f4 0x142a945c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorMagicCaster {
extern float DEG_1_ActorMagicCaster;
extern float real_41700000;
extern float DEG_15_ActorMagicCaster;

void init_DEG_15_ActorMagicCaster()
{
	DEG_15_ActorMagicCaster = real_41700000 * DEG_1_ActorMagicCaster;
}
}   // namespace ns_init_DEG_15_ActorMagicCaster

// @f4 0x142a945e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ActorMagicCaster {
extern float DEG_TO_RAD_ActorMagicCaster;
extern float DEG_1_ActorMagicCaster;

void init_DEG_1_ActorMagicCaster()
{
    DEG_1_ActorMagicCaster = DEG_TO_RAD_ActorMagicCaster;
}
}   // namespace ns_init_DEG_1_ActorMagicCaster

// @f4 0x142a94600  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorMagicCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorMagicCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorMagicCaster, 0);
}

// @f4 0x142a94610  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorMagicCaster {
extern float fHk2BSScaleSC_ActorMagicCaster;
extern float fBS2HkScaleSC_ActorMagicCaster;

float init_bhkConvert_fBS2HkScaleSC_ActorMagicCaster()
{
    fBS2HkScaleSC_ActorMagicCaster = 1.0f / fHk2BSScaleSC_ActorMagicCaster;
    return 1.0f / fHk2BSScaleSC_ActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorMagicCaster

// @f4 0x142a94630  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorMagicCaster {
extern float DEG_15_ActorMagicCaster;
extern float fMaxAngleToConsiderForwardC_ActorMagicCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorMagicCaster()
{
    fMaxAngleToConsiderForwardC_ActorMagicCaster = DEG_15_ActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorMagicCaster

// @f4 0x142a94650  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMagicCaster {
extern float DEG_15_ActorMagicCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMagicCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMagicCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMagicCaster = DEG_15_ActorMagicCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMagicCaster

// @f4 0x142a94670  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ActorMagicCaster {
extern float DEG_1_ActorMagicCaster;
extern float fSmallAngleS_ActorMagicCaster;

void init_Movement_Constants_fSmallAngleS_ActorMagicCaster()
{
    fSmallAngleS_ActorMagicCaster = DEG_1_ActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorMagicCaster

// @f4 0x142a94690  bspathfinding/MovementDefines.h:208
extern float DEG_1_ActorMagicCaster;
extern float fSmallAngleSpeedS_ActorMagicCaster;

void init_Movement_Constants_fSmallAngleSpeedS_ActorMagicCaster()
{
    fSmallAngleSpeedS_ActorMagicCaster = DEG_1_ActorMagicCaster;
}

// @f4 0x142a946b0  game/magic/ActorMagicCaster.cpp:297
namespace ns_init_reticuleController {
extern unsigned char reticuleController_DataA_iSize[];
extern void* reticuleController_uiNextUpdate;
void BSTArrayBase_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_reticuleController();

void init_reticuleController()
{
    BSTArrayBase_ctor(reticuleController_DataA_iSize);
    reticuleController_uiNextUpdate = 0;
    atexit_atonexit(atexit_reticuleController);
}
}   // namespace ns_init_reticuleController

// @f4 0x142a946e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorMagicCaster {
extern float fBS2HkScaleSC_ActorMagicCaster;
extern float vBS2HkScaleSC_ActorMagicCaster;
extern float vBS2HkScaleSC_m128_f32_1_ActorMagicCaster;
extern float vBS2HkScaleSC_m128_f32_2_ActorMagicCaster;

// src: reasoned name (static initializer: fills a uniform three-component value from a scalar)
void InitUniformVector()
{
    vBS2HkScaleSC_ActorMagicCaster = fBS2HkScaleSC_ActorMagicCaster;
    vBS2HkScaleSC_m128_f32_1_ActorMagicCaster = fBS2HkScaleSC_ActorMagicCaster;
    vBS2HkScaleSC_m128_f32_2_ActorMagicCaster = fBS2HkScaleSC_ActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorMagicCaster

// @f4 0x142a94710  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorMagicCaster {
extern float fHk2BSScaleSC_ActorMagicCaster;
extern float vHk2BSScaleSC_ActorMagicCaster;
extern float vHk2BSScaleSC_m128_f32_1_ActorMagicCaster;
extern float vHk2BSScaleSC_m128_f32_2_ActorMagicCaster;

void init_bhkConvert_vHk2BSScaleSC_ActorMagicCaster()
{
	vHk2BSScaleSC_ActorMagicCaster = fHk2BSScaleSC_ActorMagicCaster;
	vHk2BSScaleSC_m128_f32_1_ActorMagicCaster = fHk2BSScaleSC_ActorMagicCaster;
	vHk2BSScaleSC_m128_f32_2_ActorMagicCaster = fHk2BSScaleSC_ActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorMagicCaster

// @f4 0x142bd4850
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMagicCaster

// @f4 0x142bd48b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMagicCaster

// @f4 0x142bd48c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorMagicCaster

// @f4 0x142bd48d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMagicCaster

// @f4 0x142bd48e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMagicCaster

// @f4 0x142bd48f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorMagicCaster

// @f4 0x142bd4900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMagicCaster

// @f4 0x142bd4910
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_ActorMagicCaster;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_ActorMagicCaster); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ActorMagicCaster

// @f4 0x142bd4920
namespace ns_atexit_reticuleController {
extern uint32_t reticuleController;
extern uint64_t reticuleController_DataA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t reticuleController_DataA_iSize;

void BSTArray_DestructItems_MagicSystem(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_reticuleController()
{
    if ((reticuleController & 0x80000000u) != 0 || reticuleController_DataA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_DestructItems_MagicSystem(&reticuleController, 0, reticuleController_DataA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&reticuleController);
        reticuleController_DataA_iSize = 0;
    }
    BSTArrayBase_dtor(&reticuleController_DataA_iSize);
}
}   // namespace ns_atexit_reticuleController
