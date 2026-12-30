// Functions of game/magic/ReferenceEffectControllers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include <float.h>
#include "TESForm.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/ReferenceEffectController.h"
#include "shared/RefCounted.h"
#include "NiAVObject.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSEquipIndex.h"
#include "fields/WeaponEnchantmentController.h"
#include "types/TESEffectShader.h"
#include "types/NiNode.h"
#include "types/EffectSetting.h"
#include "types/BGSEquipSlot.h"
#include "TESObjectREFR.h"
#include "types/OwnedCameraEffectController.h"
#include "types/ActiveEffectReferenceEffectController.h"
#include "enums/BSContainer.h"

// @f4 0x140c7ce20  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ReferenceEffectControllers_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140c7ce40  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool ReferenceEffectControllers_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::ReferenceEffectControllers_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140c7ce80  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ReferenceEffectControllers_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140c7ce90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReferenceEffectControllers_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_3917b636_operator_call

// @f4 0x140c7cee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffectControllers_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ReferenceEffectControllers_lambda_4b841932_operator_call

// @f4 0x140c7cf30  game/magic/ReferenceEffectControllers.cpp:80
namespace ns_ReferenceEffectController_dtor {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void ReferenceEffectController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::ReferenceEffectController_dtor()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace ns_ReferenceEffectController_dtor

// @f4 0x140c7cf50  game/magic/ReferenceEffectControllers.cpp:74
namespace ns_ReferenceEffectController_HandleEvent {
class ReferenceEffectController;

// src: RTTI (slot 1 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_HandleEvent(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_HandleEvent

// @f4 0x140c7cf60  game/magic/ReferenceEffectControllers.cpp:85
// Returns a zero value.
float ReferenceEffectController_GetElapsedTime()
{
    return 0.0f;
}

// @f4 0x140c7cf70  game/magic/ReferenceEffectControllers.cpp:91
namespace ns_ReferenceEffectController_GetScale {
extern float real_3f800000;

float ReferenceEffectController_GetScale()
{
    return real_3f800000;
}
}   // namespace ns_ReferenceEffectController_GetScale

// @f4 0x140c7cf80  game/magic/ReferenceEffectControllers.cpp:97
namespace ns_ReferenceEffectController_SwitchAttachedRoot {
class ReferenceEffectController;

// src: RTTI (slot 4 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SwitchAttachedRoot(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_SwitchAttachedRoot

// @f4 0x140c7cf90  game/magic/ReferenceEffectControllers.cpp:103
namespace ns_ReferenceEffectController_GetSourcePosition {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* ReferenceEffectController_GetSourcePosition() const;
};

const void* BGSProcedureRangeExecState::ReferenceEffectController_GetSourcePosition() const
{
    return &NiPoint3_ZERO;
}
}   // namespace ns_ReferenceEffectController_GetSourcePosition

// @f4 0x140c7cfa0  game/magic/ReferenceEffectControllers.cpp:109
class ReferenceEffectController;

bool ReferenceEffectController_GetUseSourcePosition(const ReferenceEffectController*)
{
    return false;
}

// @f4 0x140c7cfb0  game/magic/ReferenceEffectControllers.cpp:115
namespace ns_ReferenceEffectController_GetNoInitialFlare {
class ReferenceEffectController;

bool ReferenceEffectController_GetNoInitialFlare(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetNoInitialFlare

// @f4 0x140c7cfc0  game/magic/ReferenceEffectControllers.cpp:121
namespace ns_ReferenceEffectController_GetEffectPersists {
class ReferenceEffectController;

bool ReferenceEffectController_GetEffectPersists(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_GetEffectPersists

// @f4 0x140c7cfd0  game/magic/ReferenceEffectControllers.cpp:127
namespace ns_ReferenceEffectController_GetGoryVisuals {
class ReferenceEffectController;

bool ReferenceEffectController_GetGoryVisuals(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetGoryVisuals

// @f4 0x140c7cfe0  game/magic/ReferenceEffectControllers.cpp:133
namespace ns_ReferenceEffectController_RemoveHitEffect {
class ReferenceEffectController;

// src: RTTI (slot 10 of ReferenceEffectController's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_RemoveHitEffect(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_RemoveHitEffect

// @f4 0x140c7cff0  game/magic/ReferenceEffectControllers.cpp:55
namespace ns_ReferenceEffectController_GetAttachRoot {
class TESObjectREFR
{
public:
    virtual void Unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown028();
    virtual void Unknown030();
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
    virtual void Unknown190();
    virtual void Unknown198();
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
    virtual void Unknown260();
    virtual void Unknown268();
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
    virtual void Unknown380();
    virtual void Unknown388();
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
    virtual void Unknown458();
    virtual void* Slot460();   // 0x460
};

// src: RTTI (ReferenceEffectController, virtual slot 15)
class ReferenceEffectController
{
public:
    virtual void Unknown00();
    virtual void HandleEvent();
    virtual void GetElapsedTime();
    virtual void GetScale();
    virtual void SwitchAttachedRoot();
    virtual void GetSourcePosition();
    virtual void GetUseSourcePosition();
    virtual void GetNoInitialFlare();
    virtual void GetEffectPersists();
    virtual void GetGoryVisuals();
    virtual void RemoveHitEffect();
    virtual TESObjectREFR* GetTargetReference();   // 0x58

    void* GetAttachRoot();
};

// Forwards to the target reference's slot-140 virtual, or returns null without a target.
void* ReferenceEffectController::GetAttachRoot()
{
    TESObjectREFR* target = GetTargetReference();
    return target ? target->Slot460() : 0;
}
}   // namespace ns_ReferenceEffectController_GetAttachRoot

// @f4 0x140c7d020  game/magic/ReferenceEffectControllers.cpp:139
// Returns a zero value.
float ReferenceEffectController_GetParticleAttachExtent()
{
    return 0.0f;
}

// @f4 0x140c7d030  game/magic/ReferenceEffectControllers.cpp:145
namespace ns_ReferenceEffectController_GetUseParticleAttachExtent {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseParticleAttachExtent(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetUseParticleAttachExtent

// @f4 0x140c7d040  game/magic/ReferenceEffectControllers.cpp:151
namespace ns_ReferenceEffectController_GetDoParticles {
class ReferenceEffectController;

bool ReferenceEffectController_GetDoParticles(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_GetDoParticles

// @f4 0x140c7d050  game/magic/ReferenceEffectControllers.cpp:157
class ReferenceEffectController;

bool ReferenceEffectController_GetParticlesUseLocalSpace(const ReferenceEffectController*)
{
    return false;
}

// @f4 0x140c7d060  game/magic/ReferenceEffectControllers.cpp:163
namespace ns_ReferenceEffectController_GetUseRootWorldRotate {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseRootWorldRotate(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetUseRootWorldRotate

// @f4 0x140c7d070  game/magic/ReferenceEffectControllers.cpp:47
namespace ns_ReferenceEffectController_GetIsRootActor {
// Whether the controller's target reference (its virtual at +0x58) is an actor (ACHR).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char HandleEvent[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

class Actor;

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor();
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// The reference as an actor (ACHR), or null.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : NULL;
}

// src: RTTI (ReferenceEffectController); virtual slots by their vtable offset
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent();
    virtual void GetElapsedTime();
    virtual void GetScale();
    virtual void SwitchAttachedRoot();
    virtual void GetSourcePosition();
    virtual void GetUseSourcePosition();
    virtual void GetNoInitialFlare();
    virtual void GetEffectPersists();
    virtual void GetGoryVisuals();
    virtual void RemoveHitEffect();
    virtual TESObjectREFR* GetTargetReference();

    bool GetIsRootActor();
};

bool ReferenceEffectController::GetIsRootActor()
{
    TESObjectREFR* reference = GetTargetReference();
    if (reference && reference->AsActor())
        return true;
    return false;
}
}   // namespace ns_ReferenceEffectController_GetIsRootActor

// @f4 0x140c7d0b0  game/magic/ReferenceEffectControllers.cpp:169
namespace ns_ReferenceEffectController_GetClearWhenCellIsUnloaded {
class ReferenceEffectController;

bool ReferenceEffectController_GetClearWhenCellIsUnloaded(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetClearWhenCellIsUnloaded

// @f4 0x140c7d0c0  game/magic/ReferenceEffectControllers.cpp:175
namespace ns_ReferenceEffectController_EffectShouldFaceTarget {
class ReferenceEffectController;

bool ReferenceEffectController_EffectShouldFaceTarget(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_EffectShouldFaceTarget

// @f4 0x140c7d0d0  game/magic/ReferenceEffectControllers.cpp:181
namespace ns_ReferenceEffectController_GetFacingTarget {
class ReferenceEffectController;

int ReferenceEffectController_GetFacingTarget(const ReferenceEffectController*)
{
    return 0;
}
}   // namespace ns_ReferenceEffectController_GetFacingTarget

// @f4 0x140c7d0e0  game/magic/ReferenceEffectControllers.cpp:187
namespace ns_ReferenceEffectController_GetShaderUseParentCell {
class ReferenceEffectController;

bool ReferenceEffectController_GetShaderUseParentCell(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_GetShaderUseParentCell

// @f4 0x140c7d0f0  game/magic/ReferenceEffectControllers.cpp:193
namespace ns_ReferenceEffectController_EffectAttachesToCamera {
class ReferenceEffectController;

bool ReferenceEffectController_EffectAttachesToCamera(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_EffectAttachesToCamera

// @f4 0x140c7d100  game/magic/ReferenceEffectControllers.cpp:199
namespace ns_ReferenceEffectController_EffectRotatesWithCamera {
class ReferenceEffectController;

bool ReferenceEffectController_EffectRotatesWithCamera(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_EffectRotatesWithCamera

// @f4 0x140c7d110  game/magic/ReferenceEffectControllers.cpp:63
class ReferenceEffectController;

bool ReferenceEffectController_GetAllowTargetRoot(const ReferenceEffectController*)
{
    return true;
}

// @f4 0x140c7d120  game/magic/ReferenceEffectControllers.cpp:66
namespace ns_ReferenceEffectController_IsReadyForAttach {
class ReferenceEffectController;

bool ReferenceEffectController_IsReadyForAttach(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_IsReadyForAttach

// @f4 0x140c7d130  game/magic/ReferenceEffectControllers.cpp:70
namespace ns_ReferenceEffectController_SetWindPoint {
class ReferenceEffectController;

// src: RTTI (slot 30 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SetWindPoint(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_SetWindPoint

// @f4 0x140c7d140  game/magic/ReferenceEffectControllers.cpp:69
namespace ns_ReferenceEffectController_GetWindPoint {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* ReferenceEffectController_GetWindPoint() const;
};

const void* BGSProcedureRangeExecState::ReferenceEffectController_GetWindPoint() const
{
    return &NiPoint3_ZERO;
}
}   // namespace ns_ReferenceEffectController_GetWindPoint

// @f4 0x140c7d150  game/magic/ReferenceEffectControllers.cpp:217
namespace ns_ReferenceEffectController_GetAllowNo3D {
class ReferenceEffectController;

bool ReferenceEffectController_GetAllowNo3D(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetAllowNo3D

// @f4 0x140c7d160  game/magic/ReferenceEffectControllers.cpp:205
namespace ns_ReferenceEffectController_SaveGame {
class ReferenceEffectController;

// src: RTTI (slot 33 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SaveGame(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_SaveGame

// @f4 0x140c7d170  game/magic/ReferenceEffectControllers.cpp:211
namespace ns_ReferenceEffectController_LoadGame {
class ReferenceEffectController;

// src: RTTI (slot 34 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_LoadGame(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_LoadGame

// @f4 0x140c7d180  game/magic/ReferenceEffectControllers.cpp:326
namespace ns_OwnedController_GetTargetReference {
class NiRefObject {
public:
    virtual void Reserved();
    virtual void Destroy();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char base[0x20];
    NiRefObject handle;
};

struct OwnedController {
    char base[0x20];
    unsigned int hTarget;
};

extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(unsigned int* handle, TESObjectREFR** target);

TESObjectREFR* OwnedController_GetTargetReference(OwnedController* controller)
{
    TESObjectREFR* target = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&controller->hTarget, &target);

    if (target) {
        NiRefObject* handle = &target->handle;
        if (((_InterlockedExchangeAdd(&handle->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            handle->Destroy();
    }

    return target;
}
}   // namespace ns_OwnedController_GetTargetReference

// @f4 0x140c7d1d0  game/magic/ReferenceEffectControllers.cpp:341
namespace ns_OwnedController_GetHitEffectArt {
class BGSArtObject;
struct OwnedController {
    uint64_t unk00;
    uint64_t pShader;
    BGSArtObject* pArt;
};

BGSArtObject* OwnedController_GetHitEffectArt(const OwnedController* self) {
    return self->pArt;
}
}   // namespace ns_OwnedController_GetHitEffectArt

// @f4 0x140c7d1e0  game/magic/ReferenceEffectControllers.cpp:347
namespace ns_OwnedController_GetHitEffectShader {
class TESEffectShader;
struct OwnedController {
    uint64_t unk00;
    TESEffectShader* pShader;
};

TESEffectShader* OwnedController_GetHitEffectShader(const OwnedController* self) {
    return self->pShader;
}
}   // namespace ns_OwnedController_GetHitEffectShader

// @f4 0x140c7d1f0  game/magic/ReferenceEffectControllers.cpp:353
namespace ns_OwnedController_EffectShouldFaceTarget {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool OwnedController_EffectShouldFaceTarget(char* self)
{
    uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x24));
    bool value3 = value2 != value1;
    return value3;
}
}   // namespace ns_OwnedController_EffectShouldFaceTarget

// @f4 0x140c7d210  game/magic/ReferenceEffectControllers.cpp:359
namespace ns_OwnedController_GetFacingTarget {
class OwnedController;
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);


extern "C" void* OwnedController_GetFacingTarget(void* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(reinterpret_cast<uint8_t*>(self) + 0x24, &result);
    if (result != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(obj);
        }
        result = *&result;
    }
    return result;
}
}   // namespace ns_OwnedController_GetFacingTarget

// @f4 0x140c7d260  game/magic/ReferenceEffectControllers.cpp:366
class OwnedController;

bool OwnedController_GetManagerHandlesSaveLoad(const OwnedController*)
{
    return true;
}

// @f4 0x140c7d270  game/magic/ReferenceEffectControllers.cpp:314
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* OwnedController_GetAttachRoot(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x18));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        char* result3 = (*reinterpret_cast<char* (***)(char*)>(self))[11](self);
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>(result3);
            return (*reinterpret_cast<char* (***)(char*)>(result3))[140](result3);
        }
        return result3;
    }
    return value1;
}

// @f4 0x140c7d3a0  game/magic/ReferenceEffectControllers.cpp:250
namespace ns_OwnedController_LoadGame {

// src: RTTI
class BGSArtObject : public TESForm
{
public:
    virtual ~BGSArtObject();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Reader* reader, void* value);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct OwnedController
{
    uint8_t          unk00[8];
    TESEffectShader* pShader;
    BGSArtObject*    pArt;
    uint32_t         unk18;
    uint32_t         unk1c;
    uint32_t         hTarget;
    uint32_t         hFacingTarget;
};

void OwnedController_LoadGame(OwnedController* data, Reader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &data->hTarget);

    data->pShader = dynamic_cast<TESEffectShader*>(ReadForm(apLoadGameBuffer));
    data->pArt = dynamic_cast<BGSArtObject*>(ReadForm(apLoadGameBuffer));

    return BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &data->hFacingTarget);
}
}   // namespace ns_OwnedController_LoadGame

// @f4 0x140c7d550  game/magic/ReferenceEffectControllers.cpp:335
namespace ns_OwnedController_SetTargetReference {

struct OwnedController
{
    uint8_t unknown000[0x20];
    uint32_t hTarget;
    void SetTargetReference(TESObjectREFR* source);
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* result);

void OwnedController::SetTargetReference(TESObjectREFR* apTarget)
{
    uint32_t field;
    if (apTarget && (apTarget->m_uiRefCount & 0x3ff) == 0)
        field = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&field);
    hTarget = field;
}
}   // namespace ns_OwnedController_SetTargetReference

// @f4 0x140c7d5a0  game/magic/ReferenceEffectControllers.cpp:283
namespace ns_OwnedCameraEffectController_ctor {
struct BGSArtObject;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct NiAVObject {
    void* vtable;
    volatile long refCount;
    uint8_t pad10[0x18];
    uint8_t pad28[4];
    uint32_t flags;
};

extern NiAVObject* Main_spWeatherRoot;
extern NiAVObject* pPlayer_2;

struct BSPointerHandle {
    uint32_t handle;
};

extern "C" BSPointerHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle* result, void* object);

extern void* OwnedController_vftable;
extern void* OwnedCameraEffectController_vftable;

class OwnedController {
public:
    void* vtable;
    uint64_t pShader;
    BGSArtObject* art;
    NiAVObject* refObject;
    uint64_t handles;
    uint8_t unk28;
};

class OwnedCameraEffectController : public OwnedController {
public:
    OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation);

    bool bInheritRotation;
};

extern "C" void OwnedController_UpdateAttachRootOverride(OwnedController* controller);

// src: PC_PDB_2019 0x140c7d5a0
OwnedCameraEffectController::OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation)
{
    OwnedController* base = this;
    NiAVObject* ref = Main_spWeatherRoot;
    NiAVObject* attachRoot = pPlayer_2;
    uint8_t inherit = abInheritRotation;

    base->vtable = &OwnedController_vftable;
    base->art = apArt;
    (&base->pShader)[0] = 0;
    base->refObject = ref;
    if (ref)
        _InterlockedIncrement(&ref->refCount);
    base->handles = 0;

    BSPointerHandle created;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&created, 0);
    *(uint32_t*)((uint8_t*)base + 0x24) = created.handle;

    uint32_t value;
    if (attachRoot && !(attachRoot->flags & 0x3ff))
        value = BSUntypedPointerHandle_21_5_hNull;
    else {
        BSPointerHandle attachHandle;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&attachHandle, attachRoot);
        value = attachHandle.handle;
    }

    *(uint32_t*)((uint8_t*)base + 0x20) = value;
    OwnedController_UpdateAttachRootOverride(base);
    base->vtable = &OwnedCameraEffectController_vftable;
    *(uint8_t*)((uint8_t*)base + 0x28) = inherit;
}
}   // namespace ns_OwnedCameraEffectController_ctor

// @f4 0x140c7d660  game/magic/ReferenceEffectControllers.cpp:288


bool OwnedCameraEffectController::EffectAttachesToCamera() const
{
    return true;
}


// @f4 0x140c7d670  game/magic/ReferenceEffectControllers.cpp:294

unsigned int OwnedCameraEffectController_EffectRotatesWithCamera(const OwnedCameraEffectController* self) {
    return self->bInheritRotation;
}

// @f4 0x140c7d680  game/magic/ReferenceEffectControllers.cpp:300


bool OwnedCameraEffectController::GetClearWhenCellIsUnloaded() const
{
    return true;
}


// @f4 0x140c7d690  game/magic/ReferenceEffectControllers.cpp:262
struct CameraEffectSaveBuffer {
    char base[8];
    unsigned char* data;
    unsigned int capacity;
    unsigned int used;
};

struct OwnedCameraEffect {
    char base[0x28];
    unsigned char state;
};

extern void BGSSaveGameBuffer_ExpandBuffer(CameraEffectSaveBuffer*, unsigned int);
extern void OwnedController_SaveGame(OwnedCameraEffect*, CameraEffectSaveBuffer*);

void OwnedCameraEffectController_SaveGame(OwnedCameraEffect* effect, CameraEffectSaveBuffer* buffer)
{
    const unsigned char state = effect->state;
    const unsigned int next = buffer->used + 1;
    if (next > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, next);

    buffer->data[buffer->used] = state;
    buffer->used = next;
    OwnedController_SaveGame(effect, buffer);
}

// @f4 0x140c7d700  game/magic/ReferenceEffectControllers.cpp:271
namespace ns_OwnedCameraEffectController_LoadGame {
void BGSLoadGameBuffer_LoadDataEndian(char*, char*, uint32_t, uint32_t);
void OwnedController_LoadGame(char*, char*);
extern char* Main_spWeatherRoot;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void OwnedCameraEffectController_LoadGame(char* self, char* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (self + 0x28), 1, 1);
    OwnedController_LoadGame(self, apLoadGameBuffer);
    char* value3 = Main_spWeatherRoot;
    char* value4 = *reinterpret_cast<char**>((self + 0x18));
    if (value4 != value3) {
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>((self + 0x18)) = value3;
        if (value4 != 0) {
            long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
            if (interlockedDecrement == 0) {
                char* value7 = *reinterpret_cast<char**>(value4);
                (*reinterpret_cast<void (***)(char*)>(value4))[1](value4);
            }
        }
    }
}
}   // namespace ns_OwnedCameraEffectController_LoadGame

// @f4 0x140c7d770  game/magic/ReferenceEffectControllers.cpp:410
namespace ns_ActiveEffectReferenceEffectController_dtor {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void ActiveEffectReferenceEffectController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::ActiveEffectReferenceEffectController_dtor()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace ns_ActiveEffectReferenceEffectController_dtor

// @f4 0x140c7d790  game/magic/ReferenceEffectControllers.cpp:418
namespace ns_ActiveEffectReferenceEffectController_SetTarget {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};


extern Handle BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle* handle, TESObjectREFR* target);

// An object holding a handle at +0x1c.  src: reasoned name
struct ActiveEffectReferenceEffectController {
    char unknown000[0x1c];
    Handle hTarget;

    void ActiveEffectReferenceEffectController_SetTarget(TESObjectREFR* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_SetTarget(TESObjectREFR* apTarget)
{
    ActiveEffectReferenceEffectController* self = this;
    if (apTarget && !(apTarget->m_uiRefCount & 0x3ff)) {
        self->hTarget = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, apTarget);
        self->hTarget = made;
    }
}
}   // namespace ns_ActiveEffectReferenceEffectController_SetTarget

// @f4 0x140c7d7e0  game/magic/ReferenceEffectControllers.cpp:425
namespace ns_ActiveEffectReferenceEffectController_HandleEvent {
// ActiveEffectReferenceEffectController_HandleEvent: calls virtual function 16 of the object held at +0x08.
// src: reasoned (name unknown)
class ActiveEffect {
public:
    virtual void Unk00();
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
    virtual void HandleEvent();  // 80
};

struct ActiveEffectReferenceEffectController {
    uint64_t unk00;  // 00
    ActiveEffect* inner;  // 08

    void ActiveEffectReferenceEffectController_HandleEvent();
};

void ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_HandleEvent()
{
    inner->HandleEvent();
}
}   // namespace ns_ActiveEffectReferenceEffectController_HandleEvent

// @f4 0x140c7d800  game/magic/ReferenceEffectControllers.cpp:433
namespace ns_ActiveEffectReferenceEffectController_GetElapsedTime {
struct ActiveEffect
{
    uint8_t unk00[0x78];
    float value; // 0x78
};

struct ActiveEffectReferenceEffectController
{
    float ActiveEffectReferenceEffectController_GetElapsedTime() const;

    uint8_t unk00[0x8];
    ActiveEffect* pEffect; // 0x08
};

// Returns the inner object's value.
float ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_GetElapsedTime() const
{
    return pEffect->value;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetElapsedTime

// @f4 0x140c7d810  game/magic/ReferenceEffectControllers.cpp:440
namespace ns_ActiveEffectReferenceEffectController_GetScale {
uint64_t ActiveEffect_QEffectSetting(uint64_t);
uint64_t EffectSetting_IsHitEffectArtScaleOverridden(uint64_t);

extern float real_3f800000;

float ActiveEffectReferenceEffectController_GetScale(const ActiveEffectReferenceEffectController* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pEffect);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if (!((static_cast<uint8_t>((value2 >> 12)) & 1) == 0)) {
        const uint64_t callResult1 = ActiveEffect_QEffectSetting(value1);
        const uint64_t callResult2 = EffectSetting_IsHitEffectArtScaleOverridden(callResult1);
        if (!(static_cast<uint8_t>(callResult2) != 0)) {
            const uint64_t value5 = reinterpret_cast<uint64_t>(self->pEffect);
            const uint64_t callResult3 = ActiveEffect_QEffectSetting(value5);
            const float value7 = *reinterpret_cast<const float*>(callResult3 + 0x128);
            return value7;
        }
        const float value5 = real_3f800000;
        return value5;
    }
    const float value3 = real_3f800000;
    return value3;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetScale

// @f4 0x140c7d870  game/magic/ReferenceEffectControllers.cpp:456
namespace ns_ActiveEffectReferenceEffectController_SwitchAttachedRoot {
// ActiveEffectReferenceEffectController_SwitchAttachedRoot: calls virtual function 17 of the object held at +0x08.
// src: reasoned (name unknown)
class ActiveEffect {
public:
    virtual void Unk00();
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
    virtual void SwitchAttachedRoot();  // 88
};

struct ActiveEffectReferenceEffectController {
    uint64_t unk00;  // 00
    ActiveEffect* inner;  // 08

    void ActiveEffectReferenceEffectController_SwitchAttachedRoot();
};

void ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_SwitchAttachedRoot()
{
    inner->SwitchAttachedRoot();
}
}   // namespace ns_ActiveEffectReferenceEffectController_SwitchAttachedRoot

// @f4 0x140c7d890  game/magic/ReferenceEffectControllers.cpp:464
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ActiveEffectReferenceEffectController_GetSourcePosition(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x40));
    return (value2 + 0xA0);
}

// @f4 0x140c7d8b0  game/magic/ReferenceEffectControllers.cpp:472
namespace ns_ActiveEffectReferenceEffectController_GetUseSourcePosition {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;           // 0x1A
};

class Actor
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk032();
    virtual void Unk033();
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
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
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
    virtual uint32_t GetState();       // 0x348
};

class ActiveEffect
{
public:
    virtual void Unk00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual TESForm* GetBaseObject();   // 0x20

    bool ActiveEffect_IsCaster(TESForm* form);

    char pad08[0x40 - 0x8];
    NiNode* data;                 // 0x40
    Actor* target;    // 0x48
};

// src: RTTI (class name)
class ActiveEffectReferenceEffectController
{
public:
    bool GetUseSourcePosition();

    void* vtable;                       // 0x00
    ActiveEffect* effect;     // 0x08
};

// Virtual slot 6: the effect is active for its (form type 0x41) base object, its target is in state 2 and it has data.
bool ActiveEffectReferenceEffectController::GetUseSourcePosition()
{
    TESForm* form = effect->GetBaseObject();
    TESForm* typed = 0;
    if (form && form->formType == 0x41)
        typed = form;
    if (effect->ActiveEffect_IsCaster(typed) && effect->target->GetState() == 2 && effect->data)
        return true;
    return false;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetUseSourcePosition

// @f4 0x140c7d920  game/magic/ReferenceEffectControllers.cpp:483
namespace ns_ActiveEffectReferenceEffectController_GetNoInitialFlare {
// Bit 4 of the owning active effect's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); the flags field is named in our own words, with a bit test of our own
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    bool GetNoInitialFlare();

    ActiveEffect* effect;   // 008
};

bool ActiveEffectReferenceEffectController::GetNoInitialFlare()
{
    return effect->IsFlagSet(4);
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetNoInitialFlare

// @f4 0x140c7d940  game/magic/ReferenceEffectControllers.cpp:491
namespace ns_ActiveEffectReferenceEffectController_GetEffectPersists {
struct ActiveEffectReferenceEffectController;
struct Result0;

struct ActiveEffectReferenceEffectController
{
	char pad00[0x8];
	unsigned __int64 pEffect;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned int ActiveEffectReferenceEffectController_GetEffectPersists(const ActiveEffectReferenceEffectController* apThis)
{
	Result0* r0 = ActiveEffect_QEffectSetting(apThis->pEffect);
	return (r0->u70 >> 0xc) & 1;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetEffectPersists

// @f4 0x140c7d970  game/magic/ReferenceEffectControllers.cpp:507
namespace ns_ActiveEffectReferenceEffectController_GetGoryVisuals {
struct ActiveEffectReferenceEffectController;
struct Result0;

struct ActiveEffectReferenceEffectController
{
	char pad00[0x8];
	unsigned __int64 pEffect;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned int ActiveEffectReferenceEffectController_GetGoryVisuals(const ActiveEffectReferenceEffectController* apThis)
{
	Result0* r0 = ActiveEffect_QEffectSetting(apThis->pEffect);
	return (r0->u70 >> 0xe) & 1;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetGoryVisuals

// @f4 0x140c7d9a0  game/magic/ReferenceEffectControllers.cpp:499
namespace ns_ActiveEffectReferenceEffectController_RemoveHitEffect {
void BSSimpleList_ReferenceEffect_Remove(char*, uint64_t*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActiveEffectReferenceEffectController_RemoveHitEffect(char* self, uint64_t apHitEffect)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    out1 = apHitEffect;
    char* value2 = *reinterpret_cast<char**>((value1 + 0x68));
    if (value2 != 0) {
        BSSimpleList_ReferenceEffect_Remove(value2, &out1, 0, 0);
    }
}
}   // namespace ns_ActiveEffectReferenceEffectController_RemoveHitEffect

// @f4 0x140c7d9e0  game/magic/ReferenceEffectControllers.cpp:515
namespace ns_ActiveEffectReferenceEffectController_GetTargetReference {
class ActiveEffectReferenceEffectController;
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" void* ActiveEffectReferenceEffectController_GetTargetReference(void* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(static_cast<uint8_t*>(self) + 0x1c, &result);
    if (result != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(static_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void** vt = static_cast<void**>(obj->vtable);
            typedef void (*Fn)(void*);
            Fn fn = reinterpret_cast<Fn>(vt[1]);
            fn(obj);
        }
    }
    return result;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetTargetReference

// @f4 0x140c7da30  game/magic/ReferenceEffectControllers.cpp:524
namespace ns_ActiveEffectReferenceEffectController_GetHitEffectArt {
// The hit effect art: none when flag bit 2 is set, otherwise the base effect's art, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// src: RTTI (BGSArtObject)
class BGSArtObject;

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    BGSArtObject* GetHitEffectArt(bool option) const;   // the effect's art for a reference
};

// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    BGSArtObject* GetHitEffectArt();

    ActiveEffect* effect;   // 008
};

BGSArtObject* ActiveEffectReferenceEffectController::GetHitEffectArt()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 2))
        return owner->ActiveEffect_QEffectSetting()->GetHitEffectArt(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetHitEffectArt

// @f4 0x140c7da80  game/magic/ReferenceEffectControllers.cpp:538
namespace ns_ActiveEffectReferenceEffectController_GetHitEffectShader {
// The hit effect shader: none when flag bit 1 is set, otherwise the base effect's shader, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// src: RTTI (TESEffectShader)


// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    TESEffectShader* GetHitEffectShader();

    ActiveEffect* effect;   // 008
};

TESEffectShader* ActiveEffectReferenceEffectController::GetHitEffectShader()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 1))
        return owner->ActiveEffect_QEffectSetting()->GetEffectShader(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetHitEffectShader

// @f4 0x140c7dad0  game/magic/ReferenceEffectControllers.cpp:585
class ActiveEffectReferenceEffectController;

bool ActiveEffectReferenceEffectController_GetManagerHandlesSaveLoad(const ActiveEffectReferenceEffectController*)
{
    return false;
}

// @f4 0x140c7dae0  game/magic/ReferenceEffectControllers.cpp:551
namespace ns_ActiveEffectReferenceEffectController_EffectShouldFaceTarget {
struct ActiveEffectReferenceEffectController;
struct Entry;
struct Node;

class ActiveEffect;
struct ActiveEffectReferenceEffectController
{
    bool EffectShouldFaceTarget();

    uint8_t unknown000[0x8];
    ActiveEffect* pEffect;
};

struct Entry
{
    uint8_t unknown000[0x138];
    Node* unknown138;
};

struct Node
{
    uint8_t unknown000[0x30];
    uint8_t unknown030;
};

Entry* ActiveEffect_QEffectSetting(void*);  // ActiveEffect::QEffectSetting (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
bool ActiveEffectReferenceEffectController::EffectShouldFaceTarget()
{
    Entry* entry;

    if (this->pEffect != NULL)
    {
        entry = ActiveEffect_QEffectSetting(this->pEffect);
        if (entry != NULL)
        {
            entry = ActiveEffect_QEffectSetting(this->pEffect);
            if (entry->unknown138 != 0)
            {
                entry = ActiveEffect_QEffectSetting(this->pEffect);
                if ((entry->unknown138->unknown030 & 1) != 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_ActiveEffectReferenceEffectController_EffectShouldFaceTarget

// @f4 0x140c7db40  game/magic/ReferenceEffectControllers.cpp:558
namespace ns_ActiveEffectReferenceEffectController_GetFacingTarget {
class ActiveEffectReferenceEffectController;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct TESObjectREFR {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct EffectTargetPointer {
    TESObjectREFR* object;

    // src: modding community (the reference's handle reference released without clearing the pointer)
    void Release()
    {
        if (object) {
            NiRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct EffectRefHandle {
    uint32_t value;

    EffectRefHandle(uint32_t handle) : value(handle) {}
    EffectRefHandle(const EffectRefHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: the active effect, its target's handle at +0x38
struct ActiveEffect {
    uint8_t unk00[0x38];
    uint32_t hCaster;  // 38
};

// src: RTTI (.?AVActiveEffectReferenceEffectController@@); fields from this function
struct ActiveEffectReferenceEffectController {
    void* vtable;
    ActiveEffect* pEffect;  // 08
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the null reference handle
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const EffectRefHandle& handle, EffectTargetPointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)

// src: RTTI (slot 24 of ActiveEffectReferenceEffectController's vtable); the function's name is not known. Returns
// the reference the effect is on, looked up from the effect's target handle (the null handle without an effect).
TESObjectREFR* ActiveEffectReferenceEffectController_GetFacingTarget(const ActiveEffectReferenceEffectController* controller)
{
    EffectRefHandle handle = controller->pEffect ? EffectRefHandle(controller->pEffect->hCaster) : EffectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    EffectTargetPointer sptarget;
    sptarget.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, sptarget);
    sptarget.Release();
    return sptarget.object;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetFacingTarget

// @f4 0x140c7dbc0  game/magic/ReferenceEffectControllers.cpp:567
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void ActiveEffectReferenceEffectController_SetWindPoint(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}

// @f4 0x140c7dbe0  game/magic/ReferenceEffectControllers.cpp:564
namespace ns_ActiveEffectReferenceEffectController_GetWindPoint {
struct ActiveEffectReferenceEffectController {
    uint64_t unk00;
    uint64_t pEffect;
    uint8_t unk10;
};

void* ActiveEffectReferenceEffectController_GetWindPoint(ActiveEffectReferenceEffectController* self) {
    return &self->unk10;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetWindPoint

// @f4 0x140c7dbf0  game/magic/ReferenceEffectControllers.cpp:596
namespace ns_ActiveEffectReferenceEffectController_GetAllowNo3D {
class TESObjectREFR
{
public:
    virtual void vfn000() {} virtual void vfn001() {} virtual void vfn002() {} virtual void vfn003() {}
    virtual void vfn004() {} virtual void vfn005() {} virtual void vfn006() {} virtual void vfn007() {}
    virtual void vfn008() {} virtual void vfn009() {} virtual void vfn010() {} virtual void vfn011() {}
    virtual void vfn012() {} virtual void vfn013() {} virtual void vfn014() {} virtual void vfn015() {}
    virtual void vfn016() {} virtual void vfn017() {} virtual void vfn018() {} virtual void vfn019() {}
    virtual void vfn020() {} virtual void vfn021() {} virtual void vfn022() {} virtual void vfn023() {}
    virtual void vfn024() {} virtual void vfn025() {} virtual void vfn026() {} virtual void vfn027() {}
    virtual void vfn028() {} virtual void vfn029() {} virtual void vfn030() {} virtual void vfn031() {}
    virtual void vfn032() {} virtual void vfn033() {} virtual void vfn034() {} virtual void vfn035() {}
    virtual void vfn036() {} virtual void vfn037() {} virtual void vfn038() {} virtual void vfn039() {}
    virtual void vfn040() {} virtual void vfn041() {} virtual void vfn042() {} virtual void vfn043() {}
    virtual void vfn044() {} virtual void vfn045() {} virtual void vfn046() {} virtual void vfn047() {}
    virtual void vfn048() {} virtual void vfn049() {} virtual void vfn050() {} virtual void vfn051() {}
    virtual void vfn052() {} virtual void vfn053() {} virtual void vfn054() {} virtual void vfn055() {}
    virtual void vfn056() {} virtual void vfn057() {} virtual void vfn058() {} virtual void vfn059() {}
    virtual void vfn060() {} virtual void vfn061() {} virtual void vfn062() {} virtual void vfn063() {}
    virtual void vfn064() {} virtual void vfn065() {} virtual void vfn066() {} virtual void vfn067() {}
    virtual void vfn068() {} virtual void vfn069() {} virtual void vfn070() {} virtual void vfn071() {}
    virtual void vfn072() {} virtual void vfn073() {} virtual void vfn074() {} virtual void vfn075() {}
    virtual void vfn076() {} virtual void vfn077() {} virtual void vfn078() {} virtual void vfn079() {}
    virtual void vfn080() {} virtual void vfn081() {} virtual void vfn082() {} virtual void vfn083() {}
    virtual void vfn084() {} virtual void vfn085() {} virtual void vfn086() {} virtual void vfn087() {}
    virtual void vfn088() {} virtual void vfn089() {} virtual void vfn090() {} virtual void vfn091() {}
    virtual void vfn092() {} virtual void vfn093() {} virtual void vfn094() {} virtual void vfn095() {}
    virtual void vfn096() {} virtual void vfn097() {} virtual void vfn098() {} virtual void vfn099() {}
    virtual void vfn100() {} virtual void vfn101() {} virtual void vfn102() {} virtual void vfn103() {}
    virtual void vfn104() {} virtual void vfn105() {} virtual void vfn106() {} virtual void vfn107() {}
    virtual void vfn108() {} virtual void vfn109() {} virtual void vfn110() {} virtual void vfn111() {}
    virtual void vfn112() {} virtual void vfn113() {} virtual void vfn114() {} virtual void vfn115() {}
    virtual void vfn116() {} virtual void vfn117() {} virtual void vfn118() {} virtual void vfn119() {}
    virtual void vfn120() {} virtual void vfn121() {} virtual void vfn122() {} virtual void vfn123() {}
    virtual void vfn124() {} virtual void vfn125() {} virtual void vfn126() {} virtual void vfn127() {}
    virtual void vfn128() {} virtual void vfn129() {} virtual void vfn130() {} virtual void vfn131() {}
    virtual void vfn132() {} virtual void vfn133() {} virtual void vfn134() {} virtual void vfn135() {}
    virtual void vfn136() {} virtual void vfn137() {} virtual void vfn138() {} virtual void vfn139() {}
    virtual NiAVObject* Get3D() const;
};

class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class ActiveEffect
{
public:
    MagicTarget* GetTarget() const { return target; }

private:
    char pad[0x58];
    MagicTarget* target;
};

class ActiveEffectReferenceEffectController
{
public:
    virtual bool GetAllowNo3D() const;

private:
    ActiveEffect* effect;
};

// src: PC_PDB_2019 0x140c7dbf0
bool ActiveEffectReferenceEffectController::GetAllowNo3D() const
{
    if (effect && effect->GetTarget())
    {
        TESObjectREFR* target = effect->GetTarget()->GetTargetStatsObject();
        if (!target)
            return false;
        if (target->Get3D())
            return true;
    }
    return false;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetAllowNo3D

// @f4 0x140c7dcb0  game/magic/ReferenceEffectControllers.cpp:579
namespace ns_ActiveEffectReferenceEffectController_LoadGame {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* arg, uint32_t* handle);

// src: RTTI (ActiveEffectReferenceEffectController, virtual function slot 34)
struct ActiveEffectReferenceEffectController {
    virtual void LoadGame(BGSLoadGameBuffer* arg);

    uint8_t pad08[0x14];
    uint32_t targetHandle;
};

// Passes the argument and this controller's reference handle on to the shared handler.
void ActiveEffectReferenceEffectController::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &targetHandle);
}
}   // namespace ns_ActiveEffectReferenceEffectController_LoadGame

// @f4 0x140c7dcd0  game/magic/ReferenceEffectControllers.cpp:633
namespace ns_WeaponEnchantmentController_ctor {
struct Inner
{
    char pad00[0x20];
    void* field20;          // 0x20
    void* field28;          // 0x28
};

struct Object
{
    char pad00[0xb0];
    void* fieldB0;          // 0xb0
    char padb8[0x130 - 0xb8];
    void* field130;         // 0x130
    char pad138[8];
    Inner* inner; // 0x140
};

class Actor
{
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v32();
    virtual void v33();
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
    virtual void v4c();
    virtual void v4d();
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
    virtual void v70();
    virtual void v71();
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
    virtual void v8b();
    virtual void v8c();
    virtual void GetFullyLoaded3D();
    virtual bool IsPlayer();    // 0x470
};

Object* MagicItem_GetAVEffect(void* handle) throw();

extern Actor* TESObjectREFR_pPlayerRefr;

class WeaponEnchantmentController
{
public:
    WeaponEnchantmentController(void* owner, Actor* actor, void* handle);
    virtual ~WeaponEnchantmentController();

    void* owner;            // 0x08
    Actor* actor; // 0x10
    void* value18;          // 0x18
    void* value20;          // 0x20
    void* value28;          // 0x28
    void* value30;          // 0x30
    bool flag38;            // 0x38
};

WeaponEnchantmentController::WeaponEnchantmentController(void* apCaster, Actor* apTarget, void* arSpell)
    : owner(apCaster), actor(apTarget), value28(0), value30(0)
{
    Object* object = MagicItem_GetAVEffect(arSpell);
    value18 = object ? (object->inner ? object->inner->field28 : object->fieldB0) : 0;
    value20 = object ? (object->inner ? object->inner->field20 : object->field130) : 0;
    flag38 = apTarget && apTarget == TESObjectREFR_pPlayerRefr && apTarget->IsPlayer();
}
}   // namespace ns_WeaponEnchantmentController_ctor

// @f4 0x140c7ddc0  game/magic/ReferenceEffectControllers.cpp:765
namespace ns_WeaponEnchantmentController_GetTargetReference {
class TESObjectREFR;
class Actor;
struct WeaponEnchantmentController {
    uint64_t unk00;
    uint64_t pCaster;
    Actor* pTarget;
};

void* WeaponEnchantmentController_GetTargetReference(const WeaponEnchantmentController* self) {
    return self->pTarget;
}
}   // namespace ns_WeaponEnchantmentController_GetTargetReference

// @f4 0x140c7ddd0  game/magic/ReferenceEffectControllers.cpp:771
namespace ns_WeaponEnchantmentController_GetHitEffectArt {
class BGSArtObject;
struct WeaponEnchantmentController {
    uint64_t unk00;
    uint64_t pCaster;
    uint64_t pTarget;
    uint64_t pShader;
    BGSArtObject* pArt;
};

BGSArtObject* WeaponEnchantmentController_GetHitEffectArt(const WeaponEnchantmentController* self) {
    return self->pArt;
}
}   // namespace ns_WeaponEnchantmentController_GetHitEffectArt

// @f4 0x140c7dde0  game/magic/ReferenceEffectControllers.cpp:777
namespace ns_WeaponEnchantmentController_GetHitEffectShader {
class TESEffectShader;
struct WeaponEnchantmentController {
    uint64_t unk00;
    uint64_t pCaster;
    uint64_t pTarget;
    TESEffectShader* pShader;
};

TESEffectShader* WeaponEnchantmentController_GetHitEffectShader(const WeaponEnchantmentController* self) {
    return self->pShader;
}
}   // namespace ns_WeaponEnchantmentController_GetHitEffectShader

// @f4 0x140c7ddf0  game/magic/ReferenceEffectControllers.cpp:783
namespace ns_WeaponEnchantmentController_GetManagerHandlesSaveLoad {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetManagerHandlesSaveLoad(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace ns_WeaponEnchantmentController_GetManagerHandlesSaveLoad

// @f4 0x140c7de00  game/magic/ReferenceEffectControllers.cpp:735
namespace ns_WeaponEnchantmentController_GetAttachRoot {
// src: PC_PDB_2019 0x140c7de00
// WeaponEnchantmentController::GetAttachRoot -- virtual function slot 15.


namespace MagicSystem { enum CastingSource { kCastingSource_Default = 0 }; }


class RefObj {
public:
    void** vptr;
    volatile long refCount;
};

template <class T> class BGSObjectInstanceT {
public:
    T*       ptr;      // +0x00
    RefObj*  refObj;   // +0x08
    ~BGSObjectInstanceT()
    {
        RefObj* r = refObj;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            ((void (*)(RefObj*, unsigned int))r->vptr[0])(r, 1);
    }
    operator T*() const { return ptr; }
};


class Actor : public TESObjectREFR {
public:
    const BGSEquipSlot* GetMagicEquipSlot(MagicSystem::CastingSource src) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex idx) const;
};

extern "C" { extern void* const TESObjectREFR_pPlayerRefr; }

class WeaponEnchantmentController {
public:
    virtual NiAVObject* GetAttachRoot() const;
private:
    void SetAttachRoot();
    void*         pCaster;        // +0x08
    Actor*        pTarget;        // +0x10
    void*         pShader;        // +0x18
    void*         pArt;           // +0x20
    NiAVObject*   pAttachRoot;    // +0x28
    void*         pLastWeapon;    // +0x30
    bool          bFirstPerson;   // +0x38
};

NiAVObject* WeaponEnchantmentController::GetAttachRoot() const
{
    void** casterVt = *(void***)pCaster;
    int source = ((int (*)(void*))casterVt[0xb0 / 8])(pCaster);

    Actor* target = pTarget;
    const BGSEquipSlot* slot = target->GetMagicEquipSlot((MagicSystem::CastingSource)source);
    TESObjectWEAP* weapon = target->GetCurrentWeapon(target->GetEquipIndex(slot));

    if (!weapon || weapon != pLastWeapon)
        ((WeaponEnchantmentController*)this)->pAttachRoot = 0;

    bool firstPerson = (pTarget == TESObjectREFR_pPlayerRefr) && !((bool (*)(void*))(*(void***)pTarget)[0x470 / 8])(pTarget);

    if (!pAttachRoot || firstPerson != bFirstPerson)
        ((WeaponEnchantmentController*)this)->SetAttachRoot();

    return pAttachRoot;
}
}   // namespace ns_WeaponEnchantmentController_GetAttachRoot

// @f4 0x140c7e000  game/magic/ReferenceEffectControllers.cpp:789
namespace ns_WeaponEnchantmentController_GetUseParticleAttachExtent {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetUseParticleAttachExtent(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetUseParticleAttachExtent

// @f4 0x140c7e010  game/magic/ReferenceEffectControllers.cpp:676
namespace ns_WeaponEnchantmentController_GetDoParticles {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetDoParticles(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetDoParticles

// @f4 0x140c7e020  game/magic/ReferenceEffectControllers.cpp:795
namespace ns_WeaponEnchantmentController_GetParticlesUseLocalSpace {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetParticlesUseLocalSpace(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetParticlesUseLocalSpace

// @f4 0x140c7e030  game/magic/ReferenceEffectControllers.cpp:801
namespace ns_WeaponEnchantmentController_GetUseRootWorldRotate {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetUseRootWorldRotate(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetUseRootWorldRotate

// @f4 0x140c7e040  game/magic/ReferenceEffectControllers.cpp:813
namespace ns_WeaponEnchantmentController_GetIsRootActor {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetIsRootActor(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace ns_WeaponEnchantmentController_GetIsRootActor

// @f4 0x140c7e050  game/magic/ReferenceEffectControllers.cpp:807
namespace ns_WeaponEnchantmentController_GetShaderUseParentCell {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetShaderUseParentCell(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace ns_WeaponEnchantmentController_GetShaderUseParentCell

// @f4 0x140c7e060  game/magic/ReferenceEffectControllers.cpp:755
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetAllowTargetRoot(const WeaponEnchantmentController*)
{
    return false;
}

// @f4 0x140c7e070  game/magic/ReferenceEffectControllers.cpp:759
namespace ns_WeaponEnchantmentController_IsReadyForAttach {
struct WeaponEnchantmentController;
class NiAVObject;
struct Result0;

struct WeaponEnchantmentController
{
	char pad00[0x28];
	NiAVObject* pAttachRoot;
};

class NiAVObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual Result0* V4();
};

struct Result0
{
	char pad00[0x134];
	unsigned short u134;
};

unsigned char WeaponEnchantmentController_IsReadyForAttach(const WeaponEnchantmentController* apThis)
{
	NiAVObject* p282 = apThis->pAttachRoot;
	if (p282)
	{
	Result0* r0 = p282->V4();
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u134)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_WeaponEnchantmentController_IsReadyForAttach

// @f4 0x140c7e0b0  game/magic/ReferenceEffectControllers.cpp:687
namespace ns_WeaponEnchantmentController_SetAttachRoot {
typedef uint64_t code_t(...);

extern void* TESObjectREFR_pPlayerRefr;
extern int BGSEquipIndex_DEFAULT;
extern "C" uint64_t TESObjectREFR_GetEquipIndex(uint64_t, uint64_t, uint64_t);
extern "C" uint64_t Actor_GetCurrentWeapon(uint64_t, uint64_t, uint32_t);
extern "C" uint64_t Actor_GetMagicEquipSlot(uint64_t, uint64_t);
extern "C" uint64_t AIProcess_GetWeaponBone(uint64_t, uint64_t, uint64_t, int);
extern "C" uint64_t AIProcess_GetTorchBone(uint64_t, uint64_t);
extern "C" uint64_t BSShaderUtil_FindBloodDecalGeometry(uint64_t);

void WeaponEnchantmentController_SetAttachRoot(int64_t self)
{
  uint32_t u4;
  uint64_t u9;
  uint64_t u6;
  uint64_t u8;
  uint64_t *pu7;
  int64_t *pl8;
  int64_t l2;
  int64_t l10;
  int64_t *pl11;
  int iFirstPerson;
  uint64_t *sp;
  uint8_t h8 [8];
  struct { uint8_t m0[8]; uint64_t * m8; } s18;

  u4 = (uint32_t)((**(code_t **)(**(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pCaster + 0xb0))(*(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pCaster));
  u9 = *(uint64_t *)&((fields::WeaponEnchantmentController *)self)->pTarget;
  u6 = Actor_GetMagicEquipSlot(u9,u4);
  pu7 = (uint64_t *)TESObjectREFR_GetEquipIndex(u9,(uint64_t)(h8),u6);
  pl8 = (int64_t *)Actor_GetCurrentWeapon(u9,(uint64_t)(s18.m0),*pu7);
  iFirstPerson = 1;
  l2 = *pl8;
  sp = s18.m8;
  if (sp != (uint64_t *)0x0) {
    if (_InterlockedDecrement((long *)(sp + 1)) == 0) {
      (**(code_t **)*sp)(sp,iFirstPerson);
    }
  }
  if (l2 == 0) {
    return;
  }
  pl8 = *(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pTarget;
  l10 = pl8[0x60];
  if ((pl8 != TESObjectREFR_pPlayerRefr) || ((char)((**(code_t **)(*pl8 + 0x470))(pl8)) != '\0')) {
    iFirstPerson = 0;
  }
  *(uint8_t *)&((fields::WeaponEnchantmentController *)self)->bFirstPerson = (uint8_t)iFirstPerson;
  if ((*(char *)(l2 + 0x2cf) == '\a') || ((int)((**(code_t **)(**(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pCaster + 0xb0))(*(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pCaster)) == 0)) {
    u8 = (**(code_t **)(**(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pTarget + 0x508))(*(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pTarget,*(uint8_t *)&((fields::WeaponEnchantmentController *)self)->bFirstPerson);
    pl8 = (int64_t *)AIProcess_GetTorchBone(l10,u8);
  }
  else {
    u8 = (**(code_t **)(**(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pTarget + 0x508))(*(int64_t * *)&((fields::WeaponEnchantmentController *)self)->pTarget,*(uint8_t *)&((fields::WeaponEnchantmentController *)self)->bFirstPerson);
    pl8 = (int64_t *)AIProcess_GetWeaponBone(l10,*(uint64_t *)&((fields::WeaponEnchantmentController *)self)->pTarget,u8,BGSEquipIndex_DEFAULT);
  }
  if (pl8 == (int64_t *)0x0) {
    return;
  }
  l10 = (**(code_t **)(*pl8 + 0x20))(pl8);
  if (l10 == 0) {
    return;
  }
  if (*(short *)(l10 + 0x134) == 0) {
    return;
  }
  if ((*(uint8_t *)(*(int64_t *)&((fields::WeaponEnchantmentController *)self)->pShader + 0xeb) & 1) != 0) {
    pl11 = (int64_t *)BSShaderUtil_FindBloodDecalGeometry((uint64_t)(pl8));
    if (pl11 != (int64_t *)0x0) {
      pl8 = pl11;
    }
  }
  else {
    pl8 = (int64_t *)(*(int64_t *)(*(int64_t *)(l10 + 0x128)));
  }
  ((int64_t **)self)[5] = pl8;
  ((int64_t **)self)[6] = (int64_t *)(l2);
  return;
}
}   // namespace ns_WeaponEnchantmentController_SetAttachRoot

// @f4 0x140c7e220  game/magic/ReferenceEffectControllers.cpp:848
namespace ns_SkyEffectController_dtor {
// The destructor of ReferenceEffectController: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};

ReferenceEffectController::~ReferenceEffectController()
{
}
}   // namespace ns_SkyEffectController_dtor

// @f4 0x140c7e240  game/magic/ReferenceEffectControllers.cpp:844
namespace ns_SkyEffectController_GetTargetReference {
// A global singleton pointer.
extern void* pPlayer_2;

// Returns the singleton stored at pPlayer_2.
void* SkyEffectController_GetTargetReference()
{
    return pPlayer_2;
}
}   // namespace ns_SkyEffectController_GetTargetReference

// @f4 0x140c7e250  game/magic/ReferenceEffectControllers.cpp:832
void Sky_GetCurrentEffectArt();

void SkyEffectController_GetHitEffectArt(void)
{
    Sky_GetCurrentEffectArt();
    return;
}

// @f4 0x140c7e260  game/magic/ReferenceEffectControllers.cpp:855
namespace ns_SkyEffectController_GetHitEffectShader {
class SkyEffectController;

int SkyEffectController_GetHitEffectShader(const SkyEffectController*)
{
    return 0;
}
}   // namespace ns_SkyEffectController_GetHitEffectShader

// @f4 0x140c7e270  game/magic/ReferenceEffectControllers.cpp:861
namespace ns_SkyEffectController_GetManagerHandlesSaveLoad {
class SkyEffectController;

bool SkyEffectController_GetManagerHandlesSaveLoad(const SkyEffectController*)
{
    return false;
}
}   // namespace ns_SkyEffectController_GetManagerHandlesSaveLoad

// @f4 0x140c7e280  game/magic/ReferenceEffectControllers.cpp:867
namespace ns_SkyEffectController_EffectAttachesToCamera {
class SkyEffectController;

bool SkyEffectController_EffectAttachesToCamera(const SkyEffectController*)
{
    return true;
}
}   // namespace ns_SkyEffectController_EffectAttachesToCamera

// @f4 0x140c7e290  game/magic/ReferenceEffectControllers.cpp:836
void Sky_ReferenceEffectRotatesWithCamera();

void SkyEffectController_EffectRotatesWithCamera(void)
{
    Sky_ReferenceEffectRotatesWithCamera();
    return;
}

// @f4 0x140c7e2a0  game/magic/ReferenceEffectControllers.cpp:840
extern void Sky_RemoveReferenceEffect(void* value);

void SkyEffectController_RemoveHitEffect(void*, void* value)
{
    Sky_RemoveReferenceEffect(value);
}

// @f4 0x140c7e2b0  game/magic/ReferenceEffectControllers.cpp:874
extern void* Main_spWeatherRoot;

void* SkyEffectController_GetAttachRoot()
{
    return Main_spWeatherRoot;
}

// @f4 0x140c7e2c0  game/ai/AIProcess.h:1380
void* ReferenceEffectControllers_lambda_4378a6d9_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140c7e2d0  game/ai/AIProcess.h:1380
namespace ns_ReferenceEffectControllers_lambda_4378a6d9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ReferenceEffectControllers_lambda_4378a6d9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ReferenceEffectControllers_lambda_4378a6d9_operator_call

// @f4 0x140c7e300  game/ai/AIProcess.h:1395
namespace ns_ReferenceEffectControllers_lambda_c95dfff9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ReferenceEffectControllers_lambda_c95dfff9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ReferenceEffectControllers_lambda_c95dfff9_operator_call

// @f4 0x140c7e3b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReferenceEffectControllers_lambda_1f6f58d3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_1f6f58d3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_1f6f58d3_operator_call

// @f4 0x140c7e430  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReferenceEffectControllers_lambda_97fe5ed8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_97fe5ed8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_97fe5ed8_operator_call

// @f4 0x140c7e4b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReferenceEffectControllers_lambda_185ae8eb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_185ae8eb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_185ae8eb_operator_call

// @f4 0x140c7e540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffectControllers_lambda_ce1d5d8c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_ce1d5d8c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ReferenceEffectControllers_lambda_ce1d5d8c_operator_call

// @f4 0x140c7e590  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_ce1d5d8c_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140c7e610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffectControllers_lambda_8960c764_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ReferenceEffectControllers_lambda_8960c764_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_8960c764_operator_call

// @f4 0x140c7e630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffectControllers_lambda_8960c764_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ReferenceEffectControllers_lambda_8960c764_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_8960c764_helper_func_cdecl

// @f4 0x140c7e680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ReferenceEffectControllers_lambda_6c8ebaaf_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_operator_call

// @f4 0x140c7e6d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_6c8ebaaf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_helper_func_cdecl

// @f4 0x140c7e750  game/ai/AIProcess.h:1441
namespace ns_ReferenceEffectControllers_lambda_292abc07_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ReferenceEffectControllers_lambda_292abc07_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ReferenceEffectControllers_lambda_292abc07_operator_call

// @f4 0x140c7e790  game/ai/AIProcess.h:1453
namespace ns_ReferenceEffectControllers_lambda_90a6dff4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ReferenceEffectControllers_lambda_90a6dff4_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ReferenceEffectControllers_lambda_90a6dff4_operator_call

// @f4 0x140c7e7d0  game/ai/AIProcess.h:1441
namespace ns_ReferenceEffectControllers_lambda_5c2f1f68_operator_call {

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

uint32_t ReferenceEffectControllers_lambda_5c2f1f68_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ReferenceEffectControllers_lambda_5c2f1f68_operator_call

// @f4 0x140c7e800  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESEffectShader {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESEffectShader; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESEffectShader(Reader* reader, TESEffectShader** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESEffectShader*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESEffectShader

// @f4 0x140c7e860
namespace ns_WeaponEnchantmentController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVReferenceEffectController@@)
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController() {}
};

// src: RTTI (.?AVWeaponEnchantmentController@@)
class WeaponEnchantmentController : public ReferenceEffectController {
public:
    virtual ~WeaponEnchantmentController() {}
};

// src: RTTI (slot 0 of WeaponEnchantmentController's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponEnchantmentController* object, unsigned int flags)
{
    object->WeaponEnchantmentController::~WeaponEnchantmentController();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponEnchantmentController_scalar_deleting_dtor

// @f4 0x140c7e8f0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_ReferenceEffect_Remove {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_ReferenceEffect_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_ReferenceEffect_Remove(ListNode* list, void** itemPointer, NodeCallback apDeallocateFn, void* apArg)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn) {
                apDeallocateFn(second, apArg);
                return;
            }
            BSSimpleList_ReferenceEffect_dtor(second);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_ReferenceEffect_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_BSSimpleList_ReferenceEffect_Remove

// @f4 0x140c7ea20  game/magic/ActiveEffect.h:231
struct ActiveEffect;

struct ActiveEffect
{
	char pad00[0x68];
	unsigned __int64 pHitEffects;
    void RemoveHitEffect(unsigned __int64 auiArg1);
};

void BSSimpleList_ReferenceEffect_Remove(unsigned __int64, void*, unsigned int, unsigned int);

void ActiveEffect::RemoveHitEffect(unsigned __int64 auiArg1)
{
	unsigned __int64 u682 = pHitEffects;
	if (u682)
	{
	BSSimpleList_ReferenceEffect_Remove(u682, &auiArg1, 0, 0);
	}
}

// @f4 0x142a97ee0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers

// @f4 0x142a97f10  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ReferenceEffectControllers()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a97f20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers

// @f4 0x142a97f30  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers);
}

// @f4 0x142a97f40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers

// @f4 0x142a97f50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers

// @f4 0x142a97f60  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers();

void init_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers

// @f4 0x142a97f70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ReferenceEffectControllers {
extern float DEG_1_ReferenceEffectControllers;
extern float real_41700000;
extern float DEG_15_ReferenceEffectControllers;

void init_DEG_15_ReferenceEffectControllers()
{
	DEG_15_ReferenceEffectControllers = real_41700000 * DEG_1_ReferenceEffectControllers;
}
}   // namespace ns_init_DEG_15_ReferenceEffectControllers

// @f4 0x142a97f90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ReferenceEffectControllers {
extern float DEG_TO_RAD_ReferenceEffectControllers;
extern float DEG_1_ReferenceEffectControllers;

void init_DEG_1_ReferenceEffectControllers()
{
    DEG_1_ReferenceEffectControllers = DEG_TO_RAD_ReferenceEffectControllers;
}
}   // namespace ns_init_DEG_1_ReferenceEffectControllers

// @f4 0x142a97fb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ReferenceEffectControllers[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ReferenceEffectControllers()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ReferenceEffectControllers, 0);
}

// @f4 0x142a97fc0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ReferenceEffectControllers {
extern float fHk2BSScaleSC_ReferenceEffectControllers;
extern float fBS2HkScaleSC_ReferenceEffectControllers;

float init_bhkConvert_fBS2HkScaleSC_ReferenceEffectControllers()
{
    fBS2HkScaleSC_ReferenceEffectControllers = 1.0f / fHk2BSScaleSC_ReferenceEffectControllers;
    return 1.0f / fHk2BSScaleSC_ReferenceEffectControllers;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ReferenceEffectControllers

// @f4 0x142a97fe0  bspathfinding/MovementDefines.h:247
extern float DEG_15_ReferenceEffectControllers;
extern float fMaxAngleToConsiderForwardC_ReferenceEffectControllers;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ReferenceEffectControllers()
{
    fMaxAngleToConsiderForwardC_ReferenceEffectControllers = DEG_15_ReferenceEffectControllers;
}

// @f4 0x142a98000  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers {
extern float DEG_15_ReferenceEffectControllers;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers = DEG_15_ReferenceEffectControllers;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers

// @f4 0x142a98020  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ReferenceEffectControllers {
extern float DEG_1_ReferenceEffectControllers;
extern float fSmallAngleS_ReferenceEffectControllers;

void init_Movement_Constants_fSmallAngleS_ReferenceEffectControllers()
{
    fSmallAngleS_ReferenceEffectControllers = DEG_1_ReferenceEffectControllers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ReferenceEffectControllers

// @f4 0x142a98040  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffectControllers {
extern float DEG_1_ReferenceEffectControllers;
extern float fSmallAngleSpeedS_ReferenceEffectControllers;

void init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffectControllers()
{
    fSmallAngleSpeedS_ReferenceEffectControllers = DEG_1_ReferenceEffectControllers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffectControllers

// @f4 0x142a98060  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ReferenceEffectControllers {
extern float fBS2HkScaleSC_ReferenceEffectControllers;
extern float vBS2HkScaleSC_ReferenceEffectControllers;
extern float vBS2HkScaleSC_m128_f32_1_ReferenceEffectControllers;
extern float vBS2HkScaleSC_m128_f32_2_ReferenceEffectControllers;

void init_bhkConvert_vBS2HkScaleSC_ReferenceEffectControllers()
{
	vBS2HkScaleSC_ReferenceEffectControllers = fBS2HkScaleSC_ReferenceEffectControllers;
	vBS2HkScaleSC_m128_f32_1_ReferenceEffectControllers = fBS2HkScaleSC_ReferenceEffectControllers;
	vBS2HkScaleSC_m128_f32_2_ReferenceEffectControllers = fBS2HkScaleSC_ReferenceEffectControllers;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ReferenceEffectControllers

// @f4 0x142a98090  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ReferenceEffectControllers {
extern float fHk2BSScaleSC_ReferenceEffectControllers;
extern float vHk2BSScaleSC_ReferenceEffectControllers;
extern float vHk2BSScaleSC_m128_f32_1_ReferenceEffectControllers;
extern float vHk2BSScaleSC_m128_f32_2_ReferenceEffectControllers;

void init_bhkConvert_vHk2BSScaleSC_ReferenceEffectControllers()
{
	vHk2BSScaleSC_ReferenceEffectControllers = fHk2BSScaleSC_ReferenceEffectControllers;
	vHk2BSScaleSC_m128_f32_1_ReferenceEffectControllers = fHk2BSScaleSC_ReferenceEffectControllers;
	vHk2BSScaleSC_m128_f32_2_ReferenceEffectControllers = fHk2BSScaleSC_ReferenceEffectControllers;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ReferenceEffectControllers

// @f4 0x142bd5dd0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers

// @f4 0x142bd5e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers

// @f4 0x142bd5e40
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers()
{
}

// @f4 0x142bd5e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers

// @f4 0x142bd5e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers

// @f4 0x142bd5e70
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_ReferenceEffectControllers;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_ReferenceEffectControllers); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers
