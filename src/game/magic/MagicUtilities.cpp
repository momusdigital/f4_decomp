// Functions of game/magic/MagicUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include "Setting.h"
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include <utility>
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTSingletonImplicit.h"
#include "NiAVObject.h"
#include "Actor.h"
#include "TESForm.h"
#include "shared/BSTArrayIterator.h"
#include "types/bhkNPCollisionObject.h"
#include "types/EffectItem.h"
#include "enums/MagicSystem.h"

// @f4 0x140c735b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicUtilities_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool MagicUtilities_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_MagicUtilities_lambda_3917b636_operator_call

// @f4 0x140c73600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicUtilities_lambda_4b841932_operator_call {
// Resource entry control word; its state is published asynchronously.
struct ResourceEntryControl {
    volatile unsigned int Value;
};

// Resource entry as seen by the lambda functor.
struct ResourceEntry {
    unsigned char reserved[0xC];
    ResourceEntryControl Ctrl;
};

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* aDb, ResourceEntry* aEntry);

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PDB 1.10.155 <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()
char MagicUtilities_lambda_4b841932_operator_call(void* aHandle, ResourceEntry** aEntries)
{
    ResourceEntry* entry = *aEntries;
    char* dbBase = (char*)BSTSingletonSDMBase_pinstanceS_BSModelDB;

    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(dbBase + 0x100, entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace ns_MagicUtilities_lambda_4b841932_operator_call

// @f4 0x140c73650  game/magic/MagicUtilities.cpp:90
namespace ns_MagicUtilities_GetAssociatedResource {
struct MagicItem {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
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
    virtual void unk190();
    virtual void unk198();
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
    virtual void unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unk290();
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
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int  GetSpellType();
    virtual void SetCastingType();
    virtual int  GetCastingType();
};

struct Global {
    uint8_t unk00[0x120];
    void*   unk120;
    uint8_t GetMustUpdate[0xd8];
    void*   unk200;
};

Global* BSTSingletonImplicit_ActorValue_QInstance();

void* MagicUtilities_GetAssociatedResource(MagicItem* apSpell, int aeSource)
{
    if (apSpell != 0)
    {
        int type = apSpell->GetSpellType();
        if (type != 0)
        {
            type -= 3;
            if (type != 0)
            {
                type -= 2;
                if (type != 0)
                {
                    type -= 1;
                    if (type == 0 || type == 6)
                    {
                        if (apSpell->GetCastingType() != 0)
                        {
                            Global* global = BSTSingletonImplicit_ActorValue_QInstance();
                            if (aeSource == MagicSystem::LEFT_HAND)
                                return global->unk120;
                            return global->unk200;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_MagicUtilities_GetAssociatedResource

// @f4 0x140c736e0  game/magic/MagicUtilities.cpp:96
namespace ns_MagicUtilities_GetAssociatedResourceReason {
uint64_t MagicUtilities_GetAssociatedResource();
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint64_t MagicUtilities_GetAssociatedResourceReason(void)

{

  int64_t associatedResource;

  int64_t instance;

  associatedResource = MagicUtilities_GetAssociatedResource();

  instance = BSTSingletonImplicit_ActorValue_QInstance();

  if (associatedResource != *(int64_t *)(instance + 0x200)) {

    instance = BSTSingletonImplicit_ActorValue_QInstance();

    if (associatedResource != *(int64_t *)(instance + 0x120)) {

      return MagicSystem::NOCAST_OK;

    }

  }

  return MagicSystem::NOCAST_ITEM_CHARGE;

}
}   // namespace ns_MagicUtilities_GetAssociatedResourceReason

// @f4 0x140c737e0  game/magic/MagicUtilities.cpp:115
namespace ns_MagicUtilities_UsesResourceWhileCasting {
class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0x120];
    ActorValueInfo* LeftItemCharge;     // 0x120
    char pad128[0x200 - 0x128];
    ActorValueInfo* RightItemCharge;    // 0x200
};


namespace MagicSystem
{
    enum SpellType
    {
        SPELL_TYPE_SPELL = 0,
        SPELL_TYPE_POWER = 3,
        SPELL_TYPE_ADDICTION = 5,
        SPELL_TYPE_ENCHANTMENT = 6,
        SPELL_TYPE_STAFF_ENCHANTMENT = 12
    };

    enum CastingType
    {
        CASTING_TYPE_CONSTANT_EFFECT = 0,
        CASTING_TYPE_FIRE_AND_FORGET = 1,
        CASTING_TYPE_CONCENTRATION = 2
    };

    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0,
        CASTING_SOURCE_RIGHT_HAND = 1,
        CASTING_SOURCE_OTHER = 2,
        CASTING_SOURCE_INSTANT = 3
    };
}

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
    virtual MagicSystem::SpellType GetSpellType() const;        // slot 103 (0x338)
    virtual void SetCastingType();
    virtual MagicSystem::CastingType GetCastingType() const;    // slot 105 (0x348)
};

namespace MagicUtilities
{
    bool UsesResourceWhileCasting(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

// src: PC_PDB_2019 0x140c737e0
bool MagicUtilities::UsesResourceWhileCasting(const MagicItem* apSpell, MagicSystem::CastingSource aeSource)
{
    if (apSpell)
    {
        switch (apSpell->GetSpellType())
        {
        case MagicSystem::SPELL_TYPE_SPELL:
        case MagicSystem::SPELL_TYPE_POWER:
        case MagicSystem::SPELL_TYPE_ADDICTION:
            return false;
        case MagicSystem::SPELL_TYPE_ENCHANTMENT:
        case MagicSystem::SPELL_TYPE_STAFF_ENCHANTMENT:
            if (apSpell->GetCastingType() != MagicSystem::CASTING_TYPE_CONSTANT_EFFECT && aeSource != MagicSystem::CASTING_SOURCE_INSTANT)
            {
                ActorValueInfo* pChargeAV;
                if (aeSource == MagicSystem::CASTING_SOURCE_LEFT_HAND)
                    pChargeAV = BSTSingletonImplicit<ActorValue>::QInstance().LeftItemCharge;
                else
                    pChargeAV = BSTSingletonImplicit<ActorValue>::QInstance().RightItemCharge;
                if (pChargeAV && apSpell->GetCastingType() == MagicSystem::CASTING_TYPE_CONCENTRATION)
                    return true;
            }
            break;
        }
    }
    return false;
}
}   // namespace ns_MagicUtilities_UsesResourceWhileCasting

// @f4 0x140c73930  game/magic/MagicUtilities.cpp:127
namespace ns_MagicUtilities_IsValidTelekinesisRef {

struct hknpBodyId {
    uint32_t value;
};

struct hknpBody {
    char unknown00[0x40];
    uint8_t flags;              // +0x40
    char unknown41[3];
    uint32_t collisionFilterInfo; // +0x44, low 7 bits are the collision layer
};

struct TESForm {
    char unknown00[0x1a];
    uint8_t formType;           // +0x1a
};

struct TESObjectREFR {
    virtual void Unused000();

    NiAVObject* Get3D() { return ((NiAVObject* (*)(TESObjectREFR*))(*(void***)this)[0x460 / 8])(this); }

    char unknown08[0xe0 - 8];
    TESForm* data_objectReference; // +0xe0
};

extern "C" TESObjectREFR* pcachedREFR;
extern "C" bool bcachedResult;

extern "C" bhkNPCollisionObject* bhkUtilFunctions_FindFirstCollisionObject(NiAVObject* apObject);
// GetBodyId returns its id through a hidden result pointer.
extern "C" hknpBodyId* bhkNPCollisionObject_GetBodyId(const bhkNPCollisionObject* apThis, hknpBodyId* apResult);
extern "C" const hknpBody* bhkNPCollisionObject_GetBody(const bhkNPCollisionObject* apThis);

// src: PC_PDB_2019 0x140c73930
// MagicUtilities::IsValidTelekinesisRef
bool MagicUtilities_IsValidTelekinesisRef(TESObjectREFR* apRef)
{
    bool bValid = false;
    if (apRef == pcachedREFR) {
        return bcachedResult;
    }
    if (apRef) {
        if (apRef->data_objectReference->formType != 0x1f) {
            bhkNPCollisionObject* pCollision = bhkUtilFunctions_FindFirstCollisionObject(apRef->Get3D());
            hknpBodyId bodyId;
            if (pCollision && bhkNPCollisionObject_GetBodyId(pCollision, &bodyId)->value != 0x7fffffff) {
                const hknpBody* pBody = bhkNPCollisionObject_GetBody(pCollision);
                if (pBody && !(pBody->flags & 5)) {
                    uint32_t layer = pBody->collisionFilterInfo & 0x7f;
                    if (layer - 4 <= 1 || layer == 0x1d) {
                        bValid = true;
                    }
                }
            }
        }
        pcachedREFR = apRef;
        bcachedResult = bValid;
    }
    return bValid;
}
}   // namespace ns_MagicUtilities_IsValidTelekinesisRef

// @f4 0x140c73a00  game/magic/MagicUtilities.cpp:210
namespace ns_MagicUtilities_CleanupOrphanedModifiers {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// An actor.  src: RTTI

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad000[0x16c];
    uint32_t flags;  // src: reasoned (+0x16c; bit 1: skip)

    bool IsSkipped() const { return (flags & 2) != 0; }
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x998];  // src: reasoned (the forms start at +0x998)
    PointerArray<TESForm> forms;
};

// The data handler.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The check run on each form for the actor (a lambda of the game, called as its own function).  src: reasoned
struct OrphanedModifierCheck {
    // _lambda_676bdbe26358cb721b8ba65552e2eb11_::operator()  // src: modding community (Buffout 4 PDB)
    int32_t MagicUtilities_lambda_676bdbe2_operator_call(TESForm* form);

    Actor& actor;
};

namespace MagicUtilities {
// MagicUtilities::CleanupOrphanedModifiers  // src: modding community (Buffout 4 PDB)
void CleanupOrphanedModifiers(Actor& actor);

// Removes the actor's modifiers that no longer have a source.
void CleanupOrphanedModifiers(Actor& actor)
{
    OrphanedModifierCheck check = { actor };
    for (TESForm* form : BSTSingletonSDMBase_pinstanceS_TESDataHandler->forms) {
        if (form && !form->IsSkipped() && !check.MagicUtilities_lambda_676bdbe2_operator_call(form)) {
            break;
        }
    }
}
}
}   // namespace ns_MagicUtilities_CleanupOrphanedModifiers

// @f4 0x140c73a80  game/magic/MagicUtilities.cpp:228
namespace ns_MagicUtilities_SendSwitchRaceComplete {
class NiRefObject
{
public:
    virtual void Unused();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject part;
};

struct SmartPtr
{
    TESObjectREFR* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
void TESObjectREFR_Events_SendSwitchRaceCompleteEvent(SmartPtr* target);

class Actor
{
public:
    const uint32_t* TESObjectREFR_GetHandle(uint32_t* out);
    void MagicUtilities_SendSwitchRaceComplete();

    uint64_t unk0;
    uint64_t SourceFiles;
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
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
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
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t AVStorage_AVLock;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint8_t flags488;
};

void Actor::MagicUtilities_SendSwitchRaceComplete()
{
    if (flags488 & 1) {
        uint32_t scratch;
        const uint32_t* handle = TESObjectREFR_GetHandle(&scratch);
        SmartPtr spthis;
        spthis.ptr = 0;
        ResolveHandle(handle, spthis);
        TESObjectREFR_Events_SendSwitchRaceCompleteEvent(&spthis);
        flags488 &= 0xfe;
        if (spthis.ptr) {
            NiRefObject* part = &spthis.ptr->part;
            uint32_t n = (uint32_t)_InterlockedExchangeAdd((long*)&part->m_uiRefCount, -1) - 1;
            if ((n & 0x3ff) == 0)
                part->Destroy();
        }
    }
}
}   // namespace ns_MagicUtilities_SendSwitchRaceComplete

// @f4 0x140c73be0  game/magic/MagicUtilities.cpp:304
namespace ns_MagicUtilities_GetCooldownTimer {
class MagicItem;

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

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
float Calendar_GetTimeScale(unsigned __int64);

float MagicUtilities_GetCooldownTimer(MagicItem* apSpell)
{
	if (apSpell)
	{
	unsigned int r0 = apSpell->GetSpellType();
	unsigned int v0 = (unsigned int)r0 - 2;
	if ((v0))
	{
	if ((v0 - 1))
	{
	return 0.0f;
	}
	return 3.0f;
	}
	float timeScale = Calendar_GetTimeScale(BSTSingletonSDMBase_pinstanceS_Calendar);
	return (3600.0f / timeScale) * 24.0f;
	}
	return 0.0f;
}
}   // namespace ns_MagicUtilities_GetCooldownTimer

// @f4 0x140c73c40  game/magic/MagicUtilities.cpp:336
extern float real_49742400;

float MagicUtilities_GetImmunityThreshold()
{
    return real_49742400;
}

// @f4 0x140c73c50  game/magic/MagicUtilities.cpp:344
namespace ns_MagicUtilities_GetSpellResistance {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" void* MagicUtilities_GetSpellResistance(void* arSpell)
{
    void** vtable = *reinterpret_cast<void***>(arSpell);
    typedef bool (*Fn)(void*);
    if (reinterpret_cast<Fn>(vtable[0x3a8 / 8])(arSpell)) {
        uint8_t* p = static_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
        return *reinterpret_cast<void**>(p + 0x188);
    }
    uint8_t* p = static_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    return *reinterpret_cast<void**>(p + 0x2f8);
}
}   // namespace ns_MagicUtilities_GetSpellResistance

// @f4 0x140c73c90  game/magic/MagicUtilities.cpp:295
namespace ns_MagicItemDataCollector_ctor {
class MagicItem:public TESForm {};
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T> class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class MagicItemTraversalFunctor {
public:
    SETTING_VALUE result;
    MagicItemTraversalFunctor(){memset(&result,0,sizeof(result));}
    virtual bool Visit(EffectItem* effect)=0;
};
class MagicItemDataCollector:public MagicItemTraversalFunctor {
public:
    BSTArray<EffectItem*> ProjectileEffectList;
    EffectItem* pCostliestEffect;
    int iHighestCost;
    EffectItem* pLargestAreaEffect;
    float fHighestArea;
    unsigned int uiFlags;
    bool bSummonsExtraLargeCreature;
    MagicItemDataCollector(MagicItem& spell);
    virtual bool Visit(EffectItem* effect);
};
// src: PC_PDB_2019 0x140c73c90
MagicItemDataCollector::MagicItemDataCollector(MagicItem& arSpell)
    :pCostliestEffect(0),iHighestCost(-1),pLargestAreaEffect(0),fHighestArea(0),uiFlags(0),bSummonsExtraLargeCreature(false) {
    uiFlags=arSpell.cFormType==0x21?8:0;
}
}   // namespace ns_MagicItemDataCollector_ctor

// @f4 0x140c73d10  game/magic/MagicUtilities.cpp:257
namespace ns_MagicItemDataCollector_operator_call {
// src: PC_PDB_2019 0x140c73d10
struct ThirdObject {
    uint64_t unk0;
    uint64_t unk8;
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
    uint32_t unk1A8;
    uint32_t type1AC;
};

struct SubObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t marker1A;
    uint8_t unk1B;
    uint32_t unk1C;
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
    ThirdObject* linked1B8;
};

struct EffectSetting {
    uint64_t unk0;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t pMenuDispObject;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pKeywordsA;
    uint64_t unk58;
    uint64_t pFilterValidationFunction;
    uint64_t pFilterValidationItem;
    uint32_t data_iFlags;
    uint32_t data_fBaseCost;
    SubObject* data_pAssociatedForm;
    uint64_t data_pAssociatedSkill;
    uint64_t data_pResistVariable;
    uint64_t unk90;
    uint64_t data_pLight;
    uint64_t unkA0;
    uint64_t data_pEffectShader;
    uint64_t data_pEnchantEffect;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint32_t data_eArchetype;
    uint32_t unkD4;
    uint64_t data_pPrimaryAV;
    uint64_t data_pProjectileBase;
    uint64_t data_pExplosion;
    uint32_t data_eCastingType;
    uint32_t data_eDelivery;
};

struct EffectItem {
    uint64_t unk00;
    uint64_t unk08;
    EffectSetting* data10;
    int GetArea() const;
};

struct ArrayBlock {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct MagicItemDataCollector {
    void* vtbl;
    uint64_t result;
    ArrayBlock block10;
    EffectItem* pCostliestEffect;
    int iHighestCost;
    uint32_t unk34;
    EffectItem* pLargestAreaEffect;
    float fHighestArea;
    uint32_t uiFlags;
    bool bSummonsExtraLargeCreature;

    bool MagicItemDataCollector_operator_call(EffectItem* apItem);
};

void MagicItem_CheckItemCost(EffectItem* item, uint32_t kind, bool flag, EffectItem** cost, int* best);
int EffectItem_GetArea(EffectItem* item);

bool MagicItemDataCollector::MagicItemDataCollector_operator_call(EffectItem* apItem)
{
    if (apItem) {
        if (!(uiFlags & 1))
            MagicItem_CheckItemCost(apItem, MagicSystem::DELIVERY_COUNT, false, &pCostliestEffect, &iHighestCost);

        uint8_t flag1 = (uint8_t)(uiFlags >> 1);
        if (!(flag1 & 1)) {
            EffectSetting* data = apItem->data10;
            if (data->data_eDelivery == 4 && data->data_pProjectileBase != 0) {
                ArrayBlock* block = &block10;
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&block->allocator);
                uint32_t index = block->array.AddUninitialized(functor, block->allocator.capacity, 8);
                if (index != 0xFFFFFFFF) {
                    EffectItem** slot = static_cast<EffectItem**>(block->allocator.data) + index;
                    if (slot)
                        *slot = apItem;
                }
            }
        }

        EffectSetting* data2 = apItem->data10;
        if (data2) {
            if (data2->data_eArchetype == 0x12) {
                SubObject* sub = data2->data_pAssociatedForm;
                if (sub && sub->marker1A == 0x2d) {
                    ThirdObject* third = sub->linked1B8;
                    if (third && third->type1AC == 3)
                        bSummonsExtraLargeCreature = true;
                }
            }
        }

        uint8_t flag2 = (uint8_t)(uiFlags >> 2);
        if (!(flag2 & 1)) {
            if (((uint8_t)~(uint8_t)(apItem->data10->data_iFlags >> 0x19)) & 1) {
                float area = (float)EffectItem_GetArea(apItem);
                if (area > fHighestArea) {
                    fHighestArea = area;
                    pLargestAreaEffect = apItem;
                }
            }
        }
    }
    uint8_t endFlag = (uint8_t)(uiFlags >> 3);
    return ((uint8_t)~endFlag) & 1;
}
}   // namespace ns_MagicItemDataCollector_operator_call

// @f4 0x140c73e50  game/magic/MagicUtilities.cpp:50
namespace ns_GetAssociatedResourceHelper {
struct Holder {
    char pad[0x200];
    void* slot200;
};

class MagicItem {
public:
    virtual void Reserved0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Reserved5();
    virtual void Reserved6();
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
    virtual void Reserved50();
    virtual void Reserved51();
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
    virtual void Reserved78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Reserved82();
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
    virtual void Reserved94();
    virtual void Reserved95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int GetKind();
    virtual void SetCastingType();
    virtual int GetCount();
};

struct Source {
    char pad[0x120];
    void* slot120;
    char pad128[0x200 - 0x128];
    void* slot200;
};

Source* BSTSingletonImplicit_ActorValue_QInstance();

void* GetAssociatedResourceHelper(MagicItem* apSpell, int aeSource, bool abForConsumption)
{
    if (!apSpell)
        return 0;
    switch (apSpell->GetKind()) {
    case 0:
    case 3:
    case 5:
        return 0;
    case 6:
    case 12:
        break;
    default:
        return 0;
    }
    if (!apSpell->GetCount())
        return 0;
    if (abForConsumption && aeSource == MagicSystem::INSTANT)
        return 0;
    Source* source = BSTSingletonImplicit_ActorValue_QInstance();
    if (aeSource == MagicSystem::LEFT_HAND)
        return source->slot120;
    return source->slot200;
}
}   // namespace ns_GetAssociatedResourceHelper

// @f4 0x140c73ff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicUtilities_lambda_d4b9eb25_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MagicUtilities_lambda_d4b9eb25_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicUtilities_lambda_d4b9eb25_operator_call

// @f4 0x140c74070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicUtilities_lambda_7050159d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MagicUtilities_lambda_7050159d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicUtilities_lambda_7050159d_operator_call

// @f4 0x140c740f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicUtilities_lambda_727841d7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MagicUtilities_lambda_727841d7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicUtilities_lambda_727841d7_operator_call

// @f4 0x140c74180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicUtilities_lambda_c8e41c59_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicUtilities_lambda_c8e41c59_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MagicUtilities_lambda_c8e41c59_operator_call

// @f4 0x140c741d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicUtilities_lambda_c8e41c59_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140c74250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicUtilities_lambda_1ff44199_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MagicUtilities_lambda_1ff44199_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicUtilities_lambda_1ff44199_operator_call

// @f4 0x140c74270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicUtilities_lambda_1ff44199_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool MagicUtilities_lambda_1ff44199_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicUtilities_lambda_1ff44199_helper_func_cdecl

// @f4 0x140c742a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicUtilities_lambda_fea62d0c_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MagicUtilities_lambda_fea62d0c_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_MagicUtilities_lambda_fea62d0c_operator_call

// @f4 0x140c742f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicUtilities_lambda_fea62d0c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicUtilities_lambda_fea62d0c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MagicUtilities_lambda_fea62d0c_helper_func_cdecl

// @f4 0x140c743b0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CountActorValueEffects {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

class ActorValueInfo;

class EffectSetting
{
public:
    enum EffectFlag
    {
        kRecover = 1 << 1  // guess: name from the Skyrim flag at this bit
    };

    struct EffectSettingData
    {
        unsigned int uiFlags;  // EffectFlag bits
        unsigned int uiUnknown04;  // meaning unknown
        unsigned long long uiUnknown08;  // meaning unknown
        unsigned long long uiUnknown10;  // meaning unknown
        unsigned long long uiUnknown18;  // meaning unknown
        unsigned long long uiUnknown20;  // meaning unknown
        unsigned long long uiUnknown28;  // meaning unknown
        unsigned long long uiUnknown30;  // meaning unknown
        unsigned long long uiUnknown38;  // meaning unknown
        unsigned long long uiUnknown40;  // meaning unknown
        unsigned long long uiUnknown48;  // meaning unknown
        unsigned long long uiUnknown50;  // meaning unknown
        unsigned long long uiUnknown58;  // meaning unknown
        unsigned long long uiUnknown60;  // meaning unknown
        ActorValueInfo* pPrimaryActorValue;  // guess: name from use
        unsigned long long uiUnknown70;  // meaning unknown
        unsigned long long uiUnknown78;  // meaning unknown
        unsigned long long uiUnknown80;  // meaning unknown
        ActorValueInfo* pSecondaryActorValue;  // guess: name from use
    };

    unsigned long long uiUnknown00;  // meaning unknown
    unsigned long long uiUnknown08;  // meaning unknown
    unsigned long long uiUnknown10;  // meaning unknown
    unsigned long long uiUnknown18;  // meaning unknown
    unsigned long long uiUnknown20;  // meaning unknown
    unsigned long long uiUnknown28;  // meaning unknown
    unsigned long long uiUnknown30;  // meaning unknown
    unsigned long long uiUnknown38;  // meaning unknown
    unsigned long long uiUnknown40;  // meaning unknown
    unsigned long long uiUnknown48;  // meaning unknown
    unsigned long long uiUnknown50;  // meaning unknown
    unsigned long long uiUnknown58;  // meaning unknown
    unsigned long long uiUnknown60;  // meaning unknown
    unsigned long long uiUnknown68;  // meaning unknown
    EffectSettingData data;

    // guess: accessor name; the flag test is inlined at each use
    bool GetFlag(EffectFlag aeFlag) const { return (data.uiFlags & aeFlag) != 0; }
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit);
};

namespace {
struct CountActorValueEffects {
    ActorValueInfo* pActorValue;
    bool bFound;

    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& aspEffect)
    {
        if (aspEffect && aspEffect->QEffectSetting()
            && aspEffect->QEffectSetting()->GetFlag(EffectSetting::kRecover)
            && (aspEffect->QEffectSetting()->data.pPrimaryActorValue == pActorValue
                || aspEffect->QEffectSetting()->data.pSecondaryActorValue == pActorValue))
            bFound = true;
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140c743b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<CountActorValueEffects>(CountActorValueEffects& functor)
{
    iterator current = begin();
    iterator last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CountActorValueEffects

// @f4 0x140c74480  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_CountActorValueEffects {
struct Entry;
struct CountActorValueEffects {
    const void* pActorValue;
    bool bFound;
};

struct ActiveEffectList {
    Entry** DataA_pBuffer;
    uint64_t allocation;
    uint32_t DataA_iSize;
    uint32_t pendingChanges;
    uint8_t ucIterating;

    int BSTArray_ForEach_CountActorValueEffects(CountActorValueEffects& search);
    int ActiveEffectList_ForEach_CountActorValueEffects(CountActorValueEffects& search);
};

int ActiveEffectList::ActiveEffectList_ForEach_CountActorValueEffects(CountActorValueEffects& arFunctor)
{
    ++ucIterating;
    int result = BSTArray_ForEach_CountActorValueEffects(arFunctor);
    --ucIterating;
    return result;
}
}   // namespace ns_ActiveEffectList_ForEach_CountActorValueEffects

// @f4 0x140c744a0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_CountActorValueEffects {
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

void BSTArray_ForEach_CountActorValueEffects(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_CountActorValueEffects(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_CountActorValueEffects

// @f4 0x140c744e0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_676bdbe2 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct LocalActorValue
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int MagicUtilities_lambda_676bdbe2_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void ActorValue_ForEachActorValue_lambda_676bdbe2(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!MagicUtilities_lambda_676bdbe2_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!MagicUtilities_lambda_676bdbe2_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_676bdbe2

// @f4 0x140c745c0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_7994efec {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int MagicUtilities_lambda_676bdbe2_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_7994efec(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* item : owner->lists[aeType]) {
        if (item) {
            int kind = *arFunc->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (MagicUtilities_lambda_676bdbe2_operator_call(arFunc->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_7994efec

// @f4 0x140c74660  game/magic/MagicUtilities.cpp:190
uint64_t ActiveEffect_QEffectSetting(uint64_t);

bool CountActorValueEffects_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value131 == 0)) {
        const uint64_t callResult241 = ActiveEffect_QEffectSetting(value131);
        if (!(callResult241 == 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult371 = ActiveEffect_QEffectSetting(value341);
            const uint32_t value421 = *reinterpret_cast<const uint32_t*>(callResult371 + 0x70);
            if (!((static_cast<uint8_t>((value421 >> 1)) & 1) == 0)) {
                const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint64_t callResult551 = ActiveEffect_QEffectSetting(value521);
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(callResult551 + 0xd8);
                if (value631 == value601) {
                    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
                } else {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t callResult751 = ActiveEffect_QEffectSetting(value721);
                    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(callResult751 + 0xf8);
                    if (!(value831 != value801)) {
                        *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
                    }
                }
            }
        }
    }
    const uint8_t value981 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    return value981 == static_cast<uint8_t>(0);
}

// @f4 0x140c746f0  shared/ai/ActorValue.h:227
namespace ns_ActorValue_QLEFT_ITEM_CHARGE {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot120() {
    return BSTSingletonImplicit_ActorValue_QInstance()[36];
}
}   // namespace ns_ActorValue_QLEFT_ITEM_CHARGE

// @f4 0x140c74710  shared/ai/ActorValue.h:256
namespace ns_ActorValue_QRIGHT_ITEM_CHARGE {
struct SettingKey;

struct SettingCatalog
{
    SettingKey* entries[0x84];
};

SettingCatalog* BSTSingletonImplicit_ActorValue_QInstance();

SettingKey* ActorValue_QRIGHT_ITEM_CHARGE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->entries[64];
}
}   // namespace ns_ActorValue_QRIGHT_ITEM_CHARGE

// @f4 0x142a96f70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicUtilities

// @f4 0x142a96fa0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicUtilities()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a96fb0  bsresource/bsresourcestreamer.h:162
extern "C" void atexit_atonexit(void *callback);
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicUtilities;

// src: reasoned name - registers the static callback with the global registrar.
void RegisterStaticCallback()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicUtilities);
}

// @f4 0x142a96fc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities

// @f4 0x142a96fd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities

// @f4 0x142a96fe0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MagicUtilities {
extern float DEG_1_MagicUtilities;
extern float real_41700000;
extern float DEG_15_MagicUtilities;

void init_DEG_15_MagicUtilities()
{
	DEG_15_MagicUtilities = real_41700000 * DEG_1_MagicUtilities;
}
}   // namespace ns_init_DEG_15_MagicUtilities

// @f4 0x142a97000  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MagicUtilities {
extern float DEG_TO_RAD_MagicUtilities;
extern float DEG_1_MagicUtilities;

void init_DEG_1_MagicUtilities()
{
    DEG_1_MagicUtilities = DEG_TO_RAD_MagicUtilities;
}
}   // namespace ns_init_DEG_1_MagicUtilities

// @f4 0x142a97020  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MagicUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicUtilities, 0);
}

// @f4 0x142a97030  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicUtilities {
extern float fHk2BSScaleSC_MagicUtilities;
extern float fBS2HkScaleSC_MagicUtilities;

float init_bhkConvert_fBS2HkScaleSC_MagicUtilities()
{
    fBS2HkScaleSC_MagicUtilities = 1.0f / fHk2BSScaleSC_MagicUtilities;
    return 1.0f / fHk2BSScaleSC_MagicUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicUtilities

// @f4 0x142a97050  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicUtilities {
extern float DEG_15_MagicUtilities;
extern float fMaxAngleToConsiderForwardC_MagicUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicUtilities()
{
    fMaxAngleToConsiderForwardC_MagicUtilities = DEG_15_MagicUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicUtilities

// @f4 0x142a97070  bspathfinding/MovementDefines.h:205
extern float DEG_1_MagicUtilities;
extern float fSmallAngleS_MagicUtilities;

void init_Movement_Constants_fSmallAngleS_MagicUtilities()
{
    fSmallAngleS_MagicUtilities = DEG_1_MagicUtilities;
}

// @f4 0x142a97090  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicUtilities {
extern float DEG_1_MagicUtilities;
extern float fSmallAngleSpeedS_MagicUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_MagicUtilities()
{
    fSmallAngleSpeedS_MagicUtilities = DEG_1_MagicUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicUtilities

// @f4 0x142a970b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicUtilities {
extern float fBS2HkScaleSC_MagicUtilities;
extern float vBS2HkScaleSC_MagicUtilities;
extern float vBS2HkScaleSC_m128_f32_1_MagicUtilities;
extern float vBS2HkScaleSC_m128_f32_2_MagicUtilities;

void init_bhkConvert_vBS2HkScaleSC_MagicUtilities()
{
	vBS2HkScaleSC_MagicUtilities = fBS2HkScaleSC_MagicUtilities;
	vBS2HkScaleSC_m128_f32_1_MagicUtilities = fBS2HkScaleSC_MagicUtilities;
	vBS2HkScaleSC_m128_f32_2_MagicUtilities = fBS2HkScaleSC_MagicUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicUtilities

// @f4 0x142a970e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicUtilities {
extern float fHk2BSScaleSC_MagicUtilities;
extern float vHk2BSScaleSC_MagicUtilities;
extern float vHk2BSScaleSC_m128_f32_1_MagicUtilities;
extern float vHk2BSScaleSC_m128_f32_2_MagicUtilities;

void init_bhkConvert_vHk2BSScaleSC_MagicUtilities()
{
	vHk2BSScaleSC_MagicUtilities = fHk2BSScaleSC_MagicUtilities;
	vHk2BSScaleSC_m128_f32_1_MagicUtilities = fHk2BSScaleSC_MagicUtilities;
	vHk2BSScaleSC_m128_f32_2_MagicUtilities = fHk2BSScaleSC_MagicUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicUtilities

// @f4 0x142bd5730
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

// @f4 0x142bd5790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicUtilities

// @f4 0x142bd57a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicUtilities

// @f4 0x142bd57b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicUtilities
