// Functions of shared/tesforms/character/TESActorBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/Collector.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "SEX.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "OBJ_REFR.h"
#include "IMovementState.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/Form.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BipedAnim.h"
#include "types/BGSSaveLoadReferencesMap.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "enums/BSContainer.h"

// @f4 0x1405a24c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorBase_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESActorBase_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESActorBase_lambda_3917b636_operator_call

// @f4 0x1405a2510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBase_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESActorBase_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESActorBase_lambda_4b841932_operator_call

// @f4 0x1405a2560  shared/tesforms/character/TESActorBase.cpp:45

// A non-player character form: form type at 0x1a, base data flags at 0x70.  src: modding community (F4SE TESNPC)
class TESNPC {
public:
    SEX GetSex();

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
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
    uint8_t actorBaseFlags;
};

// Female (1) or male (0) for an NPC form (type 0x2d), else none.  src: modding community (F4SE 0.6.23)
SEX TESNPC::GetSex()
{
    if (formType == 0x2D) {
        return static_cast<SEX>(actorBaseFlags & 1);
    }
    return SEX_NONE;
}

// @f4 0x1405a2580  shared/tesforms/character/TESActorBase.cpp:56
// Reasoned: a form of type 0x2D whose flag bit 4 (at 0x70) is set.
struct TESActorBase_IsAutoCalc_Form
{
    bool TESActorBase_IsAutoCalc() const;

    uint8_t  unk00[0x1a];
    uint8_t  formType; // 0x1a
    uint8_t  unk1B[0x55];
    uint32_t unk70Low : 4; // 0x70
    uint32_t flag4 : 1;
    uint32_t unk70High : 27;
    bool IsFlag4() const { return (bool)flag4; }
};

bool TESActorBase_IsAutoCalc_Form::TESActorBase_IsAutoCalc() const
{
    if (formType == 0x2D && IsFlag4())
        return true;
    return false;
}

// @f4 0x1405a25a0  shared/tesforms/character/TESActorBase.cpp:64
extern "C" {
    extern void TESActorBaseData_SetFlagBit(void* rcx, int32_t rdx, uint8_t r8, uint8_t r9);
}

struct TESActorBase_SetAutoCalc_Object
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
};

extern "C" void TESActorBase_SetAutoCalc(TESActorBase_SetAutoCalc_Object* self, uint8_t rdx)
{
    if (self->unk1a == 0x2d)
    {
        TESActorBase_SetAutoCalc_Object* arg_rcx = (TESActorBase_SetAutoCalc_Object*)((uint8_t*)self + 0x68);
        int32_t arg_rdx = rdx;
        uint8_t arg_r8 = rdx;
        uint8_t arg_r9 = 1;
        int32_t arg_edx = 0x10;
        TESActorBaseData_SetFlagBit(arg_rcx, arg_edx, arg_r8, arg_r9);
    }
}

// @f4 0x1405a25d0  shared/tesforms/character/TESActorBase.cpp:73
namespace ns_TESActorBase_GetActorValue {
struct ActorValueInfo;

// The actor value singletons (ActorValue global lists).
struct ActorValues {
    char pad000[0x10];
    ActorValueInfo* value10;   // 010
    char pad018[0x28];
    ActorValueInfo* value40;   // 040
    char pad048[0x50];
    ActorValueInfo* value98;   // 098
    char pad0a0[0xb8];
    ActorValueInfo* value158;  // 158
    char pad160[0x1b0];
    ActorValueInfo* value310;  // 310
};
ActorValues* BSTSingletonImplicit_ActorValue_QInstance();

// TESActorBaseData queries (take the TESActorBaseData base at -0x38).
bool TESAIForm_GetAggression(void* actorData);
bool TESAIForm_GetAssistance(void* actorData);
bool TESAIForm_GetConfidence(void* actorData);
bool TESAIForm_GetEnergy(void* actorData);
// The base value from the actor value list at +0x70.
float BGSPropertySheet_GetPropertyValue(void* values, ActorValueInfo* actorValue);

// The ActorValueOwner interface of TESActorBase (0x38 bytes into the object).
struct TESActorBase {
    void* vftable;          // 00
    char pad08[0x68];
    char baseValues[0x10];  // 70

    char* ActorData() { return reinterpret_cast<char*>(this) - 0x38; }

    float TESActorBase_GetActorValue(ActorValueInfo* actorValue);
};

// src: RTTI - TESActorBase, virtual function slot 1 (ActorValueOwner): the base value of an actor value.
float TESActorBase::TESActorBase_GetActorValue(ActorValueInfo* arInfo)
{
    if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->value10)
    {
        return static_cast<float>(TESAIForm_GetAggression(ActorData()));
    }
    if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->value40)
    {
        return static_cast<float>(TESAIForm_GetAssistance(ActorData()));
    }
    if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->value98)
    {
        return static_cast<float>(TESAIForm_GetConfidence(ActorData()));
    }
    if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->value310)
    {
        return static_cast<float>(TESAIForm_GetEnergy(ActorData()));
    }
    if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->value158)
    {
        uint32_t flags = *reinterpret_cast<uint32_t*>(ActorData() + 8);
        return static_cast<float>(static_cast<uint8_t>((flags >> 13) & 3));
    }
    return BGSPropertySheet_GetPropertyValue(baseValues, arInfo);
}
}   // namespace ns_TESActorBase_GetActorValue

// @f4 0x1405a2830  shared/tesforms/character/TESActorBase.cpp:265
// Reasoned: the record that holds this part at 0x11c; its state word is at 0x00.
struct TESActorBase_GetIsPlayerOwner_Outer
{
    int32_t state; // 0x00
};

struct TESActorBase_GetIsPlayerOwner_Inner
{
    bool TESActorBase_GetIsPlayerOwner() const;
};

bool TESActorBase_GetIsPlayerOwner_Inner::TESActorBase_GetIsPlayerOwner() const
{
    const TESActorBase_GetIsPlayerOwner_Outer* outer = reinterpret_cast<const TESActorBase_GetIsPlayerOwner_Outer*>(reinterpret_cast<const char*>(this) - 0x11c);
    return outer->state == 7;
}

// @f4 0x1405a2850  shared/tesforms/character/TESActorBase.cpp:123
namespace ns_TESActorBase_ShouldRunInitDefaultWorn {
// src: PC_PDB_2019 0x1405a2850

class Actor;
class BGSInventoryList;
class MovementControllerNPC;
class SpellItem;

class BGSChangeFlags {
public:
    BGSChangeFlags() : uiChangeFlags(0) {}
    explicit BGSChangeFlags(uint32_t auiFlags) : uiChangeFlags(auiFlags) {}

    uint32_t uiChangeFlags;
};


class BGSSaveLoadChangesMap;

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aChangeFlags) const;

    uint8_t aPreReferencesData[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    uint8_t aMidSaveGameData[0x1d8];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

extern BGSSaveLoadGame* pSaveLoadGame;



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
    struct Event;
}






namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};


class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool IsDead(bool abNotEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};




class bhkNonSupportContactEvent;


namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

template <class T, class Owner>
struct NiTFlags {
    T m_uFlags;
};


struct BSPointerHandleBase {
    uint32_t uiHandle;
};


template <class T, uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        T* pData;
        uint8_t localData[sizeof(T) * N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray {
public:
    BSTSmallArrayHeapAllocator<T, N> allocator;
    BSTArrayBase base;
};



class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent> {
public:
    NiTFlags<uint32_t, Actor> m_uFlags;
    uint8_t aPreMovementData[0x44];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    uint8_t aPostMovementData[0x18];
    ActorValueStorage AVStorage;
    uint8_t aPreTargetHandlesData[0x0c];
    BSPointerHandleBase hDialogueItemTarget;
    BSPointerHandleBase hCurrentCombatTarget;
    BSPointerHandleBase hMyKiller;
    uint8_t aPostKillerData[0x1c];
    AITimeStamp fCalculateVendorFactionTimer;
    uint8_t aPreAddedSpellsData[0x08];
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    uint8_t aPostAddedSpellsData[0x60];
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    uint32_t uiFlags;
    uint32_t uiMoreFlags;
};

class TESActorBase {
public:
    bool ShouldRunInitDefaultWorn(TESObjectREFR* apRef);
};

bool TESActorBase::ShouldRunInitDefaultWorn(TESObjectREFR* apRef) {
    bool bResult = true;
    Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : nullptr;
    if (pActor && ((unsigned char)(pActor->uiMoreFlags >> 12) & 1)) {
        bResult = false;
    } else if ((unsigned char)(pSaveLoadGame->iGlobalFlags >> 1) & 1) {
        if (((unsigned char)(apRef->iFormFlags >> 21) & 1) &&
            pSaveLoadGame->GetChange(apRef, BGSChangeFlags(0x8000020))) {
            bResult = false;
        }
    } else if (pActor &&
               ((unsigned char)(pActor->m_uFlags.m_uFlags >> 26) & 1) &&
               pSaveLoadGame->GetChange(apRef, BGSChangeFlags(0x8000020))) {
        bResult = false;
    } else if (apRef->IsDead(true)) {
        if (pSaveLoadGame->GetChange(apRef, BGSChangeFlags(0x400))) {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace ns_TESActorBase_ShouldRunInitDefaultWorn

// @f4 0x1405a2950  shared/tesforms/character/TESActorBase.cpp:152
namespace ns_TESActorBase_AddChange {
struct TESActorBase;

struct TESActorBase
{
    uint8_t pad0[0x14];
    int iFormID; // +0x14
    uint8_t pad18[0x50];
    unsigned char m68; // +0x68
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* pSaveLoadGame;
unsigned char TESDataHandler_IsFormIDCreated(void*, int);
void TESActorBaseData_AddChangeFlags(void*, int);
bool TESForm_AddChange(TESActorBase*, int);
unsigned char BGSSaveLoadGame_ShouldAddChanges(void*, TESActorBase*, int);

bool TESActorBase_AddChange(TESActorBase* apArg1, int aiChangeFlags)
{
    if ((TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apArg1->iFormID)) != 0)
    {
        if ((BGSSaveLoadGame_ShouldAddChanges(pSaveLoadGame, apArg1, 0)) != 0)
        {
            TESActorBaseData_AddChangeFlags(&apArg1->m68, aiChangeFlags);
            return true;
        }
        return false;
    }
    return TESForm_AddChange(apArg1, aiChangeFlags);
}
}   // namespace ns_TESActorBase_AddChange

// @f4 0x1405a29d0  shared/tesforms/character/TESActorBase.cpp:168
namespace ns_TESActorBase_RemoveChange {
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void* pSaveLoadGame;
extern "C" bool TESDataHandler_IsFormIDCreated(void* self, uint32_t id);
extern "C" bool BGSSaveLoadGame_ShouldRemoveChanges(void* self, void* obj);
extern "C" void TESActorBaseData_RemoveChangeFlags(void* self, uint32_t flags);
extern "C" void TESForm_RemoveChange(void* self, uint32_t flags);

struct TESActorBase {
    uint8_t unk00[0x14];
    uint32_t iFormID;
};

extern "C" void TESActorBase_RemoveChange(TESActorBase* self, int aiChangeFlags)
{
    if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, self->iFormID)) {
        if (BGSSaveLoadGame_ShouldRemoveChanges(pSaveLoadGame, self)) {
            TESActorBaseData_RemoveChangeFlags(reinterpret_cast<uint8_t*>(self) + 0x68, aiChangeFlags);
            return;
        }
    }
    TESForm_RemoveChange(self, aiChangeFlags);
}
}   // namespace ns_TESActorBase_RemoveChange

// @f4 0x1405a2a40  shared/tesforms/character/TESActorBase.cpp:183
uint64_t TESForm_SaveGame();
uint64_t TESActorBaseData_SaveGame(uint64_t, uint64_t);
uint64_t TESSpellList_SaveGame(uint64_t, uint64_t);
uint64_t TESAIForm_SaveGame(uint64_t, uint64_t);
class DispatchInterface_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSSaveGameBuffer_SaveString(uint64_t, uint64_t, uint32_t);

void TESActorBase_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    TESForm_SaveGame();
    TESActorBaseData_SaveGame(self + 0x68, apSaveGameBuffer);
    TESSpellList_SaveGame(self + 0xe8, apSaveGameBuffer);
    TESAIForm_SaveGame(self + 0xf8, apSaveGameBuffer);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x1b);
    if ((static_cast<uint8_t>((value5 >> 5)) & 1) == 0) {
        return;
    }
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_53*>(self + 0x120)->Invoke();
    BGSSaveGameBuffer_SaveString(apSaveGameBuffer, callResult5, 0);
    return;
}

// @f4 0x1405a2ac0  shared/tesforms/character/TESActorBase.cpp:202
extern __declspec(thread) uint32_t etMemContextS;

struct SourceFile
{
    char pad00[0x40];
    uint32_t flags;

    bool HasExtraData() const { return ((flags >> 5) & 1) != 0; }
};

struct LoadedForm
{
    char base00[0x68];
    char component68[0x80];
    char componentE8[0x10];
    char componentF8[0x30];
    char extraData128[8];
};

void TESForm_LoadGame(LoadedForm* form, SourceFile* file);
void TESActorBaseData_LoadGame(void* component, SourceFile* file);
void TESSpellList_LoadGame(void* component, SourceFile* file);
void TESAIForm_LoadGame(void* component, SourceFile* file);
void BGSLoadGameBuffer_LoadStringA_char(SourceFile* file, char* buffer);
void BGSLocalizedString_SetString(void* extraData, char* buffer);

// Loads the form's base data and components, then its extra data when the file has it.
void TESActorBase_LoadGame(LoadedForm* form, SourceFile* file)
{
    TESForm_LoadGame(form, file);
    TESActorBaseData_LoadGame(form->component68, file);
    TESSpellList_LoadGame(form->componentE8, file);
    TESAIForm_LoadGame(form->componentF8, file);
    if (file->HasExtraData()) {
        char buffer[0x110];
        BGSLoadGameBuffer_LoadStringA_char(file, buffer);
        uint32_t savedContext = etMemContextS;
        etMemContextS = 0x62;
        BGSLocalizedString_SetString(form->extraData128, buffer);
        etMemContextS = savedContext;
    }
}

// @f4 0x1405a2b80  shared/tesforms/character/TESActorBase.cpp:222
void TESForm_Revert();

void TESActorBase_Revert(void)
{
    TESForm_Revert();
    return;
}

// @f4 0x1405a2b90  shared/tesforms/character/TESActorBase.cpp:243
namespace ns_TESActorBase_Reset3DForLoadedActors {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* pPlayer_2;
extern char Reset3DMobIterator_vftable;

void ProcessLists_IterateMobs(void* queue, void* iterator);
void* Actor_GetActorBase(void* state);
void AIProcess_Set3DUpdateFlag(void* target, bool reset);
}

// Stack iterator whose vtable is the Reset3DMobIterator RTTI class.
// src: RTTI (Reset3DMobIterator vtable at 0x142cb82d8)
class TESActorBase;
struct Reset3DMobIterator {
    void* vtable;
    int32_t phase;
    void* owner;
    bool reset;
};

// Global state; the reset callback lives at +0x300.
struct GlobalMobState {
    uint8_t reservedBytes[0x300];
    void* resetHandler;
};

void TESActorBase_Reset3DForLoadedActors(TESActorBase* owner, bool acResetFlags)
{
    if (!acResetFlags)
        return;

    Reset3DMobIterator iterator;
    iterator.vtable = &Reset3DMobIterator_vftable;
    iterator.phase = 0;
    iterator.owner = owner;
    iterator.reset = acResetFlags;

    ProcessLists_IterateMobs(BSTSingletonSDMBase_pinstanceS_ProcessLists, &iterator);
    iterator.phase = 1;
    ProcessLists_IterateMobs(BSTSingletonSDMBase_pinstanceS_ProcessLists, &iterator);

    if (Actor_GetActorBase(pPlayer_2) == owner) {
        void* handler = ((GlobalMobState*)pPlayer_2)->resetHandler;
        if (handler)
            AIProcess_Set3DUpdateFlag(handler, acResetFlags);
    }
}
}   // namespace ns_TESActorBase_Reset3DForLoadedActors

// @f4 0x1405a2c40  game/ai/AIProcess.h:1380
namespace ns_TESActorBase_lambda_5e745c74_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESActorBase_lambda_5e745c74_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESActorBase_lambda_5e745c74_operator_call

// @f4 0x1405a2c70  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESActorBase_lambda_7af89d58_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x1405a2ca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorBase_lambda_6b663f30_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESActorBase_lambda_6b663f30_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESActorBase_lambda_6b663f30_operator_call

// @f4 0x1405a2d20  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESActorBase_lambda_1cea00ad_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1405a2db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBase_lambda_085ea737_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESActorBase_lambda_085ea737_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESActorBase_lambda_085ea737_operator_call

// @f4 0x1405a2dd0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESActorBase_lambda_085ea737_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1405a2e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBase_lambda_b317bde4_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESActorBase_lambda_b317bde4_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESActorBase_lambda_b317bde4_operator_call

// @f4 0x1405a2e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBase_lambda_b317bde4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActorBase_lambda_b317bde4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESActorBase_lambda_b317bde4_helper_func_cdecl

// @f4 0x1405a2f10  game/ai/AIProcess.h:1441
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}

// @f4 0x1405a2f50  game/ai/AIProcess.h:1453
namespace ns_TESActorBase_lambda_0ca6ef30_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESActorBase_lambda_0ca6ef30_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESActorBase_lambda_0ca6ef30_operator_call

// @f4 0x1405a2f90  game/ai/AIProcess.h:1441
namespace ns_TESActorBase_lambda_f086e72f_operator_call {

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

uint32_t TESActorBase_lambda_f086e72f_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_TESActorBase_lambda_f086e72f_operator_call

// @f4 0x1405a3000
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char MobIterOperator_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Reset3DMobIterator_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &MobIterOperator_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x1405a3050  shared/tesforms/character/TESActorBase.cpp:231
namespace ns_Reset3DMobIterator_Operate {
uint64_t AIProcess_Set3DUpdateFlag(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t Reset3DMobIterator_Operate(uint64_t self, uint64_t apMob, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apMob + 0xe0);
    if (value2 != value1) {
        return value1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(apMob + 0x300);
    if (value3 == 0) {
        return value1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    return AIProcess_Set3DUpdateFlag(value3, static_cast<uint32_t>(value4), self, arg4);
}
}   // namespace ns_Reset3DMobIterator_Operate

// @f4 0x1405a3080  shared/ai/ActorValue.h:199
namespace ns_ActorValue_QASSISTANCE {
struct Ret {
    char m_pad_0x0[0x40];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QASSISTANCE() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x40); }
}   // namespace ns_ActorValue_QASSISTANCE

// @f4 0x1405a30a0  shared/ai/ActorValue.h:290
namespace ns_ActorValue_QENERGY {
// ActorValue_QENERGY: the pointer at +0x310 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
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
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    void*    value;  // 310
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QENERGY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QENERGY

// @f4 0x1429d57e0  bscore/bscoremath.h:47
extern float DEG_1_TESActorBase;
extern float real_41700000;
extern float DEG_15_TESActorBase;

void init_DEG_15_TESActorBase()
{
	DEG_15_TESActorBase = real_41700000 * DEG_1_TESActorBase;
}

// @f4 0x1429d5800  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESActorBase {
extern float DEG_TO_RAD_TESActorBase;
extern float DEG_1_TESActorBase;

void init_DEG_1_TESActorBase()
{
    DEG_1_TESActorBase = DEG_TO_RAD_TESActorBase;
}
}   // namespace ns_init_DEG_1_TESActorBase

// @f4 0x1429d5820  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESActorBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESActorBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESActorBase, 0);
}

// @f4 0x1429d5830  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActorBase {
extern float fHk2BSScaleSC_TESActorBase;
extern float fBS2HkScaleSC_TESActorBase;

float init_bhkConvert_fBS2HkScaleSC_TESActorBase()
{
    fBS2HkScaleSC_TESActorBase = 1.0f / fHk2BSScaleSC_TESActorBase;
    return 1.0f / fHk2BSScaleSC_TESActorBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActorBase

// @f4 0x1429d5850  bspathfinding/MovementDefines.h:247
extern float DEG_15_TESActorBase;
extern float fMaxAngleToConsiderForwardC_TESActorBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActorBase()
{
    fMaxAngleToConsiderForwardC_TESActorBase = DEG_15_TESActorBase;
}

// @f4 0x1429d5870  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESActorBase {
extern float DEG_15_TESActorBase;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESActorBase;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESActorBase()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESActorBase = DEG_15_TESActorBase;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESActorBase

// @f4 0x1429d5890  bspathfinding/MovementDefines.h:205
extern float DEG_1_TESActorBase;
extern float fSmallAngleS_TESActorBase;

void init_Movement_Constants_fSmallAngleS_TESActorBase()
{
    fSmallAngleS_TESActorBase = DEG_1_TESActorBase;
}

// @f4 0x1429d58b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActorBase {
extern float DEG_1_TESActorBase;
extern float fSmallAngleSpeedS_TESActorBase;

void init_Movement_Constants_fSmallAngleSpeedS_TESActorBase()
{
    fSmallAngleSpeedS_TESActorBase = DEG_1_TESActorBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActorBase

// @f4 0x1429d58d0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_TESActorBase;
extern float vBS2HkScaleSC_TESActorBase;
extern float vBS2HkScaleSC_m128_f32_1_TESActorBase;
extern float vBS2HkScaleSC_m128_f32_2_TESActorBase;

void init_bhkConvert_vBS2HkScaleSC_TESActorBase()
{
	vBS2HkScaleSC_TESActorBase = fBS2HkScaleSC_TESActorBase;
	vBS2HkScaleSC_m128_f32_1_TESActorBase = fBS2HkScaleSC_TESActorBase;
	vBS2HkScaleSC_m128_f32_2_TESActorBase = fBS2HkScaleSC_TESActorBase;
}

// @f4 0x1429d5900  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESActorBase {
extern float fHk2BSScaleSC_TESActorBase;
extern float vHk2BSScaleSC_TESActorBase;
extern float vHk2BSScaleSC_m128_f32_1_TESActorBase;
extern float vHk2BSScaleSC_m128_f32_2_TESActorBase;

void init_bhkConvert_vHk2BSScaleSC_TESActorBase()
{
	vHk2BSScaleSC_TESActorBase = fHk2BSScaleSC_TESActorBase;
	vHk2BSScaleSC_m128_f32_1_TESActorBase = fHk2BSScaleSC_TESActorBase;
	vHk2BSScaleSC_m128_f32_2_TESActorBase = fHk2BSScaleSC_TESActorBase;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESActorBase

// @f4 0x142b6e170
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
