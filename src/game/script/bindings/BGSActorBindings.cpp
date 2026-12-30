// Functions of game/script/bindings/BGSActorBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdint.h>
#include "Actor.h"
#include <new>
#include "BSFixedString.h"
#include <float.h>
#include <emmintrin.h>
#include "IMovementInterface.h"
#include "MagicTarget.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <utility>
#include "shared/BSScriptStackFrame.h"
#include "shared/Collector.h"
#include "shared/ContainerObject.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/FunctorObject.h"
#include "shared/HandleOwner.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PapyrusVariable.h"
#include "shared/PointerList.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefCountedObject.h"
#include "shared/RefObject.h"
#include "shared/ReferenceHandle.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Shared.h"
#include "shared/Form.h"
#include "MemoryManager.h"
#include "shared/BSStorage.h"
#include "shared/EffectSetting.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSEquipIndex.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "shared/TESModel.h"
#include "shared/TESObjectWEAP.h"
#include "NiAVObject.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSPointerHandle.h"
#include "shared/BSStaticStringT.h"
#include "shared/HandleManager.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "fields/Actor.h"
#include "types/ExtraDataList.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSLocation.h"
#include "types/BGSOutfit.h"
#include "types/BGSScene.h"
#include "types/DialogueResponse.h"
#include "types/MagicCaster.h"
#include "types/TESPackage.h"
#include "types/TESTopicInfo.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSDecalGroup.h"
#include "types/TESFaction.h"
#include "AIProcess.h"
#include "types/BSAnimationUpdateData.h"
#include "types/BSFaceGenNiNode.h"
#include "types/BipedAnim.h"
#include "types/NiNode.h"
#include "BSReadWriteLock.h"
#include "types/Projectile.h"
#include "types/TESContainer.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/RESET_3D_FLAGS.h"
#include "types/BGSKeyword.h"

// @f4 0x141386200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSActorBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSActorBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSActorBindings_lambda_3917b636_operator_call

// @f4 0x141386250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActorBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSActorBindings_lambda_4b841932_operator_call

// @f4 0x141386310  game/ai/AIProcess.h:1380
namespace ns_BGSActorBindings_lambda_33c166c4_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSActorBindings_lambda_33c166c4_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSActorBindings_lambda_33c166c4_operator_call

// @f4 0x141386340  game/ai/AIProcess.h:1395
namespace ns_BGSActorBindings_lambda_99d6cf67_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSActorBindings_lambda_99d6cf67_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSActorBindings_lambda_99d6cf67_operator_call

// @f4 0x1413863c0  game/script/bindings/BGSActorBindings.cpp:101
namespace ns_GameScript_LogAVError {
extern "C" __declspec(dllimport) int __cdecl strncpy_s(char* dest, size_t size,
                                                        const char* source, size_t count);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void* BSFixedString_ctor(void* self);

// The concrete error message vtable.  src: RTTI
extern "C" char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The script error interface the message is delivered to.  src: reasoned name
struct TargetVtbl {
    void* unused[0x3c];
    void (*send)(void* self, void* error, int32_t id, int32_t flags);    // +0x1e0
};

// A cached error message: vtable plus the text it reports.  src: reasoned name
struct ErrorObject {
    void* vtable;           // +0x00
    const char* message;    // +0x08
};

// The message object together with its compressed name.  src: reasoned name
struct ErrorBlock {
    ErrorObject error;      // +0x00
    char name[8];           // +0x10
};

// Reports that an actor value is missing or invalid.  src: reasoned name
void GameScript_LogAVError(const char* asAVName, const char* asError, void* apVM, int32_t auiStackID)
{
    char snameBuffer[0x50];
    char serrorBuffer[0x50];
    char smessageBuffer[0x100];
    ErrorBlock block;

    strncpy_s(snameBuffer, 0x50, asAVName, 0x4f);
    snameBuffer[0x4f] = 0;
    strncpy_s(serrorBuffer, 0x50, asError, 0x4f);
    serrorBuffer[0x4f] = 0;
    FormatTextBuffer(smessageBuffer, 0x100, "Actor value \"%s\" %s.", snameBuffer, serrorBuffer);

    BSScript_ICachedErrorMessage_ctor(&block.error);
    block.error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    block.error.message = smessageBuffer;
    BSFixedString_ctor(block.name);

    (*(TargetVtbl**)apVM)->send(apVM, &block.error, auiStackID, 2);
    ((BSFixedString*)block.name)->~BSFixedString();
    BSScript_ICachedErrorMessage_dtor(&block.error);
}
}   // namespace ns_GameScript_LogAVError

// @f4 0x1413864c0  game/script/bindings/BGSActorBindings.cpp:124
namespace ns_GameScript_PlayIdle {
void BSFixedString_ctor(FixedString* self) throw();
void BSFixedString_dtor(FixedString* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    ErrorMessageBase_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Actor
{
    uint8_t pad00[0x300];
    AIProcess* process;              // 0x300
};

bool AIProcess_SetupSpecialIdle(void* process, Actor* actor, int type, void* idle, bool flag, void* arg) throw();
void GameScript_LogFormError_TESForm(Actor* actor, const char* text, BSScript::Logger* vm, uint32_t stackId, int severity);
void BSScript_IVirtualMachine_PostErrorToLogger_char_36_uint(BSScript::Logger* vm, const char* text, uint32_t stackId, int severity);

bool GameScript_PlayIdle(Actor* apActor, void* apIdle, void* apTarget, BSScript::Logger* apVM, uint32_t auiStackID)
{
    if (apActor)
    {
        if (apIdle)
        {
            if (apActor->process)
                return AIProcess_SetupSpecialIdle(apActor->process, apActor, 0x35, apIdle, true, apTarget);
            GameScript_LogFormError_TESForm(apActor, "has no AI process, so no idle can be played.", apVM, auiStackID, 2);
            return false;
        }
        BSScript_IVirtualMachine_PostErrorToLogger_char_36_uint(apVM, "Cannot play a None idle on an actor", auiStackID, 2);
        return false;
    }
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot play an idle on a None actor");
    apVM->Log(&msg, auiStackID, 2);
    BSFixedString_dtor(&msg.text);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return false;
}
}   // namespace ns_GameScript_PlayIdle

// @f4 0x141386dd0  game/script/bindings/BGSActorBindings.cpp:305
namespace ns_GameScript_AttachAshPileFunctor_SaveImpl {
struct RefPointer
{
    TESObjectREFR* object;
};

struct ConditionList;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, RefPointer& out);
bool GameScript_WriteFormIDToSave(ConditionList* list, uint32_t formID);

struct AttachAshPileFunctor
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t targetHandle;
    uint32_t unk14;
    TESForm* other;

    bool GameScript_AttachAshPileFunctor_SaveImpl(ConditionList* list);
};

// True when the list accepts both the target reference and the other form.
bool AttachAshPileFunctor::GameScript_AttachAshPileFunctor_SaveImpl(ConditionList* arStorage)
{
    RefPointer sptargetActor = { 0 };
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&targetHandle, sptargetActor);
    RefPointer held = sptargetActor;
    uint32_t targetID = 0;
    if (held.object)
        targetID = held.object->iFormID;
    bool first = GameScript_WriteFormIDToSave(arStorage, targetID);
    uint32_t otherID = 0;
    if (other)
        otherID = other->iFormID;
    bool result = first && GameScript_WriteFormIDToSave(arStorage, otherID);
    if (held.object)
        held.object->DecRefCount();
    return result;
}
}   // namespace ns_GameScript_AttachAshPileFunctor_SaveImpl

// @f4 0x141386e80  game/script/bindings/BGSActorBindings.cpp:331
namespace ns_GameScript_AttachAshPileFunctor_LoadImpl {

struct BSPointerHandle {
    unsigned int handle;
};

struct TESForm {
    void** vptr;
    char pad[0x12];
    unsigned char formType;
};

struct Actor : TESForm {
    BSPointerHandle GetActorHandle();
};

struct GameVM {
    char pad[0xb0];
    RefObject* ref;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

extern "C" bool GameScript_ReadFormIDFromSave(BSStorage const& aStorage, unsigned int& formID);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int formID);

struct AttachAshPileFunctor {
    void* vptr;
    char pad0[8];
    BSPointerHandle actorHandle;
    char pad1[4];
    TESForm* ashPile;
    RefObject* ref;
};

// src: PC_PDB_2019 0x141386e80
extern "C" bool GameScript_AttachAshPileFunctor_LoadImpl(AttachAshPileFunctor* self, BSStorage const& aStorage, unsigned int, bool& arDataValid)
{
    unsigned int formID = 0;
    bool ret;

    if (GameScript_ReadFormIDFromSave(aStorage, formID))
    {
        if (formID)
        {
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form && form->formType == 0x41)
                self->actorHandle = ((Actor*)form)->GetActorHandle();
        }
        if (GameScript_ReadFormIDFromSave(aStorage, formID))
        {
            ret = true;
            if (formID)
            {
                TESForm* form2 = TESForm_GetFormByNumericID(formID);
                bool valid;
                if (form2 && ((bool (*)(TESForm*))form2->vptr[0x170 / 8])(form2))
                {
                    valid = ret;
                    self->ashPile = form2;
                }
                else
                    valid = false;
                arDataValid = arDataValid && valid;
            }
        }
        else
            ret = false;
    }
    else
        ret = false;

    RefObject* newRef = BSTSingletonSDMBase_pinstanceS_GameVM->ref;
    RefObject* oldRef = self->ref;
    if (newRef != oldRef)
    {
        if (newRef)
            _InterlockedIncrement(&newRef->refCount);
        self->ref = newRef;
        if (oldRef)
        {
            if (_InterlockedDecrement(&oldRef->refCount) == 0)
                delete oldRef;
        }
    }
    return ret;
}
}   // namespace ns_GameScript_AttachAshPileFunctor_LoadImpl

// @f4 0x141387170  game/script/bindings/BGSActorBindings.cpp:436
namespace ns_GameScript_ResurrectFunctor_LoadImpl {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PDB 1.10.155  GameScript::ReadFormIDFromSave
extern bool GameScript_ReadFormIDFromSave(void* apStorage, unsigned int* apFormID);

extern TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

// src: PDB 1.10.155  BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle {
    unsigned int iBits;
};

// src: PDB 1.10.155  Actor::GetActorHandle
extern BSPointerHandle* Actor_GetActorHandle(void* apActor, BSPointerHandle* apResult);

// src: PDB 1.10.155  BSScript::IVirtualMachine: vtable at 0, refcount at 8
struct IVirtualMachine {
    volatile long refCount;
    virtual ~IVirtualMachine() {} // src: PDB 1.10.155  dtr_IVirtualMachine, slot 0
};

// src: PDB 1.10.155  GameVM singleton instance holder
struct GameVMHolder {
    unsigned char pad[0xb0];
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  GameScript::ResurrectFunctor
struct ResurrectFunctor {
    void* m_vftable;
    volatile long refCount;
    unsigned int uiStackID;
    BSPointerHandle hTargetActor;
    unsigned int pad;
    IVirtualMachine* pVM;

    bool __fastcall LoadImpl(void* aStorage, unsigned int, bool* arDataValid);
};

// src: PDB 1.10.155  GameScript::`anonymous namespace'::ResurrectFunctor::LoadImpl
bool __fastcall ResurrectFunctor::LoadImpl(void* aStorage, unsigned int, bool* arDataValid)
{
    unsigned int formID = 0;
    bool readOK = GameScript_ReadFormIDFromSave(aStorage, &formID);

    if (readOK && formID != 0)
    {
        TESForm* form = TESForm_GetFormByNumericID(formID);
        bool isActor;
        if (form != nullptr && form->cFormType == 65)
        {
            isActor = true;
            BSPointerHandle handle;
            this->hTargetActor.iBits = Actor_GetActorHandle(form, &handle)->iBits;
        }
        else
        {
            isActor = false;
        }
        *arDataValid = (*arDataValid && isActor);
    }

    IVirtualMachine* oldVM = this->pVM;
    IVirtualMachine* newVM = ((GameVMHolder*)BSTSingletonSDMBase_pinstanceS_GameVM)->pVM;
    if (newVM != oldVM)
    {
        if (newVM != nullptr)
            _InterlockedIncrement(&newVM->refCount);
        this->pVM = newVM;
        if (oldVM != nullptr && _InterlockedDecrement(&oldVM->refCount) == 0)
            delete oldVM;
    }
    return readOK;
}
}   // namespace ns_GameScript_ResurrectFunctor_LoadImpl

// @f4 0x141387250  game/script/bindings/BGSActorBindings.cpp:464
namespace ns_GameScript_mem_Actor_AddPerk {
// Reports a failed perk addition, either through a formatted warning or through
// the script error channel.  src: string "Attempted to add invalid perk to the actor".

extern "C" {
extern void* TESObjectREFR_pPlayerRefr;
extern const char* sPerkAdded_uValue_str;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void Actor_AddPerk(void* actor, void* perk, int unused);
void BSsprintf_char_uint64(char* buffer, size_t size, const char* format, const char* value);
void SendHUDMessage_ShowHUDMessage(char* buffer, int mode, bool first, bool second);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
}

struct PerkName {
    void** vtable;
};

struct Perk {
    char reserved[0x20];
    PerkName name;
};

struct ErrorImpl {
    void* vtable;
    const char* text;
};

struct ErrorStorage {
    char reserved[0x10];
};

struct ErrorReporter {
    void** vtable;
};

void GameScript_mem_Actor_AddPerk(ErrorReporter* apVM, int auiStackID, void* apSelf, Perk* arg1, bool arg2)
{
    if (arg1) {
        Actor_AddPerk(apSelf, arg1, 0);
        if (arg2 && apSelf == TESObjectREFR_pPlayerRefr) {
            void** vtable = arg1->name.vtable;
            const char* format = sPerkAdded_uValue_str;
            char buffer[0x400];
            const char* value = ((const char* (*)(PerkName*))vtable[8])(&arg1->name);
            BSsprintf_char_uint64(buffer, sizeof(buffer), format, value);
            bool enabled = true;
            SendHUDMessage_ShowHUDMessage(buffer, 0, enabled, enabled);
        }
    } else {
        ErrorImpl error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.text = "Attempted to add invalid perk to the actor";
        ErrorStorage storage;
        BSFixedString_ctor(&storage);
        void** vtable = apVM->vtable;
        ((void (*)(ErrorReporter*, ErrorImpl*, int, int))vtable[0x1e0 / 8])(apVM, &error, auiStackID, 2);
        BSFixedString_dtor(&storage);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
}
}   // namespace ns_GameScript_mem_Actor_AddPerk

// @f4 0x1413874a0  game/script/bindings/BGSActorBindings.cpp:517
namespace ns_GameScript_mem_Actor_RemoveSpell {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* TaskQueueInterface_pInstance;

void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Object* object, const Source* source);
bool TaskQueueInterface_QueueRemoveSpell(void* global, Object* object, void* context);

bool GameScript_mem_Actor_RemoveSpell(void* apVM, void* auiStackID, const Source* source, void* arg1)
{
    Object object;
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object.unknown000 = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&object, source);
    }
    TaskQueueInterface_QueueRemoveSpell(TaskQueueInterface_pInstance, &object, arg1);
    return true;
}
}   // namespace ns_GameScript_mem_Actor_RemoveSpell

// @f4 0x141387500  game/script/bindings/BGSActorBindings.cpp:530
namespace ns_GameScript_mem_Actor_DispelSpell {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* TaskQueueInterface_pInstance;

void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Object* object, const Source* source);
bool TaskQueueInterface_QueueDispelSpell(void* global, Object* object, void* context);

bool GameScript_mem_Actor_DispelSpell(void* apVM, void* auiStackID, const Source* source, void* arg1)
{
    Object object;
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object.unknown000 = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&object, source);
    }
    TaskQueueInterface_QueueDispelSpell(TaskQueueInterface_pInstance, &object, arg1);
    return true;
}
}   // namespace ns_GameScript_mem_Actor_DispelSpell

// @f4 0x141387560  game/script/bindings/BGSActorBindings.cpp:543
namespace ns_GameScript_mem_Actor_HasMagicEffect {



// A cached string handle (one pointer).
struct CachedString {
    const char* data;
};

// BSScript::Internal::CachedErrorMessageImpl<const char*>, built and torn down by hand.
struct CachedErrorMessage {
    const void* const* vtable;
    const char* text;
    CachedString message;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(CachedString* text);
void BSFixedString_dtor(CachedString* text);

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

enum ErrorSeverity {
    kSeverityInfo,
    kSeverityWarning,
    kSeverityError,
    kSeverityFatal
};

class IVirtualMachine {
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
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void PostError(const CachedErrorMessage* error, uint32_t stackId, ErrorSeverity severity);
};

// Papyrus Actor.HasMagicEffect: reports a script error when the effect is missing.
bool GameScript_mem_Actor_HasMagicEffect(IVirtualMachine* apVM, uint32_t auiStackID, Actor* apSelf, EffectSetting* arg1) {
    bool result = false;
    if (arg1)
        result = reinterpret_cast<MagicTarget*>(reinterpret_cast<uint8_t*>(apSelf) + 0x110)->HasEffect(arg1);
    else {
        CachedErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.text = "HasMagicEffect called with invalid Magic Effect";
        BSFixedString_ctor(&error.message);
        apVM->PostError(&error, auiStackID, kSeverityError);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return result;
}
}   // namespace ns_GameScript_mem_Actor_HasMagicEffect

// @f4 0x141387be0  game/script/bindings/BGSActorBindings.cpp:706
namespace ns_GameScript_mem_Actor_AttemptAnimationSetSwitch {
void Actor_HandleDefaultAnimationsSwitch(void*, void*, void*);
void Actor_HandleItemEquip(void*, unsigned char);

void GameScript_mem_Actor_AttemptAnimationSetSwitch(void* apVM, void* auiStackID, void* apSelf)
{
    Actor_HandleDefaultAnimationsSwitch(apSelf, auiStackID, apSelf);
    Actor_HandleItemEquip(apSelf, 1);
}
}   // namespace ns_GameScript_mem_Actor_AttemptAnimationSetSwitch

// @f4 0x141387c10  game/script/bindings/BGSActorBindings.cpp:720
namespace ns_GameScript_mem_Actor_ChangeAnimArchetype {
// Stand-in for the script VM; passed through to the error helper only.
struct VirtualMachine;
struct Actor;
struct BGSKeyword;

uint16_t BGSKeyword_GetIndexForTypedKeyword(BGSKeyword* keyword, uint32_t formType);
bool ActorUtils_ChangeAnimArchetype(Actor* object, BGSKeyword* keyword);
void GameScript_LogFormError_TESForm(BGSKeyword* keyword, const char* message, VirtualMachine* virtualMachine, uint32_t stackId, int32_t severity);

// Papyrus native: changes the actor's animation archetype to the given keyword's archetype. A keyword that is not a
// valid archetype is reported to the script VM and the call returns false.
bool GameScript_mem_Actor_ChangeAnimArchetype(VirtualMachine* apVM, uint32_t auiStackID, Actor* apSelf, BGSKeyword* arg1)
{
    if (arg1 != 0) {
        if (BGSKeyword_GetIndexForTypedKeyword(arg1, ::BGSKeyword::AnimArchetype) == 0xffff) {
            GameScript_LogFormError_TESForm(arg1, "Is not a valid anim archetype", apVM, auiStackID, 2);
            return false;
        }
    }
    return ActorUtils_ChangeAnimArchetype(apSelf, arg1);
}
}   // namespace ns_GameScript_mem_Actor_ChangeAnimArchetype

// @f4 0x141387ca0  game/script/bindings/BGSActorBindings.cpp:738
namespace ns_GameScript_mem_Actor_ChangeAnimFlavor {
struct Object;
struct Target;
struct Arg;

uint16_t BGSKeyword_GetIndexForTypedKeyword(Arg* arg, int type);
void GameScript_LogFormError_TESForm(Arg* arg, const char* message, Object* script, uint32_t stackId, uint32_t severity);
bool ActorUtils_ChangeAnimFlavor(Target* target, Arg* arg);

bool GameScript_mem_Actor_ChangeAnimFlavor(Object* apVM, uint32_t auiStackID, Target* apSelf, Arg* arg1)
{
    if (arg1 != 0)
    {
        if (BGSKeyword_GetIndexForTypedKeyword(arg1, BGSKeyword::AnimFlavor) == 0xffff)
        {
            GameScript_LogFormError_TESForm(arg1, "Is not a valid anim flavor", apVM, auiStackID, 2);
            return false;
        }
    }
    return ActorUtils_ChangeAnimFlavor(apSelf, arg1);
}
}   // namespace ns_GameScript_mem_Actor_ChangeAnimFlavor

// @f4 0x141387d30  game/script/bindings/BGSActorBindings.cpp:758
namespace ns_GameScript_mem_Actor_ChangeHeadPart {
struct BGSHeadPart;
struct TESNPC;
struct IVirtualMachine;
struct Object2;

struct IVirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void* TESNPC_RemoveHeadPart(void*, void*, bool);
void* TESNPC_AddUniqueHeadType(void*, void*);
void* Actor_Reset3D(void*, bool, uint32_t, bool, uint32_t);
void* Actor_GetNPC(void*);
void* AIProcess_Set3DUpdateFlag(void*, int);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_mem_Actor_ChangeHeadPart(IVirtualMachine* apVM, int auiStackID, Actor* apSelf, BGSHeadPart* arg1, bool arg2, bool arg3)
{
    StackObj30 errorMsg;
    unsigned char errorText[16];
    if (arg1 != 0)
    {
        TESNPC* npc = (TESNPC*)Actor_GetNPC(apSelf);
        if (arg2)
            TESNPC_RemoveHeadPart(npc, arg1, arg3);
        else
            TESNPC_AddUniqueHeadType(npc, arg1);

        AIProcess* process = apSelf->pCurrentProcess;
        if (process != 0)
            AIProcess_Set3DUpdateFlag(process, RESET_HEAD);

        Actor_Reset3D(apSelf, 0, 0, 1, 0);
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorMsg);
        errorMsg.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMsg.m8 = "Cannot ChangeHeadPart with a None item";
        BSFixedString_ctor(errorText);
        apVM->vf60(&errorMsg, auiStackID, 2);
        BSFixedString_dtor(errorText);
        BSScript_ICachedErrorMessage_dtor(&errorMsg);
    }
}
}   // namespace ns_GameScript_mem_Actor_ChangeHeadPart

// @f4 0x141387e30  game/script/bindings/BGSActorBindings.cpp:781
namespace ns_GameScript_mem_Actor_ClearArrested {
uint64_t AIProcess_GetArrested(uint64_t);
uint64_t AIProcess_SetArrested(uint64_t, uint32_t);
uint64_t Actor_EvaluatePackage(uint64_t, uint32_t, uint32_t);
uint64_t ProcessLists_StopCombatandAlarmonActor(uint64_t, uint64_t, uint8_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_ProcessLists;

void GameScript_mem_Actor_ClearArrested(uint64_t apVM, uint64_t auiStackID, uint64_t apSelf)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apSelf + 0x300);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = AIProcess_GetArrested(value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return;
    }
    AIProcess_SetArrested(value1, 0);
    Actor_EvaluatePackage(apSelf, 0, 0);
    const uint64_t value5 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    ProcessLists_StopCombatandAlarmonActor(value5, apSelf, 1);
    return;
}
}   // namespace ns_GameScript_mem_Actor_ClearArrested

// @f4 0x141387e90  game/script/bindings/BGSActorBindings.cpp:798
namespace ns_GameScript_mem_Actor_ClearExpressionOverride {
struct Arg2;

struct Arg2
{
	char pad00[0x300];
	unsigned __int64 u300;
};

extern char str_Does_not_have_face_animation_data_and_th[];
unsigned __int64 AIProcess_GetFaceAnimationData(unsigned __int64, Arg2*);
void Actor_SetFaceToArchetypeExpression(Arg2*);
void GameScript_LogFormError_TESForm(Arg2*, void*, unsigned __int64, unsigned int, unsigned int);

void GameScript_mem_Actor_ClearExpressionOverride(unsigned __int64 apVM, unsigned int auiStackID, Arg2* apSelf)
{
	unsigned __int64 u3002 = apSelf->u300;
	if (u3002)
	{
	unsigned __int64 faceAnimationData = AIProcess_GetFaceAnimationData(u3002, apSelf);
	if (faceAnimationData)
	{
	Actor_SetFaceToArchetypeExpression(apSelf);
	return;
	}
	}
	GameScript_LogFormError_TESForm(apSelf, str_Does_not_have_face_animation_data_and_th, apVM, (unsigned int)auiStackID, 2);
}
}   // namespace ns_GameScript_mem_Actor_ClearExpressionOverride

// @f4 0x141387f10  game/script/bindings/BGSActorBindings.cpp:811
namespace ns_GameScript_mem_Actor_ClearExtraArrows {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_RemoveExtraArrows3D(void*, void*, void*);

void GameScript_mem_Actor_ClearExtraArrows(void* apVM, void* auiStackID, void* apSelf)
{
    Actor_RemoveExtraArrows3D(apSelf, auiStackID, apSelf);
}
}   // namespace ns_GameScript_mem_Actor_ClearExtraArrows

// @f4 0x141387f20  game/script/bindings/BGSActorBindings.cpp:822
namespace ns_GameScript_mem_Actor_ClearLookAt {
struct Actor {
    uint8_t unknown0[0x100];
    ExtraDataList* spExtraList;
    uint8_t unknown108[0x1f8];
    AIProcess* pCurrentProcess;
};
extern int BSUntypedPointerHandle_21_5_hNull;
void ExtraDataList_SetHeadTrackTargetExtra(void* a, int* v);
void AIProcess_ClearScriptHeadTrackTarget(void* a, Actor* b);
void Actor_ClearLookAtTarget(Actor* a);
void AIProcess_SetPathLookAtTarget(void* a, int* v);
// Processes the object's secondary target under the global mode value.
void GameScript_mem_Actor_ClearLookAt(void* apVM, void* auiStackID, Actor* c)
{
    int v = BSUntypedPointerHandle_21_5_hNull;
    ExtraDataList_SetHeadTrackTargetExtra(c->spExtraList, &v);
    if (c->pCurrentProcess) {
        AIProcess_ClearScriptHeadTrackTarget(c->pCurrentProcess, c);
        Actor_ClearLookAtTarget(c);
        v = BSUntypedPointerHandle_21_5_hNull;
        AIProcess_SetPathLookAtTarget(c->pCurrentProcess, &v);
    }
}
}   // namespace ns_GameScript_mem_Actor_ClearLookAt

// @f4 0x141387f90  game/script/bindings/BGSActorBindings.cpp:845
namespace ns_GameScript_mem_Actor_Dismember {
extern "C" bool operator_eq_char_BSFixedString(const char* apString, const BSFixedString& arString);

class Actor;
class BGSBodyPart;

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    kLimb_Count = 26
};

enum CAUSE_OF_DEATH
{
    kCause_None = -1
};
}

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};


class HitData
{
public:
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, float afDamage);

    unsigned int& Flags() { return *(unsigned int*)((char*)this + 0xc4); }
    int& Limb() { return *(int*)((char*)this + 0xd0); }
    const BGSObjectInstance& Weapon() const { return *(const BGSObjectInstance*)((const char*)this + 0x58); }

    char cData[0xe0];
};

class Actor
{
public:
    void* GetCurrentProcess() const { return *(void* const*)(this + 0x300); }
};

extern "C" BGSBodyPartData* Actor_GetBodyPartData(const Actor* apActor);
extern "C" BGSBodyPart* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData* apData, BGSBodyPartDefs::LIMB_ENUM aeLimb);
extern "C" void Actor_DismemberLimbs(Actor* apActor, const HitData& arHitData, const BGSObjectInstance& arWeapon, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, bool abExplode, bool abForce, bool abBlood);


extern const char* pLimbEnumNames[];
extern "C" void HitData_ctor(HitData* aData);
extern "C" void HitData_dtor(HitData* aData);
extern "C" void HitData_InitializeHitData_float(HitData* aData, Actor* apAggressor, Actor* apTarget, float afDamage);

extern "C" int BSsprintf_char_uint64(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
}
}

namespace GameScript
{
extern "C" void GameScript_LogFormError_TESForm(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x141387f90
void mem_Actor_Dismember(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, const BSFixedString& arg1, bool arg2, bool arg3, bool arg4)
{
    if (apSelf->GetCurrentProcess())
    {
        int iLimb;
        for (iLimb = 0; iLimb < BGSBodyPartDefs::kLimb_Count; ++iLimb)
        {
            if (operator_eq_char_BSFixedString(pLimbEnumNames[iLimb], arg1))
            {
                BGSBodyPartData* pBodyParts = Actor_GetBodyPartData(apSelf);
                if (pBodyParts && BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(pBodyParts, (BGSBodyPartDefs::LIMB_ENUM)iLimb))
                {
                    HitData hitData;
                    HitData_ctor(&hitData);
                    HitData_InitializeHitData_float(&hitData, 0, 0, 0.0f);
                    hitData.Flags() |= 0x20;
                    hitData.Limb() = iLimb;
                    if (arg2)
                        hitData.Flags() |= 0x80;
                    else if (arg3)
                        hitData.Flags() |= 0x40;
                    Actor_DismemberLimbs(apSelf, hitData, hitData.Weapon(), BGSBodyPartDefs::kCause_None, arg4, arg3, arg2);
                    HitData_dtor(&hitData);
                }
                break;
            }
        }
        if (iLimb == BGSBodyPartDefs::kLimb_Count)
        {
            char smessageBuffer[256];
            BSsprintf_char_uint64(smessageBuffer, sizeof(smessageBuffer), "Cannot find limb '%s' to be dismembered.", arg1.QString());
            GameScript_LogFormError_TESForm(reinterpret_cast<TESForm*>(apSelf), smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
    }
    else
    {
        GameScript_LogFormError_TESForm(reinterpret_cast<TESForm*>(apSelf), "Cannot dismember a disabled actor.", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
    }
}
}
}   // namespace ns_GameScript_mem_Actor_Dismember

// @f4 0x1413885e0  game/script/bindings/BGSActorBindings.cpp:971
namespace ns_BGSActorBindings_lambda_7c024ea4_operator_call {
uint8_t ExtraDataList_GetQuickkeyIndex(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSActorBindings_lambda_7c024ea4_operator_call(char* self, char* arStack)
{
    char* value1 = *reinterpret_cast<char**>((arStack + 0x18));
    uint8_t result2 = ExtraDataList_GetQuickkeyIndex(value1);
    char* value3 = *reinterpret_cast<char**>(self);
    uint8_t value4 = *value3;
    if (result2 == value4) {
        *value3 = 0xFF;
    }
    char* value5 = *reinterpret_cast<char**>(self);
    uint8_t value6 = *value5;
    bool value7 = value6 != 0xFF;
    return value7;
}
}   // namespace ns_BGSActorBindings_lambda_7c024ea4_operator_call

// @f4 0x1413886f0  game/script/bindings/BGSActorBindings.cpp:1016
namespace ns_GameScript_mem_Actor_UnequipSpell {
struct CachedErrorMessage
{
    const void* dispatchTable;
    const char* text;
    const char* cachedText;
};

struct ScriptLog;
typedef void (*ReportError)(ScriptLog*, CachedErrorMessage*, uint32_t, uint32_t);

struct ScriptLogDispatch
{
    void* inheritedSlots[60];
    ReportError reportError;
};

struct ScriptLog
{
    const ScriptLogDispatch* dispatchTable;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
CachedErrorMessage* BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(const char** text);
void BSFixedString_dtor(const char** text);

struct Actor;
struct Spell;
struct SpellManager;
extern SpellManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

void BSScript_IVirtualMachine_PostErrorToLogger_char_26(ScriptLog* log, const char* text, uint32_t stackId, uint32_t severity);
void ActorEquipManager_UnequipSpell_MagicSystem(SpellManager* manager, Actor* actor, Spell* spell, uint32_t castingSource);

void GameScript_mem_Actor_UnequipSpell(ScriptLog* apVM, uint32_t auiStackID, Actor* apSelf, Spell* arg1, uint32_t arg2)
{
    const uint32_t errorSeverity = 2;
    if (arg1)
    {
        if (arg2 >= 3)
            return BSScript_IVirtualMachine_PostErrorToLogger_char_26(apVM, "Casting source is invalid", auiStackID, errorSeverity);
        return ActorEquipManager_UnequipSpell_MagicSystem(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apSelf, arg1, arg2);
    }
    else
    {
        CachedErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.dispatchTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.text = "Cannot unequip a None spell";
        BSFixedString_ctor(&message.cachedText);
        apVM->dispatchTable->reportError(apVM, &message, auiStackID, errorSeverity);
        BSFixedString_dtor(&message.cachedText);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_mem_Actor_UnequipSpell

// @f4 0x1413887c0  game/script/bindings/BGSActorBindings.cpp:1034
namespace ns_GameScript_mem_Actor_EvaluatePackage {
namespace BSScript {
class IVirtualMachine;
}

class Actor : public TESObjectREFR
{
public:
    bool IsDisabled() const { return (iFormFlags & 0x800) != 0; }
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    void EvaluatePackage(bool abImmediate, bool abResetAI);
};

namespace GameScript {

// src: STRING "EvaluatePackage" (native function of the script class Actor)
void EvaluatePackage(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1)
{
    if (!apSelf->IsDisabled() && !apSelf->IsDeleted())
        apSelf->EvaluatePackage(false, arg1);
}

}
}   // namespace ns_GameScript_mem_Actor_EvaluatePackage

// @f4 0x141388920  game/script/bindings/BGSActorBindings.cpp:1056
namespace ns_BGSActorBindings_lambda_55c84e4c_operator_call {
struct ScriptValue;

struct ScrapValueArray
{
    void* heap;
    ScriptValue** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct ScrapArrayAllocatorFunctor
{
    const void* const* dispatch;
    ScrapValueArray* array;

    ScrapArrayAllocatorFunctor(ScrapValueArray& owner)
        : dispatch(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), array(&owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ScrapArrayAllocatorFunctor* allocator,
    uint32_t capacity, uint32_t elementSize);

struct ScriptValueCollector
{
    ScrapValueArray* array;

    uint32_t BGSActorBindings_lambda_55c84e4c_operator_call(ScriptValue* value);
};

uint32_t ScriptValueCollector::BGSActorBindings_lambda_55c84e4c_operator_call(ScriptValue* apActor)
{
    ScrapValueArray* values = array;
    const uint32_t capacity = values->capacity;
    ScrapArrayAllocatorFunctor allocator(*values);
    const uint32_t index = BSTArrayBase_AddUninitialized(&values->count, &allocator, capacity, sizeof(apActor));
    if (index != uint32_t(-1))
    {
        new (&values->entries[index]) ScriptValue*(apActor);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSActorBindings_lambda_55c84e4c_operator_call

// @f4 0x1413889a0  game/script/bindings/BGSActorBindings.cpp:1071
namespace ns_GameScript_mem_Actor_GetCombatState {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetCombatState(void*, void*, void*);

void GameScript_mem_Actor_GetCombatState(void* apVM, void* auiStackID, void* apSelf)
{
    Actor_GetCombatState(apSelf, auiStackID, apSelf);
}
}   // namespace ns_GameScript_mem_Actor_GetCombatState

// @f4 0x1413889b0  game/script/bindings/BGSActorBindings.cpp:1083
namespace ns_GameScript_mem_Actor_GetCombatTarget {
struct VirtualMachine;

struct NiRefObject {
    virtual void Destroy();
    virtual void Release();
    long m_uiRefCount;
};

struct ObjectRef {
    uint8_t unk_0000[0x20];
    NiRefObject refBase;
};

struct Actor {
    uint8_t unk_0000[0x380];
    uint32_t combatTargetHandle;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t* handle, ObjectRef** result);

// Papyrus native: returns the object held by the actor's stored handle, or null when the handle is empty.
ObjectRef* GameScript_mem_Actor_GetCombatTarget(VirtualMachine* apVM, uint32_t auiStackID, Actor* self)
{
    uint32_t handle = self->combatTargetHandle;
    ObjectRef* sptarget = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &sptarget);
    if (sptarget != 0) {
        NiRefObject* base = &sptarget->refBase;
        if ((_InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1 & 0x3ff) == 0) {
            base->Release();
        }
    }
    return sptarget;
}
}   // namespace ns_GameScript_mem_Actor_GetCombatTarget

// @f4 0x141388a10  game/script/bindings/BGSActorBindings.cpp:1096
namespace ns_GameScript_mem_Actor_GetCurrentPackage {
extern uint64_t ExtraDataList_GetPackageExtra(uint64_t);
extern uint64_t TESPackage_GetIsCreated(uint64_t);
extern uint64_t Actor_GetPackageSetAsPcurrent(uint64_t);

int64_t GameScript_mem_Actor_GetCurrentPackage(uint64_t apVM,uint64_t auiStackID,int64_t apSelf)
{
  char spExtraList_pPtr2;
  int64_t packageSetAsPcurrent;
  int64_t value3;

  packageSetAsPcurrent = Actor_GetPackageSetAsPcurrent((uint64_t)(apSelf));
  int64_t result = packageSetAsPcurrent;
  if (!(((packageSetAsPcurrent == 0) || (spExtraList_pPtr2 = (char)TESPackage_GetIsCreated((uint64_t)(packageSetAsPcurrent)), spExtraList_pPtr2 == '\0')) ||
      (value3 = ExtraDataList_GetPackageExtra((uint64_t)(*(uint64_t *)&((fields::Actor *)apSelf)->spExtraList_pPtr)), value3 == 0))) {
    packageSetAsPcurrent = ExtraDataList_GetPackageExtra((uint64_t)(*(uint64_t *)&((fields::Actor *)apSelf)->spExtraList_pPtr));
    result = packageSetAsPcurrent;
  }
  return result;
}
}   // namespace ns_GameScript_mem_Actor_GetCurrentPackage

// @f4 0x141388a80  game/script/bindings/BGSActorBindings.cpp:1114
namespace ns_GameScript_mem_Actor_GetDialogueTarget {
// The reference header every resolved form carries at +0x20; the low ten bits of
// the count decide when the object is released.  src: reasoned name
struct NiRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    long m_uiRefCount;   // +0x08

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A resolved form: its type byte at +0x1A and the reference header at +0x20.
// src: reasoned name
typedef struct
{
    char pad00[0x1a];
    unsigned char formType;   // 0x1A
    char pad1b[5];
    NiRefObject header;  // 0x20
} FormRef;

// The object that carries the form handle.
// src: reasoned name
typedef struct
{
    char pad00[0x37c];
    uint32_t formID;   // 0x37C
} FormHolder;

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, FormRef** out);

// Resolves the holder's form handle and returns the form while it is of type
// 0x41, dropping the resolver's reference on the way out.
// src: reasoned name
FormRef* GetForm41(void* apVM, void* auiStackID, FormHolder* holder)
{
    uint32_t handle = holder->formID;
    FormRef* sptarget = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &sptarget);

    FormRef* result = 0;
    if (sptarget)
    {
        if (sptarget->formType == 0x41)
            result = sptarget;
        sptarget->header.Release();
    }
    return result;
}
}   // namespace ns_GameScript_mem_Actor_GetDialogueTarget

// @f4 0x141388bc0  game/script/bindings/BGSActorBindings.cpp:1155
namespace ns_GameScript_mem_Actor_GetEquippedWeapon {
// The refcounted object's virtual table.  src: reasoned name
struct RefVtbl
{
    void (*m_pfn0)(void* aSelf, int aFlags);  // 0x00
};

// The refcounted object.  src: reasoned name
struct Ref
{
    RefVtbl* m_pVtbl;          // 0x00
    volatile long m_refCount;  // 0x08
};

// The 16-byte scratch record.  src: reasoned name
struct Local
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// Looks up the record.  src: reasoned name
extern "C" void** Actor_GetCurrentWeapon(void* a1, Local* aLocal, unsigned int a3);

// Looks up the value and releases the temporary reference.
// src: reasoned name
void* GameScript_mem_Actor_GetEquippedWeapon(void* apVM, void* auiStackID, void* apSelf, unsigned int arg1)
{
    Local local;
    void** result = Actor_GetCurrentWeapon(apSelf, &local, arg1);
    void* value = *result;

    Ref* r = (Ref*)local.m_p8;
    if (r != NULL && _InterlockedDecrement(&r->m_refCount) == 0)
        r->m_pVtbl->m_pfn0(r, 1);

    return value;
}
}   // namespace ns_GameScript_mem_Actor_GetEquippedWeapon

// @f4 0x141388c10  game/script/bindings/BGSActorBindings.cpp:1168
namespace ns_GameScript_mem_Actor_GetEquippedItemType {
// Papyrus native: returns the type code of the item in an equipment slot, or 0 when the slot is empty.
struct VirtualMachine;
struct Item;

struct TBO_InstanceData {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct ItemHandle {
    Item* object;
    TBO_InstanceData* block;
};

extern char str_has_no_AI_and_so_their_equipped_item_typ;

void* TESObjectREFR_GetEquipSlot(Actor* self, int32_t index);
ItemHandle* AIProcess_GetEquippedItem(void* container, ItemHandle* result, void* item);
int16_t BGSEquipType_GetEquipTypeID(Item* object);
void GameScript_LogFormError_TESForm(Actor* self, const char* message, VirtualMachine* vm, uint32_t stackId, int32_t severity);
void BSScript_IVirtualMachine_PostErrorToLogger_char_29(VirtualMachine* vm, const char* message, uint32_t stackId, int32_t severity);

int32_t GameScript_mem_Actor_GetEquippedItemType(VirtualMachine* apVM, uint32_t auiStackID, Actor* apSelf, int32_t arg1)
{
    if (apSelf->pCurrentProcess != 0) {
        void* item = TESObjectREFR_GetEquipSlot(apSelf, arg1);
        if (item != 0) {
            ItemHandle handle;
            Item* object = AIProcess_GetEquippedItem(apSelf->pCurrentProcess, &handle, item)->object;
            TBO_InstanceData* block = handle.block;
            if (block != 0 && _InterlockedDecrement(&block->uiRefCount) == 0) {
                block->DeleteThis(1);
            }
            if (object != 0) {
                return BGSEquipType_GetEquipTypeID(object);
            }
            return 0;
        }
        BSScript_IVirtualMachine_PostErrorToLogger_char_29(apVM, "Invalid slot index specified", auiStackID, 2);
        return 0;
    }
    GameScript_LogFormError_TESForm(apSelf, &str_has_no_AI_and_so_their_equipped_item_typ, apVM, auiStackID, 2);
    return 0;
}
}   // namespace ns_GameScript_mem_Actor_GetEquippedItemType

// @f4 0x141388db0  game/script/bindings/BGSActorBindings.cpp:1210
namespace ns_GameScript_mem_Actor_GetFactionReaction {
struct ICachedErrorMessage
{
    void* vftable;
    const char* message;
    BSFixedString cached;
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

extern "C" unsigned int Actor_GetFactionFightReaction(void*, void*);
extern "C" void BSScript_ICachedErrorMessage_ctor(void*) throw();
extern "C" void BSFixedString_ctor(void*);
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);
extern char str_Cannot_get_faction_reaction_against_a_No[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

unsigned int GameScript_mem_Actor_GetFactionReaction(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, void* arg1)
{
    unsigned int reaction = 0;
    if (arg1)
        reaction = Actor_GetFactionFightReaction(apSelf, arg1);
    else
    {
        ICachedErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.message = str_Cannot_get_faction_reaction_against_a_No;
        BSFixedString_ctor(&error.cached);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
        BSFixedString_dtor(&error.cached);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return reaction;
}
}   // namespace ns_GameScript_mem_Actor_GetFactionReaction

// @f4 0x141388e50  game/script/bindings/BGSActorBindings.cpp:1225
namespace ns_GameScript_mem_Actor_GetHighestRelationshipRank {
extern const int32_t BGSRelationship_iNumericValueForRelationShip[]; // a value per type

void* Actor_GetActorBase(void* object);
void* TESNPC_GetBestRelationship(void* object);
int32_t BGSRelationship_GetRelationshipLevel(void* object); // the type index

// Reasoned: looks up the value for the type of the object found from the third argument.
struct GameScript_mem_Actor_GetHighestRelationshipRank_Handler
{
    int32_t GameScript_mem_Actor_GetHighestRelationshipRank(void* a, void* object);
};

int32_t GameScript_mem_Actor_GetHighestRelationshipRank_Handler::GameScript_mem_Actor_GetHighestRelationshipRank(void* auiStackID, void* apSelf)
{
    void* found = TESNPC_GetBestRelationship(Actor_GetActorBase(apSelf));
    if (found)
        return BGSRelationship_iNumericValueForRelationShip[BGSRelationship_GetRelationshipLevel(found)];
    return 0;
}
}   // namespace ns_GameScript_mem_Actor_GetHighestRelationshipRank

// @f4 0x141388e90  game/script/bindings/BGSActorBindings.cpp:1243
namespace ns_GameScript_mem_Actor_GetKiller {
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(unsigned *handle, void **outPtr);

typedef char (*VFn0)(void *, int);
typedef void (*VFn1)(void *);

struct RefObj {
    void **vt;
    long refs;
};

__forceinline void dec_ref(RefObj *q) {
    long r = _InterlockedExchangeAdd(&q->refs, -1) - 1;
    if ((r & 0x3ff) == 0)
        ((VFn1 *)q->vt)[1](q);
}

void *GameScript_mem_Actor_GetKiller(void *apVM, void *auiStackID, void *obj) {
    void *p = obj;
    if (((VFn0 *)*(void ***)p)[0x600 / 8](p, 0)) {
        unsigned handle = *(unsigned *)((char *)p + 0x384);
        void *found = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &found);
        p = found;
        if (p)
            dec_ref((RefObj *)((char *)p + 0x20));
        return p;
    }
    return 0;
}
}   // namespace ns_GameScript_mem_Actor_GetKiller

// @f4 0x141388f10  game/script/bindings/BGSActorBindings.cpp:1258
namespace ns_GameScript_mem_Actor_GetForcedLandingMarker {
// The header at +0x20 of a form reference: its second virtual slot deletes
// the object.  src: reasoned name
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    long m_uiRefCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A resolved form reference.  src: reasoned name
struct FormRef {
    char pad00[0x20];         // +0x00
    NiRefObject header;  // +0x20
};

// An object that owns a form handle.  src: reasoned name
struct HandleOwner {
    char pad00[0x100];  // +0x00
    void* handle;       // +0x100
};

// Reads the form id stored in a handle.  src: reasoned name
extern "C" uint32_t* ExtraDataList_GetForcedLandingMarker(void* handle, uint32_t* formId);

// Resolves a form id to a reference in the caller's slot.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* formId, FormRef** out);

// Resolves the owner's handle to a form reference and drops the temporary.
// src: reasoned name
FormRef* GetFormRef(void* apVM, void* auiStackID, HandleOwner* owner)
{
    uint32_t formId;
    uint32_t* id = ExtraDataList_GetForcedLandingMarker(owner->handle, &formId);

    FormRef* spref = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(id, &spref);

    if (spref != NULL)
        spref->header.Release();

    return spref;
}
}   // namespace ns_GameScript_mem_Actor_GetForcedLandingMarker

// @f4 0x141388f90  game/script/bindings/BGSActorBindings.cpp:1287
namespace ns_GameScript_mem_Actor_GetLowestRelationshipRank {
uint64_t Actor_GetActorBase(uint64_t);
uint64_t TESNPC_GetWorstRelationship(uint64_t);
uint64_t BGSRelationship_GetRelationshipLevel(uint64_t);

extern unsigned char BGSRelationship_iNumericValueForRelationShip[];

uint64_t GameScript_mem_Actor_GetLowestRelationshipRank(uint64_t apVM, uint64_t auiStackID, uint64_t apSelf)
{
    const uint64_t callResult1 = Actor_GetActorBase(apSelf);
    const uint64_t callResult2 = TESNPC_GetWorstRelationship(callResult1);
    if (!(callResult2 == 0)) {
        const uint64_t callResult3 = BGSRelationship_GetRelationshipLevel(callResult2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(BGSRelationship_iNumericValueForRelationShip) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult3)))) * 4));
        return static_cast<uint64_t>(value4);
    }
    return callResult2;
}
}   // namespace ns_GameScript_mem_Actor_GetLowestRelationshipRank

// @f4 0x141388fd0  game/script/bindings/BGSActorBindings.cpp:1304
namespace ns_GameScript_mem_Actor_GetPlayerControls {
char* Actor_QMovementControllerNPC(char*);
bool MovementControllerNPC_GetControlsDriven(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_Actor_GetPlayerControls(char* apVM, char* auiStackID, char* apSelf)
{
    char* result1 = Actor_QMovementControllerNPC(apSelf);
    char* value2 = *reinterpret_cast<char**>(result1);
    if (value2 != 0) {
        char* result3 = Actor_QMovementControllerNPC(apSelf);
        char* value4 = *reinterpret_cast<char**>(result3);
        return MovementControllerNPC_GetControlsDriven(value4);
    }
    return false;
}
}   // namespace ns_GameScript_mem_Actor_GetPlayerControls

// @f4 0x141389110  game/script/bindings/BGSActorBindings.cpp:1346
namespace ns_GameScript_mem_Actor_HasDetectionLOS {
struct ScriptVM;
struct ScriptObject;
struct Form;

bool GameScript_CheckDetectionLOSValid(ScriptObject* object, Form* form, ScriptVM* vm, uint32_t stackId);
bool GameScript_DetectionLOSToTarget(ScriptObject* object, Form* form, bool* isActor);

bool GameScript_mem_Actor_HasDetectionLOS(ScriptVM* apVM, uint32_t auiStackID, ScriptObject* apSelf, Form* arg1)
{
    if (GameScript_CheckDetectionLOSValid(apSelf, arg1, apVM, auiStackID))
    {
        bool btemp = false;
        return GameScript_DetectionLOSToTarget(apSelf, arg1, &btemp);
    }
    return false;
}
}   // namespace ns_GameScript_mem_Actor_HasDetectionLOS

// @f4 0x141389170  game/script/bindings/BGSActorBindings.cpp:1364
namespace ns_GameScript_mem_Actor_HasFamilyRelationship {
void* Actor_GetActorBase(void* p) throw();
void* BGSRelationship_GetRelationship(void* a, void* b) throw();
bool BGSRelationship_GetFamilyRelationship(void* p) throw();
bool TESNPC_HasFamilyRelationship(void* p) throw();

bool GameScript_mem_Actor_HasFamilyRelationship(void* apVM, void* auiStackID, void* apSelf, void* arg1)
{
    void* x = Actor_GetActorBase(apSelf);
    if (arg1) {
        void* h = BGSRelationship_GetRelationship(x, Actor_GetActorBase(arg1));
        if (h) { if (BGSRelationship_GetFamilyRelationship(h)) return true; }
        return false;
    }
    return TESNPC_HasFamilyRelationship(x);
}
}   // namespace ns_GameScript_mem_Actor_HasFamilyRelationship

// @f4 0x1413892c0  game/script/bindings/BGSActorBindings.cpp:1408
namespace ns_GameScript_mem_Actor_IsAlarmed {
// True when the actor's current package is of package type 21; the package is looked up again for the test.
// Written after the matched Skyrim SE source of a function with the same shape (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage
{
public:
    uint8_t unknown000[0x20];
    PACKAGE_DATA data;   // 20
};

// The actor's current package; null when the actor has no process.
TESPackage* Actor_GetCurrentPackage(const Actor* actor);

bool GameScript_mem_Actor_IsAlarmed(void*, uint32_t, Actor* apSelf)
{
    return Actor_GetCurrentPackage(apSelf) && Actor_GetCurrentPackage(apSelf)->data.packType == 21;
}
}   // namespace ns_GameScript_mem_Actor_IsAlarmed

// @f4 0x141389300  game/script/bindings/BGSActorBindings.cpp:1420
namespace ns_GameScript_mem_Actor_IsAllowedToFly {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CanFly(void*, void*, void*);

void GameScript_mem_Actor_IsAllowedToFly(void* apVM, void* auiStackID, void* apSelf)
{
    Actor_CanFly(apSelf, auiStackID, apSelf);
}
}   // namespace ns_GameScript_mem_Actor_IsAllowedToFly

// @f4 0x141389310  game/script/bindings/BGSActorBindings.cpp:1432
namespace ns_GameScript_mem_Actor_IsArrested {
struct Arg2;

struct Arg2
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char AIProcess_GetArrested(unsigned __int64);

unsigned char GameScript_mem_Actor_IsArrested(void*, void*, Arg2* apSelf)
{
	unsigned __int64 u3002 = apSelf->u300;
	if (u3002)
	{
	unsigned char arrested = AIProcess_GetArrested(u3002);
	unsigned __int64 v1 = arrested;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_GameScript_mem_Actor_IsArrested

// @f4 0x141389340  game/script/bindings/BGSActorBindings.cpp:1444
namespace ns_GameScript_mem_Actor_IsBleedingOut {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsBleedingOut" (native function of the script class Actor)
bool IsBleedingOut(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    const unsigned int essentialDownState = 7;
    const unsigned int bleedoutState = 8;
    const unsigned int lifeState = apSelf->nLifeState;
    return lifeState == essentialDownState || lifeState == bleedoutState;
}

}
}   // namespace ns_GameScript_mem_Actor_IsBleedingOut

// @f4 0x141389360  game/script/bindings/BGSActorBindings.cpp:1457
namespace ns_GameScript_mem_Actor_IsDead {
namespace BSScript {
class IVirtualMachine;
}

enum BIPED_OBJECT;
class Explosion;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;
class TESActorBase;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class TESBoundObject;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0> class BSScrapArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
};

class Actor : public TESObjectREFR
{
};

namespace GameScript {

// src: STRING "IsDead" (native function of the script class Actor)
bool IsDead(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    return apSelf->IsDead(true);
}

}
}   // namespace ns_GameScript_mem_Actor_IsDead

// @f4 0x141389380  game/script/bindings/BGSActorBindings.cpp:1470
namespace ns_GameScript_mem_Actor_IsDetectedBy {
void BSFixedString_ctor(FixedString* self) throw();
void BSFixedString_dtor(FixedString* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    ErrorMessageBase_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}


int Actor_RequestDetectionLevel(Actor* a, Actor* b, int mode);

bool GameScript_mem_Actor_IsDetectedBy(BSScript::Logger* apVM, uint32_t auiStackID, Actor* apSelf, Actor* arg1)
{
    if (arg1)
    {
        if (apSelf->pCurrentProcess && arg1->pCurrentProcess)
            return Actor_RequestDetectionLevel(arg1, apSelf, DETECTION_PRIORITY_NORMAL) > 0;
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot be detected by a None actor");
        apVM->Log(&msg, auiStackID, 2);
        BSFixedString_dtor(&msg.text);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    return false;
}
}   // namespace ns_GameScript_mem_Actor_IsDetectedBy

// @f4 0x141389440  game/script/bindings/BGSActorBindings.cpp:1489
namespace ns_GameScript_mem_Actor_IsDismembered {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class BSFixedString;

extern const char* pLimbEnumNames[];
extern const char str_Cannot_find_limb_s_in_IsDismembered_func[];

extern bool operator_eq_char_BSFixedString(const char* a, const BSFixedString& b);
extern uint32_t BSFixedString_QLength(const BSFixedString* s);
extern const char* BSFixedString_QString(const BSFixedString* s);
extern bool TESObjectREFR_GetDismembered(Actor* self, int limb);
extern int BSsprintf_char_uint64(char* buf, size_t size, const char* fmt, ...);
extern void GameScript_LogFormError_TESForm(const Actor* form, const char* msg, BSScript::IVirtualMachine* vm, unsigned int stackId, int severity);

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141389440
bool mem_Actor_IsDismembered(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, const BSFixedString& arg1) {
    bool bDismembered = false;
    int i;
    for (i = 0; !bDismembered && i < 26; ++i) {
        if (operator_eq_char_BSFixedString(pLimbEnumNames[i], arg1) || BSFixedString_QLength(&arg1) == 0) {
            if (TESObjectREFR_GetDismembered(apSelf, i)) {
                bDismembered = true;
            }
        }
    }
    if (BSFixedString_QLength(&arg1) != 0 && i == 26) {
        char smessageBuffer[256];
        BSsprintf_char_uint64(smessageBuffer, sizeof(smessageBuffer), str_Cannot_find_limb_s_in_IsDismembered_func, BSFixedString_QString(&arg1));
        GameScript_LogFormError_TESForm(apSelf, smessageBuffer, apVM, auiStackID, 2);
    }
    return bDismembered;
}

} // namespace
} // namespace GameScript
}   // namespace ns_GameScript_mem_Actor_IsDismembered

// @f4 0x141389540  game/script/bindings/BGSActorBindings.cpp:1520
namespace ns_GameScript_mem_Actor_IsEquipped {
class Actor;

struct ICachedErrorMessage
{
    const void* vftable;
    const char* message;
};

class IVirtualMachine
{
public:
    virtual void Slot00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0a() = 0;
    virtual void Slot0b() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void CreateStruct() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1a() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void Slot1c() = 0;
    virtual void Slot1d() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void Slot2d() = 0;
    virtual void Slot2e() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent() = 0;
    virtual void UnregisterForLogEvent() = 0;
    virtual void RegisterForStatsEvent() = 0;
    virtual void UnregisterForStatsEvent() = 0;
    virtual void PostError(ICachedErrorMessage* message, unsigned int stackID, int severity) = 0;
    virtual ~IVirtualMachine() {}
};

struct FormArrayBuffer
{
    TESForm** pData;
    uint32_t capacity;
};

struct FormArray
{
    FormArrayBuffer buffer;
    uint32_t count;

    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : buffer.pData; }
    TESForm** end() const { return empty() ? 0 : buffer.pData + count; }
};

struct FormList : TESForm
{
    FormArray arrayOfForms;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void BSScript_ICachedErrorMessage_ctor(void*) throw();
void* BSFixedString_ctor(void*);
void BSFixedString_dtor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void GameScript_LogFormError_TESForm(const TESForm*, const char*, IVirtualMachine*, unsigned int, int);
bool TESObjectREFR_WearingObject(Actor*, TESBoundObject*, unsigned int*);

bool GameScript_mem_Actor_IsEquipped(IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1)
{
    ICachedErrorMessage cachedMessage;
    BSFixedString fixedString[2];

    if (arg1 != 0)
    {
        if (arg1->cFormType == 0x5e)
        {
            FormList* list = static_cast<FormList*>(arg1);
            for (TESForm* object : list->arrayOfForms)
            {
                if (object->IsBoundObject())
                {
                    if (TESObjectREFR_WearingObject(apSelf, reinterpret_cast<TESBoundObject*>(object), 0))
                        return true;
                }
            }
        }
        else
        {
            if (arg1->IsBoundObject())
                return TESObjectREFR_WearingObject(apSelf, reinterpret_cast<TESBoundObject*>(arg1), 0);
            GameScript_LogFormError_TESForm(arg1, "has no 3d and cannot be equipped", apVM, auiStackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&cachedMessage);
        cachedMessage.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        cachedMessage.message = "Cannot check to for a None item to be equipped";
        BSFixedString_ctor(fixedString);
        apVM->PostError(&cachedMessage, auiStackID, 2);
        BSFixedString_dtor(fixedString);
        BSScript_ICachedErrorMessage_dtor(&cachedMessage);
    }
    return false;
}
}   // namespace ns_GameScript_mem_Actor_IsEquipped

// @f4 0x1413896b0  game/script/bindings/BGSActorBindings.cpp:1529
namespace ns_BGSActorBindings_lambda_56027774_operator_call {
struct Form;
struct FormCollection;

struct FormDispatch
{
    void (*baseMethods[46])();
    bool (*IsEligible)(Form*);
};

struct Form
{
    const FormDispatch* dispatch;
};

struct CollectionHandle
{
    FormCollection* collection;
};

struct SearchVisitor
{
    const CollectionHandle* source;
    bool* found;
};

bool TESObjectREFR_WearingObject(FormCollection*, Form*, uint32_t*);

uint32_t BGSActorBindings_lambda_56027774_operator_call(const SearchVisitor* visitor, Form* apForm)
{
    if (apForm->dispatch->IsEligible(apForm) &&
        TESObjectREFR_WearingObject(visitor->source->collection, apForm, 0))
    {
        *visitor->found = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSActorBindings_lambda_56027774_operator_call

// @f4 0x141389710  game/script/bindings/BGSActorBindings.cpp:1560
namespace ns_GameScript_mem_Actor_IsPlayersLastRiddenHorse {
char* TESObjectREFR_GetHandle(char*, uint64_t*);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_Actor_IsPlayersLastRiddenHorse(char* apVM, char* auiStackID, char* apSelf)
{
    uint64_t out1;
    uint64_t out2;
    char* value1 = pPlayer_2;
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint64_t*)>(value1))[285](value1, &out2);
    char* result4 = TESObjectREFR_GetHandle(apSelf, &out1);
    uint32_t value5 = *reinterpret_cast<uint32_t*>(result3);
    uint32_t value6 = *reinterpret_cast<uint32_t*>(result4);
    bool value7 = value6 == value5;
    return value7;
}
}   // namespace ns_GameScript_mem_Actor_IsPlayersLastRiddenHorse

// @f4 0x141389760  game/script/bindings/BGSActorBindings.cpp:1573
namespace ns_GameScript_mem_Actor_GetRelationshipRank {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

struct Actor;

void* Actor_GetActorBase(Actor* actor);
int BGSRelationship_GetRelationshipLevel_TESNPC(void* a, void* b);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Cannot_determine_relationship_rank_with;
extern int BGSRelationship_iNumericValueForRelationShip[];

// Papyrus native: returns the relationship rank between the actor and akOther.
int GameScript_mem_Actor_GetRelationshipRank(IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, Actor* arg1)
{
    int rank = 4;
    if (arg1 != 0) {
        void* a = Actor_GetActorBase(apSelf);
        void* b = Actor_GetActorBase(arg1);
        if (a != 0 && b != 0) {
            rank = BGSRelationship_GetRelationshipLevel_TESNPC(a, b);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = (const char*)&str_Cannot_determine_relationship_rank_with;
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
    return BGSRelationship_iNumericValueForRelationShip[rank];
}
}   // namespace ns_GameScript_mem_Actor_GetRelationshipRank

// @f4 0x141389840  game/script/bindings/BGSActorBindings.cpp:1593
namespace ns_GameScript_mem_Actor_GetSitState {
class Actor;
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace {

struct SitStateVtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void* slotB0;
    void* slotB8;
    void* slotC0;
    void* slotC8;
    void* slotD0;
    void* slotD8;
    void* slotE0;
    void* slotE8;
    void* slotF0;
    void* slotF8;
    void* slot100;
    void* slot108;
    void* slot110;
    void* slot118;
    unsigned int(__fastcall* GetSitState)(void*);
};

struct ActorStateView {
    SitStateVtable* vtable;
};

unsigned int mem_Actor_GetSitState(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf) // src: PC_PDB_2019 0x141389840
{
    ActorStateView* stateView = reinterpret_cast<ActorStateView*>(reinterpret_cast<char*>(apSelf) + 0x128);
    int sitState = static_cast<int>(stateView->vtable->GetSitState(stateView));

    unsigned int result = 0;
    switch (sitState) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        break;
    }
    return result;
}

} // namespace
} // namespace GameScript
}   // namespace ns_GameScript_mem_Actor_GetSitState

// @f4 0x1413898a0  game/script/bindings/BGSActorBindings.cpp:1623
namespace ns_GameScript_mem_Actor_GetSleepState {
// The vtable, with the entry this function uses.  src: reasoned name
struct VT
{
    char pad000[0x120];
    int (*m_pVf120)(void* aObj);   // 0x120
};

// The queried object.  src: reasoned name
struct Obj
{
    VT* m_pVtable;   // 0x00
};

// Maps the queried state to a code.
// src: reasoned name
int GameScript_mem_Actor_GetSleepState(void* apVM, void* auiStackID, char* apSelf, void* a4)
{
    Obj* o = (Obj*)(apSelf + 0x128);
    int r = o->m_pVtable->m_pVf120(o);

    switch (r)
    {
    case 5:
    case 6:
        return 2;
    case 7:
        return 3;
    case 8:
        return 4;
    default:
        return 0;
    }
}
}   // namespace ns_GameScript_mem_Actor_GetSleepState

// @f4 0x141389900  game/script/bindings/BGSActorBindings.cpp:1652
namespace ns_GameScript_mem_Actor_IsInCell {
void BSFixedString_ctor(FixedString* self) throw();
void BSFixedString_dtor(FixedString* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    ErrorMessageBase_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Cell;

struct LocalActor
{
    uint8_t pad00[0xb8];
    Cell* cell;       // 0xb8
};

bool GameScript_mem_Actor_IsInCell(BSScript::Logger* apVM, uint32_t auiStackID, LocalActor* apSelf, Cell* arg1)
{
    bool result = false;
    if (arg1)
    {
        result = apSelf->cell == arg1;
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Actor can not be inside a None cell");
        apVM->Log(&msg, auiStackID, 2);
        BSFixedString_dtor(&msg.text);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    return result;
}
}   // namespace ns_GameScript_mem_Actor_IsInCell

// @f4 0x141389b50  game/script/bindings/BGSActorBindings.cpp:1711
namespace ns_GameScript_mem_Actor_KillSilent {
void GameScript_KillHelper(void*, void*, int, void*, uint32_t);

void GameScript_mem_Actor_KillSilent(void* apVM, uint32_t auiStackID, void* apSelf, void* arg1)
{
    GameScript_KillHelper(apSelf, arg1, 0, apVM, auiStackID);
}
}   // namespace ns_GameScript_mem_Actor_KillSilent

// @f4 0x141389b80  game/script/bindings/BGSActorBindings.cpp:1721
namespace ns_GameScript_mem_Actor_Kill {
void GameScript_KillHelper(void*, void*, bool, void*, uint32_t);

void GameScript_mem_Actor_Kill(void* apVM, uint32_t auiStackID, void* apSelf, void* arg1)
{
    GameScript_KillHelper(apSelf, arg1, true, apVM, auiStackID);
}
}   // namespace ns_GameScript_mem_Actor_Kill

// @f4 0x141389e50  game/script/bindings/BGSActorBindings.cpp:1826
namespace ns_GameScript_MoveToPackLocFunctor_LoadImpl {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : handle(o.handle) {}
    uint32_t handle;
};



class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);

    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class Actor : public TESForm
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    volatile long refCount;     // 0x08
};

struct GameVM
{
    char pad00[0xb0];
    IVirtualMachine* spField;        // 0xb0
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;       // GameVM* pinstanceS

namespace GameScript {
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID);
}

struct MoveToPackLocFunctor
{
    char pad00[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;      // 0x10
    IVirtualMachine* pVM;                                                   // 0x18
    bool LoadImpl(const BSStorage& aStorage, uint32_t, bool& arDataValid);
};

// src: PC_PDB_2019 0x141389e50
bool MoveToPackLocFunctor::LoadImpl(const BSStorage& aStorage, uint32_t, bool& arDataValid)
{
    uint32_t formID = 0;
    bool bRead = GameScript::ReadFormIDFromSave(aStorage, formID);
    if (formID)
    {
        bool bFound;
        TESForm* form = TESForm::GetFormByNumericID(formID);
        if (form && form->formType == 0x41)
        {
            bFound = true;
            hActor = static_cast<Actor*>(form)->GetActorHandle();
        }
        else
            bFound = false;
        arDataValid = arDataValid && bFound;
    }
    IVirtualMachine* newVM = BSTSingletonSDMBase_pinstanceS_GameVM->spField;
    IVirtualMachine* oldVM = pVM;
    if (newVM != oldVM)
    {
        if (newVM)
            _InterlockedIncrement(&newVM->refCount);
        pVM = newVM;
        if (oldVM && AtomicDecrement(&oldVM->refCount) == 0)
            delete oldVM;
    }
    return bRead;
}
}   // namespace ns_GameScript_MoveToPackLocFunctor_LoadImpl

// @f4 0x14138a0d0  game/script/bindings/BGSActorBindings.cpp:1886
namespace ns_GameScript_mem_Actor_OpenInventory {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x2d0];
    int m2d0; // +0x2d0
};

unsigned int ContainerMenu_OpenContainerMenu(Object*, int, int, unsigned char);

unsigned int GameScript_mem_Actor_OpenInventory(void* apVM, void* auiStackID, Object* apSelf, unsigned char arg1)
{
    if ((((unsigned int)apSelf->m2d0 >> 0x1a) & 1) != 0 || arg1 != 0)
    {
        return ContainerMenu_OpenContainerMenu(apSelf, 0 + 3, 0, arg1);
    }
    return (unsigned int)apSelf->m2d0 >> 0x1a;
}
}   // namespace ns_GameScript_mem_Actor_OpenInventory

// @f4 0x14138a1f0  game/script/bindings/BGSActorBindings.cpp:1931
namespace ns_GameScript_mem_Actor_PlayIdle {
void GameScript_PlayIdle(void* target, void* data, void* extra, void* source, uint32_t value);

// Forwards to GameScript_PlayIdle with the arguments reordered and no extra data.
void GameScript_mem_Actor_PlayIdle(void* apVM, uint32_t auiStackID, void* apSelf, void* arg1)
{
    GameScript_PlayIdle(apSelf, arg1, 0, apVM, auiStackID);
}
}   // namespace ns_GameScript_mem_Actor_PlayIdle

// @f4 0x14138a220  game/script/bindings/BGSActorBindings.cpp:1943
namespace ns_GameScript_mem_Actor_PlayIdleWithTarget {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class TESIdleForm;
class TESObjectREFR;

namespace GameScript {

// The shared helper of the script functions that play an idle
namespace {
bool PlayIdle(Actor* apActor, TESIdleForm* apIdle, TESObjectREFR* apTarget, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);
}

// src: STRING "PlayIdleWithTarget" (native function of the script class Actor)
bool PlayIdleWithTarget(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESIdleForm* arg1, TESObjectREFR* arg2)
{
    return PlayIdle(apSelf, arg1, arg2, apVM, auiStackID);
}

}
}   // namespace ns_GameScript_mem_Actor_PlayIdleWithTarget

// @f4 0x14138a250  game/script/bindings/BGSActorBindings.cpp:1953
namespace ns_GameScript_mem_Actor_PlaySubGraphAnimation {
// src: reasoned name; reference-counted object returned by event target resolution.
struct BSAnimationGraphManager {
    virtual ~BSAnimationGraphManager();
    long uiRefCount;
};

// src: reasoned names; interface whose fifth slot resolves an event target.
struct IAnimationGraphManagerHolder {
    virtual void Unknown0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Resolve(BSAnimationGraphManager** target);
};

// src: reasoned names; services preceding the embedded target resolver.
struct EventContext {
    void* virtualTable;
    void* typeRegistry;
    void* scriptLoader;
    void* objectRegistry;
    void* handlePolicy;
    void* bindPolicy;
    void* stackRegistry;
    void* eventRegistry;
    void* errorLogger;
    IAnimationGraphManagerHolder targetResolver;
};

extern bool BSAnimationGraphManager_SendEventToSubManagers(BSAnimationGraphManager* target, const void* eventName);
extern const char* BSFixedString_QString(const void* eventName);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);
extern void GameScript_LogFormError_TESForm(EventContext* context, const char* message, void* source,
                         unsigned int stackId, unsigned int severity);
extern "C" const char str_Actor_did_not_have_a_valid_Animation_Gra[];

// src: reasoned name; resolves a target, sends an event, and reports failures.
void SendEventWithDiagnostics(void* apVM, unsigned int auiStackID, EventContext* context,
                              const void* arg1)
{
    BSAnimationGraphManager* target = 0;
    if (context->targetResolver.Resolve(&target)) {
        if (!BSAnimationGraphManager_SendEventToSubManagers(target, arg1)) {
            char smessageBuffer[1024];
            FormatTextBuffer(smessageBuffer, sizeof(smessageBuffer),
                             "Failed to send event %s for unspecified reasons",
                             BSFixedString_QString(arg1));
            GameScript_LogFormError_TESForm(context, smessageBuffer, apVM, auiStackID, 2);
        }
    } else {
        GameScript_LogFormError_TESForm(context, str_Actor_did_not_have_a_valid_Animation_Gra, apVM, auiStackID, 2);
    }
    BSAnimationGraphManager* releasedTarget = target;
    if (releasedTarget && _InterlockedDecrement(&releasedTarget->uiRefCount) == 0)
        delete releasedTarget;
}
}   // namespace ns_GameScript_mem_Actor_PlaySubGraphAnimation

// @f4 0x14138a650  game/script/bindings/BGSActorBindings.cpp:2037
namespace ns_GameScript_mem_Actor_PlayIdleAction {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class BGSAction;
class TESObjectREFR;

namespace GameScript {

// The shared helper of the script functions that play an idle
namespace {
bool PlayIdleAction(Actor* apActor, BGSAction* apAction, TESObjectREFR* apTarget, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);
}

// src: STRING "PlayIdleAction" (native function of the script class Actor)
bool PlayIdleAction(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSAction* arg1, TESObjectREFR* arg2)
{
    return PlayIdleAction(apSelf, arg1, arg2, apVM, auiStackID);
}

}
}   // namespace ns_GameScript_mem_Actor_PlayIdleAction

// @f4 0x14138a680  game/script/bindings/BGSActorBindings.cpp:2046
namespace ns_GameScript_mem_Actor_SendAssaultAlarm {
void Actor_AttackAlarm(char*, char*, uint32_t);
uint32_t AIProcess_EnterCombat(char*, char*, char*, uint32_t);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_mem_Actor_SendAssaultAlarm(char* apVM, char* auiStackID, char* apSelf)
{
    char* value1 = pPlayer_2;
    Actor_AttackAlarm(apSelf, value1, 0);
    uint32_t value3 = *reinterpret_cast<uint32_t*>((apSelf + 0x2D0));
    uint32_t value4 = value3 >> 0x1e;
    if ((value4 & 1) == 0) {
        char* value5 = *reinterpret_cast<char**>((apSelf + 0x300));
        if (value5 != 0) {
            char* value6 = pPlayer_2;
            return AIProcess_EnterCombat(value5, apSelf, value6, 0);
        }
        return value4;
    }
    return value4;
}
}   // namespace ns_GameScript_mem_Actor_SendAssaultAlarm

// @f4 0x14138a790  game/script/bindings/BGSActorBindings.cpp:2075
namespace ns_GameScript_mem_Actor_SetAllowFlying {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct ActorStandIn {
    unsigned char field_00[0x10];
    uint32_t field_10;
    unsigned char field_14[0x130 - 0x14];
    uint32_t field_130;
    uint32_t field_134;
};

struct PlayerStandIn {
    unsigned char field_00[0xd0];
    void* field_d0;
};

bool Actor_IsInActiveCombat(void* object);
void* TESObjectREFR_GetWorldSpace(void* object);
void* Actor_FindClosestLandingZone(void* object, void* container, bool flag, bool allowCrash);
void Actor_InitiateLandingPackage(void* object, void* found, bool allowSearch, bool a4, bool a5, bool a6);
extern PlayerStandIn* pPlayer_2;

// Papyrus native: sets whether the actor may fly.
void GameScript_mem_Actor_SetAllowFlying(VirtualMachine* apVM, unsigned int auiStackID, ActorStandIn* apSelf, bool arg1, bool arg2, bool arg3)
{
    if (arg1) {
        apSelf->field_134 |= 0x100;
        return;
    }
    uint32_t mode = (apSelf->field_130 >> 14) & 7;
    bool hidden = ((apSelf->field_10 >> 11) & 1) != 0;
    if (mode != 0 && mode != 5 && !hidden && !Actor_IsInActiveCombat(apSelf)) {
        void* worldSpace = TESObjectREFR_GetWorldSpace(apSelf);
        if (worldSpace != 0 && worldSpace == TESObjectREFR_GetWorldSpace(pPlayer_2)) {
            void* found = Actor_FindClosestLandingZone(apSelf, &pPlayer_2->field_d0, true, arg2);
            if (found != 0 || arg3) {
                Actor_InitiateLandingPackage(apSelf, found, arg3, false, false, false);
            }
        }
    }
    apSelf->field_134 &= 0xfffffeff;
}
}   // namespace ns_GameScript_mem_Actor_SetAllowFlying

// @f4 0x14138a8f0  game/script/bindings/BGSActorBindings.cpp:2132
namespace ns_GameScript_mem_Actor_SetCriticalStage {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct Actor;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern void* TaskQueueInterface_pInstance;

void Actor_SetCriticalStage(Actor* self, uint32_t criticalStage);
void TaskQueueInterface_QueueActorApplyCriticalStage(void* singleton, Actor* self);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: sets the actor's critical stage, or reports a stage outside the valid range.
void GameScript_mem_Actor_SetCriticalStage(IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, uint32_t arg1)
{
    if (arg1 < 7) {
        Actor_SetCriticalStage(apSelf, arg1);
        TaskQueueInterface_QueueActorApplyCriticalStage(TaskQueueInterface_pInstance, apSelf);
        return;
    }
    char sbuffer[0x400];
    FormatTextBuffer(sbuffer, 0x400, "Actor critical stage of %u is invalid", arg1);
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    errorMessage.message = sbuffer;
    BSFixedString_ctor(&errorMessage.name);
    apVM->LogError(&errorMessage, auiStackID, 2);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
}
}   // namespace ns_GameScript_mem_Actor_SetCriticalStage

// @f4 0x14138a9c0  game/script/bindings/BGSActorBindings.cpp:2152
namespace ns_GameScript_mem_Actor_ChangeAnimFaceArchetype {
class Actor;
class BGSKeyword;

namespace BSScript
{
    class IVirtualMachine;
}

uint16_t BGSKeyword_GetIndexForTypedKeyword(BGSKeyword* keyword, uint32_t keywordType);
void GameScript_LogFormError_TESForm(BGSKeyword* form, const char* message, BSScript::IVirtualMachine* vm, uint32_t stackID, uint32_t severity);
void Actor_ChangeFaceArchetypeExpression(Actor* actor, BGSKeyword* archetype);

namespace PapyrusActor
{
    // src: STRING "ChangeAnimFaceArchetype" (registered as an Actor native)
    void ChangeAnimFaceArchetype(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, Actor* apSelf, BGSKeyword* arg1)
    {
        if (arg1 && BGSKeyword_GetIndexForTypedKeyword(arg1, ::BGSKeyword::AnimFaceArchetype) == 0xFFFF)
            GameScript_LogFormError_TESForm(arg1, "Is not a valid anim face archetype", apVM, auiStackID, 2);
        else
            Actor_ChangeFaceArchetypeExpression(apSelf, arg1);
    }
}
}   // namespace ns_GameScript_mem_Actor_ChangeAnimFaceArchetype

// @f4 0x14138ac00  game/script/bindings/BGSActorBindings.cpp:2205
namespace ns_GameScript_mem_Actor_SetEssential {
void ExtraDataList_OverrideEssential(char*, uint8_t);
void Actor_CalculateEssentialProtected(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetEssential(void* apVM, void* auiStackID, char* apSelf, uint8_t arg1)
{
    char* v1 = *reinterpret_cast<char**>((apSelf + 0x100));
    ExtraDataList_OverrideEssential(v1, arg1);
    Actor_CalculateEssentialProtected(apSelf);
}
}   // namespace ns_GameScript_mem_Actor_SetEssential

// @f4 0x14138ac30  game/script/bindings/BGSActorBindings.cpp:2219
namespace ns_GameScript_mem_Actor_SetFactionRank {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct Actor;
struct Faction;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void Actor_SetFactionRank(Actor* self, Faction* faction, bool flag);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: sets an actor's rank in a faction, or reports a None faction to the script VM.
void GameScript_mem_Actor_SetFactionRank(IVirtualMachine* apVM, uint32_t auiStackID, Actor* apSelf, Faction* arg1, bool arg2)
{
    if (arg1 != 0) {
        Actor_SetFactionRank(apSelf, arg1, arg2);
    }
    else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = "Cannot set the faction rank with a None faction";
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_Actor_SetFactionRank

// @f4 0x14138acd0  game/script/bindings/BGSActorBindings.cpp:2232
namespace ns_GameScript_mem_Actor_SetHeadTracking {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x130];
    int m130; // +0x130
};


int GameScript_mem_Actor_SetHeadTracking(void* apVM, void* auiStackID, Object* apSelf, unsigned char arg1)
{
    apSelf->m130 &= 0x7fffffff;
    apSelf->m130 |= arg1 << 0x1f;
    return arg1 << 0x1f;
}
}   // namespace ns_GameScript_mem_Actor_SetHeadTracking

// @f4 0x14138acf0  game/script/bindings/BGSActorBindings.cpp:2247
namespace ns_GameScript_mem_Actor_SetForcedLandingMarker {
extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

template<int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template<class T, class H>
class BSPointerHandle {
public:
    unsigned int handle;
    BSPointerHandle() : handle(0) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};


template<class T, class M>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* ref);
};

class ExtraDataList {
public:
    void SetForcedLandingMarker(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > marker);
};

struct Actor;
typedef void (*LandingMarkerFn)(Actor*, unsigned int);
struct ActorVTable {
    void* unusedSlots[13];
    LandingMarkerFn setForcedLandingMarker;
};
struct Actor {
    unsigned char reserved[0x100];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14138acf0
void mem_Actor_SetForcedLandingMarker(void* apVM, unsigned int auiStackID, Actor* apSelf, TESObjectREFR* arg1)
{
    unsigned int handle;
    if (arg1 != nullptr && !(arg1->m_uiRefCount & 0x3ff))
        handle = BSUntypedPointerHandle_21_5_hNull;
    else {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > result =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(arg1);
        handle = result.handle;
    }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hmarker;
    hmarker.handle = handle;
    apSelf->spExtraList->SetForcedLandingMarker(hmarker);
    ActorVTable* vtable = *(ActorVTable**)apSelf;
    LandingMarkerFn markerFn = vtable->setForcedLandingMarker;
    markerFn(apSelf, 0x80000000u);
}
}   // namespace ns_GameScript_mem_Actor_SetForcedLandingMarker

// @f4 0x14138ad50  game/script/bindings/BGSActorBindings.cpp:2263
namespace ns_GameScript_mem_Actor_SetLookAt {
struct Object;
struct Object2;
struct IVirtualMachine;

struct Object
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
    virtual void* AddChange(unsigned int);
    uint8_t pad8[0xf8];
    void* m100;
    uint8_t pad108[0x1f8];
    void* m300;
};

struct Object2
{
    uint8_t pad0[0xd0];
    unsigned char md0;
};

struct IVirtualMachine
{
    virtual void vf0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void vf22();
    virtual void vf23();
    virtual void CreateStruct();
    virtual void vf25();
    virtual void vf26();
    virtual void BindNativeMethod();
    virtual void vf28();
    virtual void vf29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void vf37();
    virtual void vf38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void vf45();
    virtual void vf46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void* vf60(void*, int, int);
};

struct StackObj30
{
    void* m0;
    const char* m8;
};

struct StackObj78
{
};

extern float real_3f800000;
extern float real_00800000;
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern unsigned char str_has_no_AI_process_and_cannot_have_its_lo[];
extern unsigned char str_Cannot_look_at_a_None_target[];
void ExtraDataList_SetHeadTrackTargetExtra(void*, void*);
void TESObjectREFR_SetTargeted(void*, unsigned char);
void* TESObjectREFR_GetHandle(void*, void*);
void Actor_SetLookAtTarget_NiPoint3(Object*, void*, float, float, float);
void AIProcess_SetScriptHeadTrackTarget(void*, void*, Object2*, Object2*);
void AIProcess_SetPathLookAtTarget(void*, void*);
void GameScript_LogFormError_TESForm(void*, const char*, void*, int, int);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_mem_Actor_SetLookAt(IVirtualMachine* apVM, int auiStackID, Object* apSelf, Object2* apArg4, unsigned char arg2)
{
    StackObj78 tmp;
    StackObj30 tmp2;
    unsigned char tmp3[16];
    if (apArg4 != 0)
    {
        if (apSelf->m300 != 0)
        {
            if (arg2 != 0)
            {
                Actor_SetLookAtTarget_NiPoint3(apSelf, &apArg4->md0, real_00800000, real_3f800000, real_3f800000);
                void* value2 = apSelf->m300;
                void* result2 = TESObjectREFR_GetHandle(apArg4, &tmp);
                AIProcess_SetPathLookAtTarget(value2, result2);
                TESObjectREFR_SetTargeted(apArg4, 1);
                apSelf->AddChange(0x80000000);
                return;
            }
            AIProcess_SetScriptHeadTrackTarget(apSelf->m300, apSelf, apArg4, apArg4);
            void* value8 = apSelf->m100;
            void* result7 = TESObjectREFR_GetHandle(apArg4, &tmp);
            ExtraDataList_SetHeadTrackTargetExtra(value8, result7);
            apSelf->AddChange(0x80000000);
            return;
        }
        GameScript_LogFormError_TESForm(apSelf, (const char*)str_has_no_AI_process_and_cannot_have_its_lo, apVM, auiStackID, 2);
        return;
    }
    BSScript_ICachedErrorMessage_ctor(&tmp2);
    tmp2.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    tmp2.m8 = (const char*)str_Cannot_look_at_a_None_target;
    BSFixedString_ctor(tmp3);
    apVM->vf60(&tmp2, auiStackID, 2);
    BSFixedString_dtor(tmp3);
    BSScript_ICachedErrorMessage_dtor(&tmp2);
}
}   // namespace ns_GameScript_mem_Actor_SetLookAt

// @f4 0x14138aed0  game/script/bindings/BGSActorBindings.cpp:2295
namespace ns_GameScript_mem_Actor_SetOutfit {
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError };
}
}
class TESForm {};
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1 };
class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS flag);
};
class TESNPC {
public:
    char pad[0x2b0];
    BGSOutfit* defaultOutfit;
    BGSOutfit* sleepOutfit;
};
class TESObjectREFR : public TESForm {
public:
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xa4];
    TESObjectCELL* loaded;
    char pad2[0x20];
    TESNPC* baseForm;
    char pad3[0x218];
    AIProcess* currentProcess;
    char pad4[0x138];
    unsigned int moreFlags;
    void RemoveOutfitItems(BGSOutfit* outfit);
    void AddWornOutfit(BGSOutfit* outfit, bool update);
    bool InitInventoryIfRequired(bool force);
};
typedef TESObjectREFR Actor;
void TESNPC_SetSleepOutfit(TESNPC* npc, BGSOutfit* outfit);
void TESNPC_SetDefaultOutfit(TESNPC* npc, BGSOutfit* outfit);

namespace GameScript {
void LogFormError(const TESForm* form, const char* msg, BSScript::IVirtualMachine* vm, unsigned int stackID, BSScript::ErrorLogger::Severity severity);
}

// src: PC_PDB_2019 0x14138aed0
void mem_Actor_SetOutfit(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSOutfit* arg1, bool arg2)
{
    if (arg1) {
    TESNPC* npc = apSelf->baseForm;
    if (arg2) {
        if (arg1 == npc->sleepOutfit)
            return;
        apSelf->RemoveOutfitItems(npc->sleepOutfit);
        TESNPC_SetSleepOutfit(npc, arg1);
    } else {
        if (arg1 == npc->defaultOutfit)
            return;
        apSelf->RemoveOutfitItems(npc->defaultOutfit);
        TESNPC_SetDefaultOutfit(npc, arg1);
        apSelf->moreFlags &= ~0x1000u;
    }
    apSelf->InitInventoryIfRequired(false);
    bool update = !((apSelf->flags >> 11) & 1);
    bool hasLoaded = !apSelf->loaded || apSelf->loaded->cCellState;
    if (!hasLoaded || !apSelf->currentProcess)
        update = false;
    apSelf->AddWornOutfit(arg1, update);
    if (update)
        apSelf->currentProcess->Set3DUpdateFlag(RESET_3D_MODEL);
    } else {
        GameScript::LogFormError(apSelf, "Cannot set sleep or default outfit to None", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace ns_GameScript_mem_Actor_SetOutfit

// @f4 0x14138aff0  game/script/bindings/BGSActorBindings.cpp:2347
namespace ns_GameScript_mem_Actor_SetPlayerControls {
char* Actor_QMovementControllerNPC(char*);
void Actor_SetProcessMe(char*, bool, uint32_t);
char* MovementControllerNPC_SetAIDriven(char*);
char* MovementControllerNPC_SetControlsDriven(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_mem_Actor_SetPlayerControls(char* apVM, char* auiStackID, char* apSelf, uint8_t arg1)
{
    char* result1 = Actor_QMovementControllerNPC(apSelf);
    char* value2 = *reinterpret_cast<char**>(result1);
    if (value2 != 0) {
        bool value3 = arg1 == 0;
        Actor_SetProcessMe(apSelf, value3, 0);
        char* result5 = Actor_QMovementControllerNPC(apSelf);
        char* value6 = *reinterpret_cast<char**>(result5);
        if (arg1 != 0) {
            return MovementControllerNPC_SetControlsDriven(value6);
        }
        char* result7 = MovementControllerNPC_SetAIDriven(value6);
        return result7;
    }
    return result1;
}
}   // namespace ns_GameScript_mem_Actor_SetPlayerControls

// @f4 0x14138b060  game/script/bindings/BGSActorBindings.cpp:2366
namespace ns_GameScript_mem_Actor_SetPlayerResistingArrest {
void* Actor_GetCrimeTrackingFaction(void*);
void Actor_SetPlayerResistingArrest(void*, bool, void*);

void GameScript_mem_Actor_SetPlayerResistingArrest(void*, void*, void* apSelf)
{
    Actor_SetPlayerResistingArrest(apSelf, true, Actor_GetCrimeTrackingFaction(apSelf));
}
}   // namespace ns_GameScript_mem_Actor_SetPlayerResistingArrest

// @f4 0x14138b090  game/script/bindings/BGSActorBindings.cpp:2380
namespace ns_GameScript_mem_Actor_SetProtected {
void ExtraDataList_OverrideProtected(char*, uint8_t);
void Actor_CalculateEssentialProtected(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetProtected(void* apVM, void* auiStackID, char* apSelf, uint8_t arg1)
{
    char* v1 = *reinterpret_cast<char**>((apSelf + 0x100));
    ExtraDataList_OverrideProtected(v1, arg1);
    Actor_CalculateEssentialProtected(apSelf);
}
}   // namespace ns_GameScript_mem_Actor_SetProtected

// @f4 0x14138b0c0  game/script/bindings/BGSActorBindings.cpp:2393
namespace ns_GameScript_mem_Actor_SetRace {
uint64_t Actor_SwitchRace(uint64_t, uint64_t, bool, uint8_t);
uint64_t TES_IsCellLoaded(uint64_t, uint64_t, uint32_t);
uint64_t AIProcess_Set3DUpdateFlag(uint64_t, uint32_t);
uint64_t ModelLoader_QueueReference(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t tes_2;
extern uint64_t BSTSingletonSDMBase_pinstanceS_ModelLoader;

uint64_t GameScript_mem_Actor_SetRace(uint64_t apVM, uint64_t auiStackID, uint64_t apSelf, uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apSelf + 0x418);
    if (arg1 == value1) {
        return arg1;
    }
    const uint64_t value2 = TESObjectREFR_pPlayerRefr;
    const uint64_t callResult1 = Actor_SwitchRace(apSelf, arg1, apSelf == value2, 1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(apSelf + 0xb8);
    if (value4 == 0) {
        return callResult1;
    }
    const uint64_t value5 = tes_2;
    const uint64_t callResult2 = TES_IsCellLoaded(value5, value4, 0);
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(apSelf + 0x300);
    AIProcess_Set3DUpdateFlag(value7, 0x17);
    const uint64_t value9 = BSTSingletonSDMBase_pinstanceS_ModelLoader;
    return ModelLoader_QueueReference(value9, apSelf, IO_TASK_PRIORITY_CRITICAL, 0);
}
}   // namespace ns_GameScript_mem_Actor_SetRace

// @f4 0x14138b310  game/script/bindings/BGSActorBindings.cpp:2473
namespace ns_GameScript_mem_Actor_SetRestrained {
extern void Actor_SetRestrained(void* self, bool flag);
extern void Actor_ClearPath(void* self);

bool GameScript_mem_Actor_SetRestrained(void*, uint32_t, void* apSelf, bool arg1)
{
    typedef bool (*SlotFn)(void*, uint32_t);
    void* const* vtable = *reinterpret_cast<void* const* const*>(apSelf);
    bool ok = !reinterpret_cast<SlotFn>(vtable[192])(apSelf, 0);
    if (ok) {
        Actor_SetRestrained(apSelf, arg1);
        if (arg1) {
            Actor_ClearPath(apSelf);
        }
    }
    return ok;
}
}   // namespace ns_GameScript_mem_Actor_SetRestrained

// @f4 0x14138b370  game/script/bindings/BGSActorBindings.cpp:2496
namespace ns_GameScript_mem_Actor_SetAvoidPlayer {
uint64_t GameScript_LogFormError_TESForm(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t AIProcess_SetAvoidPlayer(uint64_t, uint8_t);

extern unsigned char str_has_no_AI_process_so_cannot_SetAvoidPlay[];

uint64_t GameScript_mem_Actor_SetAvoidPlayer(uint64_t apVM, uint64_t auiStackID, uint64_t apSelf, uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(apSelf + 0x300);
    if (!(value101 == 0)) {
        return AIProcess_SetAvoidPlayer(value101, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg1))));
    } else {
        const uint64_t callResult561 = GameScript_LogFormError_TESForm(apSelf, reinterpret_cast<uintptr_t>(str_has_no_AI_process_so_cannot_SetAvoidPlay), apVM, static_cast<uint32_t>(auiStackID), 2);
        return callResult561;
    }
}
}   // namespace ns_GameScript_mem_Actor_SetAvoidPlayer

// @f4 0x14138b3c0  game/script/bindings/BGSActorBindings.cpp:2513
namespace ns_GameScript_mem_Actor_SetCommandState {
extern void* BSTSingletonSDMBase_pinstanceS_ViewCaster;

struct Identifiable
{
    uint32_t id;
};

Identifiable* TESObjectREFR_GetHandle(void* item, uint32_t* out);
Identifiable* ViewCasterBase_QActivatePickRef(void* holder, uint32_t* out);
void Actor_SetCommandState(void* item, uint8_t flag, void* context);

void GameScript_mem_Actor_SetCommandState(void* apVM, void* auiStackID, void* apSelf, uint8_t arg1)
{
    Identifiable* first;
    void* holder = BSTSingletonSDMBase_pinstanceS_ViewCaster;
    uint32_t firstId;
    first = TESObjectREFR_GetHandle(apSelf, &firstId);
    uint32_t secondId;
    Identifiable* second = ViewCasterBase_QActivatePickRef(holder, &secondId);
    if (second->id == first->id)
        Actor_SetCommandState(apSelf, arg1, 0);
}
}   // namespace ns_GameScript_mem_Actor_SetCommandState

// @f4 0x14138b430  game/script/bindings/BGSActorBindings.cpp:2542
namespace ns_GameScript_mem_Actor_SetSubGraphFloatVariable {
// Papyrus native: sets a float sub-graph variable on the actor's animation graph; reports an error when no graph
// variable block is found.
struct VirtualMachine;

struct BSAnimationGraphManager {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct SubGraphFloatRequest {
    BSFixedString name;
    float value;
    bool enabled;
};

struct AnimationGraph {
    virtual void Slot00() {}
    virtual void NotifyAnimationGraphImpl() {}
    virtual void EventSuccessfullyProcessed() {}
    virtual void ModifyInitialAnimationStateImpl() {}
    virtual bool FindVariableBlock(BSAnimationGraphManager** result) { return false; }
};

struct Actor {
    unsigned char field_00[0x48];
    AnimationGraph graph;
};

extern char str_Actor_did_not_have_a_valid_Animation_Gra;

void GameScript_LogFormError_TESForm(Actor* self, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
void BSAnimationGraphManager_ForEachSubGraphManager_GameScript(BSAnimationGraphManager* block, SubGraphFloatRequest* request);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);
void BSFixedString_dtor(BSFixedString* name);

void GameScript_mem_Actor_SetSubGraphFloatVariable(VirtualMachine* apVM, unsigned int auiStackID, Actor* self, const BSFixedString& arg1, float arg2)
{
    BSAnimationGraphManager* block = 0;
    if (self->graph.FindVariableBlock(&block)) {
        SubGraphFloatRequest setVariableFunctor;
        BSFixedString_ctor_2(&setVariableFunctor.name, &arg1);
        setVariableFunctor.value = arg2;
        setVariableFunctor.enabled = true;
        BSAnimationGraphManager_ForEachSubGraphManager_GameScript(block, &setVariableFunctor);
        BSFixedString_dtor(&setVariableFunctor.name);
    } else {
        GameScript_LogFormError_TESForm(self, &str_Actor_did_not_have_a_valid_Animation_Gra, apVM, auiStackID, 2);
    }
    BSAnimationGraphManager* found = block;
    if (found != 0 && _InterlockedDecrement(&found->uiRefCount) == 0) {
        found->DeleteThis(1);
    }
}
}   // namespace ns_GameScript_mem_Actor_SetSubGraphFloatVariable

// @f4 0x14138b500  game/script/bindings/BGSActorBindings.cpp:2561
namespace ns_GameScript_mem_Actor_SetUnconscious {
struct VirtualMachine {
    void** vtable;
};

struct HandlerOwner;

struct Actor {
    void** vtable;
    uint8_t pad_0008[0x128];
    uint32_t flags_130;
    uint8_t pad_134[0x1cc];
    AIProcess* pCurrentProcess;
};

extern float real_bf800000;

void SetTargetHandler(HandlerOwner* owner, void* target);
void Actor_SetUnconscious(Actor* actor, bool value);
void Actor_ClearPath(Actor* actor);
void AIProcess_SetIdleTimer(void* handler, float value);

// Papyrus native: sets the actor's unconscious state; returns whether the state changed.
bool GameScript_mem_Actor_SetUnconscious(VirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, bool arg1)
{
    bool changed = !reinterpret_cast<bool (*)(Actor*, int)>(apSelf->vtable[192])(apSelf, 0);
    if (changed) {
        if (arg1) {
            reinterpret_cast<void (*)(Actor*)>(apSelf->vtable[256])(apSelf);
            if ((apSelf->flags_130 & 0x1e0000) != 0x60000 && apSelf->pCurrentProcess != 0) {
                SetTargetHandler(reinterpret_cast<HandlerOwner*>(apSelf->pCurrentProcess), 0);
            }
            Actor_SetUnconscious(apSelf, true);
            Actor_ClearPath(apSelf);
            if (apSelf->pCurrentProcess != 0) {
                AIProcess_SetIdleTimer(apSelf->pCurrentProcess, real_bf800000);
            }
        } else {
            if ((apSelf->flags_130 & 0x1e0000) == 0x60000 && apSelf->pCurrentProcess != 0) {
                SetTargetHandler(reinterpret_cast<HandlerOwner*>(apSelf->pCurrentProcess), 0);
            }
            Actor_SetUnconscious(apSelf, false);
        }
    }
    return changed;
}
}   // namespace ns_GameScript_mem_Actor_SetUnconscious

// @f4 0x14138b600  game/script/bindings/BGSActorBindings.cpp:2595
namespace ns_GameScript_mem_Actor_SetVehicle {
char* TESObjectREFR_GetHandle(char*, uint64_t*);
void ExtraDataList_SetHorse(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetVehicle(char* apVM, char* auiStackID, char* apSelf, char* arg3)
{
    uint64_t out1;
    if (arg3 != 0) {
        char* value1 = *reinterpret_cast<char**>((apSelf + 0x100));
        char* result2 = TESObjectREFR_GetHandle(arg3, &out1);
        ExtraDataList_SetHorse(value1, result2);
    }
}
}   // namespace ns_GameScript_mem_Actor_SetVehicle

// @f4 0x14138b640  game/script/bindings/BGSActorBindings.cpp:2612
namespace ns_GameScript_mem_Actor_SetOverrideVoiceType {
void ExtraDataList_SetOverrideVoiceType(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetOverrideVoiceType(void* apVM, void* auiStackID, char* apSelf, void* arg1)
{
    char* v1 = *reinterpret_cast<char**>((apSelf + 0x100));
    ExtraDataList_SetOverrideVoiceType(v1, arg1);
    char* v3 = *reinterpret_cast<char**>(apSelf);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(apSelf))[13](apSelf, 0x80000000);
}
}   // namespace ns_GameScript_mem_Actor_SetOverrideVoiceType

// @f4 0x14138b680  game/script/bindings/BGSActorBindings.cpp:2625
namespace ns_GameScript_mem_Actor_ShowBarterMenu {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BarterMenu_OpenBarterMenu(void*, void*, void*);

void GameScript_mem_Actor_ShowBarterMenu(void* apVM, void* auiStackID, void* apSelf)
{
    BarterMenu_OpenBarterMenu(apSelf, auiStackID, apSelf);
}
}   // namespace ns_GameScript_mem_Actor_ShowBarterMenu

// @f4 0x14138b690  game/script/bindings/BGSActorBindings.cpp:2637
namespace ns_GameScript_mem_Actor_SnapIntoInteraction {
struct Reference;
struct SceneNode;
struct ScriptVM;

struct ReferenceDispatch
{
    void* referenceOperations[0x460 / sizeof(void*)];
    SceneNode* (*Get3D)(Reference* reference);
};

struct Reference
{
    const ReferenceDispatch* dispatch;

    SceneNode* Get3D()
    {
        return dispatch->Get3D(this);
    }
};

void GameScript_LogFormError_TESForm(Reference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);
bool Actor_ShouldBeRagdolled(Reference* actor);
bool ActorUtils_SnapIntoInteraction(Reference* actor, Reference* interactionObject);

bool GameScript_mem_Actor_SnapIntoInteraction(ScriptVM* apVM, uint32_t auiStackID, Reference* apSelf,
                   Reference* arg1)
{
    if (!apSelf->Get3D())
        GameScript_LogFormError_TESForm(apSelf, "Cannot call SnapIntoInteraction on actors without 3D", apVM, auiStackID, 2);

    bool snapped = false;
    if (Actor_ShouldBeRagdolled(apSelf))
    {
        GameScript_LogFormError_TESForm(apSelf, "An actor that wants to be ragdolled should not SnapIntoInteraction", apVM, auiStackID, 2);
    }
    else if (arg1)
    {
        if (!arg1->Get3D())
            GameScript_LogFormError_TESForm(arg1, "Cannot SnapIntoInteraction into an object without 3D", apVM, auiStackID, 2);
        else
            snapped = ActorUtils_SnapIntoInteraction(apSelf, arg1);
    }
    return snapped;
}
}   // namespace ns_GameScript_mem_Actor_SnapIntoInteraction

// @f4 0x14138b760  game/script/bindings/BGSActorBindings.cpp:2667
namespace ns_GameScript_mem_Actor_StartCannibal {
typedef uint64_t vfunc_t(...);

class TESForm;
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity {};
}
}
namespace GameScript { void LogFormError(TESForm const *, char const *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
void GameScript_mem_Actor_StartCannibal(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4);

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;

uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_mem_Actor_StartCannibal(uint8_t *apVM,uint32_t auiStackID,uint8_t *apSelf,uint8_t *arg1)
{
    char v1;
    uint8_t *v2;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (arg1 != (uint8_t *)0x0) {
        v2 = arg1[0x1a] == 0x41 ? arg1 : (uint8_t *)0x0;
        if (v2 != (uint8_t *)0x0) {
            v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)arg1 + 0x600)))(arg1,0));
            if ((v1 != '\0') && (*(int64_t *)&((fields::Actor *)arg1)->pCurrentProcess != 0)) {
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)apSelf + 0x720)))(apSelf,arg1);
                return;
            }
            v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)arg1 + 0x600)))(arg1,0));
            if (v1 == '\0') {
                GameScript::LogFormError((TESForm const *)(arg1), (char const *)("Actor param is not dead so actor cannot start cannibal on the actor"), (BSScript::IVirtualMachine *)(apVM), auiStackID, (BSScript::ErrorLogger::Severity)(2));
                return;
            }
            if (*(int64_t *)&((fields::Actor *)arg1)->pCurrentProcess != 0) {
                return;
            }
            GameScript::LogFormError((TESForm const *)(apSelf), (char const *)("Actor param has no AI process so actor cannot start cannibal on the actor"), (BSScript::IVirtualMachine *)(apVM), auiStackID, (BSScript::ErrorLogger::Severity)(2));
            return;
        }
    }
    BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s28.f0);
    m_s28.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable);
    m_s28.f1 = "Cannot start cannibal  with a None actor";
    BSFixedString_ctor(s18);
    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)apVM + 0x1e0)))(apVM,&m_s28.f0,auiStackID,2);
    BSFixedString_dtor(s18);
    BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s28.f0);
    return;
}
}   // namespace ns_GameScript_mem_Actor_StartCannibal

// @f4 0x14138bab0  game/script/bindings/BGSActorBindings.cpp:2733
namespace ns_GameScript_mem_Actor_StartFrenzyAttack {
// The process memory manager and its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* pManager, int* pState);
extern "C" void* MemoryManager_Allocate(void* pManager, size_t uiSize, bool bAligned, uint32_t uiExtra);

// Builds the random target selector.  src: reasoned name
extern "C" void* CombatTargetSelectorRandom_ctor(void* pNew, void* pParent, uint32_t uiFlags, float fFirst, float fSecond);

// Stores the new selector in the container's smart pointer.  src: reasoned name
extern "C" void CombatController_SetDefaultTargetSelector(void* pContainer, void* pNew);

// The constructed selector, 0x38 bytes.  src: reasoned name
struct TargetSelector
{
    uint8_t m_auData[0x38];
};

// The owning object with the selector container at 0x328.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x328];
    void* m_pSelector;  // 0x328
};

// Replaces the container's selector when the given limit is positive.  src: reasoned name
void GameScript_mem_Actor_StartFrenzyAttack(int apVM, float auiStackID, Owner* apSelf, float arg1, float arg2)
{
    if (arg2 > 0.0f)
    {
        void* pContainer = apSelf->m_pSelector;
        if (pContainer != NULL)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            void* pNew = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(TargetSelector), false, 0);
            if (pNew != NULL)
                pNew = CombatTargetSelectorRandom_ctor(pNew, pContainer, 3, arg1, arg2);

            CombatController_SetDefaultTargetSelector(pContainer, pNew);
        }
    }
}
}   // namespace ns_GameScript_mem_Actor_StartFrenzyAttack

// @f4 0x14138bd00  game/script/bindings/BGSActorBindings.cpp:2780
void ExtraDataList_RemovePlayerCrimeListExtra(char*, char*);
void Actor_SetAngryAtPlayer(char*, uint32_t);
extern char* TESObjectREFR_pPlayerRefr;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_StopCombat(char* apVM, char* auiStackID, char* apSelf)
{
    char* value1 = *reinterpret_cast<char**>((apSelf + 0x328));
    if (value1 != 0) {
        *((value1 + 0x189)) = 1;
    } else {
        char* value2 = TESObjectREFR_pPlayerRefr;
        if (apSelf == value2) {
            char* value3 = *reinterpret_cast<char**>(apSelf);
            (*reinterpret_cast<void (***)(char*)>(apSelf))[256](apSelf);
        }
    }
    char* value7 = *reinterpret_cast<char**>((apSelf + 0x100));
    ExtraDataList_RemovePlayerCrimeListExtra(value7, apSelf);
    Actor_SetAngryAtPlayer(apSelf, 0);
}

// @f4 0x14138bd60  game/script/bindings/BGSActorBindings.cpp:2797
namespace ns_GameScript_mem_Actor_StopCombatAlarm {
void Actor_SetAngryAtPlayer(char*, uint32_t);
void ProcessLists_StopCombatandAlarmonActor(char*, char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_StopCombatAlarm(void* apVM, void* auiStackID, char* apSelf)
{
    char* v1 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    ProcessLists_StopCombatandAlarmonActor(v1, apSelf, 0);
    char* v3 = *reinterpret_cast<char**>(apSelf);
    (*reinterpret_cast<void (***)(char*)>(apSelf))[256](apSelf);
    Actor_SetAngryAtPlayer(apSelf, 0);
}
}   // namespace ns_GameScript_mem_Actor_StopCombatAlarm

// @f4 0x14138bda0  game/script/bindings/BGSActorBindings.cpp:2811
namespace ns_GameScript_A0x930aebc0_SwitchFromHelper {
extern void* TESObjectREFR_pPlayerRefr;

uint8_t PowerArmor_IsExitLocationClear(void*, int);
void PowerArmor_SwitchFromPowerArmorStart(void*);
void Actor_InitiateClearPowerArmorExit(void*);

bool GameScript_A0x930aebc0_SwitchFromHelper(void* arWearer)
{
    if (PowerArmor_IsExitLocationClear(arWearer, 0) != 0) {
        PowerArmor_SwitchFromPowerArmorStart(arWearer);
        return true;
    }
    if (arWearer != TESObjectREFR_pPlayerRefr) {
        Actor_InitiateClearPowerArmorExit(arWearer);
        return true;
    }
    return false;
}
}   // namespace ns_GameScript_A0x930aebc0_SwitchFromHelper

// @f4 0x14138bf80  game/script/bindings/BGSActorBindings.cpp:2883
namespace ns_GameScript_mem_Actor_TrapSoul {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "TrapSoul" (native function of the script class Actor)
bool TrapSoul(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, Actor* arg1)
{
    return apSelf->TrapSoul(arg1);
}

}
}   // namespace ns_GameScript_mem_Actor_TrapSoul

// @f4 0x14138bfa0  game/script/bindings/BGSActorBindings.cpp:2894
namespace ns_GameScript_mem_Actor_UnequipAll {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_UnequipAll(void*, void*, void*);

void GameScript_mem_Actor_UnequipAll(void* apVM, void* auiStackID, void* apSelf)
{
    Actor_UnequipAll(apSelf, auiStackID, apSelf);
}
}   // namespace ns_GameScript_mem_Actor_UnequipAll

// @f4 0x14138c2c0  game/script/bindings/BGSActorBindings.cpp:2958
namespace ns_GameScript_mem_Actor_UnequipItemSlot {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

// Stand-in for the actor class: only the virtual slots up to the one this function calls.
struct Actor {
    virtual void Slot000() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void Slot005() {}
    virtual void Slot006() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void Slot050() {}
    virtual void Slot051() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void Predestroy() {}
    virtual void PreModelLoaderQueueing() {}
    virtual void Slot076() {}
    virtual void Slot077() {}
    virtual void IsTalking() {}
    virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {}
    virtual void UpdateSoundCallBack() {}
    virtual void SetDialoguewithPlayer() {}
    virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {}
    virtual void GetFullLODRef() {}
    virtual void SetFullLODRef() {}
    virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {}
    virtual void GetAllowPromoteToPersistent() {}
    virtual void DoesFloat() {}
    virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {}
    virtual void SetCurrentScene() {}
    virtual void UpdateInDialogue() {}
    virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {}
    virtual void StopCurrentDialogue() {}
    virtual void FadeCurrentDialogue() {}
    virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {}
    virtual void SetActorCause() {}
    virtual void GetActorCause() {}
    virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {}
    virtual void GetStartingAngle() {}
    virtual void GetStartingLocation() {}
    virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem() {}
    virtual void AddWornOutfitImpl() {}
    virtual void AddWornItem() {}
    virtual void Slot112() {}
    virtual void Slot113() {}
    virtual void SetEquipStateLocked() {}
    virtual void SendContainerChangedEvent() {}
    virtual void UnequipSlotVirtual(unsigned int slot, void* extra) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: unequips the item in a slot by calling the actor's virtual, or reports a slot outside the valid range.
void GameScript_mem_Actor_UnequipItemSlot(IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, int arg1)
{
    if ((unsigned int)arg1 < 44) {
        apSelf->UnequipSlotVirtual((unsigned int)arg1, nullptr);
    } else {
        char sbuffer[0x400];
        FormatTextBuffer(sbuffer, 0x400, "Slot of %u is out of range", arg1);
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        errorMessage.message = sbuffer;
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_Actor_UnequipItemSlot

// @f4 0x14138c390  game/script/bindings/BGSActorBindings.cpp:2974
namespace ns_GameScript_mem_Actor_UnlockOwnedDoorsInCell {
struct ScriptVM;
struct Position;
struct Cell;

struct ObjectReference
{
    Cell* GetParentCell() const
    {
        const size_t parentCellOffset = 0xb8;
        return *reinterpret_cast<Cell* const*>(
            this + parentCellOffset);
    }
};

struct Cell
{
    bool IsInterior() const
    {
        const size_t flagsOffset = 0x40;
        return (reinterpret_cast<const uint8_t*>(this)[flagsOffset] & 1) != 0;
    }
};

const Position* Actor_GetLocationOnActor(ObjectReference* reference);
bool AIProcessUtils_UnLockDoorsatLocation(ObjectReference* candidate, ObjectReference* owner);
bool TESObjectCELL_EnumReferencesCloseToPoint(Cell* cell, const Position* center, float radius, const Position* origin,
                   float height, bool (*visitor)(ObjectReference*, ObjectReference*),
                   ObjectReference* owner);
void GameScript_LogFormError_TESForm(ObjectReference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);

void GameScript_mem_Actor_UnlockOwnedDoorsInCell(ScriptVM* apVM, uint32_t auiStackID, ObjectReference* apSelf)
{
    Cell* cell = apSelf->GetParentCell();
    if (cell && cell->IsInterior())
    {
        TESObjectCELL_EnumReferencesCloseToPoint(cell, Actor_GetLocationOnActor(apSelf), FLT_MAX, Actor_GetLocationOnActor(apSelf),
                      FLT_MAX, AIProcessUtils_UnLockDoorsatLocation, apSelf);
    }
    else
    {
        GameScript_LogFormError_TESForm(apSelf,
            "has no parentcell or parentcell is not an interior so can not unlock any doors",
            apVM, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_Actor_UnlockOwnedDoorsInCell

// @f4 0x14138c590  game/script/bindings/BGSActorBindings.cpp:3026
namespace ns_GameScript_mem_Actor_WouldRefuseCommand {
class Actor;
class TESObjectREFR;

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];  // CachedErrorMessageImpl<const char*> vtable

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class IVirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unk22();
    virtual void Unk23();
    virtual void CreateStruct();
    virtual void Unk25();
    virtual void Unk26();
    virtual void BindNativeMethod();
    virtual void Unk28();
    virtual void Unk29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk37();
    virtual void Unk38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk45();
    virtual void Unk46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

void BSScript_ICachedErrorMessage_ctor(CachedStringMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedStringMessage* message);
void BSFixedString_ctor(void** text);
void BSFixedString_dtor(void** text);
uint32_t TESObjectREFR_CalculateWouldDoFavor(TESObjectREFR* target, Actor* actor);

namespace PapyrusActor {
uint32_t WouldRefuseCommand(IVirtualMachine* vm, uint32_t stackID, Actor* actor, TESObjectREFR* target);
}

// Actor.WouldRefuseCommand: whether the actor would refuse a command on the target.
uint32_t PapyrusActor::WouldRefuseCommand(IVirtualMachine* apVM, uint32_t auiStackID, Actor* apSelf,
                                      TESObjectREFR* arg1)  // src: STRING "WouldRefuseCommand"
{
    uint32_t result = 0;
    if (arg1) {
        result = TESObjectREFR_CalculateWouldDoFavor(arg1, apSelf);
    } else {
        CachedStringMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.text = "Cannot check doing a command on a none ref";
        BSFixedString_ctor(&error.message);
        apVM->PostError(&error, auiStackID, 2);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return result;
}
}   // namespace ns_GameScript_mem_Actor_WouldRefuseCommand

// @f4 0x14138c630  game/script/bindings/BGSActorBindings.cpp:3039
namespace ns_GameScript_mem_Actor_StartSneaking {
struct VirtualMachine;

struct Actor;

struct Data {
    float fData;
};


struct DefaultObjectManager {
    unsigned char field_0000[0x1a0];
    void* field_01a0;
};

struct TESActionData {
    void* vtable;
    unsigned char field_08[0x20];
    BSFixedString field_28;
    BSFixedString field_30;
    unsigned int iResult;
    unsigned char field_3c[0x04];
    __m128i field_40;
    unsigned int uiSequenceIndex;
    unsigned char field_54[0x04];
    unsigned int uiFlags;
};

extern char TESActionData_vftable;
extern char BGSActionData_vftable;

DefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void ActionInput_ctor(TESActionData* action, int actionType, Actor* actor, void* defaultObject, void* unused, Data value);
void ActionInput_dtor(TESActionData* action);
void TESActionData_DoIt(TESActionData* action);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native body: builds a default action record for the actor and runs it.
void GameScript_mem_Actor_StartSneaking(VirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf)
{
    DefaultObjectManager* manager = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    Data zero;
    zero.fData = 0.0f;
    TESActionData actionData;
    ActionInput_ctor(&actionData, 2, apSelf, manager->field_01a0, nullptr, zero);
    BSFixedString_ctor(&actionData.field_28);
    BSFixedString_ctor(&actionData.field_30);
    actionData.field_40 = _mm_setzero_si128();
    actionData.vtable = &TESActionData_vftable;
    actionData.iResult = 0;
    actionData.uiSequenceIndex = 0;
    actionData.uiFlags = 0;
    TESActionData_DoIt(&actionData);
    actionData.vtable = &BGSActionData_vftable;
    BSFixedString_dtor(&actionData.field_30);
    BSFixedString_dtor(&actionData.field_28);
    ActionInput_dtor(&actionData);
}
}   // namespace ns_GameScript_mem_Actor_StartSneaking

// @f4 0x14138c700  game/script/bindings/BGSActorBindings.cpp:3053
namespace ns_GameScript_mem_Actor_DrawWeapon {
namespace BSScript {
class IVirtualMachine;
}

enum BIPED_OBJECT;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
class Explosion;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class NiNode;
class Projectile;
enum RESET_3D_FLAGS;
class TESActorBase;
class TESContainer;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class ExtraDataList;
class TESObjectCELL;
class TESBoundObject;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0> class BSScrapArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
};

// The virtual functions an actor adds, in the order of its table
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;
    virtual void SetAvoidanceDisabled(bool abTF);
    virtual void DrawWeaponMagicHands(bool abDraw);
};

namespace GameScript {

// src: STRING "DrawWeapon" (native function of the script class Actor)
void DrawWeapon(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    apSelf->DrawWeaponMagicHands(true);
}

}
}   // namespace ns_GameScript_mem_Actor_DrawWeapon

// @f4 0x14138c920  game/script/bindings/BGSActorBindings.cpp:3112
namespace ns_GameScript_mem_Actor_StartDeferredKill {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "StartDeferredKill" (native function of the script class Actor)
void StartDeferredKill(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    apSelf->StartDeferredKill(true);
}

}
}   // namespace ns_GameScript_mem_Actor_StartDeferredKill

// @f4 0x14138c930  game/script/bindings/BGSActorBindings.cpp:3124
void Actor_EndDeferredKill(void*, bool);

void GameScript_mem_Actor_EndDeferredKill(void*, void*, void* actor)
{
    Actor_EndDeferredKill(actor, true);
}

// @f4 0x14138c940  game/script/bindings/BGSActorBindings.cpp:3241
// src: STRING "Actor" (the script object type name it passes); reasoned name. It forwards the type id 0x41 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindActorTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x41, "Actor");
}

// @f4 0x14138c960  game/script/bindings/BGSActorBindings.cpp:3249
namespace ns_GameScript_BindActorToScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType() {}
    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Method22();
    virtual void Method23();
    virtual void CreateStruct();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void GameScript_mem_Actor_AddPerk();
NativeFunction* BSScript_NativeFunction2_Actor_void_BGSPerk_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_AddSpell();
NativeFunction* BSScript_NativeFunction2_Actor_bool_SpellItem_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue();
extern const void* const BSScript_NativeFunction1_Actor_void_bool_vftable[];
void GameScript_mem_Actor_AllowPCDialogue();
void GameScript_mem_Actor_AttachAshPile();
NativeFunction* BSScript_NativeFunction1_Actor_void_TESForm_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_AttemptAnimationSetSwitch();
extern const void* const BSScript_NativeFunction0_Actor_void_vftable[];
void GameScript_BindActorToScript_mem_Actor_CanFlyHere_Actor_CanFlyHere();
extern const void* const BSScript_NativeFunction0_Actor_bool_vftable[];
void GameScript_mem_Actor_ChangeAnimArchetype();
NativeFunction* BSScript_NativeFunction1_Actor_bool_BGSKeyword_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_ChangeAnimFlavor();
void GameScript_mem_Actor_ChangeHeadPart();
NativeFunction* BSScript_NativeFunction3_Actor_void_BGSHeadPart_bool_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_ClearArrested();
void GameScript_mem_Actor_ClearExpressionOverride();
void GameScript_mem_Actor_ClearExtraArrows();
void GameScript_mem_Actor_ClearLookAt();
void GameScript_mem_Actor_Dismember();
NativeFunction* BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_Dismount_Actor_Dismount();
void GameScript_BindActorToScript_mem_Actor_DispelAllSpells_Actor_DispelAllSpells();
void GameScript_mem_Actor_DispelSpell();
NativeFunction* BSScript_NativeFunction1_Actor_bool_SpellItem_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_DoCombatSpellApply_Actor_DoCombatSpellApply();
NativeFunction* BSScript_NativeFunction2_Actor_void_SpellItem_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_EnableAI_Actor_EnableAI();
extern const void* const BSScript_NativeFunction2_Actor_void_bool_bool_vftable[];
void GameScript_mem_Actor_EndDeferredKill_address();
void GameScript_mem_Actor_EquipItem();
NativeFunction* BSScript_NativeFunction3_Actor_void_TESForm_bool_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_EquipSpell();
NativeFunction* BSScript_NativeFunction2_Actor_void_SpellItem_unsigned_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_EvaluatePackage();
void GameScript_mem_Actor_GetAllCombatTargets();
void BSScript_ArrayWrapper_Actor_QTypeInfo(ScriptType *, IVirtualMachine *);
extern const void* const BSScript_NativeFunction0_Actor_BSScript_ArrayWrapper_Actor_vftable[];
void GameScript_BindActorToScript_mem_Actor_GetBribeAmount_Actor_GetBribeAmount();
extern const void* const BSScript_NativeFunction0_Actor_unsigned_int_vftable[];
void GameScript_BindActorToScript_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction();
NativeFunction* BSScript_NativeFunction0_Actor_TESFaction_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetCombatState();
void GameScript_mem_Actor_GetCombatTarget();
NativeFunction* BSScript_NativeFunction0_Actor_Actor_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetCurrentPackage();
NativeFunction* BSScript_NativeFunction0_Actor_TESPackage_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetDialogueTarget();
void GameScript_mem_Actor_GetEquippedSpell();
NativeFunction* BSScript_NativeFunction1_Actor_SpellItem_unsigned_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetEquippedWeapon();
NativeFunction* BSScript_NativeFunction1_Actor_TESObjectWEAP_unsigned_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_GetEquippedShield_Actor_GetEquippedShield();
NativeFunction* BSScript_NativeFunction0_Actor_TESObjectARMO_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetEquippedItemType();
extern const void* const BSScript_NativeFunction1_Actor_int_unsigned_int_vftable[];
void GameScript_mem_Actor_GetFactionRank();
NativeFunction* BSScript_NativeFunction1_Actor_int_TESFaction_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetFactionReaction();
NativeFunction* BSScript_NativeFunction1_Actor_unsigned_int_Actor_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_GetFlyingState_Actor_GetFlyingState();
void GameScript_BindActorToScript_mem_Actor_GetGoldAmount_Actor_GetGoldAmount();
extern const void* const BSScript_NativeFunction0_Actor_int_vftable[];
void GameScript_mem_Actor_GetHighestRelationshipRank();
void GameScript_mem_Actor_GetKiller();
void GameScript_mem_Actor_GetForcedLandingMarker();
NativeFunction* BSScript_NativeFunction0_Actor_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_GetLevel_Actor_GetLevel();
void GameScript_mem_Actor_GetLeveledActorBase();
NativeFunction* BSScript_NativeFunction0_Actor_TESNPC_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_GetLightLevel_Actor_GetLightLevel();
extern const void* const BSScript_NativeFunction0_Actor_float_vftable[];
void GameScript_mem_Actor_GetLowestRelationshipRank();
void GameScript_BindActorToScript_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery();
void GameScript_mem_Actor_GetPlayerControls();
void GameScript_BindActorToScript_mem_Actor_GetRace_Actor_GetRace();
NativeFunction* BSScript_NativeFunction0_Actor_TESRace_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetRelationshipRank();
NativeFunction* BSScript_NativeFunction1_Actor_int_Actor_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_GetSitState();
void GameScript_mem_Actor_GetSleepState();
void GameScript_mem_Actor_HasAssociation();
NativeFunction* BSScript_NativeFunction2_Actor_bool_BGSAssociationType_Actor_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_HasDetectionLOS();
NativeFunction* BSScript_NativeFunction1_Actor_bool_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_HasFamilyRelationship();
NativeFunction* BSScript_NativeFunction1_Actor_bool_Actor_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_HasMagicEffect();
NativeFunction* BSScript_NativeFunction1_Actor_bool_EffectSetting_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_HasMagicEffectWithKeyword();
void GameScript_mem_Actor_HasParentRelationship();
void GameScript_mem_Actor_HasPerk();
NativeFunction* BSScript_NativeFunction1_Actor_bool_BGSPerk_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_HasSpell();
NativeFunction* BSScript_NativeFunction1_Actor_bool_TESForm_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_IsAIEnabled_Actor_IsAIEnabled();
void GameScript_mem_Actor_IsAlarmed();
void GameScript_BindActorToScript_mem_Actor_IsAlerted_Actor_IsAlerted();
void GameScript_mem_Actor_IsAllowedToFly();
void GameScript_mem_Actor_IsArrested();
void GameScript_BindActorToScript_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget();
void GameScript_BindActorToScript_mem_Actor_IsBeingRidden_Actor_IsBeingRidden();
void GameScript_BindActorToScript_mem_Actor_IsBeingRiddenBy_Actor_IsBeingRiddenBy();
void GameScript_mem_Actor_IsBleedingOut();
void GameScript_BindActorToScript_mem_Actor_IsBribed_Actor_IsBribed();
void GameScript_BindActorToScript_mem_Actor_IsChild_Actor_IsChild();
void GameScript_BindActorToScript_mem_Actor_IsCommandedActor_Actor_IsCommandedActor();
void GameScript_mem_Actor_IsDead();
void GameScript_mem_Actor_IsDetectedBy();
void GameScript_mem_Actor_IsDismembered();
NativeFunction* BSScript_NativeFunction1_Actor_bool_BSFixedString_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_IsDoingFavor_Actor_IsDoingFavor();
void GameScript_mem_Actor_IsEquipped();
void GameScript_BindActorToScript_mem_Actor_IsEssential_Actor_IsEssential();
void GameScript_BindActorToScript_mem_Actor_IsFlying_Actor_IsFlying();
void GameScript_BindActorToScript_mem_Actor_IsGhost_Actor_IsGhost();
NativeFunction* BSScript_NativeFunction0_Actor_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_IsGuard_Actor_IsGuard();
void GameScript_BindActorToScript_mem_Actor_IsHostileToActor_Actor_IsHostileToActor();
void GameScript_BindActorToScript_mem_Actor_IsInCombat_Actor_IsInCombat();
void GameScript_BindActorToScript_mem_Actor_IsInFaction_Actor_IsInFaction();
NativeFunction* BSScript_NativeFunction1_Actor_bool_TESFaction_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_IsInIronSights_Actor_IsInIronSights();
void GameScript_BindActorToScript_mem_Actor_IsInKillMove_Actor_IsInKillMove();
void GameScript_BindActorToScript_mem_Actor_IsInScene_Actor_IsInScene();
void GameScript_BindActorToScript_mem_Actor_IsIntimidated_Actor_IsIntimidated();
void GameScript_BindActorToScript_mem_Actor_IsOnMount_Actor_IsOnMount();
void GameScript_BindActorToScript_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered();
void GameScript_mem_Actor_IsPlayersLastRiddenHorse();
void GameScript_BindActorToScript_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate();
void GameScript_BindActorToScript_mem_Actor_IsRunning_Actor_IsRunning();
void GameScript_BindActorToScript_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied();
void GameScript_BindActorToScript_mem_Actor_IsSneaking_Actor_IsSneaking();
void GameScript_BindActorToScript_mem_Actor_IsSprinting_Actor_IsSprinting();
void GameScript_BindActorToScript_mem_Actor_IsTalking_Actor_IsTalking();
void GameScript_BindActorToScript_mem_Actor_IsTrespassing_Actor_IsTrespassing();
void GameScript_BindActorToScript_mem_Actor_IsUnconscious_Actor_IsUnconscious();
void GameScript_BindActorToScript_mem_Actor_IsWeaponDrawn_Actor_IsWeaponDrawn();
void GameScript_mem_Actor_KillSilent();
NativeFunction* BSScript_NativeFunction1_Actor_void_Actor_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_Kill();
void GameScript_mem_Actor_MarkItemAsFavorite();
NativeFunction* BSScript_NativeFunction2_Actor_void_TESForm_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_ModFactionRank();
NativeFunction* BSScript_NativeFunction2_Actor_void_TESFaction_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_latentMem_Actor_MoveToPackageLocation();
extern const void* const BSScript_NativeLatentFunction0_Actor_void_vftable[];
void GameScript_mem_Actor_OpenInventory();
NativeFunction* BSScript_NativeFunction1_Actor_void_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_latentMem_Actor_PathToReference();
NativeFunction* BSScript_NativeFunction2_Actor_bool_TESObjectREFR_float_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
extern const void* const BSScript_NativeLatentFunction2_Actor_bool_TESObjectREFR_float_vftable[];
void GameScript_mem_Actor_PlayIdle();
NativeFunction* BSScript_NativeFunction1_Actor_bool_TESIdleForm_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_PlayIdleAction();
NativeFunction* BSScript_NativeFunction2_Actor_bool_BGSAction_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_PlayIdleWithTarget();
NativeFunction* BSScript_NativeFunction2_Actor_bool_TESIdleForm_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_PlaySubGraphAnimation();
NativeFunction* BSScript_NativeFunction1_Actor_void_BSFixedString_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_RemoveFromFaction_Actor_RemoveFromFaction();
NativeFunction* BSScript_NativeFunction1_Actor_void_TESFaction_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_RemoveFromAllFactions();
NativeFunction* BSScript_NativeFunction0_Actor_void_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_RemovePerk();
NativeFunction* BSScript_NativeFunction1_Actor_void_BGSPerk_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_RemoveSpell();
void GameScript_BindActorToScript_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs();
void GameScript_latentMem_Actor_Resurrect();
void GameScript_mem_Actor_SendAssaultAlarm();
void GameScript_mem_Actor_SendTrespassAlarm();
void GameScript_BindActorToScript_mem_Actor_SetAlert_Actor_SetAlert();
void GameScript_mem_Actor_SetAllowFlying();
NativeFunction* BSScript_NativeFunction3_Actor_void_bool_bool_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetAlpha();
NativeFunction* BSScript_NativeFunction2_Actor_void_float_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight();
void GameScript_mem_Actor_SetAvoidPlayer();
void GameScript_BindActorToScript_mem_Actor_SetBribed_Actor_SetBribed();
void GameScript_mem_Actor_SetCommandState();
void GameScript_BindActorToScript_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand();
void GameScript_BindActorToScript_mem_Actor_SetCombatStyle_Actor_SetCombatStyle();
NativeFunction* BSScript_NativeFunction1_Actor_void_TESCombatStyle_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_SetCrimeFaction_Actor_SetCrimeFaction();
void GameScript_mem_Actor_SetCriticalStage();
NativeFunction* BSScript_NativeFunction1_Actor_void_unsigned_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_SetDoingFavor_Actor_SetDoingFavor();
NativeFunction* BSScript_NativeFunction2_Actor_void_bool_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_ChangeAnimFaceArchetype();
NativeFunction* BSScript_NativeFunction1_Actor_void_BGSKeyword_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetEssential();
void GameScript_mem_Actor_SetEyeTexture();
NativeFunction* BSScript_NativeFunction1_Actor_void_BGSTextureSet_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetFactionRank();
void GameScript_BindActorToScript_mem_Actor_SetGhost_Actor_SetGhost();
void GameScript_BindActorToScript_mem_Actor_SetHasChargenSkeleton_Actor_SetHasChargenSkeleton();
void GameScript_mem_Actor_SetHeadTracking();
void GameScript_mem_Actor_SetForcedLandingMarker();
NativeFunction* BSScript_NativeFunction1_Actor_void_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_SetIntimidated_Actor_SetIntimidated();
void GameScript_mem_Actor_SetLookAt();
NativeFunction* BSScript_NativeFunction2_Actor_void_TESObjectREFR_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindActorToScript_mem_Actor_SetNoBleedoutRecovery_Actor_SetNoBleedoutRecovery();
void GameScript_BindActorToScript_mem_Actor_SetNotShowOnStealthMeter_Actor_SetNotShowOnStealthMeter();
void GameScript_mem_Actor_SetOutfit();
NativeFunction* BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetOverrideVoiceType();
NativeFunction* BSScript_NativeFunction1_Actor_void_BGSVoiceType_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetPlayerControls();
void GameScript_mem_Actor_SetPlayerResistingArrest();
void GameScript_BindActorToScript_mem_Actor_SetPlayerTeammate_Actor_SetPlayerTeammate();
void GameScript_mem_Actor_SetProtected();
void GameScript_mem_Actor_SetRace();
NativeFunction* BSScript_NativeFunction1_Actor_void_TESRace_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetRelationshipRank();
NativeFunction* BSScript_NativeFunction2_Actor_void_Actor_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetRestrained();
NativeFunction* BSScript_NativeFunction1_Actor_bool_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetSubGraphFloatVariable();
NativeFunction* BSScript_NativeFunction2_Actor_void_BSFixedString_float_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_SetUnconscious();
void GameScript_mem_Actor_SetVehicle();
void GameScript_mem_Actor_ShowBarterMenu();
void GameScript_mem_Actor_SnapIntoInteraction();
void GameScript_mem_Actor_StartCannibal();
void GameScript_mem_Actor_StartCombat();
NativeFunction* BSScript_NativeFunction2_Actor_void_Actor_bool_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_StartDeferredKill();
void GameScript_mem_Actor_StartFrenzyAttack();
NativeFunction* BSScript_NativeFunction2_Actor_void_float_float_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_StartVampireFeed();
void GameScript_mem_Actor_StopCombat();
void GameScript_mem_Actor_StopCombatAlarm();
void GameScript_mem_Actor_SwitchToPowerArmor();
void GameScript_mem_Actor_TrapSoul();
void GameScript_mem_Actor_UnequipAll();
void GameScript_mem_Actor_UnequipItem();
void GameScript_mem_Actor_UnequipItemSlot();
void GameScript_mem_Actor_UnequipSpell();
void GameScript_mem_Actor_UnlockOwnedDoorsInCell();
void GameScript_BindActorToScript_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed();
void GameScript_mem_Actor_WornHasKeyword();
void GameScript_mem_Actor_WouldBeStealing();
void GameScript_mem_Actor_WouldRefuseCommand();
NativeFunction* BSScript_NativeFunction1_Actor_unsigned_int_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_mem_Actor_StartSneaking();
void GameScript_mem_Actor_DrawWeapon();
void GameScript_mem_Actor_DogPlaceInMouth();
void GameScript_BindActorToScript_mem_Actor_DogDropItems_Actor_DogDropItems();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);


inline NativeFunction* ConstructTypedResult(NativeFunction* function, const char* name, const char* scriptClass,
    NativeCallback callback, const void* dispatch, void (*resolve)(ScriptType*, IVirtualMachine*), IVirtualMachine*& machine)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    ScriptType result;
    resolve(&result, machine);
    function->returnType = result;
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentObjectFunction(NativeFunction *function, ObjectFunctionConstructor construct, const char* name,
    const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    construct(function, name, scriptClass, callback, machine);
        function->dispatch = dispatch;
        function->returnType = ScriptType(result);
        function->isLatent = true;
    return function;
}

void* operator_new(size_t);
MemoryManager *MemoryManager_Instance();
void GameScript_BindActorToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_BGSPerk_bool_ctor(storage, "AddPerk", "Actor", GameScript_mem_Actor_AddPerk, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_bool_SpellItem_bool_ctor(storage, "AddSpell", "Actor", GameScript_mem_Actor_AddSpell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction1(storage, "AllowBleedoutDialogue", "Actor", GameScript_BindActorToScript_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue, BSScript_NativeFunction1_Actor_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction1(storage, "AllowPCDialogue", "Actor", GameScript_mem_Actor_AllowPCDialogue, BSScript_NativeFunction1_Actor_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESForm_ctor(storage, "AttachAshPile", "Actor", GameScript_mem_Actor_AttachAshPile, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "AttemptAnimationSetSwitch", "Actor", GameScript_mem_Actor_AttemptAnimationSetSwitch, BSScript_NativeFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "CanFlyHere", "Actor", GameScript_BindActorToScript_mem_Actor_CanFlyHere_Actor_CanFlyHere, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_BGSKeyword_ctor(storage, "ChangeAnimArchetype", "Actor", GameScript_mem_Actor_ChangeAnimArchetype, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_BGSKeyword_ctor(storage, "ChangeAnimFlavor", "Actor", GameScript_mem_Actor_ChangeAnimFlavor, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction3_Actor_void_BGSHeadPart_bool_bool_ctor(storage, "ChangeHeadPart", "Actor", GameScript_mem_Actor_ChangeHeadPart, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearArrested", "Actor", GameScript_mem_Actor_ClearArrested, BSScript_NativeFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearExpressionOverride", "Actor", GameScript_mem_Actor_ClearExpressionOverride, BSScript_NativeFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearExtraArrows", "Actor", GameScript_mem_Actor_ClearExtraArrows, BSScript_NativeFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearLookAt", "Actor", GameScript_mem_Actor_ClearLookAt, BSScript_NativeFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_ctor(storage, "Dismember", "Actor", GameScript_mem_Actor_Dismember, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "Dismount", "Actor", GameScript_BindActorToScript_mem_Actor_Dismount_Actor_Dismount, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "DispelAllSpells", "Actor", GameScript_BindActorToScript_mem_Actor_DispelAllSpells_Actor_DispelAllSpells, BSScript_NativeFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_SpellItem_ctor(storage, "DispelSpell", "Actor", GameScript_mem_Actor_DispelSpell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_SpellItem_TESObjectREFR_ctor(storage, "DoCombatSpellApply", "Actor", GameScript_BindActorToScript_mem_Actor_DoCombatSpellApply_Actor_DoCombatSpellApply, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction2(storage, "EnableAI", "Actor", GameScript_BindActorToScript_mem_Actor_EnableAI_Actor_EnableAI, BSScript_NativeFunction2_Actor_void_bool_bool_vftable, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "EndDeferredKill", "Actor", GameScript_mem_Actor_EndDeferredKill_address, BSScript_NativeFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction3_Actor_void_TESForm_bool_bool_ctor(storage, "EquipItem", "Actor", GameScript_mem_Actor_EquipItem, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_SpellItem_unsigned_int_ctor(storage, "EquipSpell", "Actor", GameScript_mem_Actor_EquipSpell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction1(storage, "EvaluatePackage", "Actor", GameScript_mem_Actor_EvaluatePackage, BSScript_NativeFunction1_Actor_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructTypedResult(storage, "GetAllCombatTargets", "Actor", GameScript_mem_Actor_GetAllCombatTargets, BSScript_NativeFunction0_Actor_BSScript_ArrayWrapper_Actor_vftable, BSScript_ArrayWrapper_Actor_QTypeInfo, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetBribeAmount", "Actor", GameScript_BindActorToScript_mem_Actor_GetBribeAmount_Actor_GetBribeAmount, BSScript_NativeFunction0_Actor_unsigned_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_TESFaction_ctor(storage, "GetCrimeFaction", "Actor", GameScript_BindActorToScript_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetCombatState", "Actor", GameScript_mem_Actor_GetCombatState, BSScript_NativeFunction0_Actor_unsigned_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_Actor_ctor(storage, "GetCombatTarget", "Actor", GameScript_mem_Actor_GetCombatTarget, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_TESPackage_ctor(storage, "GetCurrentPackage", "Actor", GameScript_mem_Actor_GetCurrentPackage, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_Actor_ctor(storage, "GetDialogueTarget", "Actor", GameScript_mem_Actor_GetDialogueTarget, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_SpellItem_unsigned_int_ctor(storage, "GetEquippedSpell", "Actor", GameScript_mem_Actor_GetEquippedSpell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_TESObjectWEAP_unsigned_int_ctor(storage, "GetEquippedWeapon", "Actor", GameScript_mem_Actor_GetEquippedWeapon, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_TESObjectARMO_ctor(storage, "GetEquippedShield", "Actor", GameScript_BindActorToScript_mem_Actor_GetEquippedShield_Actor_GetEquippedShield, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction1(storage, "GetEquippedItemType", "Actor", GameScript_mem_Actor_GetEquippedItemType, BSScript_NativeFunction1_Actor_int_unsigned_int_vftable, ScriptType::kInteger, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_int_TESFaction_ctor(storage, "GetFactionRank", "Actor", GameScript_mem_Actor_GetFactionRank, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_unsigned_int_Actor_ctor(storage, "GetFactionReaction", "Actor", GameScript_mem_Actor_GetFactionReaction, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetFlyingState", "Actor", GameScript_BindActorToScript_mem_Actor_GetFlyingState_Actor_GetFlyingState, BSScript_NativeFunction0_Actor_unsigned_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetGoldAmount", "Actor", GameScript_BindActorToScript_mem_Actor_GetGoldAmount_Actor_GetGoldAmount, BSScript_NativeFunction0_Actor_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetHighestRelationshipRank", "Actor", GameScript_mem_Actor_GetHighestRelationshipRank, BSScript_NativeFunction0_Actor_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_Actor_ctor(storage, "GetKiller", "Actor", GameScript_mem_Actor_GetKiller, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_TESObjectREFR_ctor(storage, "GetForcedLandingMarker", "Actor", GameScript_mem_Actor_GetForcedLandingMarker, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLevel", "Actor", GameScript_BindActorToScript_mem_Actor_GetLevel_Actor_GetLevel, BSScript_NativeFunction0_Actor_unsigned_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_TESNPC_ctor(storage, "GetLeveledActorBase", "Actor", GameScript_mem_Actor_GetLeveledActorBase, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLightLevel", "Actor", GameScript_BindActorToScript_mem_Actor_GetLightLevel_Actor_GetLightLevel, BSScript_NativeFunction0_Actor_float_vftable, ScriptType::kFloat) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLowestRelationshipRank", "Actor", GameScript_mem_Actor_GetLowestRelationshipRank, BSScript_NativeFunction0_Actor_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetNoBleedoutRecovery", "Actor", GameScript_BindActorToScript_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetPlayerControls", "Actor", GameScript_mem_Actor_GetPlayerControls, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_TESRace_ctor(storage, "GetRace", "Actor", GameScript_BindActorToScript_mem_Actor_GetRace_Actor_GetRace, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_int_Actor_ctor(storage, "GetRelationshipRank", "Actor", GameScript_mem_Actor_GetRelationshipRank, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetSitState", "Actor", GameScript_mem_Actor_GetSitState, BSScript_NativeFunction0_Actor_unsigned_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "GetSleepState", "Actor", GameScript_mem_Actor_GetSleepState, BSScript_NativeFunction0_Actor_unsigned_int_vftable, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_bool_BGSAssociationType_Actor_ctor(storage, "HasAssociation", "Actor", GameScript_mem_Actor_HasAssociation, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_TESObjectREFR_ctor(storage, "HasDetectionLOS", "Actor", GameScript_mem_Actor_HasDetectionLOS, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_Actor_ctor(storage, "HasFamilyRelationship", "Actor", GameScript_mem_Actor_HasFamilyRelationship, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_EffectSetting_ctor(storage, "HasMagicEffect", "Actor", GameScript_mem_Actor_HasMagicEffect, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_BGSKeyword_ctor(storage, "HasMagicEffectWithKeyword", "Actor", GameScript_mem_Actor_HasMagicEffectWithKeyword, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_Actor_ctor(storage, "HasParentRelationship", "Actor", GameScript_mem_Actor_HasParentRelationship, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_BGSPerk_ctor(storage, "HasPerk", "Actor", GameScript_mem_Actor_HasPerk, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_TESForm_ctor(storage, "HasSpell", "Actor", GameScript_mem_Actor_HasSpell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAIEnabled", "Actor", GameScript_BindActorToScript_mem_Actor_IsAIEnabled_Actor_IsAIEnabled, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAlarmed", "Actor", GameScript_mem_Actor_IsAlarmed, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAlerted", "Actor", GameScript_BindActorToScript_mem_Actor_IsAlerted_Actor_IsAlerted, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAllowedToFly", "Actor", GameScript_mem_Actor_IsAllowedToFly, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsArrested", "Actor", GameScript_mem_Actor_IsArrested, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsArrestingTarget", "Actor", GameScript_BindActorToScript_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBeingRidden", "Actor", GameScript_BindActorToScript_mem_Actor_IsBeingRidden_Actor_IsBeingRidden, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_Actor_ctor(storage, "IsBeingRiddenBy", "Actor", GameScript_BindActorToScript_mem_Actor_IsBeingRiddenBy_Actor_IsBeingRiddenBy, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBleedingOut", "Actor", GameScript_mem_Actor_IsBleedingOut, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBribed", "Actor", GameScript_BindActorToScript_mem_Actor_IsBribed_Actor_IsBribed, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsChild", "Actor", GameScript_BindActorToScript_mem_Actor_IsChild_Actor_IsChild, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsCommandedActor", "Actor", GameScript_BindActorToScript_mem_Actor_IsCommandedActor_Actor_IsCommandedActor, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsDead", "Actor", GameScript_mem_Actor_IsDead, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_Actor_ctor(storage, "IsDetectedBy", "Actor", GameScript_mem_Actor_IsDetectedBy, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_BSFixedString_ctor(storage, "IsDismembered", "Actor", GameScript_mem_Actor_IsDismembered, apVM) : 0);
    }
    {
        MemoryManager *manager = MemoryManager_Instance();
        NativeFunction *storage = static_cast<NativeFunction*>(MemoryManager_Allocate(manager, sizeof(NativeFunction), 0, false));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsDoingFavor", "Actor", GameScript_BindActorToScript_mem_Actor_IsDoingFavor_Actor_IsDoingFavor, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        MemoryManager *manager = MemoryManager_Instance();
        NativeFunction *storage = static_cast<NativeFunction*>(MemoryManager_Allocate(manager, sizeof(NativeFunction), 0, false));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_TESForm_ctor(storage, "IsEquipped", "Actor", GameScript_mem_Actor_IsEquipped, apVM) : 0);
    }
    {
        MemoryManager *manager = MemoryManager_Instance();
        NativeFunction *storage = static_cast<NativeFunction*>(MemoryManager_Allocate(manager, sizeof(NativeFunction), 0, false));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsEssential", "Actor", GameScript_BindActorToScript_mem_Actor_IsEssential_Actor_IsEssential, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsFlying", "Actor", GameScript_BindActorToScript_mem_Actor_IsFlying_Actor_IsFlying, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsGhost", "Actor", GameScript_BindActorToScript_mem_Actor_IsGhost_Actor_IsGhost, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsGuard", "Actor", GameScript_BindActorToScript_mem_Actor_IsGuard_Actor_IsGuard, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_Actor_ctor(storage, "IsHostileToActor", "Actor", GameScript_BindActorToScript_mem_Actor_IsHostileToActor_Actor_IsHostileToActor, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsInCombat", "Actor", GameScript_BindActorToScript_mem_Actor_IsInCombat_Actor_IsInCombat, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_TESFaction_ctor(storage, "IsInFaction", "Actor", GameScript_BindActorToScript_mem_Actor_IsInFaction_Actor_IsInFaction, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsInIronSights", "Actor", GameScript_BindActorToScript_mem_Actor_IsInIronSights_Actor_IsInIronSights, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsInKillMove", "Actor", GameScript_BindActorToScript_mem_Actor_IsInKillMove_Actor_IsInKillMove, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsInScene", "Actor", GameScript_BindActorToScript_mem_Actor_IsInScene_Actor_IsInScene, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsIntimidated", "Actor", GameScript_BindActorToScript_mem_Actor_IsIntimidated_Actor_IsIntimidated, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsOnMount", "Actor", GameScript_BindActorToScript_mem_Actor_IsOnMount_Actor_IsOnMount, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsOverEncumbered", "Actor", GameScript_BindActorToScript_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsPlayersLastRiddenHorse", "Actor", GameScript_mem_Actor_IsPlayersLastRiddenHorse, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsPlayerTeammate", "Actor", GameScript_BindActorToScript_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsRunning", "Actor", GameScript_BindActorToScript_mem_Actor_IsRunning_Actor_IsRunning, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_BGSKeyword_ctor(storage, "IsSeatOccupied", "Actor", GameScript_BindActorToScript_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsSneaking", "Actor", GameScript_BindActorToScript_mem_Actor_IsSneaking_Actor_IsSneaking, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsSprinting", "Actor", GameScript_BindActorToScript_mem_Actor_IsSprinting_Actor_IsSprinting, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "IsTalking", "Actor", GameScript_BindActorToScript_mem_Actor_IsTalking_Actor_IsTalking, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsTrespassing", "Actor", GameScript_BindActorToScript_mem_Actor_IsTrespassing_Actor_IsTrespassing, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsUnconscious", "Actor", GameScript_BindActorToScript_mem_Actor_IsUnconscious_Actor_IsUnconscious, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructFunction0(storage, "IsWeaponDrawn", "Actor", GameScript_BindActorToScript_mem_Actor_IsWeaponDrawn_Actor_IsWeaponDrawn, BSScript_NativeFunction0_Actor_bool_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_Actor_ctor(storage, "KillSilent", "Actor", GameScript_mem_Actor_KillSilent, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_Actor_ctor(storage, "Kill", "Actor", GameScript_mem_Actor_Kill, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_TESForm_int_ctor(storage, "MarkItemAsFavorite", "Actor", GameScript_mem_Actor_MarkItemAsFavorite, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_TESFaction_int_ctor(storage, "ModFactionRank", "Actor", GameScript_mem_Actor_ModFactionRank, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, BSScript_NativeFunction0_Actor_bool_ctor, "MoveToPackageLocation", "Actor", GameScript_latentMem_Actor_MoveToPackageLocation, apVM, BSScript_NativeLatentFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "OpenInventory", "Actor", GameScript_mem_Actor_OpenInventory, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, BSScript_NativeFunction2_Actor_bool_TESObjectREFR_float_ctor, "PathToReference", "Actor", GameScript_latentMem_Actor_PathToReference, apVM, BSScript_NativeLatentFunction2_Actor_bool_TESObjectREFR_float_vftable, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_TESIdleForm_ctor(storage, "PlayIdle", "Actor", GameScript_mem_Actor_PlayIdle, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_bool_BGSAction_TESObjectREFR_ctor(storage, "PlayIdleAction", "Actor", GameScript_mem_Actor_PlayIdleAction, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_bool_TESIdleForm_TESObjectREFR_ctor(storage, "PlayIdleWithTarget", "Actor", GameScript_mem_Actor_PlayIdleWithTarget, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_BSFixedString_ctor(storage, "PlaySubGraphAnimation", "Actor", GameScript_mem_Actor_PlaySubGraphAnimation, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESFaction_ctor(storage, "RemoveFromFaction", "Actor", GameScript_BindActorToScript_mem_Actor_RemoveFromFaction_Actor_RemoveFromFaction, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "RemoveFromAllFactions", "Actor", GameScript_mem_Actor_RemoveFromAllFactions, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_BGSPerk_ctor(storage, "RemovePerk", "Actor", GameScript_mem_Actor_RemovePerk, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_SpellItem_ctor(storage, "RemoveSpell", "Actor", GameScript_mem_Actor_RemoveSpell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "ResetHealthAndLimbs", "Actor", GameScript_BindActorToScript_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, BSScript_NativeFunction0_Actor_bool_ctor, "Resurrect", "Actor", GameScript_latentMem_Actor_Resurrect, apVM, BSScript_NativeLatentFunction0_Actor_void_vftable, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "SendAssaultAlarm", "Actor", GameScript_mem_Actor_SendAssaultAlarm, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_Actor_ctor(storage, "SendTrespassAlarm", "Actor", GameScript_mem_Actor_SendTrespassAlarm, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetAlert", "Actor", GameScript_BindActorToScript_mem_Actor_SetAlert_Actor_SetAlert, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction3_Actor_void_bool_bool_bool_ctor(storage, "SetAllowFlying", "Actor", GameScript_mem_Actor_SetAllowFlying, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_float_bool_ctor(storage, "SetAlpha", "Actor", GameScript_mem_Actor_SetAlpha, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetAttackActorOnSight", "Actor", GameScript_BindActorToScript_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetAvoidPlayer", "Actor", GameScript_mem_Actor_SetAvoidPlayer, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetBribed", "Actor", GameScript_BindActorToScript_mem_Actor_SetBribed_Actor_SetBribed, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetCommandState", "Actor", GameScript_mem_Actor_SetCommandState, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetCanDoCommand", "Actor", GameScript_BindActorToScript_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESCombatStyle_ctor(storage, "SetCombatStyle", "Actor", GameScript_BindActorToScript_mem_Actor_SetCombatStyle_Actor_SetCombatStyle, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESFaction_ctor(storage, "SetCrimeFaction", "Actor", GameScript_BindActorToScript_mem_Actor_SetCrimeFaction_Actor_SetCrimeFaction, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_unsigned_int_ctor(storage, "SetCriticalStage", "Actor", GameScript_mem_Actor_SetCriticalStage, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_bool_bool_ctor(storage, "SetDoingFavor", "Actor", GameScript_BindActorToScript_mem_Actor_SetDoingFavor_Actor_SetDoingFavor, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_BGSKeyword_ctor(storage, "ChangeAnimFaceArchetype", "Actor", GameScript_mem_Actor_ChangeAnimFaceArchetype, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetEssential", "Actor", GameScript_mem_Actor_SetEssential, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_BGSTextureSet_ctor(storage, "SetEyeTexture", "Actor", GameScript_mem_Actor_SetEyeTexture, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_TESFaction_int_ctor(storage, "SetFactionRank", "Actor", GameScript_mem_Actor_SetFactionRank, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetGhost", "Actor", GameScript_BindActorToScript_mem_Actor_SetGhost_Actor_SetGhost, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetHasChargenSkeleton", "Actor", GameScript_BindActorToScript_mem_Actor_SetHasChargenSkeleton_Actor_SetHasChargenSkeleton, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetHeadTracking", "Actor", GameScript_mem_Actor_SetHeadTracking, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESObjectREFR_ctor(storage, "SetForcedLandingMarker", "Actor", GameScript_mem_Actor_SetForcedLandingMarker, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetIntimidated", "Actor", GameScript_BindActorToScript_mem_Actor_SetIntimidated_Actor_SetIntimidated, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_TESObjectREFR_bool_ctor(storage, "SetLookAt", "Actor", GameScript_mem_Actor_SetLookAt, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetNoBleedoutRecovery", "Actor", GameScript_BindActorToScript_mem_Actor_SetNoBleedoutRecovery_Actor_SetNoBleedoutRecovery, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetNotShowOnStealthMeter", "Actor", GameScript_BindActorToScript_mem_Actor_SetNotShowOnStealthMeter_Actor_SetNotShowOnStealthMeter, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_ctor(storage, "SetOutfit", "Actor", GameScript_mem_Actor_SetOutfit, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_BGSVoiceType_ctor(storage, "SetOverrideVoiceType", "Actor", GameScript_mem_Actor_SetOverrideVoiceType, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetPlayerControls", "Actor", GameScript_mem_Actor_SetPlayerControls, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "SetPlayerResistingArrest", "Actor", GameScript_mem_Actor_SetPlayerResistingArrest, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction3_Actor_void_bool_bool_bool_ctor(storage, "SetPlayerTeammate", "Actor", GameScript_BindActorToScript_mem_Actor_SetPlayerTeammate_Actor_SetPlayerTeammate, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_bool_ctor(storage, "SetProtected", "Actor", GameScript_mem_Actor_SetProtected, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESRace_ctor(storage, "SetRace", "Actor", GameScript_mem_Actor_SetRace, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_Actor_int_ctor(storage, "SetRelationshipRank", "Actor", GameScript_mem_Actor_SetRelationshipRank, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_bool_ctor(storage, "SetRestrained", "Actor", GameScript_mem_Actor_SetRestrained, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_BSFixedString_float_ctor(storage, "SetSubGraphFloatVariable", "Actor", GameScript_mem_Actor_SetSubGraphFloatVariable, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_bool_ctor(storage, "SetUnconscious", "Actor", GameScript_mem_Actor_SetUnconscious, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_Actor_ctor(storage, "SetVehicle", "Actor", GameScript_mem_Actor_SetVehicle, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "ShowBarterMenu", "Actor", GameScript_mem_Actor_ShowBarterMenu, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_TESObjectREFR_ctor(storage, "SnapIntoInteraction", "Actor", GameScript_mem_Actor_SnapIntoInteraction, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_Actor_ctor(storage, "StartCannibal", "Actor", GameScript_mem_Actor_StartCannibal, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_Actor_bool_ctor(storage, "StartCombat", "Actor", GameScript_mem_Actor_StartCombat, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "StartDeferredKill", "Actor", GameScript_mem_Actor_StartDeferredKill, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_float_float_ctor(storage, "StartFrenzyAttack", "Actor", GameScript_mem_Actor_StartFrenzyAttack, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_Actor_ctor(storage, "StartVampireFeed", "Actor", GameScript_mem_Actor_StartVampireFeed, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "StopCombat", "Actor", GameScript_mem_Actor_StopCombat, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "StopCombatAlarm", "Actor", GameScript_mem_Actor_StopCombatAlarm, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESObjectREFR_ctor(storage, "SwitchToPowerArmor", "Actor", GameScript_mem_Actor_SwitchToPowerArmor, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_Actor_ctor(storage, "TrapSoul", "Actor", GameScript_mem_Actor_TrapSoul, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "UnequipAll", "Actor", GameScript_mem_Actor_UnequipAll, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction3_Actor_void_TESForm_bool_bool_ctor(storage, "UnequipItem", "Actor", GameScript_mem_Actor_UnequipItem, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_unsigned_int_ctor(storage, "UnequipItemSlot", "Actor", GameScript_mem_Actor_UnequipItemSlot, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction2_Actor_void_SpellItem_unsigned_int_ctor(storage, "UnequipSpell", "Actor", GameScript_mem_Actor_UnequipSpell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "UnlockOwnedDoorsInCell", "Actor", GameScript_mem_Actor_UnlockOwnedDoorsInCell, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_bool_ctor(storage, "WillIntimidateSucceed", "Actor", GameScript_BindActorToScript_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_BGSKeyword_ctor(storage, "WornHasKeyword", "Actor", GameScript_mem_Actor_WornHasKeyword, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_bool_TESObjectREFR_ctor(storage, "WouldBeStealing", "Actor", GameScript_mem_Actor_WouldBeStealing, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_unsigned_int_TESObjectREFR_ctor(storage, "WouldRefuseCommand", "Actor", GameScript_mem_Actor_WouldRefuseCommand, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "StartSneaking", "Actor", GameScript_mem_Actor_StartSneaking, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "DrawWeapon", "Actor", GameScript_mem_Actor_DrawWeapon, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction1_Actor_void_TESForm_ctor(storage, "DogPlaceInMouth", "Actor", GameScript_mem_Actor_DogPlaceInMouth, apVM) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(operator_new(sizeof(NativeFunction)));
        apVM->BindNativeMethod(storage ? BSScript_NativeFunction0_Actor_void_ctor(storage, "DogDropItems", "Actor", GameScript_BindActorToScript_mem_Actor_DogDropItems_Actor_DogDropItems, apVM) : 0);
    }
    context.Leave();
}
}   // namespace ns_GameScript_BindActorToScript

// @f4 0x141390e90  game/script/bindings/BGSActorBindings.cpp:3253
namespace ns_GameScript_BindActorToScript_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev




void GameScript_BindActorToScript_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue(void* apArg1, void* apArg2, Actor* apSelf, bool arg1)
{
    if (arg1 != 0)
    {
        apSelf->uiFlags |= 0x200;
        return;
    }
    apSelf->uiFlags &= -0x201;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue

// @f4 0x141390ec0  game/script/bindings/BGSActorBindings.cpp:3257
namespace ns_GameScript_BindActorToScript_mem_Actor_CanFlyHere_Actor_CanFlyHere {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CanFlyHere(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_CanFlyHere_Actor_CanFlyHere(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_CanFlyHere(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_CanFlyHere_Actor_CanFlyHere

// @f4 0x141390ed0  game/script/bindings/BGSActorBindings.cpp:3266
namespace ns_GameScript_BindActorToScript_mem_Actor_Dismount_Actor_Dismount {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_InitiateDismountPackage(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_Dismount_Actor_Dismount(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_InitiateDismountPackage(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_Dismount_Actor_Dismount

// @f4 0x141390ee0  game/script/bindings/BGSActorBindings.cpp:3267
namespace ns_GameScript_BindActorToScript_mem_Actor_DispelAllSpells_Actor_DispelAllSpells {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "DispelAllSpells" (native function of the script class Actor)
void DispelAllSpells(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    apSelf->DispelAllSpells(false);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_DispelAllSpells_Actor_DispelAllSpells

// @f4 0x141390f00  game/script/bindings/BGSActorBindings.cpp:3269
namespace ns_GameScript_BindActorToScript_mem_Actor_DoCombatSpellApply_Actor_DoCombatSpellApply {
namespace BSScript {
class IVirtualMachine;
}

class MagicItem
{
};
class SpellItem : public MagicItem
{
};

class Actor
{
public:
    void DoCombatSpellApply(MagicItem& arSpell, TESObjectREFR* apTarget);
};

namespace GameScript {

// src: STRING "DoCombatSpellApply" (native function of the script class Actor)
void DoCombatSpellApply(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, SpellItem& arg1, TESObjectREFR* arg2)
{
    apSelf->DoCombatSpellApply(arg1, arg2);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_DoCombatSpellApply_Actor_DoCombatSpellApply

// @f4 0x141390f20  game/script/bindings/BGSActorBindings.cpp:3270
namespace ns_GameScript_BindActorToScript_mem_Actor_EnableAI_Actor_EnableAI {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "EnableAI" (native function of the script class Actor)
void EnableAI(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1, bool arg2)
{
    apSelf->SetProcessMe(arg1, arg2);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_EnableAI_Actor_EnableAI

// @f4 0x141390f40  game/script/bindings/BGSActorBindings.cpp:3276
namespace ns_GameScript_BindActorToScript_mem_Actor_GetBribeAmount_Actor_GetBribeAmount {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CalculateBribeAmount(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_GetBribeAmount_Actor_GetBribeAmount(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_CalculateBribeAmount(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetBribeAmount_Actor_GetBribeAmount

// @f4 0x141390f50  game/script/bindings/BGSActorBindings.cpp:3277
namespace ns_GameScript_BindActorToScript_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetCrimeTrackingFaction(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_GetCrimeTrackingFaction(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction

// @f4 0x141390f60  game/script/bindings/BGSActorBindings.cpp:3284
namespace ns_GameScript_BindActorToScript_mem_Actor_GetEquippedShield_Actor_GetEquippedShield {
struct TBO_InstanceData
{
    virtual void unknown000(int flags);
    long uiRefCount;
};

struct LookupResult
{
    void* value;
};

struct LookupOutput
{
    void* unknown000;
    TBO_InstanceData* object;
};

struct LookupSource;

LookupResult* Actor_GetCurrentShield(LookupSource* source, LookupOutput* output);

void* GameScript_BindActorToScript_mem_Actor_GetEquippedShield_Actor_GetEquippedShield(void* owner, void* context, LookupSource* apSelf)
{
    LookupOutput output;
    LookupResult* result = Actor_GetCurrentShield(apSelf, &output);
    TBO_InstanceData* object = output.object;
    void* value = result->value;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->unknown000(1);
    }
    return value;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetEquippedShield_Actor_GetEquippedShield

// @f4 0x141390fa0  game/script/bindings/BGSActorBindings.cpp:3288
namespace ns_GameScript_BindActorToScript_mem_Actor_GetFlyingState_Actor_GetFlyingState {
struct Record
{
    unsigned char unknown[0x130];
    unsigned value;
};

unsigned GameScript_BindActorToScript_mem_Actor_GetFlyingState_Actor_GetFlyingState(void*, void*, const Record* apSelf)
{
    return (apSelf->value >> 0xe) & 7;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetFlyingState_Actor_GetFlyingState

// @f4 0x141390fc0  game/script/bindings/BGSActorBindings.cpp:3289
namespace ns_GameScript_BindActorToScript_mem_Actor_GetGoldAmount_Actor_GetGoldAmount {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetGoldAmount(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_GetGoldAmount_Actor_GetGoldAmount(void* apArg1, void* apArg2, Actor* apSelf)
{
    TESObjectREFR_GetGoldAmount(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetGoldAmount_Actor_GetGoldAmount

// @f4 0x141390fd0  game/script/bindings/BGSActorBindings.cpp:3293
namespace ns_GameScript_BindActorToScript_mem_Actor_GetLevel_Actor_GetLevel {
struct ScriptVM;
struct Actor;

uint16_t Actor_GetLevel(const Actor* actor);

uint32_t GameScript_BindActorToScript_mem_Actor_GetLevel_Actor_GetLevel(ScriptVM* virtualMachine, uint32_t stackId, Actor* apSelf)
{
    return Actor_GetLevel(apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetLevel_Actor_GetLevel

// @f4 0x141390ff0  game/script/bindings/BGSActorBindings.cpp:3295
namespace ns_GameScript_BindActorToScript_mem_Actor_GetLightLevel_Actor_GetLightLevel {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CalculateNormalizedLightLevel(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_GetLightLevel_Actor_GetLightLevel(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_CalculateNormalizedLightLevel(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetLightLevel_Actor_GetLightLevel

// @f4 0x141391000  game/script/bindings/BGSActorBindings.cpp:3297
namespace ns_GameScript_BindActorToScript_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery {
struct Record
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char GameScript_BindActorToScript_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x20u) != 0;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery

// @f4 0x141391020  game/script/bindings/BGSActorBindings.cpp:3299
namespace ns_GameScript_BindActorToScript_mem_Actor_GetRace_Actor_GetRace {
struct Record
{
    unsigned char unknown[0x418];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindActorToScript_mem_Actor_GetRace_Actor_GetRace(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_GetRace_Actor_GetRace

// @f4 0x141391030  game/script/bindings/BGSActorBindings.cpp:3311
namespace ns_GameScript_BindActorToScript_mem_Actor_IsAIEnabled_Actor_IsAIEnabled {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsAIEnabled" (native function of the script class Actor)
bool IsAIEnabled(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    const unsigned int actorFlags = reinterpret_cast<const unsigned int&>(apSelf->m_uFlags);
    return ((actorFlags >> 1) & 1) != 0;   // the actor is processed
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsAIEnabled_Actor_IsAIEnabled

// @f4 0x141391050  game/script/bindings/BGSActorBindings.cpp:3313
namespace ns_GameScript_BindActorToScript_mem_Actor_IsAlerted_Actor_IsAlerted {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetAlert(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsAlerted_Actor_IsAlerted(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_GetAlert(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsAlerted_Actor_IsAlerted

// @f4 0x141391060  game/script/bindings/BGSActorBindings.cpp:3316
namespace ns_GameScript_BindActorToScript_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsArrestingActor(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_IsArrestingActor(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget

// @f4 0x141391070  game/script/bindings/BGSActorBindings.cpp:3317
namespace ns_GameScript_BindActorToScript_mem_Actor_IsBeingRidden_Actor_IsBeingRidden {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsBeingRidden(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsBeingRidden_Actor_IsBeingRidden(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_IsBeingRidden(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsBeingRidden_Actor_IsBeingRidden

// @f4 0x141391080  game/script/bindings/BGSActorBindings.cpp:3318
namespace ns_GameScript_BindActorToScript_mem_Actor_IsBeingRiddenBy_Actor_IsBeingRiddenBy {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "IsBeingRiddenBy" (native function of the script class Actor)
bool IsBeingRiddenBy(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, Actor* arg1)
{
    return apSelf->IsBeingRiddenBy(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsBeingRiddenBy_Actor_IsBeingRiddenBy

// @f4 0x1413910a0  game/script/bindings/BGSActorBindings.cpp:3320
namespace ns_GameScript_BindActorToScript_mem_Actor_IsBribed_Actor_IsBribed {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetBribedbyPlayer(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsBribed_Actor_IsBribed(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_GetBribedbyPlayer(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsBribed_Actor_IsBribed

// @f4 0x1413910b0  game/script/bindings/BGSActorBindings.cpp:3321
namespace ns_GameScript_BindActorToScript_mem_Actor_IsChild_Actor_IsChild {
namespace BSScript {
class IVirtualMachine;
}

enum BIPED_OBJECT;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;
class TargetEntry;
class TrapData;
class TrapEntry;
class TESBoundObject;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
};

class Actor : public TESObjectREFR
{
};

namespace GameScript {

// src: STRING "IsChild" (native function of the script class Actor)
bool IsChild(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    return apSelf->IsChild();
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsChild_Actor_IsChild

// @f4 0x1413910d0  game/script/bindings/BGSActorBindings.cpp:3322
namespace ns_GameScript_BindActorToScript_mem_Actor_IsCommandedActor_Actor_IsCommandedActor {
struct Record
{
    unsigned char unknown[0x43e];
    unsigned char value;
};

unsigned char GameScript_BindActorToScript_mem_Actor_IsCommandedActor_Actor_IsCommandedActor(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x1u) != 0;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsCommandedActor_Actor_IsCommandedActor

// @f4 0x1413910f0  game/script/bindings/BGSActorBindings.cpp:3326
namespace ns_GameScript_BindActorToScript_mem_Actor_IsDoingFavor_Actor_IsDoingFavor {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetCommandState(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsDoingFavor_Actor_IsDoingFavor(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_GetCommandState(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsDoingFavor_Actor_IsDoingFavor

// @f4 0x141391100  game/script/bindings/BGSActorBindings.cpp:3328
namespace ns_GameScript_BindActorToScript_mem_Actor_IsEssential_Actor_IsEssential {
struct Record
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char GameScript_BindActorToScript_mem_Actor_IsEssential_Actor_IsEssential(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x40000u) != 0;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsEssential_Actor_IsEssential

// @f4 0x141391120  game/script/bindings/BGSActorBindings.cpp:3329
namespace ns_GameScript_BindActorToScript_mem_Actor_IsFlying_Actor_IsFlying {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Actor;

struct Actor
{
    uint8_t pad0[0x130];
    int m130; // +0x130
};


bool GameScript_BindActorToScript_mem_Actor_IsFlying_Actor_IsFlying(void* apArg1, void* apArg2, Actor* apSelf)
{
    if ((((unsigned int)apSelf->m130 >> 0xe) & 7) != 0 && (((unsigned int)apSelf->m130 >> 0xe) & 7) != 5)
    {
        return true;
    }
    return false;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsFlying_Actor_IsFlying

// @f4 0x141391140  game/script/bindings/BGSActorBindings.cpp:3330
namespace ns_GameScript_BindActorToScript_mem_Actor_IsGhost_Actor_IsGhost {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetGhost(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsGhost_Actor_IsGhost(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_GetGhost(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsGhost_Actor_IsGhost

// @f4 0x141391150  game/script/bindings/BGSActorBindings.cpp:3331
namespace ns_GameScript_BindActorToScript_mem_Actor_IsGuard_Actor_IsGuard {
struct Record
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned GameScript_BindActorToScript_mem_Actor_IsGuard_Actor_IsGuard(void*, void*, const Record* apSelf)
{
    return (apSelf->value >> 0x1e) & 1;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsGuard_Actor_IsGuard

// @f4 0x141391170  game/script/bindings/BGSActorBindings.cpp:3332
namespace ns_GameScript_BindActorToScript_mem_Actor_IsHostileToActor_Actor_IsHostileToActor {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "IsHostileToActor" (native function of the script class Actor)
bool IsHostileToActor(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, Actor* arg1)
{
    return apSelf->GetHostileToActor(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsHostileToActor_Actor_IsHostileToActor

// @f4 0x141391190  game/script/bindings/BGSActorBindings.cpp:3333
namespace ns_GameScript_BindActorToScript_mem_Actor_IsInCombat_Actor_IsInCombat {
struct Object;
struct Operations
{
    void* preceding[254];
    void (*invoke)(Object*);
};
struct Object { Operations* operations; };

void GameScript_BindActorToScript_mem_Actor_IsInCombat_Actor_IsInCombat(void*, void*, Object* apSelf)
{
    apSelf->operations->invoke(apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsInCombat_Actor_IsInCombat

// @f4 0x1413911b0  game/script/bindings/BGSActorBindings.cpp:3334
namespace ns_GameScript_BindActorToScript_mem_Actor_IsInFaction_Actor_IsInFaction {
namespace BSScript {
class IVirtualMachine;
}

enum ACTOR_LIFE_STATE;
class ActorValueInfo;
enum BIPED_OBJECT;
class BShkbAnimationGraph;
class BipedAnim;
class CombatGroup;
class DialogueResponse;
class Explosion;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class NiNode;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class Projectile;
enum RESET_3D_FLAGS;
class TESActorBase;
class TESContainer;
class TESFaction;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class bhkCharacterController;
class Actor;
class ExtraDataList;
class TESObjectCELL;
class TESBoundObject;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
};

// The virtual functions an actor adds, in the order of its table
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;
    virtual void SetAvoidanceDisabled(bool abTF);
    virtual void DrawWeaponMagicHands(bool abDraw);
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController);
    virtual void KillDying();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);
    virtual bool PutActorOnMountQuick();
    virtual void Update(float afDelta);
    virtual void UpdateNoAI(float);
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings(bhkCharacterController& arCharController);
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(float);
    virtual bool ShouldHandleEquipNow() const;
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool, unsigned int aiValue);
    virtual unsigned int ModCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;
    virtual void GoToPrison(TESFaction*, bool, bool);
    virtual void ServePrisonTime();
    virtual void PayFine(TESFaction*, bool, bool);
    virtual float GetCurrentEyeLevel() const;
    virtual void SetInDialoguewithPlayer(bool abFlag);
    virtual bool GetCannibal();
    virtual void SetCannibal(bool);
    virtual bool GetVampireFeed();
    virtual void SetVampireFeed(bool);
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);
    virtual void InitiateCannibalPackage(Actor* apTarget);
    virtual float GetEyeHeading() const;
    virtual void GetEyeAngles(float& arfEyeHeading, float& arfEyeLooking) const;
    virtual void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const;
    virtual void SetRefraction(bool abEnable, float afRefractionPower);
    virtual float GetAcrobatics() const;
    virtual bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>*, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);
    virtual void PickUpObject(TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds);
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount);
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    virtual CombatGroup* GetCombatGroup() const;
    virtual void SetCombatGroup(CombatGroup* apGroup);
    virtual bool CheckValidTarget(TESObjectREFR& arRef) const;
    virtual bool InitiateDialogue(Actor* apTarget, PackageLocation* apPackLoc, PackageLocation* apPackSecondLoc);
    virtual void EndDialogue();
    virtual Actor* SetUpTalkingActivatorActor(Actor* apTarget, Actor*& aptalkingactivator);
    virtual void InitiateFlee(TESObjectREFR* apFleeRef, bool abrunonce, bool abknows, bool abCombatMode, TESObjectCELL* apcell, TESObjectREFR* apRef, float affleeFromDist, float affleeToDist);
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
    virtual void UpdateAlpha();
    virtual void SetAlpha(float afNewAlpha);
    virtual float GetAlpha();
    virtual bool IsInCombat() const;
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual bool GetUsesAttackPercents();
    virtual unsigned char GetPowerAttackPercent(POWER_ATTACK_TYPE);
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    virtual bool HasBeenAttacked();
    virtual void SetBeenAttacked(bool abFlag);
    virtual void UseSkill(const ActorValueInfo*, float, TESForm*);
    virtual bool IsAtPoint(const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);
    virtual bool IsInFaction(const TESFaction* apFaction) const;
};

namespace GameScript {

// src: STRING "IsInFaction" (native function of the script class Actor)
bool IsInFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, TESFaction* arg1)
{
    return apSelf->IsInFaction(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsInFaction_Actor_IsInFaction

// @f4 0x1413911d0  game/script/bindings/BGSActorBindings.cpp:3335
namespace ns_GameScript_BindActorToScript_mem_Actor_IsInIronSights_Actor_IsInIronSights {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Actor;

struct Actor
{
    uint8_t pad0[0x134];
    int m134; // +0x134
};


bool GameScript_BindActorToScript_mem_Actor_IsInIronSights_Actor_IsInIronSights(void* apArg1, void* apArg2, Actor* apSelf)
{
    return ((((((unsigned int)apSelf->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsInIronSights_Actor_IsInIronSights

// @f4 0x1413911f0  game/script/bindings/BGSActorBindings.cpp:3336
namespace ns_GameScript_BindActorToScript_mem_Actor_IsInKillMove_Actor_IsInKillMove {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_InKillMove(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsInKillMove_Actor_IsInKillMove(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_InKillMove(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsInKillMove_Actor_IsInKillMove

// @f4 0x141391200  game/script/bindings/BGSActorBindings.cpp:3337
namespace ns_GameScript_BindActorToScript_mem_Actor_IsInScene_Actor_IsInScene {
struct Record
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned GameScript_BindActorToScript_mem_Actor_IsInScene_Actor_IsInScene(void*, void*, const Record* apSelf)
{
    return (apSelf->value >> 3) & 1;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsInScene_Actor_IsInScene

// @f4 0x141391220  game/script/bindings/BGSActorBindings.cpp:3338
namespace ns_GameScript_BindActorToScript_mem_Actor_IsIntimidated_Actor_IsIntimidated {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetIntimidatedbyPlayer(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsIntimidated_Actor_IsIntimidated(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_GetIntimidatedbyPlayer(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsIntimidated_Actor_IsIntimidated

// @f4 0x141391230  game/script/bindings/BGSActorBindings.cpp:3339
namespace ns_GameScript_BindActorToScript_mem_Actor_IsOnMount_Actor_IsOnMount {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsOnMount(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsOnMount_Actor_IsOnMount(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_IsOnMount(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsOnMount_Actor_IsOnMount

// @f4 0x141391240  game/script/bindings/BGSActorBindings.cpp:3340
namespace ns_GameScript_BindActorToScript_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsOverEncumbered(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_IsOverEncumbered(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered

// @f4 0x141391250  game/script/bindings/BGSActorBindings.cpp:3342
namespace ns_GameScript_BindActorToScript_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate {
struct Record
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned GameScript_BindActorToScript_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate(void*, void*, const Record* apSelf)
{
    return (apSelf->value >> 0x1a) & 1;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate

// @f4 0x141391270  game/script/bindings/BGSActorBindings.cpp:3343
namespace ns_GameScript_BindActorToScript_mem_Actor_IsRunning_Actor_IsRunning {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsRunning(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsRunning_Actor_IsRunning(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_IsRunning(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsRunning_Actor_IsRunning

// @f4 0x141391280  game/script/bindings/BGSActorBindings.cpp:3344
namespace ns_GameScript_BindActorToScript_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied {
class Actor;
class BGSKeyword;
void Actor_IsSeatOccupied(void*, void*);

void GameScript_BindActorToScript_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied(void*, void*, Actor* apSelf, BGSKeyword* arg1)
{
    Actor_IsSeatOccupied(apSelf, arg1);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied

// @f4 0x1413912a0  game/script/bindings/BGSActorBindings.cpp:3345
namespace ns_GameScript_BindActorToScript_mem_Actor_IsSneaking_Actor_IsSneaking {
struct ActorState {
    uint8_t reserved[0xC];
};

struct Actor {
    uint8_t reserved[0x128];
    ActorState actorState;
    uint32_t moveFlags;
};

bool ActorState_DoGetMoveModeBits(const ActorState* state, unsigned int mode);
bool PowerArmor_QActorInPowerArmor(const Actor* actor);
bool Actor_IsOnMount(const Actor* actor);

bool GameScript_BindActorToScript_mem_Actor_IsSneaking_Actor_IsSneaking(void*, void*, Actor* apSelf)
{
    if ((apSelf->moveFlags & 0x3800u) != 0x800u)
        goto fail;

    if (ActorState_DoGetMoveModeBits(&apSelf->actorState, 0x400u)) {
        if (!PowerArmor_QActorInPowerArmor(apSelf))
            goto fail;
    }

    if (Actor_IsOnMount(apSelf))
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsSneaking_Actor_IsSneaking

// @f4 0x141391300  game/script/bindings/BGSActorBindings.cpp:3346
namespace ns_GameScript_BindActorToScript_mem_Actor_IsSprinting_Actor_IsSprinting {
namespace BSScript {
class IVirtualMachine;
}

namespace Movement
{
    struct MaxSpeeds;
}

// The movement state of an actor: its virtual functions in the order of the table, up to the one called here
struct IMovementState : public IMovementInterface
{
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;
    virtual void unresolved_vfunc_15();
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual float DoGetFlightAngleGain() const;
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual bool DoCanRotate() const;
    virtual void unresolved_vfunc_25();
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;
    virtual void unresolved_vfunc_27();
    virtual bool DoShouldDecelerateToStop(float afCurrentSpeed, float& arfStopDistance) const;
    virtual void DoGetMaxAngles(NiPoint3& arMaxAngles) const;
    virtual void unresolved_vfunc_30();
    virtual bool DoGetSprinting() const;
};
class ActorState : public IMovementState
{
public:
    unsigned int uiMovementFlags;
    unsigned int uiWeaponFlags;
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

namespace GameScript {

// src: STRING "IsSprinting" (native function of the script class Actor)
bool IsSprinting(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    return apSelf->DoGetSprinting();
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsSprinting_Actor_IsSprinting

// @f4 0x141391320  game/script/bindings/BGSActorBindings.cpp:3347
namespace ns_GameScript_BindActorToScript_mem_Actor_IsTalking_Actor_IsTalking {
struct Object;
struct Operations
{
    void* preceding[78];
    void (*invoke)(Object*);
};
struct Object { Operations* operations; };

void GameScript_BindActorToScript_mem_Actor_IsTalking_Actor_IsTalking(void*, void*, Object* apSelf)
{
    apSelf->operations->invoke(apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsTalking_Actor_IsTalking

// @f4 0x141391340  game/script/bindings/BGSActorBindings.cpp:3348
namespace ns_GameScript_BindActorToScript_mem_Actor_IsTrespassing_Actor_IsTrespassing {
struct Record
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char GameScript_BindActorToScript_mem_Actor_IsTrespassing_Actor_IsTrespassing(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x1000u) != 0;
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsTrespassing_Actor_IsTrespassing

// @f4 0x141391360  game/script/bindings/BGSActorBindings.cpp:3349
namespace ns_GameScript_BindActorToScript_mem_Actor_IsUnconscious_Actor_IsUnconscious {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsUnconscious" (native function of the script class Actor)
bool IsUnconscious(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    const unsigned int unconsciousState = 3;
    return apSelf->nLifeState == unconsciousState ? true : false;
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsUnconscious_Actor_IsUnconscious

// @f4 0x141391380  game/script/bindings/BGSActorBindings.cpp:3350
namespace ns_GameScript_BindActorToScript_mem_Actor_IsWeaponDrawn_Actor_IsWeaponDrawn {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsWeaponDrawn" (native function of the script class Actor)
bool IsWeaponDrawn(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf)
{
    const int drawnState = 3;
    const int weaponState = apSelf->nWeaponState;
    return weaponState >= drawnState;
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_IsWeaponDrawn_Actor_IsWeaponDrawn

// @f4 0x1413913a0  game/script/bindings/BGSActorBindings.cpp:3362
namespace ns_GameScript_BindActorToScript_mem_Actor_RemoveFromFaction_Actor_RemoveFromFaction {
namespace BSScript {
class IVirtualMachine;
}



namespace GameScript {

// src: STRING "RemoveFromFaction" (native function of the script class Actor)
void RemoveFromFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, TESFaction* arg1)
{
    apSelf->RemoveFaction(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_RemoveFromFaction_Actor_RemoveFromFaction

// @f4 0x1413913c0  game/script/bindings/BGSActorBindings.cpp:3366
namespace ns_GameScript_BindActorToScript_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_RestoreFullHealthAndConditions(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_RestoreFullHealthAndConditions(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs

// @f4 0x1413913d0  game/script/bindings/BGSActorBindings.cpp:3370
namespace ns_GameScript_BindActorToScript_mem_Actor_SetAlert_Actor_SetAlert {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetAlert" (native function of the script class Actor)
void SetAlert(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1)
{
    apSelf->SetAlert(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetAlert_Actor_SetAlert

// @f4 0x1413913f0  game/script/bindings/BGSActorBindings.cpp:3373
namespace ns_GameScript_BindActorToScript_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight {
void SetDwordBitAt43CMask8000(unsigned*, bool);

void GameScript_BindActorToScript_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight(void*, void*, unsigned* apSelf, bool arg1)
{
    SetDwordBitAt43CMask8000(apSelf, arg1);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight

// @f4 0x141391410  game/script/bindings/BGSActorBindings.cpp:3375
namespace ns_GameScript_BindActorToScript_mem_Actor_SetBribed_Actor_SetBribed {
class Actor;
void Actor_SetBribedbyPlayer(void*, bool);

void GameScript_BindActorToScript_mem_Actor_SetBribed_Actor_SetBribed(void*, void*, Actor* apSelf, bool arg1)
{
    Actor_SetBribedbyPlayer(apSelf, arg1);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetBribed_Actor_SetBribed

// @f4 0x141391430  game/script/bindings/BGSActorBindings.cpp:3377
namespace ns_GameScript_BindActorToScript_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand {
class Actor;
void Actor_SetCanDoFavor(void*, bool);

void GameScript_BindActorToScript_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand(void*, void*, Actor* apSelf, bool arg1)
{
    Actor_SetCanDoFavor(apSelf, arg1);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand

// @f4 0x141391450  game/script/bindings/BGSActorBindings.cpp:3378
namespace ns_GameScript_BindActorToScript_mem_Actor_SetCombatStyle_Actor_SetCombatStyle {
class Actor;
class TESCombatStyle;
void Actor_SetCombatStyle(void*, void*);

void GameScript_BindActorToScript_mem_Actor_SetCombatStyle_Actor_SetCombatStyle(void*, void*, Actor* apSelf, TESCombatStyle* arg1)
{
    Actor_SetCombatStyle(apSelf, arg1);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetCombatStyle_Actor_SetCombatStyle

// @f4 0x141391470  game/script/bindings/BGSActorBindings.cpp:3379
namespace ns_GameScript_BindActorToScript_mem_Actor_SetCrimeFaction_Actor_SetCrimeFaction {
namespace BSScript {
class IVirtualMachine;
}



namespace GameScript {

// src: STRING "SetCrimeFaction" (native function of the script class Actor)
void SetCrimeFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, TESFaction* arg1)
{
    apSelf->SetCrimeTrackingFaction(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetCrimeFaction_Actor_SetCrimeFaction

// @f4 0x141391490  game/script/bindings/BGSActorBindings.cpp:3381
namespace ns_GameScript_BindActorToScript_mem_Actor_SetDoingFavor_Actor_SetDoingFavor {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetDoingFavor" (native function of the script class Actor)
void SetDoingFavor(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1, bool arg2)
{
    apSelf->SetCommandState(arg1, arg2);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetDoingFavor_Actor_SetDoingFavor

// @f4 0x1413914b0  game/script/bindings/BGSActorBindings.cpp:3386
namespace ns_GameScript_BindActorToScript_mem_Actor_SetGhost_Actor_SetGhost {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetGhost" (native function of the script class Actor)
void SetGhost(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1)
{
    apSelf->SetGhost(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetGhost_Actor_SetGhost

// @f4 0x1413914d0  game/script/bindings/BGSActorBindings.cpp:3387
namespace ns_GameScript_BindActorToScript_mem_Actor_SetHasChargenSkeleton_Actor_SetHasChargenSkeleton {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetHasChargenSkeleton" (native function of the script class Actor)
void SetHasChargenSkeleton(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1)
{
    apSelf->SetHasChargenSkeleton(arg1, true);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetHasChargenSkeleton_Actor_SetHasChargenSkeleton

// @f4 0x1413914f0  game/script/bindings/BGSActorBindings.cpp:3390
namespace ns_GameScript_BindActorToScript_mem_Actor_SetIntimidated_Actor_SetIntimidated {
class Actor;
void Actor_SetIntimidatedbyPlayer(void*, bool);

void GameScript_BindActorToScript_mem_Actor_SetIntimidated_Actor_SetIntimidated(void*, void*, Actor* apSelf, bool arg1)
{
    Actor_SetIntimidatedbyPlayer(apSelf, arg1);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetIntimidated_Actor_SetIntimidated

// @f4 0x141391510  game/script/bindings/BGSActorBindings.cpp:3392
namespace ns_GameScript_BindActorToScript_mem_Actor_SetNoBleedoutRecovery_Actor_SetNoBleedoutRecovery {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetNoBleedoutRecovery" (native function of the script class Actor)
void SetNoBleedoutRecovery(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1)
{
    apSelf->SetNoBleedoutRecovery(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetNoBleedoutRecovery_Actor_SetNoBleedoutRecovery

// @f4 0x141391530  game/script/bindings/BGSActorBindings.cpp:3393
namespace ns_GameScript_BindActorToScript_mem_Actor_SetNotShowOnStealthMeter_Actor_SetNotShowOnStealthMeter {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetNotShowOnStealthMeter" (native function of the script class Actor)
void SetNotShowOnStealthMeter(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1)
{
    apSelf->SetNotShowOnStealthMeter(arg1);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetNotShowOnStealthMeter_Actor_SetNotShowOnStealthMeter

// @f4 0x141391550  game/script/bindings/BGSActorBindings.cpp:3398
namespace ns_GameScript_BindActorToScript_mem_Actor_SetPlayerTeammate_Actor_SetPlayerTeammate {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetPlayerTeammate" (native function of the script class Actor)
void SetPlayerTeammate(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf, bool arg1, bool arg2, bool arg3)
{
    apSelf->SetPlayerTeammate(arg1, arg2, arg3);
}

}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_SetPlayerTeammate_Actor_SetPlayerTeammate

// @f4 0x141391570  game/script/bindings/BGSActorBindings.cpp:3422
namespace ns_GameScript_BindActorToScript_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CalculateIntimidateSuccess(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_CalculateIntimidateSuccess(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed

// @f4 0x141391580  game/script/bindings/BGSActorBindings.cpp:3429
namespace ns_GameScript_BindActorToScript_mem_Actor_DogDropItems_Actor_DogDropItems {
class Actor;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_DropDogItems(void*, void*, void*);

void GameScript_BindActorToScript_mem_Actor_DogDropItems_Actor_DogDropItems(void* apArg1, void* apArg2, Actor* apSelf)
{
    Actor_DropDogItems(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindActorToScript_mem_Actor_DogDropItems_Actor_DogDropItems

// @f4 0x141391590  game/script/bindings/BGSActorBindings.cpp:3451
namespace ns_GameScript_CleanupActorBindings {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct PathingCallbackMgr {
    virtual ~PathingCallbackMgr();
};

extern PathingCallbackMgr* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void GameScript_CleanupActorBindings()
{
    AllocationContext context(0x17);
    if (BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr) {
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr->~PathingCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr = 0;
    }
    context.Restore();
}
}   // namespace ns_GameScript_CleanupActorBindings

// @f4 0x141391600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSActorBindings_lambda_dd279885_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSActorBindings_lambda_dd279885_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSActorBindings_lambda_dd279885_operator_call

// @f4 0x141391680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSActorBindings_lambda_d8aee1e9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSActorBindings_lambda_d8aee1e9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSActorBindings_lambda_d8aee1e9_operator_call

// @f4 0x141391700  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSActorBindings_lambda_678f8d7e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141391780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSActorBindings_lambda_a67df666_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BGSActorBindings_lambda_a67df666_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSActorBindings_lambda_a67df666_operator_call

// @f4 0x141391800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSActorBindings_lambda_a2afee74_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BGSActorBindings_lambda_a2afee74_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSActorBindings_lambda_a2afee74_operator_call

// @f4 0x141391890  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_84461293_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActorBindings_lambda_84461293_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSActorBindings_lambda_84461293_operator_call

// @f4 0x1413918e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_84461293_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActorBindings_lambda_84461293_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSActorBindings_lambda_84461293_helper_func_cdecl

// @f4 0x141391980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_4349bc20_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSActorBindings_lambda_4349bc20_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSActorBindings_lambda_4349bc20_operator_call

// @f4 0x1413919a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_4349bc20_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSActorBindings_lambda_4349bc20_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSActorBindings_lambda_4349bc20_helper_func_cdecl

// @f4 0x1413919d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_8b0d1a61_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSActorBindings_lambda_8b0d1a61_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSActorBindings_lambda_8b0d1a61_operator_call

// @f4 0x141391a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_8b0d1a61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActorBindings_lambda_8b0d1a61_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSActorBindings_lambda_8b0d1a61_helper_func_cdecl

// @f4 0x141391ac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_99566ae1_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BGSActorBindings_lambda_99566ae1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BGSActorBindings_lambda_99566ae1_operator_call

// @f4 0x141391ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_99566ae1_helper_func_cdecl {
struct Receiver;
extern Receiver* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(Receiver* receiver, void* item);

// Passes the item to the global receiver; always reports success.
bool BGSActorBindings_lambda_99566ae1_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BGSActorBindings_lambda_99566ae1_helper_func_cdecl

// @f4 0x141391b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_7131fb53_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BGSActorBindings_lambda_7131fb53_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BGSActorBindings_lambda_7131fb53_operator_call

// @f4 0x141391b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorBindings_lambda_7131fb53_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSActorBindings_lambda_7131fb53_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BGSActorBindings_lambda_7131fb53_helper_func_cdecl

// @f4 0x141391b60  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_SpellItem {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_SpellItem(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x19: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_SpellItem(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x19, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x19, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_SpellItem(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_SpellItem

// @f4 0x141392f80  game/ai/AIProcess.h:1441
namespace ns_BGSActorBindings_lambda_e5b65477_operator_call {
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

uint32_t BGSActorBindings_lambda_e5b65477_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSActorBindings_lambda_e5b65477_operator_call

// @f4 0x141392fc0  game/ai/AIProcess.h:1453
namespace ns_BGSActorBindings_lambda_a4db0073_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSActorBindings_lambda_a4db0073_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSActorBindings_lambda_a4db0073_operator_call

// @f4 0x141393000  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_BGSActorBindings_lambda_16c8da74_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when an extra data list holds it.
struct QuickkeyMatcher
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra) const
    {
        if (arExtra.GetQuickkeyIndex() == rcQuickkeyIndex)
            rcQuickkeyIndex = -1;
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// The user lambda: clears the quick key index once a stack of the item holds it.
struct QuickkeyInUseLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const QuickkeyMatcher kMatcher = { rcQuickkeyIndex };
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = kMatcher(*pStack->spExtra);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// The lambda of TESContainer::ForEachContainerObject used in BGSActorBindings.cpp: loads a base container entry into
// the scratch item and hands it to the user lambda.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult BGSActorBindings_lambda_16c8da74_operator_call(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    const QuickkeyInUseLambda& rFunctor;
};

// src: PC_PDB_2019 0x141393000
BSContainer::ForEachResult ContainerObjectLambda::BGSActorBindings_lambda_16c8da74_operator_call(const ContainerObject* apContObj) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apContObj)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apContObj->uiCount;
        rItem.pObject = apContObj->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        eResult = rFunctor(rScratchItem);
    }
    return eResult;
}
}   // namespace ns_BGSActorBindings_lambda_16c8da74_operator_call

// @f4 0x1413930a0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_SpellItem {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0x19, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_SpellItem

// @f4 0x141393170  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSActorBindings {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool HandleIsType(uint32_t value, void* item);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool GetTypeIDForScriptObject(void* key, uint32_t* result);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void CreateStruct();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void BindNativeMethod();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_128();
    virtual void slot_130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_168();
    virtual void slot_170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSActorBindings(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->GetTypeIDForScriptObject(&shared->field_10, &value)) {
        void* item = akHandlePolicy->GetHandleForObject(0x40, akCObj);
        if (akHandlePolicy->HandleIsType(value, item) || item == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSActorBindings

// @f4 0x141393240  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSActorBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0xe, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSActorBindings

// @f4 0x141393310  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_Actor_BGSActorBindings {
struct ObjectTypeInfo;
struct SharedCountedVTable {
    void (*destroy)(ObjectTypeInfo* self, uint32_t flags);
};
struct ObjectTypeInfo {
    SharedCountedVTable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
    void* sName;
};

struct Object {
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Holder {
    Object* pair;
};

struct IObjectHandlePolicy;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(IObjectHandlePolicy* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(IObjectHandlePolicy* self);
    void* (*open)(IObjectHandlePolicy* self, uint32_t kind, void* context);
};
struct IObjectHandlePolicy {
    SinkVTable* vtable;
};

struct IVirtualMachine;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(IVirtualMachine* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(IVirtualMachine* self);
};
struct IVirtualMachine {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSActorBindings(Holder* holder, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* held = 0;
    uint32_t value = 0;
    if (holder->pair->pType) {
        held = holder->pair->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->uiRefCount));
    }
    if (arVM->vtable->probe(arVM, &held->sName, &value)) {
        void* item = akHandlePolicy->vtable->open(akHandlePolicy, 0x41, akCObj);
        if (akHandlePolicy->vtable->accept(akHandlePolicy, value, item) || item == akHandlePolicy->vtable->current(akHandlePolicy)) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vtable->target(arVM), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSActorBindings

// @f4 0x1413933e0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESPackage_BGSActorBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0x52, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESPackage_BGSActorBindings

// @f4 0x1413934b0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectWEAP {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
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
    virtual bool vm12(void* value, int* id);     // +0x60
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
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESObjectWEAP(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0x2b, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectWEAP

// @f4 0x141393580  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectARMO {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0x1d, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectARMO

// @f4 0x141393650  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSActorBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0x2d, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSActorBindings

// @f4 0x141393720  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESRace_BGSActorBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0x11, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESRace_BGSActorBindings

// @f4 0x141393850  game/ai/AIProcess.h:1441
namespace ns_BGSActorBindings_lambda_6051f975_operator_call {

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

uint32_t BGSActorBindings_lambda_6051f975_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSActorBindings_lambda_6051f975_operator_call

// @f4 0x1413938e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8f21e39e {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_c7ca7e0a_lambda_fe502d4c(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8f21e39e(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_c7ca7e0a_lambda_fe502d4c(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8f21e39e

// @f4 0x141393960  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESBoundObject;


// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when one stack of the item uses it.
struct ClearUsedQuickkeyFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.spExtra->GetQuickkeyIndex() == rcIndex)
            rcIndex = -1;
        return rcIndex == -1 ? BSContainer::Stop : BSContainer::Continue;
    }

    char& rcIndex;
};

// The lambda in BGSActorBindings.cpp that checks whether a quick key is free (it clears the index when a stack uses it).
class lambda_8d3d776e83064d999a207615cffbdb36
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const ClearUsedQuickkeyFunctor kStackFunctor = { rcQuickkeyIndex };
        arItem.ForEachStack(kStackFunctor);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x141393960
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_8d3d776e83064d999a207615cffbdb36>(
    const lambda_8d3d776e83064d999a207615cffbdb36& functor) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e

// @f4 0x141393a20  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_8d3d776e {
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

    void BGSInventoryList_ForEach_lambda_8d3d776e(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_8d3d776e(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_8d3d776e

// @f4 0x141393a70  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c7ca7e0a_lambda_fe502d4c {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_c7ca7e0a_lambda_fe502d4c(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_c7ca7e0a_lambda_fe502d4c(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c7ca7e0a_lambda_fe502d4c

// @f4 0x141393b40  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_16c8da74 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when an extra data list holds it.
struct QuickkeyMatcher
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra) const
    {
        if (arExtra.GetQuickkeyIndex() == rcQuickkeyIndex)
            rcQuickkeyIndex = -1;
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// The user lambda: clears the quick key index once a stack of the item holds it.
struct QuickkeyInUseLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const QuickkeyMatcher kMatcher = { rcQuickkeyIndex };
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = kMatcher(*pStack->spExtra);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the user lambda.
class lambda_16c8da74ebde66f40ec5bf77190664d2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const QuickkeyInUseLambda& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x141393b40
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_16c8da74ebde66f40ec5bf77190664d2>(const lambda_16c8da74ebde66f40ec5bf77190664d2& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_16c8da74

// @f4 0x141393c30  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_56027774 {
class Actor {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual bool Check170();
};

extern "C" bool TESObjectREFR_WearingObject(void* a, Actor* b, int c);

struct Ctx {
    void** first;
    uint8_t* flag;
};

class ActorArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Actor** begin() const { return empty() ? 0 : static_cast<Actor**>(data); }
    Actor** end() const { return empty() ? 0 : static_cast<Actor**>(data) + size; }
};

class Holder {
public:
    void Visit(Ctx* ctx);

    uint8_t pad[0x20];
    ActorArray actors;
};

void Holder::Visit(Ctx* arFunc)
{
    for (Actor* actor : actors) {
        if (actor->Check170()) {
            if (TESObjectREFR_WearingObject(*arFunc->first, actor, 0)) {
                *arFunc->flag = 1;
                break;
            }
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_56027774

// @f4 0x141393cc0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8d3d776e {
struct InventoryTemplate;
struct InventoryVisitor;
struct InventoryScratch;
struct InventoryItem;

struct InventoryEntries {
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
    uint32_t flags;
    float cachedWeight;
    uint32_t ownerHandle;
};


struct BGSInventoryList {
    std::aligned_storage<0x58, 8>::type eventState;
    InventoryEntries DataA;
    BSReadWriteLock RWLock;
};

struct TESObjectREFR {
    std::aligned_storage<0xf8, 8>::type referenceState;
    BGSInventoryList* pInventoryList;
    void TESObjectREFR_ForEachInventoryItem_lambda_8d3d776e(InventoryVisitor* visitor, bool cachedOnly);
};

struct TemplateVisitor {
    InventoryScratch* scratch;
    InventoryVisitor* visitor;
};

InventoryTemplate* TESObjectREFR_HasContainer(TESObjectREFR* object);
InventoryScratch* BGSInventoryItem_GetScratchItem();
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e(InventoryEntries* entries, InventoryVisitor* visitor);
void TESContainer_ForEachContainerObject_lambda_16c8da74(InventoryTemplate* inventory, TemplateVisitor* visitor);
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct InventoryReadScope {
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* readLock)
    {
        lock = readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            return BSReadWriteLock_UnlockRead(lock);
    }
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_8d3d776e(InventoryVisitor* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* cache = pInventoryList;
    if (cache) {
        InventoryReadScope scope;
        scope.Enter(&cache->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e(&cache->DataA, arFunctor);
        return scope.Leave();
    }

    if (!abSkipIfOriginalContainer) {
        InventoryTemplate* defaults = TESObjectREFR_HasContainer(this);
        if (defaults) {
            TemplateVisitor fallback = { BGSInventoryItem_GetScratchItem(), arFunctor };
            TESContainer_ForEachContainerObject_lambda_16c8da74(defaults, &fallback);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8d3d776e

// @f4 0x141393d50  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_7c024ea4 {
struct Stack
{
    uint8_t unknown000[0x10];
    Stack* spNextStack;
    void* spExtra;
};

struct BGSInventoryItem
{
    uint8_t unknown000[8];
    Stack* spStackData;
};

struct SearchKey
{
    uint8_t* flag;
};

extern uint8_t ExtraDataList_GetQuickkeyIndex(void* item);

int BGSInventoryItem_ForEachStack_lambda_7c024ea4(BGSInventoryItem* object, SearchKey* arFunctor)
{
    Stack* node = object->spStackData;
    int result = 1;
    do
    {
        if (node == NULL)
            break;
        uint8_t value = ExtraDataList_GetQuickkeyIndex(node->spExtra);
        if (value == *arFunctor->flag)
            *arFunctor->flag = 0xff;
        node = node->spNextStack;
        result = (*arFunctor->flag != 0xff);
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_7c024ea4

// @f4 0x141393ee0  game/ai/combat/CombatGroup.h:632
namespace ns_CombatGroup_ForEachTargetT_lambda_55c84e4c {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor
{
    unsigned char formState[0x20];
    NiRefObject references;
};

struct LinkedEntry
{
    ReferenceHandle handle;
    unsigned char entryState[0xcc];
};

struct ReferenceVisitor;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ReferenceHandle* handle, Actor** result) throw();
uint32_t BGSActorBindings_lambda_55c84e4c_operator_call(ReferenceVisitor* visitor, Actor* reference) throw();

struct ReferenceLookup
{
    Actor* found;
    Actor* resolved;
};

struct CombatGroup
{
    void* allocator;
    LinkedEntry* entries;
    uint32_t TargetArray_iAllocSize;
    uint32_t storageFlags;
    uint32_t TargetArray_iSize;

    uint32_t CombatGroup_ForEachTargetT_lambda_55c84e4c(ReferenceVisitor* visitor, Actor* excluded);
};

uint32_t CombatGroup::CombatGroup_ForEachTargetT_lambda_55c84e4c(ReferenceVisitor* arFunctor, Actor* apIgnoreTarget)
{
    uint32_t status = 1;
    for (uint32_t index = 0; index < TargetArray_iSize; ++index)
    {
        if (status != 1)
            break;

        const ReferenceHandle handle = entries[index].handle;
        ReferenceLookup sptarget;
        sptarget.found = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &sptarget.found);
        Actor* reference = sptarget.found;
        sptarget.resolved = reference;
        if (reference)
        {
            if (reference != apIgnoreTarget)
                status = BGSActorBindings_lambda_55c84e4c_operator_call(arFunctor, reference);
            reference->references.Release();
        }
    }
    return status;
}
}   // namespace ns_CombatGroup_ForEachTargetT_lambda_55c84e4c

// @f4 0x141394710  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_39_uint {
struct CachedErrorMessage
{
    const void* dispatchTable;
    const char* text;
    const char* cachedText;
};

struct IVirtualMachine;
typedef void (*ReportError)(IVirtualMachine*, CachedErrorMessage*, uint32_t, uint32_t);

struct ScriptLogDispatch
{
    void* inheritedSlots[60];
    ReportError reportError;
};

struct IVirtualMachine
{
    const ScriptLogDispatch* dispatchTable;
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t stackId);
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
CachedErrorMessage* BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(const char** text);
void BSFixedString_dtor(const char** text);

void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.dispatchTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.cachedText);
    dispatchTable->reportError(this, &message, aStackID, aSeverity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_39_uint

// @f4 0x1413949e0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_45_uint {
// BSScript::IVirtualMachine::PostErrorToLogger<char const [45]>  // src: PDB 1.10.155
// Posts a cached, stack-identified error to the virtual machine's logger.

// The cached error message object.  // src: PDB 1.10.155
//   +0x00 vftable (ICachedErrorMessage base)
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const char* Message;         // +0x08
    BSFixedString sCachedValue;  // +0x10
};

// IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
    void PostErrorToLogger(const char* aFunctorOrString, unsigned int aStackID, int aSeverity);
};

// vftable of CachedErrorMessageImpl<char const *>.  // src: PDB 1.10.155
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

extern "C" {
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);      // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);      // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* self);           // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* self);           // BSFixedString dtor  // src: PDB 1.10.155
}

void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, unsigned int aStackID, int aSeverity)
{
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.Message = aFunctorOrString;
    BSFixedString_ctor(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))__vftable[60])(
        this, &msg, aStackID, aSeverity);

    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_45_uint

// @f4 0x141394b90  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_51 {
// Cached BSScript error messages are passed to the sink through a virtual call.
// src: RTTI names in the executable
extern "C" {
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* storage);
void BSFixedString_dtor(void* storage);
}

namespace BSScript {

class __declspec(novtable) ICachedErrorMessage {
public:
    __forceinline ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
    virtual void GetMessage() = 0;
};

namespace Internal {

template <class T>
struct MessageValue {
    __forceinline explicit MessageValue(T text) : m_text(text) {}
    T m_text;
};

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage, public MessageValue<T> {
public:
    __forceinline explicit CachedErrorMessageImpl(T text) : MessageValue<T>(text) {}
    void GetMessage() override {}
};

}  // namespace Internal
}  // namespace BSScript

struct MessageReference {
    __forceinline explicit MessageReference(void* message) { BSFixedString_ctor(this); }
    void* m_message;
    char m_pad[8];
};


class IVirtualMachine {
public:
    virtual void slot00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void CreateStruct() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent() = 0;
    virtual void UnregisterForLogEvent() = 0;
    virtual void RegisterForStatsEvent() = 0;
    virtual void UnregisterForStatsEvent() = 0;
    virtual void ReportError(BSScript::ICachedErrorMessage* message, uint32_t line, uint32_t column) = 0;

    void BSScript_IVirtualMachine_PostErrorToLogger_char_51(char const* text, uint32_t line, uint32_t column);
};

void IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_char_51(char const* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity) {
    BSScript::Internal::CachedErrorMessageImpl<char const*> message(aFunctorOrString);
    MessageReference reference(&message);
    ReportError(&message, aStackID, aSeverity);
    BSFixedString_dtor(&reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_51

// @f4 0x141394cb0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_54_uint {
// Engine functions that construct / release the string and the message base.
void BSScript_ICachedErrorMessage_ctor(void* base);
void BSScript_ICachedErrorMessage_dtor(void* base);
void BSFixedString_ctor(BSFixedString* str);
void BSFixedString_dtor(BSFixedString* str);

namespace BSScript {
namespace Internal {

// A cached error message with a virtual interface and a source string.  Constructing one
// in place writes its vftable pointer and stores the source string beside it.
template <class T>
struct CachedErrorMessageImpl {
    CachedErrorMessageImpl(T src) : value(src) {}
    virtual void GetMessage();
    T value;
};

} // namespace Internal
} // namespace BSScript

// Storage for the message: vftable pointer, source string, cached fixed string.
struct MessageStorage {
    void* vftable;
    const char* value;
    BSFixedString cached;
};

// The reporting host dispatches through virtual slot 60 (byte offset 0x1e0).
struct IVirtualMachine {
    virtual void slot0() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void CreateStruct() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent() = 0;
    virtual void UnregisterForLogEvent() = 0;
    virtual void RegisterForStatsEvent() = 0;
    virtual void UnregisterForStatsEvent() = 0;
    virtual void report(MessageStorage* msg, int code, int flags) = 0;
    void PostErrorToLogger(const char* message, int code, int flags);
};

void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, int aStackID, int aSeverity) {
    MessageStorage storage;
    BSScript_ICachedErrorMessage_ctor(&storage);
    new (&storage) BSScript::Internal::CachedErrorMessageImpl<const char*>(aFunctorOrString);
    BSFixedString_ctor(&storage.cached);
    report(&storage, aStackID, aSeverity);
    BSFixedString_dtor(&storage.cached);
    BSScript_ICachedErrorMessage_dtor(&storage);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_54_uint

// @f4 0x141394ef0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct IVirtualMachine {
    uint8_t unk00[0x1e0];
};

struct CachedErrorMessage {
    void* vftable;
    void* unk08;
    uint8_t unk10[0x10];
};

extern "C" void BSScript_IVirtualMachine_PostErrorToLogger_char(IVirtualMachine* self, void** aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    void* rbx = *aFunctorOrString;
    CachedErrorMessage obj;
    BSScript_ICachedErrorMessage_ctor(&obj);
    obj.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    obj.unk08 = rbx;
    BSFixedString_ctor(&obj.unk10);
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, CachedErrorMessage*, uint32_t, uint32_t)>(vtbl[0x3c])(self, &obj, aStackID, aSeverity);
    BSFixedString_dtor(&obj.unk10);
    BSScript_ICachedErrorMessage_dtor(&obj);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char

// @f4 0x1413950e0  bsscript/bsscriptarraywrapper.h:31
namespace ns_BSScript_ArrayWrapper_Actor_ctor_IVirtualMachine {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

Object2* BSScript_ArrayWrapper_Actor_QTypeInfo(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_ArrayWrapper_Actor_ctor_IVirtualMachine(Object* arVM)
{
    __int64 tmp;
    StackObj20 tmp2;
    arVM->m0 = 0;
    (*(int*)&arVM->m0) = 0;
    arVM->m8 = 0;
    Object2* __restrict typeInfo = BSScript_ArrayWrapper_Actor_QTypeInfo(&tmp);
    void* old0 = arVM->m0;
    tmp2.m0 = old0;
    arVM->m0 = typeInfo->m0;
    void* old8 = arVM->m8;
    (&arVM->m8)[0] = 0;
    tmp2.m8 = old8;
    BSScript_Variable_Cleanup(&tmp2);
    return arVM;
}
}   // namespace ns_BSScript_ArrayWrapper_Actor_ctor_IVirtualMachine

// @f4 0x141395140  bsscript/bsscriptarraywrapper.h:57
namespace ns_BSScript_ArrayWrapper_Actor_ctor_BGSActorBindings {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_Actor_ctor_BGSActorBindings(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_Actor_ctor_BGSActorBindings

// @f4 0x141395170  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSEquipSlot_ctor {
struct ScriptEntry;
struct ScriptStorage;

uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ScriptEntryArray
{
    struct Storage
    {
        ScriptStorage* allocator;
        ScriptEntry* entries;
        uint32_t capacity;
    } storage;

    uint32_t count;

    ScriptEntryArray* BSScrapArray_BGSEquipSlot_ctor();
};

ScriptEntryArray* ScriptEntryArray::BSScrapArray_BGSEquipSlot_ctor()
{
    storage.allocator = 0;
    storage.entries = 0;
    storage.capacity = 0;
    BSTArrayBase_ctor(&count);
    return this;
}
}   // namespace ns_BSScrapArray_BGSEquipSlot_ctor

// @f4 0x1413951a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BGSEquipSlot_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_ctor

// @f4 0x1413951f0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_AttachAshPileFunctor {
// GameScript::ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>
struct AttachAshPileFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor[];  // ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, AttachAshPileFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<AttachAshPileFunctor,13> (constructor: vtable store, then registers the factory)
AttachAshPileFunctorFactory* AttachAshPileFunctorFactory_Construct(AttachAshPileFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0xd, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_AttachAshPileFunctor

// @f4 0x141395220  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_MoveToPackLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, MoveToPackLocFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10> (constructor: vtable store, then registers the factory)
MoveToPackLocFunctorFactory* MoveToPackLocFunctorFactory_Construct(MoveToPackLocFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0xa, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_MoveToPackLocFunctor

// @f4 0x141395250  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ResurrectFunctor {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, ResurrectFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20> (constructor: vtable store, then registers the factory)
ResurrectFunctorFactory* ResurrectFunctorFactory_Construct(ResurrectFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x14, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ResurrectFunctor

// @f4 0x141395280  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_Actor_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_Actor_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_Actor_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_Actor_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_int_ctor

// @f4 0x141395300  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_Actor_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_Actor_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_Actor_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_Actor_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_unsigned_int_ctor

// @f4 0x141395380  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_Actor_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_Actor_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_Actor_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_Actor_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_float_ctor

// @f4 0x141395ab0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_Actor_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_Actor_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_Actor_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_Actor_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_void_ctor

// @f4 0x141395b30  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_Actor_bool_ctor {
extern char BSScript_NativeFunction0_Actor_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_Actor_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_Actor_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_bool_ctor

// @f4 0x141395bb0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_Actor_int_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_Actor_int_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_Actor_int_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_ctor

// @f4 0x141396270  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_Actor_void_BSFixedString_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_Actor_void_BSFixedString_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_Actor_void_BSFixedString_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_ctor

// @f4 0x141396310  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_Actor_void_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_Actor_void_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_Actor_void_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_ctor

// @f4 0x141396db0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_Actor_void_bool_ctor {
extern char BSScript_NativeFunction1_Actor_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeInfo() { raw = 0; }
    TypeInfo& operator=(const TypeInfo& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeInfo type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_Actor_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_Actor_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_bool_ctor

// @f4 0x141396e50  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_Actor_bool_BSFixedString_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_Actor_bool_BSFixedString_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_Actor_bool_BSFixedString_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_ctor

// @f4 0x1413977f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_Actor_bool_bool_ctor {
// Base function object constructor in the script VM: name, doc string and the
// latent/native flags.
extern "C" void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* self, const char* name, const char* docString, int isLatent, int isNative);

// Allocation tag of the calling thread.
extern "C" __declspec(thread) int etMemContextS;

// vtable of BSScript::NativeFunction1<Actor, bool, bool>
extern "C" char BSScript_NativeFunction1_Actor_bool_bool_vftable;

namespace BSScript {

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// Tags the allocations made while the signatures of the new function are built.
struct AllocationTagScope {
    int previous;

    AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

struct NativeFunction1 {
    void* m_vtable;          // +0x00
    void* m_name;            // +0x08
    void* m_docString;       // +0x10
    void* m_parent;          // +0x18
    void* m_extra;           // +0x20
    TypeDesc m_returnType;   // +0x28
    TypeDesc* m_paramTypes;  // +0x30
    void* m_paramCount;      // +0x38
    void* m_flags;           // +0x40
    void* m_frameSize;       // +0x48
    void* m_function;        // +0x50
};

}  // namespace BSScript

BSScript::NativeFunction1* BSScript_NativeFunction1_Actor_bool_bool_ctor(BSScript::NativeFunction1* self, const char* asName, const char* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(self, asName, asObjName, 0, 1);
    self->m_function = apStub;
    self->m_vtable = &BSScript_NativeFunction1_Actor_bool_bool_vftable;
    BSScript::AllocationTagScope tag(0x12);
    BSScript::TypeDesc& returnSlot = self->m_returnType;
    returnSlot = BSScript::TypeDesc(BSScript::kType_Bool);
    BSScript::TypeDesc& paramSlot = self->m_paramTypes[1];
    paramSlot = BSScript::TypeDesc(BSScript::kType_Bool);
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_bool_ctor

// @f4 0x141397a20  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_Actor_void_BSFixedString_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_Actor_void_BSFixedString_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_Actor_void_BSFixedString_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_Actor_void_BSFixedString_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BSFixedString_float_ctor

// @f4 0x141397ad0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_Actor_void_float_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_Actor_void_float_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_Actor_void_float_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_Actor_void_float_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_float_ctor

// @f4 0x141397b80  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_Actor_void_float_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_Actor_void_float_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_Actor_void_float_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_ctor

// @f4 0x141398530  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_Actor_void_bool_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_Actor_void_bool_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_Actor_void_bool_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_ctor

// @f4 0x141398f60  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_Actor_void_bool_bool_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_Actor_void_bool_bool_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_Actor_void_bool_bool_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_ctor

// @f4 0x141399030  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 4);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
		kArray[3].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_ctor

// @f4 0x141399120  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction0_Actor_void_ctor {
extern const void* const BSScript_NativeLatentFunction0_Actor_void_vftable; // ??_7?$NativeLatentFunction0@VActor@@X@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<Actor, void, ...> (vtable ??_7?$NativeLatentFunction0@VActor@@X@BSScript@@6B@): a latent native member function of Actor.
class ActorLatentNativeFunction0
{
public:
    typedef void* Callback;

    ActorLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction0_Actor_bool_ctor(BSScript::ActorLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::ActorLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<Actor, void, ...> vtable); void is script type 0
ActorLatentNativeFunction0::ActorLatentNativeFunction0(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction0_Actor_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction0_Actor_void_vftable;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction0_Actor_void_ctor

// @f4 0x141399170  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction2_Actor_bool_TESObjectREFR_float_ctor {
extern const void* const BSScript_NativeLatentFunction2_Actor_bool_TESObjectREFR_float_vftable; // BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR*, float> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<Actor, bool, TESObjectREFR*, float>: a latent native member function of Actor.
class ActorLatentNativeFunction2
{
public:
    typedef void* Callback;

    ActorLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_Actor_bool_TESObjectREFR_float_ctor(BSScript::ActorLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::ActorLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR*, float> vtable); bool is script type 5
ActorLatentNativeFunction2::ActorLatentNativeFunction2(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction2_Actor_bool_TESObjectREFR_float_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction2_Actor_bool_TESObjectREFR_float_vftable;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_Actor_bool_TESObjectREFR_float_ctor

// @f4 0x1413992f0  game/script/bindings/BGSActorBindings.cpp:2522
namespace ns_GameScript_A0x930aebc0_SetSubGraphFloatVariableFunctor_ctor {
uint64_t BSFixedString_ctor_2();

uint64_t GameScript_A0x930aebc0_SetSubGraphFloatVariableFunctor_ctor(uint64_t self, uint64_t arVariableName, float afVal)
{
    BSFixedString_ctor_2();
    *reinterpret_cast<uint8_t*>(self + 0xc) = 1;
    *reinterpret_cast<float*>(self + 0x8) = afVal;
    return self;
}
}   // namespace ns_GameScript_A0x930aebc0_SetSubGraphFloatVariableFunctor_ctor

// @f4 0x141399330
namespace ns_BSScrapArray_BGSEquipSlot_dtor {
struct BGSEquipSlot;  // BGSEquipSlot
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSEquipSlot*, BSScrapArrayAllocator>
struct BGSEquipSlotPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSEquipSlot_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSEquipSlotPtrArrayScrap::BSScrapArray_BGSEquipSlot_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSEquipSlot_dtor

// @f4 0x141399360  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_BGSEquipSlot_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_dtor

// @f4 0x1413993b0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_AttachAshPileFunctor {
// GameScript::ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>
struct AttachAshPileFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor[];  // ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(AttachAshPileFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AttachAshPileFunctor,13> (destructor: unregisters the type, then the base destructor)
void AttachAshPileFunctorFactory_Destruct(AttachAshPileFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xd);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_AttachAshPileFunctor

// @f4 0x1413993e0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_MoveToPackLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToPackLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10> (destructor: unregisters the type, then the base destructor)
void MoveToPackLocFunctorFactory_Destruct(MoveToPackLocFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xa);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_MoveToPackLocFunctor

// @f4 0x141399410  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ResurrectFunctor {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ResurrectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20> (destructor: unregisters the type, then the base destructor)
void ResurrectFunctorFactory_Destruct(ResurrectFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x14);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ResurrectFunctor

// @f4 0x141399880
namespace ns_GameScript_AttachAshPileFunctor_dtor {
void GameScript_DelayFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_AttachAshPileFunctor_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x20));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    GameScript_DelayFunctor_dtor(self);
}
}   // namespace ns_GameScript_AttachAshPileFunctor_dtor

// @f4 0x1413998b0
namespace ns_GameScript_MoveToPackLocFunctor_dtor {
// GameScript_MoveToPackLocFunctor_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (GameScript_DelayFunctor_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct MoveToPackLocFunctor {
    void GameScript_DelayFunctor_dtor();  // the base destructor
    void GameScript_MoveToPackLocFunctor_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* pVM;  // 18
};

void MoveToPackLocFunctor::GameScript_MoveToPackLocFunctor_dtor()
{
    Shared* object = pVM;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    GameScript_DelayFunctor_dtor();
}
}   // namespace ns_GameScript_MoveToPackLocFunctor_dtor

// @f4 0x1413998e0
namespace ns_GameScript_ResurrectFunctor_dtor {
// GameScript_ResurrectFunctor_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (GameScript_DelayFunctor_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct ResurrectFunctor {
    void GameScript_DelayFunctor_dtor();  // the base destructor
    void GameScript_ResurrectFunctor_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* pVM;  // 18
};

void ResurrectFunctor::GameScript_ResurrectFunctor_dtor()
{
    Shared* object = pVM;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    GameScript_DelayFunctor_dtor();
}
}   // namespace ns_GameScript_ResurrectFunctor_dtor

// @f4 0x141399970  game/script/bindings/BGSActorBindings.cpp:2523
void BSAnimationGraphManager_ForEachAnimationGraph_float(void*, void*);

int GameScript_A0x930aebc0_SetSubGraphFloatVariableFunctor_operator_call(void* apArg1, void* apArg2)
{
    BSAnimationGraphManager_ForEachAnimationGraph_float(apArg2, apArg1);
    return 1;
}

// @f4 0x141399990
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_AttachAshPileFunctor {
// GameScript::ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>
struct AttachAshPileFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor[];  // ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(AttachAshPileFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AttachAshPileFunctor,13>, virtual slot 0 (scalar deleting destructor)
AttachAshPileFunctorFactory* AttachAshPileFunctorFactory_ScalarDeletingDestructor(AttachAshPileFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xd);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_AttachAshPileFunctor

// @f4 0x141399a00
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToPackLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToPackLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10>, virtual slot 0 (scalar deleting destructor)
MoveToPackLocFunctorFactory* MoveToPackLocFunctorFactory_ScalarDeletingDestructor(MoveToPackLocFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xa);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToPackLocFunctor

// @f4 0x141399a70
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ResurrectFunctor {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ResurrectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20>, virtual slot 0 (scalar deleting destructor)
ResurrectFunctorFactory* ResurrectFunctorFactory_ScalarDeletingDestructor(ResurrectFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x14);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ResurrectFunctor

// @f4 0x141399ae0
namespace ns_BSScript_NativeFunction0_Actor_int_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_int_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_int_scalar_deleting_dtor

// @f4 0x141399b40
namespace ns_BSScript_NativeFunction0_Actor_unsigned_int_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_unsigned_int_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_unsigned_int_scalar_deleting_dtor

// @f4 0x141399ba0
namespace ns_BSScript_NativeFunction0_Actor_float_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_float_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_float_scalar_deleting_dtor

// @f4 0x141399c00
namespace ns_BSScript_NativeFunction0_Actor_Actor_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_Actor_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_Actor_scalar_deleting_dtor

// @f4 0x141399c60
namespace ns_BSScript_NativeFunction0_Actor_TESFaction_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_TESFaction_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_TESFaction_scalar_deleting_dtor

// @f4 0x141399cc0
namespace ns_BSScript_NativeFunction0_Actor_TESNPC_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_TESNPC_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_TESNPC_scalar_deleting_dtor

// @f4 0x141399d20
namespace ns_BSScript_NativeFunction0_Actor_TESObjectARMO_scalar_deleting_dtor {
// src: RTTI (?$NativeFunction0@VActor@@PEAVTESObjectARMO@@@BSScript, virtual slot 0 of its vtable).
// Deleting destructor of the script native-function wrapper that returns a TESObjectARMO* for an Actor:
// destroy the base function object, then remove it from the global function table.

extern "C" void BSScript_NF_util_NativeFunctionBase_dtor(void* function);
extern "C" void MemoryManager_UpdateInitState(void* table, int* lockState);
extern "C" void MemoryManager_Deallocate(void* table, void* function, bool recurse);
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

void* NativeFunction0_VActor_TESObjectARMO_Delete(void* function, unsigned int flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, function, false);
    }
    return function;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_TESObjectARMO_scalar_deleting_dtor

// @f4 0x141399d80
namespace ns_BSScript_NativeFunction0_Actor_TESObjectREFR_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_TESObjectREFR_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_TESObjectREFR_scalar_deleting_dtor

// @f4 0x141399de0
namespace ns_BSScript_NativeFunction0_Actor_TESPackage_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_TESPackage_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_TESPackage_scalar_deleting_dtor

// @f4 0x141399e40
namespace ns_BSScript_NativeFunction0_Actor_TESRace_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_TESRace_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_TESRace_scalar_deleting_dtor

// @f4 0x141399ea0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_Actor_ArrayWrapper {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_dtor_Actor_ArrayWrapper(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_Actor_ArrayWrapper

// @f4 0x141399f00
namespace ns_BSScript_NativeFunction0_Actor_void_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_void_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_void_scalar_deleting_dtor

// @f4 0x141399f60
namespace ns_BSScript_NativeFunction0_Actor_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_Actor_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_bool_scalar_deleting_dtor

// @f4 0x141399fc0
namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_int_unsigned_int_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_scalar_deleting_dtor

// @f4 0x14139a020
namespace ns_BSScript_NativeFunction1_Actor_int_Actor_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_int_Actor_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_Actor_scalar_deleting_dtor

// @f4 0x14139a080
namespace ns_BSScript_NativeFunction1_Actor_int_TESFaction_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager allocation buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager initialization fence

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void BSScript_NF_util_NativeFunctionBase_dtor(void* self);                          // NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155

// BSScript::NativeFunction1<Actor,int,TESFaction *>::`scalar deleting destructor'  // src: PDB 1.10.155
void* BSScript_NativeFunction1_Actor_int_TESFaction_scalar_deleting_dtor(void* thisPtr, int shouldDeallocate)
{
    BSScript_NF_util_NativeFunctionBase_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_TESFaction_scalar_deleting_dtor

// @f4 0x14139a0e0
namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_Actor_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_unsigned_int_Actor_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_Actor_scalar_deleting_dtor

// @f4 0x14139a140
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Actor_TESObjectREFR {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_dtor_Actor_TESObjectREFR(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Actor_TESObjectREFR

// @f4 0x14139a1a0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_SpellItem {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_dtor_SpellItem(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_SpellItem

// @f4 0x14139a200
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectWEAP {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectWEAP(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectWEAP

// @f4 0x14139a260
namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_BSFixedString_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_scalar_deleting_dtor

// @f4 0x14139a2c0
namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_unsigned_int_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_scalar_deleting_dtor

// @f4 0x14139a320
namespace ns_BSScript_NativeFunction1_Actor_void_Actor_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_Actor_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_Actor_scalar_deleting_dtor

// @f4 0x14139a380
namespace ns_BSScript_NativeFunction1_Actor_void_BGSKeyword_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_BGSKeyword_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSKeyword_scalar_deleting_dtor

// @f4 0x14139a3e0
namespace ns_BSScript_NativeFunction1_Actor_void_BGSPerk_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_BGSPerk_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSPerk_scalar_deleting_dtor

// @f4 0x14139a440
namespace ns_BSScript_NativeFunction1_Actor_void_BGSTextureSet_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_BGSTextureSet_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSTextureSet_scalar_deleting_dtor

// @f4 0x14139a4a0
namespace ns_BSScript_NativeFunction1_Actor_void_BGSVoiceType_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_BGSVoiceType_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSVoiceType_scalar_deleting_dtor

// @f4 0x14139a500
namespace ns_BSScript_NativeFunction1_Actor_void_TESCombatStyle_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_TESCombatStyle_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESCombatStyle_scalar_deleting_dtor

// @f4 0x14139a560
namespace ns_BSScript_NativeFunction1_Actor_void_TESFaction_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_TESFaction_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESFaction_scalar_deleting_dtor

// @f4 0x14139a5c0
namespace ns_BSScript_NativeFunction1_Actor_void_TESForm_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_TESForm_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESForm_scalar_deleting_dtor

// @f4 0x14139a620
namespace ns_BSScript_NativeFunction1_Actor_void_TESObjectREFR_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_TESObjectREFR_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESObjectREFR_scalar_deleting_dtor

// @f4 0x14139a680
namespace ns_BSScript_NativeFunction1_Actor_void_TESRace_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_TESRace_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESRace_scalar_deleting_dtor

// @f4 0x14139a6e0
namespace ns_BSScript_NativeFunction1_Actor_void_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_void_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_bool_scalar_deleting_dtor

// @f4 0x14139a740
namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_BSFixedString_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_scalar_deleting_dtor

// @f4 0x14139a7a0
namespace ns_BSScript_NativeFunction1_Actor_bool_Actor_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_Actor_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_Actor_scalar_deleting_dtor

// @f4 0x14139a800
namespace ns_BSScript_NativeFunction1_Actor_bool_BGSKeyword_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_BGSKeyword_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BGSKeyword_scalar_deleting_dtor

// @f4 0x14139a860
namespace ns_BSScript_NativeFunction1_Actor_bool_BGSPerk_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_BGSPerk_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BGSPerk_scalar_deleting_dtor

// @f4 0x14139a8c0
namespace ns_BSScript_NativeFunction1_Actor_bool_EffectSetting_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_EffectSetting_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_EffectSetting_scalar_deleting_dtor

// @f4 0x14139a920
namespace ns_BSScript_NativeFunction1_Actor_bool_SpellItem_scalar_deleting_dtor {
struct MemoryManager;
struct ManagedObject;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSScript_NF_util_NativeFunctionBase_dtor(ManagedObject* object);

ManagedObject* BSScript_NativeFunction1_Actor_bool_SpellItem_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_SpellItem_scalar_deleting_dtor

// @f4 0x14139a980
namespace ns_BSScript_NativeFunction1_Actor_bool_TESFaction_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_TESFaction_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESFaction_scalar_deleting_dtor

// @f4 0x14139a9e0
namespace ns_BSScript_NativeFunction1_Actor_bool_TESForm_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_TESForm_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESForm_scalar_deleting_dtor

// @f4 0x14139aa40
namespace ns_BSScript_NativeFunction1_Actor_bool_TESIdleForm_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_TESIdleForm_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESIdleForm_scalar_deleting_dtor

// @f4 0x14139aaa0
namespace ns_BSScript_NativeFunction1_Actor_bool_TESObjectREFR_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_TESObjectREFR_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESObjectREFR_scalar_deleting_dtor

// @f4 0x14139ab00
namespace ns_BSScript_NativeFunction1_Actor_bool_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_Actor_bool_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_bool_scalar_deleting_dtor

// @f4 0x14139ab60
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_SpellItem_TESObjectREFR {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_dtor_Actor_SpellItem_TESObjectREFR(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_SpellItem_TESObjectREFR

// @f4 0x14139abc0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_BSFixedString_float {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_dtor_Actor_BSFixedString_float(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_BSFixedString_float

// @f4 0x14139ac20
namespace ns_BSScript_NativeFunction2_Actor_void_float_float_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_Actor_void_float_float_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_float_scalar_deleting_dtor

// @f4 0x14139ac80
namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_scalar_deleting_dtor {
struct Resource;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSScript_NF_util_NativeFunctionBase_dtor(Resource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

struct Resource
{
    void* vtable;

    Resource* BSScript_NativeFunction2_Actor_void_float_bool_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
Resource* Resource::BSScript_NativeFunction2_Actor_void_float_bool_scalar_deleting_dtor(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_scalar_deleting_dtor

// @f4 0x14139ace0
namespace ns_BSScript_NativeFunction2_Actor_void_Actor_int_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_Actor_void_Actor_int_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_Actor_int_scalar_deleting_dtor

// @f4 0x14139ad40
namespace ns_BSScript_NativeFunction2_Actor_void_Actor_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_Actor_void_Actor_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_Actor_bool_scalar_deleting_dtor

// @f4 0x14139ada0
namespace ns_BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_scalar_deleting_dtor

// @f4 0x14139ae00
namespace ns_BSScript_NativeFunction2_Actor_void_BGSPerk_bool_scalar_deleting_dtor {
struct MemoryManager;
struct ScriptObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSScript_NF_util_NativeFunctionBase_dtor(ScriptObject* object);

struct ScriptObject
{
    ScriptObject* BSScript_NativeFunction2_Actor_void_BGSPerk_bool_scalar_deleting_dtor(uint32_t deletionFlags);
};

ScriptObject* ScriptObject::BSScript_NativeFunction2_Actor_void_BGSPerk_bool_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BGSPerk_bool_scalar_deleting_dtor

// @f4 0x14139ae60
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_dtor_Actor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor

// @f4 0x14139aec0
namespace ns_BSScript_NativeFunction2_Actor_void_TESFaction_int_scalar_deleting_dtor {
struct MemoryManager;
struct NativeFunctionBase
{
    NativeFunctionBase* BSScript_NativeFunction2_Actor_void_TESFaction_int_scalar_deleting_dtor(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunctionBase* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NativeFunctionBase* NativeFunctionBase::BSScript_NativeFunction2_Actor_void_TESFaction_int_scalar_deleting_dtor(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_TESFaction_int_scalar_deleting_dtor

// @f4 0x14139af20
namespace ns_BSScript_NativeFunction2_Actor_void_TESForm_int_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_Actor_void_TESForm_int_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_TESForm_int_scalar_deleting_dtor

// @f4 0x14139af80
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_bool {
struct MemoryManager;
struct NativeFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

struct NativeFunction
{
    void* vtable;

    NativeFunction* BSScript_NativeFunction2_scalar_deleting_dtor_Actor_bool(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
NativeFunction* NativeFunction::BSScript_NativeFunction2_scalar_deleting_dtor_Actor_bool(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_bool

// @f4 0x14139afe0
namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_Actor_void_bool_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_scalar_deleting_dtor

// @f4 0x14139b040
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSAction {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_dtor_BGSAction(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSAction

// @f4 0x14139b0a0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSAssociationType {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_dtor_BGSAssociationType(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSAssociationType

// @f4 0x14139b100
namespace ns_BSScript_NativeFunction2_Actor_bool_SpellItem_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_Actor_bool_SpellItem_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_bool_SpellItem_bool_scalar_deleting_dtor

// @f4 0x14139b160
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESIdleForm {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_dtor_TESIdleForm(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESIdleForm

// @f4 0x14139b1c0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_bool_float {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_dtor_Actor_bool_float(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Actor_bool_float

// @f4 0x14139b220
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSHeadPart {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction3_scalar_deleting_dtor_BGSHeadPart(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSHeadPart

// @f4 0x14139b280
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_Actor_TESForm {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction3_scalar_deleting_dtor_Actor_TESForm(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_Actor_TESForm

// @f4 0x14139b2e0
namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction3_Actor_void_bool_bool_bool_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_scalar_deleting_dtor

// @f4 0x14139b340
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_Actor_BSFixedString {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction4_scalar_deleting_dtor_Actor_BSFixedString(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_Actor_BSFixedString

// @f4 0x14139b3a0
namespace ns_BSScript_NativeLatentFunction0_Actor_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction0_Actor_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeLatentFunction0_Actor_void_scalar_deleting_dtor

// @f4 0x14139b400
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_dtor_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_Actor

// @f4 0x14139b460
namespace ns_GameScript_AttachAshPileFunctor_scalar_deleting_dtor {
struct AttachAshPileFunctor;
struct IVirtualMachine;

struct AttachAshPileFunctor
{
    uint8_t pad0[0x20];
    IVirtualMachine* m20; // +0x20
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* GameScript_DelayFunctor_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_AttachAshPileFunctor_scalar_deleting_dtor(AttachAshPileFunctor* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        IVirtualMachine* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    GameScript_DelayFunctor_dtor(apArg1);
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
}   // namespace ns_GameScript_AttachAshPileFunctor_scalar_deleting_dtor

// @f4 0x14139b4e0
namespace ns_GameScript_MoveToPackLocFunctor_scalar_deleting_dtor {
extern "C" {
void GameScript_DelayFunctor_dtor(void* target);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
}

// A reference-counted object whose first virtual slot is invoked when the
// count reaches zero.  src: RTTI
struct IVirtualMachine {
    virtual void releaseRef(int reason) = 0;
    long uiRefCount;
};

// GameScript's deferred "move to pack location" functor.  src: RTTI
struct MoveToPackLocFunctor {
    void* gap[3];
    IVirtualMachine* lock;

    // Virtual slot 0 of the functor's vtable.  src: RTTI
    MoveToPackLocFunctor* operator()(uint32_t move);
};

MoveToPackLocFunctor* MoveToPackLocFunctor::operator()(uint32_t move)
{
    IVirtualMachine* lock = this->lock;
    if (lock) {
        if (_InterlockedDecrement(&lock->uiRefCount) == 0) {
            lock->releaseRef(1);
        }
    }
    GameScript_DelayFunctor_dtor(this);
    if (move & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_GameScript_MoveToPackLocFunctor_scalar_deleting_dtor

// @f4 0x14139b560
namespace ns_GameScript_ResurrectFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_ResurrectFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_ResurrectFunctor_scalar_deleting_dtor

// @f4 0x14139c290  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings_3 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings_3

// @f4 0x14139c370  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_TESObjectREFR {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_TESObjectREFR(ItemSource* arSelf, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_TESObjectREFR

// @f4 0x14139c470  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_BSFixedString_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_BSFixedString_0

// @f4 0x14139c550  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_BSFixedString_float {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_Actor_BSFixedString_float: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_BSFixedString_float(ItemSource* arSelf, ItemCallback apStub, void* p1, float p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_BSFixedString_float

// @f4 0x14139c650  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_Actor_BSFixedString {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, bool second, bool third, bool fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, bool p2, bool p3, bool p4, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_Actor_BSFixedString

// @f4 0x14139c770  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, uint32_t value);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, uint32_t p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_2

// @f4 0x14139c850  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_float_0 {
// A two-word value: a type word whose low half is the kind, and the payload.
struct TypedValue {
    union {
        uint64_t raw;
        uint32_t kind;
    } type;
    void* payload;
};

typedef void (*TypedValueHandler)(void* context, uint32_t arg, void* entry, float x, float y);

extern TypedValue BSScript_Variable_QNoneValue_noneVar;   // the shared empty value
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;     // its initialization guard
void atexit_BSScript_Variable_QNoneValue_noneVar_address();              // destroys the empty value at exit
void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* owner, void* context);
int atexit_atonexit(void (*func)());
void BSScript_Variable_Assign(TypedValue* dest, const TypedValue* source);   // assigns a value
void BSScript_Variable_Cleanup(TypedValue* value);                            // releases a value

// src: reasoned name (looks up the entry for a context, runs the handler on it, then resets the result to the empty value)
bool InvokeEntryHandlerAndResetResult(void* arSelf, TypedValueHandler apStub, float p1, float p2, void* apVM, uint32_t auiStackID, TypedValue* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.kind = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = nullptr;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    TypedValue empty;
    empty.type.raw = 0;
    empty.type.kind = 0;
    empty.payload = nullptr;
    BSScript_Variable_Assign(&empty, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t previousType = arRetValue->type.raw;
    arRetValue->type.raw = empty.type.raw;
    empty.type.raw = previousType;
    void* emptyPayload = empty.payload;
    empty.payload = arRetValue->payload;
    arRetValue->payload = emptyPayload;
    BSScript_Variable_Cleanup(&empty);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_float_0

// @f4 0x14139c950  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_float_bool {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, float first, bool second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, float p1, bool p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_float_bool

// @f4 0x14139ca50  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_3 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_3

// @f4 0x14139cb30  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_int {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_int(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_int

// @f4 0x14139cc30  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings {
// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_Actor_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings

// @f4 0x14139cd30  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_BGSHeadPart {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction3_StubHandler_CallStub_BGSHeadPart: looks up the item for a context and hands it to a callback with a value and two flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, bool secondExtra, bool thirdExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction3_StubHandler_CallStub_BGSHeadPart(ItemSource* arSelf, ItemCallback apStub, void* p1, bool p2, bool p3, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2, p3);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_BGSHeadPart

// @f4 0x14139ce40  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSKeyword_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSKeyword_0

// @f4 0x14139cf20  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_BGSOutfit {
// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_Actor_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_BGSOutfit(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_BGSOutfit

// @f4 0x14139d020  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSPerk_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSPerk_0

// @f4 0x14139d100  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSPerk {
// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_Actor_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSPerk(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSPerk

// @f4 0x14139d200  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTextureSet {
union TypeInfo
{
    uint64_t encoding;
    uint32_t tag;

    TypeInfo() : encoding(0) { tag = 0; }
};

struct Variable
{
    TypeInfo type;
    uint64_t payload;

    Variable() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;
struct ScriptArguments;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId,
    ScriptObject* target, ScriptArguments* arguments);

extern Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

ScriptObject* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable* receiver, ScriptVm* vm);
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*cleanup)());
void BSScript_Variable_Assign(Variable* destination, const Variable* source);
void BSScript_Variable_Cleanup(Variable* value);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTextureSet(const Variable* arSelf, NativeCallback apStub,
    ScriptArguments* p1, ScriptVm* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool invoked = true;
    ScriptObject* target = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (target)
        apStub(apVM, auiStackID, target, p1);
    else
        invoked = false;

    const uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        BSScript_Variable_QNoneValue_noneVar.type.encoding = 0;
        BSScript_Variable_QNoneValue_noneVar.type.tag = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    Variable temporary;
    BSScript_Variable_Assign(&temporary, &BSScript_Variable_QNoneValue_noneVar);
    std::swap(arRetValue->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, arRetValue->payload);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTextureSet

// @f4 0x14139d2e0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSVoiceType {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSVoiceType

// @f4 0x14139d3c0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_0(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_0

// @f4 0x14139d4c0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESCombatStyle {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESCombatStyle

// @f4 0x14139d5a0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESFaction_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESFaction_0

// @f4 0x14139d680  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESFaction_int {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESFaction_int(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESFaction_int

// @f4 0x14139d780  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESForm_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESForm_0

// @f4 0x14139d860  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESForm_int {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESForm_int(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESForm_int

// @f4 0x14139d960  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_Actor_TESForm {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction3_StubHandler_CallStub_Actor_TESForm: looks up the item for a context and hands it to a callback with a value and two flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, bool secondExtra, bool thirdExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction3_StubHandler_CallStub_Actor_TESForm(ItemSource* arSelf, ItemCallback apStub, void* p1, bool p2, bool p3, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2, p3);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_Actor_TESForm

// @f4 0x14139da70  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESObjectREFR_0_BGSActorBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESObjectREFR_0_BGSActorBindings_2

// @f4 0x14139db50  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESObjectREFR_bool {
// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_Actor_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESObjectREFR_bool(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESObjectREFR_bool

// @f4 0x14139dc50  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESRace {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESRace

// @f4 0x14139dd30  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings

// @f4 0x14139de10  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2: looks up the item for a context and hands it to a callback with two extra flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra, bool secondExtra);

Item* BSScript_TypeTraits_Actor_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2(ItemSource* arSelf, ItemCallback apStub, bool p1, bool p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2

// @f4 0x14139df10  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_Actor_bool {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, bool first, bool second, bool third);

// src: reasoned name (unpacks the object, calls the native function pointer with 3 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, bool p1, bool p2, bool p3, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_Actor_bool

// @f4 0x14139e020  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Actor_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e020
{
	TypeInfo_14139e020() {}
	explicit TypeInfo_14139e020(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e020
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e020(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14139e020(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e020() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e020& operator=(Variable_14139e020&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14139e020 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_bool(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_14139e020& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e020 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Actor_bool

// @f4 0x14139e0e0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BSFixedString {
// src: RTTI
class Actor;

// A pooled string handle; only passed on by reference here.
struct Object_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e0e0
{
	TypeInfo_14139e0e0() {}
	explicit TypeInfo_14139e0e0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e0e0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e0e0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14139e0e0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e0e0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e0e0& operator=(Variable_14139e0e0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14139e0e0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

namespace BSScript
{
	// src: PC_PDB_2019 0x14139e0e0
	template <class SelfType, class ReturnType, class Param1Type>
	class NativeFunction1
	{
	public:
		struct DummyStruct;

		// src: PC_PDB_2019 0x14139e0e0
		template <class StubReturnType, class StubParam1Type, int Unused, class Dummy>
		class StubHandler
		{
		public:
			static bool CallStub(Variable_14139e0e0& arSelf,
				StubReturnType (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, SelfType*, StubParam1Type),
				StubParam1Type p1, Internal::VirtualMachine* apVM, unsigned int auiStackID,
				Variable_14139e0e0& arRetValue);
		};
	};

	// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
	// result in arRetValue. Returns false when the object cannot be resolved.
	// src: PC_PDB_2019 0x14139e0e0
	template <>
	template <>
	bool NativeFunction1<Actor, bool, const Object_14139e0e0&>::StubHandler<bool, const Object_14139e0e0&, 0,
		NativeFunction1<Actor, bool, const Object_14139e0e0&>::DummyStruct>::CallStub(Variable_14139e0e0& arSelf,
		bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, const Object_14139e0e0&), const Object_14139e0e0& p1,
		Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_14139e0e0& arRetValue)
	{
		Actor* pSelf = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
		bool bSuccess = false;
		if (pSelf) {
			bSuccess = true;
			Variable_14139e0e0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1));
			arRetValue = std::move(kResult);
		}
		return bSuccess;
	}
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BSFixedString

// @f4 0x14139e1b0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2 {
// The object the native function is bound to.
struct Self_14139e1b0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e1b0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e1b0;
struct VirtualMachine_14139e1b0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e1b0
{
	TypeInfo_14139e1b0() {}
	explicit TypeInfo_14139e1b0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e1b0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e1b0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e1b0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e1b0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e1b0& operator=(Variable_14139e1b0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e1b0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2(Variable_14139e1b0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e1b0*, unsigned int, Self_14139e1b0*, const Param_14139e1b0&), const Param_14139e1b0& p1,
	VirtualMachine_14139e1b0* apVM, unsigned int auiStackID, Variable_14139e1b0& arRetValue)
{
	Self_14139e1b0* pSelf = reinterpret_cast<Self_14139e1b0*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e1b0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e1b0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2

// @f4 0x14139e280  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSAction {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_14139e280;

// The native function's two arguments; only passed on here.
struct Param1_14139e280;
struct Param2_14139e280;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e280
{
	TypeInfo_14139e280() {}
	explicit TypeInfo_14139e280(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e280
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e280(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e280(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e280() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e280& operator=(Variable_14139e280&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e280 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSAction(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_14139e280*, Param2_14139e280*),
	Param1_14139e280* p1, Param2_14139e280* p2,
	VirtualMachine_14139e280* apVM, unsigned int auiStackID, Variable_14139e280& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e280 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSAction

// @f4 0x14139e350  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSAssociationType {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_14139e350;

// The native function's two arguments; only passed on here.
struct Param1_14139e350;
struct Param2_14139e350;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e350
{
	TypeInfo_14139e350() {}
	explicit TypeInfo_14139e350(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e350
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e350(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e350(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e350() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e350& operator=(Variable_14139e350&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e350 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSAssociationType(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_14139e350*, Param2_14139e350*),
	Param1_14139e350* p1, Param2_14139e350* p2,
	VirtualMachine_14139e350* apVM, unsigned int auiStackID, Variable_14139e350& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e350 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSAssociationType

// @f4 0x14139e420  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSKeyword {
// The object the native function is bound to.
struct Self_14139e420;
// The native function's one argument; only passed on by reference here.
struct Param_14139e420;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e420;
struct VirtualMachine_14139e420;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e420
{
	TypeInfo_14139e420() {}
	explicit TypeInfo_14139e420(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e420
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e420(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e420(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e420() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e420& operator=(Variable_14139e420&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e420 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSKeyword(Variable_14139e420& arSelf,
	bool (*apStub)(IVirtualMachine_14139e420*, unsigned int, Self_14139e420*, const Param_14139e420&), const Param_14139e420& p1,
	VirtualMachine_14139e420* apVM, unsigned int auiStackID, Variable_14139e420& arRetValue)
{
	Self_14139e420* pSelf = reinterpret_cast<Self_14139e420*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e420 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e420*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSKeyword

// @f4 0x14139e4f0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSPerk {
// The object the native function is bound to.
struct Self_14139e4f0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e4f0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e4f0;
struct VirtualMachine_14139e4f0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e4f0
{
	TypeInfo_14139e4f0() {}
	explicit TypeInfo_14139e4f0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e4f0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e4f0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e4f0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e4f0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e4f0& operator=(Variable_14139e4f0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e4f0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSPerk(Variable_14139e4f0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e4f0*, unsigned int, Self_14139e4f0*, const Param_14139e4f0&), const Param_14139e4f0& p1,
	VirtualMachine_14139e4f0* apVM, unsigned int auiStackID, Variable_14139e4f0& arRetValue)
{
	Self_14139e4f0* pSelf = reinterpret_cast<Self_14139e4f0*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e4f0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e4f0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSPerk

// @f4 0x14139e5c0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_EffectSetting {
// The object the native function is bound to.
struct Self_14139e5c0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e5c0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e5c0;
struct VirtualMachine_14139e5c0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e5c0
{
	TypeInfo_14139e5c0() {}
	explicit TypeInfo_14139e5c0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e5c0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e5c0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e5c0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e5c0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e5c0& operator=(Variable_14139e5c0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e5c0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_EffectSetting(Variable_14139e5c0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e5c0*, unsigned int, Self_14139e5c0*, const Param_14139e5c0&), const Param_14139e5c0& p1,
	VirtualMachine_14139e5c0* apVM, unsigned int auiStackID, Variable_14139e5c0& arRetValue)
{
	Self_14139e5c0* pSelf = reinterpret_cast<Self_14139e5c0*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e5c0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e5c0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_EffectSetting

// @f4 0x14139e690  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_SpellItem {
// The object the native function is bound to.
struct Self_14139e690;
// The native function's one argument; only passed on by reference here.
struct Param_14139e690;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e690;
struct VirtualMachine_14139e690;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e690
{
	TypeInfo_14139e690() {}
	explicit TypeInfo_14139e690(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e690
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e690(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e690(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e690() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e690& operator=(Variable_14139e690&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e690 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_SpellItem(Variable_14139e690& arSelf,
	bool (*apStub)(IVirtualMachine_14139e690*, unsigned int, Self_14139e690*, const Param_14139e690&), const Param_14139e690& p1,
	VirtualMachine_14139e690* apVM, unsigned int auiStackID, Variable_14139e690& arRetValue)
{
	Self_14139e690* pSelf = reinterpret_cast<Self_14139e690*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e690 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e690*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_SpellItem

// @f4 0x14139e840  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESFaction {
// The object the native function is bound to.
struct Self_14139e840;
// The native function's one argument; only passed on by reference here.
struct Param_14139e840;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e840;
struct VirtualMachine_14139e840;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e840
{
	TypeInfo_14139e840() {}
	explicit TypeInfo_14139e840(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e840
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e840(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e840(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e840() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e840& operator=(Variable_14139e840&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e840 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESFaction(Variable_14139e840& arSelf,
	bool (*apStub)(IVirtualMachine_14139e840*, unsigned int, Self_14139e840*, const Param_14139e840&), const Param_14139e840& p1,
	VirtualMachine_14139e840* apVM, unsigned int auiStackID, Variable_14139e840& arRetValue)
{
	Self_14139e840* pSelf = reinterpret_cast<Self_14139e840*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e840 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e840*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESFaction

// @f4 0x14139e910  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESForm {
// The object the native function is bound to.
struct Self_14139e910;
// The native function's one argument; only passed on by reference here.
struct Param_14139e910;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e910;
struct VirtualMachine_14139e910;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e910
{
	TypeInfo_14139e910() {}
	explicit TypeInfo_14139e910(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e910
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e910(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e910(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e910() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e910& operator=(Variable_14139e910&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e910 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESForm(Variable_14139e910& arSelf,
	bool (*apStub)(IVirtualMachine_14139e910*, unsigned int, Self_14139e910*, const Param_14139e910&), const Param_14139e910& p1,
	VirtualMachine_14139e910* apVM, unsigned int auiStackID, Variable_14139e910& arRetValue)
{
	Self_14139e910* pSelf = reinterpret_cast<Self_14139e910*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e910 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e910*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESForm

// @f4 0x14139e9e0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESIdleForm {
// The object the native function is bound to.
struct Self_14139e9e0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e9e0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e9e0;
struct VirtualMachine_14139e9e0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e9e0
{
	TypeInfo_14139e9e0() {}
	explicit TypeInfo_14139e9e0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e9e0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e9e0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e9e0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e9e0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e9e0& operator=(Variable_14139e9e0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e9e0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESIdleForm(Variable_14139e9e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e9e0*, unsigned int, Self_14139e9e0*, const Param_14139e9e0&), const Param_14139e9e0& p1,
	VirtualMachine_14139e9e0* apVM, unsigned int auiStackID, Variable_14139e9e0& arRetValue)
{
	Self_14139e9e0* pSelf = reinterpret_cast<Self_14139e9e0*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e9e0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e9e0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESIdleForm

// @f4 0x14139eab0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESIdleForm {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_14139eab0;

// The native function's two arguments; only passed on here.
struct Param1_14139eab0;
struct Param2_14139eab0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139eab0
{
	TypeInfo_14139eab0() {}
	explicit TypeInfo_14139eab0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139eab0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139eab0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139eab0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139eab0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139eab0& operator=(Variable_14139eab0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139eab0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_TESIdleForm(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_14139eab0*, Param2_14139eab0*),
	Param1_14139eab0* p1, Param2_14139eab0* p2,
	VirtualMachine_14139eab0* apVM, unsigned int auiStackID, Variable_14139eab0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_Actor_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139eab0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESIdleForm

// @f4 0x14139eb80  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESObjectREFR {
// The object the native function is bound to.
struct Self_14139eb80;
// The native function's one argument; only passed on by reference here.
struct Param_14139eb80;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139eb80;
struct VirtualMachine_14139eb80;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139eb80
{
	TypeInfo_14139eb80() {}
	explicit TypeInfo_14139eb80(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139eb80
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139eb80(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139eb80(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139eb80() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139eb80& operator=(Variable_14139eb80&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139eb80 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESObjectREFR(Variable_14139eb80& arSelf,
	bool (*apStub)(IVirtualMachine_14139eb80*, unsigned int, Self_14139eb80*, const Param_14139eb80&), const Param_14139eb80& p1,
	VirtualMachine_14139eb80* apVM, unsigned int auiStackID, Variable_14139eb80& arRetValue)
{
	Self_14139eb80* pSelf = reinterpret_cast<Self_14139eb80*>(BSScript_TypeTraits_Actor_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139eb80 kResult(apStub(reinterpret_cast<IVirtualMachine_14139eb80*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESObjectREFR

// @f4 0x14139ee00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Clear

// @f4 0x14139ee30  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_AttachAshPileFunctor {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const void* const GameScript_AttachAshPileFunctor_vftable[];

extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void* MemoryManager_Allocate(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class ActorHandle
{
public:
    uint32_t uiHandle;

    ActorHandle()
        : uiHandle(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
    {
        vtable = GameScript_AttachAshPileFunctor_vftable;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class AttachAshPileFunctor : public DelayFunctor
{
public:
    ActorHandle hActor;
    FunctorMemberPtr pAshPileBase;
    FunctorMemberPtr pAshPileRef;

    AttachAshPileFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x14139ee30
template <>
void ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new AttachAshPileFunctor();
}

}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_AttachAshPileFunctor

// @f4 0x14139eed0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_MoveToPackLocFunctor {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch GameScript_MoveToPackLocFunctor_vftable;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &GameScript_MoveToPackLocFunctor_vftable;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void GameScript_ConcreteDelayFunctorFactory_Create_MoveToPackLocFunctor(const void* factory, FunctorPointer* apNewObj)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*apNewObj);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_MoveToPackLocFunctor

// @f4 0x14139ef70  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ResurrectFunctor {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch GameScript_ResurrectFunctor_vftable;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &GameScript_ResurrectFunctor_vftable;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void GameScript_ConcreteDelayFunctorFactory_Create_ResurrectFunctor(const void* factory, FunctorPointer* apNewObj)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*apNewObj);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ResurrectFunctor

// @f4 0x14139f010  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_SpellItem_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_SpellItem(void* apThis);

void* BSScript_TypeTraits_SpellItem_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_SpellItem(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_CreateVarFromValue

// @f4 0x14139f030  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESFaction_BGSActorBindings(void* apThis);

void* BSScript_TypeTraits_TESFaction_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESFaction_BGSActorBindings(apThis);
	return apThis;
}

// @f4 0x14139f050  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESNPC_BGSActorBindings(void* apThis);

void* BSScript_TypeTraits_TESNPC_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESNPC_BGSActorBindings(apThis);
	return apThis;
}

// @f4 0x14139f070  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESObjectARMO(void* apThis);

void* BSScript_TypeTraits_TESObjectARMO_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectARMO(apThis);
	return apThis;
}

// @f4 0x14139f090  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESObjectWEAP(void* apThis);

void* BSScript_TypeTraits_TESObjectWEAP_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectWEAP(apThis);
	return apThis;
}

// @f4 0x14139f0b0  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESPackage_BGSActorBindings(void* apThis);

void* BSScript_TypeTraits_TESPackage_CreateVarFromValue_BGSActorBindings(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESPackage_BGSActorBindings(apThis);
	return apThis;
}

// @f4 0x14139f0d0  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESRace_BGSActorBindings(void* apThis);

void* BSScript_TypeTraits_TESRace_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESRace_BGSActorBindings(apThis);
	return apThis;
}

// @f4 0x14139f0f0  bsscript/bsscripttypetraitsarray.inl:56
namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_Actor_CreateVarFromValue {
void BSScript_Variable_Assign(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_Actor_CreateVarFromValue(void* apArg1, void* akValue)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    BSScript_Variable_Assign(apArg1);
    BSScript_Variable_Cleanup(akValue);
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_Actor_CreateVarFromValue

// @f4 0x14139f260  bsscript/bsscripttypetraitsint.inl:188
namespace ns_BSScript_TypeTraits_unsigned_int_ExtractFromVariable {
namespace BSScript {

// The type of a script value.  src: modding community (Buffout 4 PDB)
class TypeInfo {
public:
    // The raw type codes.  src: reasoned (int 3 and bool 5, read from the code)
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    // BSScript::TypeInfo::GetRawType  // src: modding community (Buffout 4 PDB)
    RawType BSScript_TypeInfo_GetRawType() const;

    uint64_t data;
};

// A script value: its type and the value.  src: modding community (Buffout 4 PDB)
class Variable {
public:
    TypeInfo varType;
    union {
        int i;
        uint32_t u;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

// src: RTTI (class key)
class IVirtualMachine;

// Moves values between C++ and scripts.  src: modding community (Buffout 4 PDB)
template <class T>
struct TypeTraits {
    static T ExtractFromVariable(Variable& var, IVirtualMachine& vm);
};

// The script value as an unsigned int: 0 when it is not an int or is negative.  src: modding community (Buffout 4 PDB)
template <>
uint32_t TypeTraits<uint32_t>::ExtractFromVariable(Variable& akVar, IVirtualMachine& vm)
{
    return akVar.varType.BSScript_TypeInfo_GetRawType() == TypeInfo::kInt ? (akVar.value.i < 0 ? 0 : akVar.value.i) : 0;
}

}
}   // namespace ns_BSScript_TypeTraits_unsigned_int_ExtractFromVariable

// @f4 0x14139f290  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_Actor_ExtractFromVariable {
struct ScriptValue;
struct ScriptObject;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t, ScriptObjectType*);
    void (*getType)();
    bool (*isBound)(ScriptRegistry*, ScriptObjectType*);
    void (*registryMethods[8])();
    uintptr_t (*resolve)(ScriptRegistry*, uint32_t, ScriptObjectType*);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* BSScript_Object_pHandlePolicy;
uint32_t BSScript_TypeInfo_GetRawType(const ScriptValue*);
ScriptObject* const* BSScript_Variable_AsObjectReference(const ScriptValue*);
ScriptObjectType* BSScript_Object_GetHandle(ScriptObject*);

inline bool IsObject(const ScriptValue* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

uintptr_t BSScript_TypeTraits_Actor_ExtractFromVariable(const ScriptValue* akVar)
{
    const uint32_t expectedType = 0x41;
    ScriptObject* object;
    const bool isObject = IsObject(akVar);
    if (isObject && (object = *BSScript_Variable_AsObjectReference(akVar)))
    {
        const ScriptRegistryDispatch* dispatch = BSScript_Object_pHandlePolicy->dispatch;
        ScriptObjectType* type = BSScript_Object_GetHandle(object);
        if (dispatch->hasType(BSScript_Object_pHandlePolicy, expectedType, type))
        {
            ScriptObject* boundObject = *BSScript_Variable_AsObjectReference(akVar);
            if (boundObject)
            {
                ScriptObjectType* boundType = BSScript_Object_GetHandle(boundObject);
                if (BSScript_Object_pHandlePolicy->dispatch->isBound(BSScript_Object_pHandlePolicy, boundType))
                    return BSScript_Object_pHandlePolicy->dispatch->resolve(BSScript_Object_pHandlePolicy, expectedType, boundType);
            }
        }
        return 0;
    }
    return isObject && object;
}
}   // namespace ns_BSScript_TypeTraits_Actor_ExtractFromVariable

// @f4 0x14139f350  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSAction_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x6u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x6u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSAction_ExtractFromVariable

// @f4 0x14139f410  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSAssociationType_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x7f)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x7fu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x7fu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSAssociationType_ExtractFromVariable

// @f4 0x14139f4d0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSHeadPart_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xf)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xfu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xfu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSHeadPart_ExtractFromVariable

// @f4 0x14139f590  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x4u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x4u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings

// @f4 0x14139f650  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSOutfit_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x80)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x80u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x80u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSOutfit_ExtractFromVariable

// @f4 0x14139f710  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSPerk_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5f)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x5fu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x5fu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSPerk_ExtractFromVariable

// @f4 0x14139f7d0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSTextureSet_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x9)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x9u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x9u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSTextureSet_ExtractFromVariable

// @f4 0x14139f890  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSVoiceType_ExtractFromVariable {
struct ScriptValue;
struct ScriptObject;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t, ScriptObjectType*);
    void (*getType)();
    bool (*isBound)(ScriptRegistry*, ScriptObjectType*);
    void (*registryMethods[8])();
    uintptr_t (*resolve)(ScriptRegistry*, uint32_t, ScriptObjectType*);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* BSScript_Object_pHandlePolicy;
uint32_t BSScript_TypeInfo_GetRawType(const ScriptValue*);
ScriptObject* const* BSScript_Variable_AsObjectReference(const ScriptValue*);
ScriptObjectType* BSScript_Object_GetHandle(ScriptObject*);

inline bool IsObject(const ScriptValue* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

uintptr_t BSScript_TypeTraits_BGSVoiceType_ExtractFromVariable(const ScriptValue* akVar)
{
    const uint32_t expectedType = 0x65;
    ScriptObject* object;
    const bool isObject = IsObject(akVar);
    if (isObject && (object = *BSScript_Variable_AsObjectReference(akVar)))
    {
        const ScriptRegistryDispatch* dispatch = BSScript_Object_pHandlePolicy->dispatch;
        ScriptObjectType* type = BSScript_Object_GetHandle(object);
        if (dispatch->hasType(BSScript_Object_pHandlePolicy, expectedType, type))
        {
            ScriptObject* boundObject = *BSScript_Variable_AsObjectReference(akVar);
            if (boundObject)
            {
                ScriptObjectType* boundType = BSScript_Object_GetHandle(boundObject);
                if (BSScript_Object_pHandlePolicy->dispatch->isBound(BSScript_Object_pHandlePolicy, boundType))
                    return BSScript_Object_pHandlePolicy->dispatch->resolve(BSScript_Object_pHandlePolicy, expectedType, boundType);
            }
        }
        return 0;
    }
    return isObject && object;
}
}   // namespace ns_BSScript_TypeTraits_BGSVoiceType_ExtractFromVariable

// @f4 0x14139f950  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_EffectSetting_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x15)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x15u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x15u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_EffectSetting_ExtractFromVariable

// @f4 0x14139fa10  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2 {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x19)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x19u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x19u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2

// @f4 0x14139fad0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESCombatStyle_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x53)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x53u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x53u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESCombatStyle_ExtractFromVariable

// @f4 0x14139fb90  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESFaction_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xe)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xeu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xeu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESFaction_ExtractFromVariable

// @f4 0x14139fc50  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// BSScript::TypeTraits<TESForm const *>::ExtractFromVariable  // src: PDB 1.10.155
struct Variable
{
    unsigned __int64 VarType;
};

struct BSScriptObject
{
};

struct ObjectReference
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 BSScript_Object_pHandlePolicy;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int BSScript_TypeInfo_GetRawType(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* BSScript_Variable_AsObjectReference(Variable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 BSScript_Object_GetHandle(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

// BSScript::TypeTraits<TESForm * __ptr64>::ExtractFromVariable in the 2019 PC symbols; placeholder name kept (template: BSScript::TypeTraits<TESForm * __ptr64>::ExtractFromVariable)
const void* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(Variable* akVar, void* arVM)
{
    const void* result = nullptr;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->VarType) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 0, handle))
            {
                object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = BSScript_Object_GetHandle(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                            ->IsHandleLoaded((void*)BSScript_Object_pHandlePolicy, handle))
                    {
                        result = ((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                                     ->GetObjectForHandle((void*)BSScript_Object_pHandlePolicy, 0, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings

// @f4 0x14139fd10  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESIdleForm_ExtractFromVariable {
// The global event source registry dispatches event source notifications through
// a virtual interface; only the slots used here are named.
class IObjectHandlePolicy
{
public:
    virtual void Slot00();
    virtual bool AddEventSource(uint32_t type, void* source);
    virtual void GetHandleType();
    virtual bool RemoveEventSource(void* source);
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void* ProcessEventSource(uint32_t type, void* source);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

extern int BSScript_TypeInfo_GetRawType(void* form);
extern void** BSScript_Variable_AsObjectReference(void* ref);
extern void* BSScript_Object_GetHandle(void* object);

void* BSScript_TypeTraits_TESIdleForm_ExtractFromVariable(void* akVar)
{
    bool isReference = BSScript_TypeInfo_GetRawType(akVar) == 1;
    void* source;
    if (isReference && isReference && (source = *BSScript_Variable_AsObjectReference(akVar)) != 0)
    {
        if (!BSScript_Object_pHandlePolicy->AddEventSource(0x51, BSScript_Object_GetHandle(source)))
            return 0;

        source = *BSScript_Variable_AsObjectReference(akVar);
        if (!source)
            return 0;

        void* handle = BSScript_Object_GetHandle(source);
        if (BSScript_Object_pHandlePolicy->RemoveEventSource(handle))
            return BSScript_Object_pHandlePolicy->ProcessEventSource(0x51, handle);
        return 0;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_TESIdleForm_ExtractFromVariable

// @f4 0x14139fdd0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable {
// Forward declarations from PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155

struct Variable // src: PDB 1.10.155
{
    unsigned __int64 VarType;
};

struct BSScriptObject // src: PDB 1.10.155
{
};

struct ObjectReference // src: PDB 1.10.155
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 BSScript_Object_pHandlePolicy;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int BSScript_TypeInfo_GetRawType(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* BSScript_Variable_AsObjectReference(Variable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 BSScript_Object_GetHandle(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

// BSScript::TypeTraits<TESObjectREFR * __ptr64>::ExtractFromVariable  // src: PDB 1.10.155
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(Variable* akVar, void* arVM)
{
    TESObjectREFR* result = nullptr;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->VarType) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 0x40, handle))
            {
                object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = BSScript_Object_GetHandle(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                            ->IsHandleLoaded((void*)BSScript_Object_pHandlePolicy, handle))
                    {
                        result = (TESObjectREFR*)((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                                     ->GetObjectForHandle((void*)BSScript_Object_pHandlePolicy, 0x40, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable

// @f4 0x14139fe90  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESRace_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x11)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x11u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x11u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESRace_ExtractFromVariable

// @f4 0x14139ff50  bsscript/bsscripttypetraitsobject.inl:509
namespace ns_BSScript_TypeTraits_SpellItem_GetFromStackFrame_BGSActorBindings {
struct SpellItem
{
	SpellItem* SpellItem_ctor() throw();  // construct empty
};

struct ElementRef
{
	SpellItem* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings(void* a_out) throw();
};

struct StackFrame;

struct Stack
{
	ElementRef* BSScript_Stack_GetStackFrameVariable(StackFrame* a_container, uint32_t a_index, uint32_t a_arg) throw();
};

extern uint32_t    BSScript_TypeTraits_SpellItem_GetFromStackFrame_local_static_guard;  // init guard of the shared empty view
extern SpellItem BSScript_TypeTraits_SpellItem_GetFromStackFrame_kinvalidValue;  // the shared empty view
void atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings_2();              // its exit-time destructor
int atexit_atonexit(void (*a_func)());

// src: reasoned - view of element a_index, or the shared empty view when out of range.
struct StackFrame
{
	SpellItem* BSScript_TypeTraits_SpellItem_GetFromStackFrame(uint32_t a_index, uint32_t a_arg, void* a_out);

	Stack* storage;  // 00
	uint64_t        pPreviousFrame;    // 08
	uint64_t        pOwningFunction;    // 10
	uint64_t        pOwningObjectType;    // 18
	uint64_t        unk20;    // 20
	uint64_t        kSelf_VarType;    // 28
	uint64_t        kSelf_uiValue;    // 30
	uint32_t        uiSize;    // 38
};

SpellItem* StackFrame::BSScript_TypeTraits_SpellItem_GetFromStackFrame(uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
	uint32_t guard = BSScript_TypeTraits_SpellItem_GetFromStackFrame_local_static_guard;
	if (!(guard & 1)) {
		BSScript_TypeTraits_SpellItem_GetFromStackFrame_local_static_guard = guard | 1;
		BSScript_TypeTraits_SpellItem_GetFromStackFrame_kinvalidValue.SpellItem_ctor();
		atexit_atonexit(atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings_2);
	}
	if (auiIndex < uiSize)
		return storage->BSScript_Stack_GetStackFrameVariable(this, auiIndex, auiPageHint)->BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings(arVM);
	return &BSScript_TypeTraits_SpellItem_GetFromStackFrame_kinvalidValue;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_GetFromStackFrame_BGSActorBindings

// @f4 0x14139ffe0  bsscript/bsscripttypetraitsstring.inl:125
namespace ns_BSScript_TypeTraits_BSFixedString_GetFromStackFrame {
void BSFixedString_ctor_char(char*, char*);
void atexit_atonexit(char*);
char* BSScript_Stack_GetStackFrameVariable(char*, char*, uint32_t, uint32_t);
char* BSScript_Variable_AsStringReference(char*);
extern char atexit_BSFixedString_QEmptyString_empty[];
extern char str_empty[];
extern char BSFixedString_QEmptyString_empty[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_BSFixedString_GetFromStackFrame(char* akFrame, uint32_t auiIndex, uint32_t auiPageHint)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((akFrame + 0x38));
    if (auiIndex < value1) {
        char* value6 = *reinterpret_cast<char**>(akFrame);
        char* result7 = BSScript_Stack_GetStackFrameVariable(value6, akFrame, auiIndex, auiPageHint);
        return BSScript_Variable_AsStringReference(result7);
    }
    uint32_t value2 = BSFixedString_QEmptyString_local_static_guard;
    if ((value2 & 1) == 0) {
        uint32_t value3 = value2 | 1;
        BSFixedString_QEmptyString_local_static_guard = value3;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSScript_TypeTraits_BSFixedString_GetFromStackFrame

// @f4 0x1413a0050  bsscript/bsscripttypetraitsint.inl:42
namespace ns_BSScript_TypeTraits_int_GetFromStackFrame {
struct ScriptArguments;

struct ScriptValue
{
    uintptr_t type;
    int32_t integer;
};

struct StackFrame
{
    ScriptArguments* arguments;
    uint8_t frameState[0x30];
    uint32_t argumentCount;
};

const ScriptValue* BSScript_Stack_GetStackFrameVariable(ScriptArguments* arguments, const StackFrame* frame,
                                 uint32_t index, uint32_t pageHint);
uint32_t BSScript_TypeInfo_GetRawType(const ScriptValue* value);

int32_t BSScript_TypeTraits_int_GetFromStackFrame(const StackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint)
{
    if (auiIndex < akFrame->argumentCount)
    {
        const ScriptValue* value = BSScript_Stack_GetStackFrameVariable(akFrame->arguments, akFrame, auiIndex, auiPageHint);
        return BSScript_TypeInfo_GetRawType(value) == 3 ? value->integer : 0;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_int_GetFromStackFrame

// @f4 0x1413a0100  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_Actor_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_Actor_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_Actor_GetFromStackFrame

// @f4 0x1413a0140  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSAction_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSAction_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSAction_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSAction_GetFromStackFrame

// @f4 0x1413a0180  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSAssociationType_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSAssociationType_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSAssociationType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSAssociationType_GetFromStackFrame

// @f4 0x1413a01c0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSHeadPart_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSHeadPart_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSHeadPart_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSHeadPart_GetFromStackFrame
