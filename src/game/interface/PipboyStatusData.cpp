// Functions of game/interface/PipboyStatusData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ReadWriteLock.h"
#include "shared/PipboyValue.h"
#include "shared/FixedString.h"
#include "shared/PipboyDataGroup.h"
#include "TESForm.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/TESContainer.h"
#include "types/BSBinarySerializer.h"
#include "types/VATS.h"
#include "types/PipboyThrottleManager.h"
#include "types/ScrapHeap.h"
#include "types/UserEventEnabledEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140c442d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatusData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_3917b636_operator_call

// @f4 0x140c44320  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatusData_lambda_4b841932_operator_call

// @f4 0x140c449c0  game/interface/PipboyStatusData.cpp:145
namespace ns_PipboyStatusData_Populate {
// src: RTTI (PipboyStatusData, virtual function slot 1). Registers the status
// data's event sinks, then refreshes the status object's boolean members.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

struct BSFixedString
{
    void* data;
};

// member names
extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;
extern BSFixedString PipboyStatusData_IsLoadingKeySC;
extern BSFixedString PipboyStatusData_IsPlayerDeadKeySC;
extern BSFixedString PipboyStatusData_IsPlayerInDialogueKeySC;
extern BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC;
extern BSFixedString PipboyStatusData_IsInAnimationKeySC;
extern BSFixedString PipboyStatusData_IsInVatsKeySC;
extern BSFixedString PipboyStatusData_IsInAutoVanityKeySC;
extern BSFixedString PipboyStatusData_IsPlayerMovementLockedSC;
extern BSFixedString PipboyStatusData_IsPlayerPipboyLockedSC;
extern BSFixedString PipboyStatusData_MinigameFormIdArrayKeySC;

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void NotifyChanged();

    uint64_t unk08;
    uint64_t pParentValue;
};

class PipboyBoolValue : public PipboyValue
{
public:
    void Set(bool v)
    {
        if (value != v) {
            value = v;
            NotifyChanged();
        }
    }

    bool value;                  // +0x18
};

struct MemberEntry
{
    void*            key;
    PipboyBoolValue* value;
    MemberEntry*     next;
};

struct MemberMap
{
    uint64_t     unk00;
    uint32_t     unk08;
    uint32_t     capacity;       // +0x0c
    uint32_t     freeCount;
    uint32_t     freeIndex;
    MemberEntry* sentinel;       // +0x18
    uint64_t     unk20;
    MemberEntry* entries;        // +0x28

    MemberEntry* FindEntry(uint32_t hash, void* key)
    {
        MemberEntry* found = 0;
        if (entries) {
            MemberEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    PipboyBoolValue* Find(const BSFixedString& key)
    {
        PipboyBoolValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        MemberEntry* e = FindEntry(hash, key.data);
        if (e)
            result = e->value;
        return result;
    }
};

class PipboyObject
{
public:
    uint64_t  unk00;
    uint64_t  unk08;
    uint64_t  pParentValue;
    MemberMap members;           // +0x18
};

class PipboyArray;

class PlayerCharacter
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void Slot050();
    virtual void Slot051();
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
    virtual void Slot076();
    virtual void Slot077();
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
    virtual void Slot112();
    virtual void Slot113();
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
    virtual void Slot139();
    virtual void Slot140();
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
    virtual void Slot161();
    virtual void Slot162();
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
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(int arg);

    uint64_t SourceFiles_pArray;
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
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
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
    uint64_t pSinksA_pBuffer;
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
    uint64_t pPendingRegistersA_pBuffer;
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
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    uint32_t flags440;           // +0x440
};


extern PlayerCharacter* pPlayer_2;

class PipboyDataBase
{
public:
    virtual ~PipboyDataBase();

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
};

struct StatusSink98 { virtual void Slot00(); };
struct StatusSinkA0 { virtual void Slot00(); };
struct StatusSinkA8 { virtual void Slot00(); };
struct StatusSinkB0 { virtual void Slot00(); };
struct StatusSinkB8 { virtual void Slot00(); };
struct StatusSinkC0 { virtual void Slot00(); };
struct StatusSinkC8 { virtual void Slot00(); };

struct EventHub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t source;             // +0x18
};

struct Workshop_BSTSingletonSDMBase_pinstanceS_PlayerCamera;

extern EventHub* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern Workshop_BSTSingletonSDMBase_pinstanceS_PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

void PlayerLifeStateChanged_RegisterSink(StatusSink98* sink);
void PlayerInDialogueChanged_RegisterSink(StatusSinkA0* sink);
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(uint64_t* source, StatusSinkA8* sink);
void TESObjectREFR_RegisterInventoryEventSink(PlayerCharacter* source, StatusSinkB0* sink);
void LoadingStatusChanged_RegisterForEvent(StatusSinkB8* sink);
void VATSEvents_RegisterForModeChange(StatusSinkC0* sink);
void BSInputEnableManager_RegisterForUserEventEnabled(void* source, StatusSinkC8* sink);
bool PlayerCamera_QCameraEquals(Workshop_BSTSingletonSDMBase_pinstanceS_PlayerCamera* workshop, int mode);
PipboyArray* PipboyArray_ctor(void* memory, PipboyObject* parent);
void PipboyObject_AddMember(PipboyObject* object, BSFixedString* name, PipboyArray* value);
void PipboyArray_CreateElement_unsigned_int(PipboyArray* array, uint32_t value);

// The block of a BSScrapArray.
struct BSScrapArrayAllocator
{
    ScrapHeap*     pScrapHeap;
    uint32_t* pBuffer;              // +0x08
    uint32_t  uiAllocSize;          // +0x10
};

struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void PipboyStatusDataUtils_GetMinigameHolotapeFormIDs(ScrapArray* array);

class PipboyStatusData : public PipboyDataBase, public StatusSink98, public StatusSinkA0, public StatusSinkA8,
    public StatusSinkB0, public StatusSinkB8, public StatusSinkC0, public StatusSinkC8
{
public:
    bool IsInAnimation();
    void UpdateMenuOpened();
    void UpdateInVatsPlayback();
    void UpdatePipboyNotEquipped();
    void Populate(bool full);

    PipboyObject* object;        // +0xd0
};

void PipboyStatusData::Populate(bool abNewGame)
{
    PlayerLifeStateChanged_RegisterSink(this);
    PlayerInDialogueChanged_RegisterSink(this);
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->source, this);
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_2, this);
    LoadingStatusChanged_RegisterForEvent(this);
    VATSEvents_RegisterForModeChange(this);
    BSInputEnableManager_RegisterForUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, this);

    object->members.Find(PipboyStatusData_IsDataUnavailableKeySC)->Set(false);
    PlayerCharacter* player = pPlayer_2;
    object->members.Find(PipboyStatusData_IsPlayerDeadKeySC)->Set(player->IsDead(0));
    bool flag = (pPlayer_2->flags440 >> 3) & 1;
    object->members.Find(PipboyStatusData_IsPlayerInDialogueKeySC)->Set(flag);
    PipboyBoolValue* v = object->members.Find(PipboyStatusData_IsInAnimationKeySC);
    v->Set(IsInAnimation());
    object->members.Find(PipboyStatusData_IsInVatsKeySC)->Set(false);
    object->members.Find(PipboyStatusData_IsLoadingKeySC)->Set(false);
    bool workshop = BSTSingletonSDMBase_pinstanceS_PlayerCamera && PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 1);
    object->members.Find(PipboyStatusData_IsInAutoVanityKeySC)->Set(workshop);
    object->members.Find(PipboyStatusData_IsPlayerMovementLockedSC)->Set(false);
    object->members.Find(PipboyStatusData_IsPlayerPipboyLockedSC)->Set(false);

    if (!object->members.Find(PipboyStatusData_MinigameFormIdArrayKeySC)) {
        PipboyObject* parent = object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
        PipboyArray* array;
        if (memory)
            array = PipboyArray_ctor(memory, parent);
        else
            array = 0;
        PipboyObject_AddMember(parent, &PipboyStatusData_MinigameFormIdArrayKeySC, array);

        ScrapArray minigameHolotapeID;
        minigameHolotapeID.pScrapHeap = 0;
        minigameHolotapeID.pBuffer = 0;
        minigameHolotapeID.uiAllocSize = 0;
        BSTArrayBase_ctor(&minigameHolotapeID);
        PipboyStatusDataUtils_GetMinigameHolotapeFormIDs(&minigameHolotapeID);
        for (uint32_t i = 0; i < minigameHolotapeID.size; ++i)
            PipboyArray_CreateElement_unsigned_int(array, minigameHolotapeID.pBuffer[i]);
        if (minigameHolotapeID.pBuffer) {
            BSScrapArrayAllocator_Deallocate(&minigameHolotapeID);
            minigameHolotapeID.size = 0;
        }
        BSTArrayBase_dtor(&minigameHolotapeID);
    }

    UpdateMenuOpened();
    UpdateInVatsPlayback();
    if (abNewGame)
        object->members.Find(PipboyStatusData_IsPipboyNotEquippedKeySC)->Set(true);
    else
        UpdatePipboyNotEquipped();
}
}   // namespace ns_PipboyStatusData_Populate

// @f4 0x140c45140  game/interface/PipboyStatusData.cpp:78
namespace ns_PipboyStatusData_DoClearData {
class BSFixedString
{
public:
	const char* pData;
	bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class K, class V>
struct BSTHashMapEntry
{
	K key;                      // 00
	V value;                    // 08
	BSTHashMapEntry* pNext;     // 10
};

template <class K, class V>
class BSTHashMap
{
public:
	typedef BSTHashMapEntry<K, V> Entry;

	unsigned int pad00;         // 00
	unsigned int uiSize;        // 04
	unsigned int uiFree;        // 08
	unsigned int uiCapacity;    // 0C
	unsigned __int64 pad10;     // 10
	Entry* pSentinel;           // 18
	unsigned __int64 pad20;     // 20
	Entry* pEntries;            // 28

	__forceinline Entry* Find(const K& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pData, 0);
		Entry* pResult = 0;
		if (pEntries)
		{
			Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == arKey)
					{
						pResult = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		return pResult;
	}
};

class PipboyValue
{
public:
	virtual ~PipboyValue();
	virtual void ClearDirtyToGame();
	virtual void Serialize();
	virtual void SerializeChanges();
	virtual void GetType();
	virtual void SetDirty();    // 28
	unsigned __int64 pad08;
	unsigned __int64 pad10;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	T value;                    // 18

	void SetValue(T aValue)
	{
		if (value != aValue)
		{
			value = aValue;
			SetDirty();
		}
	}
};

class PipboyObject
{
public:
	char pad00[0x18];
	BSTHashMap<BSFixedString, PipboyValue*> kMembers;   // 18

	PipboyValue* GetMember(const BSFixedString& arName)
	{
		PipboyValue* pValue = 0;
		BSTHashMapEntry<BSFixedString, PipboyValue*>* pEntry = kMembers.Find(arName);
		if (pEntry)
			pValue = pEntry->value;
		return pValue;
	}
};

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;

class PipboyDataGroup
{
public:
	virtual ~PipboyDataGroup();
	virtual void Populate();
	virtual void DoClearData();
	char pad08[0xd0 - 8];
};

class PipboyStatusData : public PipboyDataGroup
{
public:
	PipboyObject& rStatusObject;    // D0
	virtual void DoClearData();
};

// src: PC_PDB_2019 0x140c45140
void PipboyStatusData::DoClearData()
{
	static_cast<PipboyPrimitiveValue<bool>*>(rStatusObject.GetMember(PipboyStatusData_IsDataUnavailableKeySC))->SetValue(true);
}
}   // namespace ns_PipboyStatusData_DoClearData

// @f4 0x140c451e0  game/interface/PipboyStatusData.cpp:89
namespace ns_PipboyStatusData_DoClearSink {
struct Listener;
struct Registry;
struct Player;

struct PipboyStatusData {
    uint8_t unk00[0x98];
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
};

struct RegistryHolder {
    uint8_t unk00[0x18];
    uint8_t unk18;
};

extern RegistryHolder* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Player* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void PlayerLifeStateChanged_UnregisterSink(uint64_t* slot);
void PlayerInDialogueChanged_UnregisterSink(uint64_t* slot);
void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(uint8_t* holder, uint64_t* slot);
void TESObjectREFR_UnregisterInventoryEventSink(Player* player, uint64_t* slot);
void LoadingStatusChanged_UnregisterForEvent(uint64_t* slot);
void VATSEvents_UnregisterForModeChange(uint64_t* slot);
void BSInputEnableManager_UnregisterForUserEventEnabled(void* registry, uint64_t* slot);

void PipboyStatusData_DoClearSink(PipboyStatusData* owner)
{
    PlayerLifeStateChanged_UnregisterSink(owner ? &owner->unk98 : 0);
    PlayerInDialogueChanged_UnregisterSink(owner ? &owner->unka0 : 0);
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk18, owner ? &owner->unka8 : 0);
    TESObjectREFR_UnregisterInventoryEventSink(pPlayer_2, owner ? &owner->unkb0 : 0);
    LoadingStatusChanged_UnregisterForEvent(owner ? &owner->unkb8 : 0);
    VATSEvents_UnregisterForModeChange(owner ? &owner->unkc0 : 0);
    BSInputEnableManager_UnregisterForUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, owner ? &owner->unkc8 : 0);
}
}   // namespace ns_PipboyStatusData_DoClearSink

// @f4 0x140c45490  game/interface/PipboyStatusData.cpp:116
namespace ns_PipboyStatusData_IsDataAvailable {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, uint64_t auiData, unsigned int auiSize);
}

class BSFixedString
{
public:
    const char* pData;

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
};

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;


template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T m_Value;
};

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

    uint64_t m_unk00;
    uint32_t m_unk08;
    uint32_t m_uiSize;
    uint32_t m_uiFreeCount;
    uint32_t m_uiFreeOffset;
    Entry* m_pSentinel;
    uint64_t m_unk20;
    Entry* m_pEntries;

    const Entry* FindEntry(const Key& arKey, unsigned int auiHash) const
    {
        if (!m_pEntries)
        {
            return 0;
        }
        const Entry* pEntry = &m_pEntries[static_cast<uint64_t>(auiHash) & (m_uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
        {
            return 0;
        }
        const Entry* pFound = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != m_pSentinel);
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arOutValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        const Entry* pFound = FindEntry(arKey, uiHash);
        if (pFound)
        {
            arOutValue = pFound->value;
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue
{
public:
    BSTHashMap<BSFixedString, PipboyValue*> m_Members;

    PipboyValue* GetMember(const BSFixedString& arName) const
    {
        PipboyValue* pResult = 0;
        m_Members.GetAt(arName, pResult);
        return pResult;
    }
};

class PipboyStatusData
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80, m_unk88, m_unk90, m_unk98;
    uint64_t m_unkA0, m_unkA8, m_unkB0, m_unkB8;
    uint64_t m_unkC0, m_unkC8;
    PipboyObject& rStatusObject;

    bool IsDataAvailable() const;
};

// src: PC_PDB_2019 0x140c45490
bool PipboyStatusData::IsDataAvailable() const
{
    PipboyPrimitiveValue<bool>* pUnavailable =
        static_cast<PipboyPrimitiveValue<bool>*>(rStatusObject.GetMember(PipboyStatusData_IsDataUnavailableKeySC));
    return !pUnavailable->m_Value;
}
}   // namespace ns_PipboyStatusData_IsDataAvailable

// @f4 0x140c45530  game/interface/PipboyStatusData.cpp:124
namespace ns_PipboyStatusData_IsReadOnly {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    uint64_t HashKey() const { return reinterpret_cast<uint64_t>(data); }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed);
}

template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Key& key) const
    {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.HashKey(), 0);
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};


template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    const T& GetValue() const { return value; }

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key);

    bool GetMember(const BSFixedString& key, PipboyValue*& value) const { return members.GetAt(key, value); }

private:
    BSTHashMap<BSFixedString, PipboyValue*> members;
};

extern "C" const BSFixedString PipboyStatusData_IsDataUnavailableKeySC; // IsDataUnavailable
extern "C" const BSFixedString PipboyStatusData_IsPlayerDeadKeySC; // IsPlayerDead
extern "C" const BSFixedString PipboyStatusData_IsMenuOpenKeySC; // IsMenuOpen
extern "C" const BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC; // IsPipboyNotEquipped
extern "C" const BSFixedString PipboyStatusData_IsInAnimationKeySC; // IsInAnimation
extern "C" const BSFixedString PipboyStatusData_IsInVatsKeySC; // IsInVats
extern "C" const BSFixedString PipboyStatusData_IsInVatsPlaybackKeySC; // IsInVatsPlayback
extern "C" const BSFixedString PipboyStatusData_IsInAutoVanityKeySC; // IsInAutoVanity
extern "C" const BSFixedString PipboyStatusData_IsPlayerPipboyLockedSC; // IsPlayerPipboyLocked
extern "C" const BSFixedString PipboyStatusData_IsPlayerMovementLockedSC; // IsPlayerMovementLocked

class PipboyStatusData {
public:
    bool IsReadOnly() const;

private:
    unsigned char statusState[0xd0];
    PipboyObject* status;
};

// src: PC_PDB_2019 0x140c45530
bool PipboyStatusData::IsReadOnly() const
{
    PipboyValue* flag = nullptr;
    status->GetMember(PipboyStatusData_IsDataUnavailableKeySC, flag);
    return static_cast<const PipboyPrimitiveValue<bool>*>(flag)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerDeadKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsMenuOpenKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPipboyNotEquippedKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInAnimationKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInVatsKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInVatsPlaybackKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInAutoVanityKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerPipboyLockedSC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerMovementLockedSC)->GetValue();
}
}   // namespace ns_PipboyStatusData_IsReadOnly

// @f4 0x140c456e0  game/interface/PipboyStatusData.cpp:197
namespace ns_PipboyStatusData_ProcessEvent_PlayerLifeStateChanged {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown_MemberMap MemberMap;
};

class PipboyArray;

// An actor's life state.  src: PC_PDB_2019 (ACTOR_LIFE_STATE); value names: modding community
enum ACTOR_LIFE_STATE {
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2
};

namespace PlayerLifeStateChanged {

// Sent when the player's life state changes.  src: PC_PDB_2019 (PlayerLifeStateChanged::Event)
struct Event {
    ACTOR_LIFE_STATE eLifeState;
};

}

namespace PlayerInDialogueChanged {
struct Event;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {
struct Event;
}
namespace VATSEvents {
struct ModeChange;
}


// PipboyStatusData::IsPlayerDeadKeySC.
extern const BSFixedString PipboyStatusData_IsPlayerDeadKeySC;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerLifeStateChanged::Event& arEvent, BSTEventSource<PlayerLifeStateChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Marks the player dead in the status data once the player is dying or dead.
// src: PC_PDB_2019 0x140c456e0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const PlayerLifeStateChanged::Event& arEvent, BSTEventSource<PlayerLifeStateChanged::Event>*)
{
    if (arEvent.eLifeState == ACTOR_LIFE_STATE_DYING || arEvent.eLifeState == ACTOR_LIFE_STATE_DEAD) {
        *rStatusObject.GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerDeadKeySC) = true;
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_PlayerLifeStateChanged

// @f4 0x140c457a0  game/interface/PipboyStatusData.cpp:212
namespace ns_PipboyStatusData_ProcessEvent_PlayerInDialogueChanged {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown_MemberMap MemberMap;
};

class PipboyArray;

namespace PlayerLifeStateChanged {
struct Event;
}

namespace PlayerInDialogueChanged {

// src: PC_PDB_2019 (PlayerInDialogueChanged::Event)
struct Event {
    bool bIsPlayerInDialogue;
};

}
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {
struct Event;
}
namespace VATSEvents {
struct ModeChange;
}


// PipboyStatusData::IsPlayerInDialogueKeySC.
extern const BSFixedString PipboyStatusData_IsPlayerInDialogueKeySC;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerInDialogueChanged::Event& arEvent, BSTEventSource<PlayerInDialogueChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Copies whether the player is in dialogue into the status data.
// src: PC_PDB_2019 0x140c457a0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const PlayerInDialogueChanged::Event& arEvent, BSTEventSource<PlayerInDialogueChanged::Event>*)
{
    *rStatusObject.GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerInDialogueKeySC) = arEvent.bIsPlayerInDialogue;
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_PlayerInDialogueChanged

// @f4 0x140c45850  game/interface/PipboyStatusData.cpp:222
namespace ns_PipboyStatusData_ProcessEvent_MenuOpenCloseEvent {
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" void* PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(void* self, void* key);
extern "C" void PipboyStatusData_UpdateMenuOpened(void* self);
extern "C" void* PipboyStatusData_IsInVatsKeySC;

struct PipboyStatusData {
    uint8_t unk00[0x28];
    void* pPendingRegistersA_pBuffer;
};

struct MenuOpenCloseEvent {
    void* MenuName;
    uint8_t bOpening;
};

extern "C" int PipboyStatusData_ProcessEvent_MenuOpenCloseEvent(PipboyStatusData* self, MenuOpenCloseEvent* arEvent)
{
    void* p = InterfaceStrings_QVATSMenu();
    void* v = *reinterpret_cast<void**>(p);
    if (arEvent->MenuName == v) {
        uint8_t b = arEvent->bOpening;
        void* obj = PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(self->pPendingRegistersA_pBuffer, &PipboyStatusData_IsInVatsKeySC);
        if (*(reinterpret_cast<uint8_t*>(obj) + 0x18) != b) {
            void** vt = *reinterpret_cast<void***>(obj);
            *(reinterpret_cast<uint8_t*>(obj) + 0x18) = b;
            reinterpret_cast<void(*)(void*)>(vt[5])(obj);
        }
    }
    PipboyStatusData_UpdateMenuOpened(reinterpret_cast<uint8_t*>(self) - 0xa8);
    return Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_MenuOpenCloseEvent

// @f4 0x140c458c0  game/interface/PipboyStatusData.cpp:257
namespace ns_PipboyStatusData_ProcessEvent_BGSInventoryListEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The biped slots; the value names are not known.  src: PC_PDB_2019 (BIPED_OBJECT)
enum BIPED_OBJECT {
    BIPED_OBJECT_0 = 0
};

// The biped slots of a form.  src: PC_PDB_2019 (BGSBipedObjectForm); the virtual function names are not known
class BGSBipedObjectForm {
public:
    virtual ~BGSBipedObjectForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool FillsBipedSlot(BIPED_OBJECT aeSlot);
};


// An object with bounds; only the form part is modelled, and the armor's biped slots at 0x1e0.
// src: PC_PDB_2019 (TESBoundObject, TESObjectARMO)
class TESBoundObject : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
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
    BGSBipedObjectForm bipedObjectForm;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    // GetPipboyObject.  src: PC_PDB_2019 0x1403f5f30
    BIPED_OBJECT TESObjectREFR_GetPipboyObject();
};

// The player.
extern TESObjectREFR* pPlayer_2;

// The form of the equipped pip-boy.
extern TESForm* PipboyDusty_pForm;

// A handle to a reference.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>)
struct Unknown_Handle {
    uint32_t iHandle;
};

namespace BGSInventoryListEvent {

// What changed in an inventory list; the value names are not known.  src: PC_PDB_2019 (BGSInventoryListEvent::Type)
enum Type : uint16_t {
    Type_2 = 2,
    Type_3 = 3,
    Type_4 = 4
};

// Sent when an inventory list changes.  src: PC_PDB_2019 (BGSInventoryListEvent::Event)
struct Event {
    Type ChangeType;
    Unknown_Handle hOwner;
    TESBoundObject* pObjAffected;
    uint32_t uiCount;
    uint32_t uiStackId;
};

}

namespace PlayerLifeStateChanged {
struct Event;
}
namespace PlayerInDialogueChanged {
struct Event;
}
class MenuOpenCloseEvent;


// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData); only the sinks up to this one are modelled
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*);

private:
    void UpdatePipboyNotEquipped();  // src: PC_PDB_2019 0x140c45c30
};

// Updates the pip-boy-not-equipped status when the inventory list changes (type 4), or when another armor
// that uses the player's pip-boy slot is added or removed (types 2 and 3).
// src: PC_PDB_2019 0x140c458c0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*)
{
    if (arEvent.ChangeType == BGSInventoryListEvent::Type_4) {
        UpdatePipboyNotEquipped();
    } else if (arEvent.ChangeType == BGSInventoryListEvent::Type_2 || arEvent.ChangeType == BGSInventoryListEvent::Type_3) {
        TESBoundObject* pObject = arEvent.pObjAffected;
        BIPED_OBJECT eSlot = pPlayer_2->TESObjectREFR_GetPipboyObject();
        if (pObject->cFormType == 0x1d && pObject->bipedObjectForm.FillsBipedSlot(eSlot) && pObject->iFormID != PipboyDusty_pForm->iFormID) {
            UpdatePipboyNotEquipped();
        }
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_BGSInventoryListEvent

// @f4 0x140c45950  game/interface/PipboyStatusData.cpp:275
namespace ns_PipboyStatusData_ProcessEvent_LoadingStatusChanged {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    template <class T>
    void SetPrimitiveMember(const BSFixedString& arName, T aValue)
    {
        *GetPrimitiveMember<T>(arName) = aValue;
    }

    Unknown_MemberMap MemberMap;
};

class PipboyArray;

namespace PlayerLifeStateChanged {
struct Event;
}

namespace PlayerInDialogueChanged {
struct Event;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {

// src: PC_PDB_2019 (LoadingStatusChanged::Event)
struct Event {
    bool bisLoading;
};

}
namespace VATSEvents {
struct ModeChange;
}


// PipboyStatusData::IsLoadingKeySC.
extern const BSFixedString PipboyStatusData_IsLoadingKeySC;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const LoadingStatusChanged::Event& arEvent, BSTEventSource<LoadingStatusChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Copies whether the game is loading into the status data.
// src: PC_PDB_2019 0x140c45950
BSEventNotifyControl PipboyStatusData::ProcessEvent(const LoadingStatusChanged::Event& arEvent, BSTEventSource<LoadingStatusChanged::Event>*)
{
    rStatusObject.SetPrimitiveMember<bool>(PipboyStatusData_IsLoadingKeySC, arEvent.bisLoading);
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_LoadingStatusChanged

// @f4 0x140c45a00  game/interface/PipboyStatusData.cpp:284
void PipboyStatusData_UpdateInVatsPlayback(void* p);

int PipboyStatusData_ProcessEvent_VATSEvents(char* thisPtr)
{
    PipboyStatusData_UpdateInVatsPlayback(thisPtr - 0xc0);
    return 0;
}

// @f4 0x140c45a20  game/interface/PipboyStatusData.cpp:241
namespace ns_PipboyStatusData_ProcessEvent_UserEventEnabledEvent {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct LocalBSFixedString
{
    const char* data;
};

extern LocalBSFixedString PipboyStatusData_IsPlayerMovementLockedSC;
extern LocalBSFixedString PipboyStatusData_IsPlayerPipboyLockedSC;

class PipboyValue
{
public:
    virtual void Slot00();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty();        // 0x28

    char pad08[0x18 - 0x8];
};

class PipboyBool : public PipboyValue
{
public:
    PipboyBool& operator=(bool newValue)
    {
        if (value != newValue)
        {
            value = newValue;
            SetDirty();
        }
        return *this;
    }

    bool value;                     // 0x18
};

struct MemberEntry
{
    const char* key;                        // 0x00
    PipboyValue* value;           // 0x08
    MemberEntry* next;            // 0x10: null when the slot is empty
};

struct PipboyObject
{
    MemberEntry* FindEntry(const LocalBSFixedString& name) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
        MemberEntry* result = 0;
        if (entries)
        {
            MemberEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == name.data)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    PipboyValue* GetMember(const LocalBSFixedString& name) const
    {
        PipboyValue* result = 0;
        MemberEntry* entry = FindEntry(name);
        if (entry)
            result = entry->value;
        return result;
    }

    char pad00[0x18];
    uint64_t pad18;
    uint32_t pad20;
    uint32_t capacity;                      // 0x24
    uint32_t free;                          // 0x28
    uint32_t good;                          // 0x2c
    MemberEntry* sentinel;        // 0x30
    uint64_t allocatorPad;                  // 0x38
    MemberEntry* entries;         // 0x40
};


// src: RTTI (class name; event sink at virtual slot 1)
class PipboyStatusData
{
public:
    int ProcessEvent(const UserEventEnabledEvent& event);

    void* vtable;                           // 0x00
    PipboyObject* object;         // 0x08
};

// Mirrors the two status flags of the event into the Pipboy data object.
int PipboyStatusData::ProcessEvent(const UserEventEnabledEvent& arEvent)
{
    uint32_t flags = arEvent.iNewUserEventFlag;
    *static_cast<PipboyBool*>(object->GetMember(PipboyStatusData_IsPlayerMovementLockedSC)) = (~flags & 1) != 0;
    flags = arEvent.iNewUserEventFlag;
    *static_cast<PipboyBool*>(object->GetMember(PipboyStatusData_IsPlayerPipboyLockedSC)) = (~(flags >> 8) & 1) != 0;
    return Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_UserEventEnabledEvent

// @f4 0x140c45b70  game/interface/PipboyStatusData.cpp:233
namespace ns_PipboyStatusData_UpdateMenuOpened {
// src: PC_PDB_2019 0x140c45b70

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x10];
    PipboyMemberMap Members;   // +0x18
};

class UI
{
public:
    char pad000[0x1f8];
    unsigned int uiMenuMode;   // +0x1f8
};

extern "C" UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" BSFixedString PipboyStatusData_IsMenuOpenKeySC;   // status member name


class PipboyStatusData : public PipboyDataGroup
{
public:
    void UpdateMenuOpened();

    char pad98[0xd0 - 0x98];
    PipboyObject& rStatusObject;   // +0xd0
};

void PipboyStatusData::UpdateMenuOpened()
{
    const bool bMenuOpened = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode > 0;
    PipboyPrimitiveValue<bool>* pValue = rStatusObject.GetPrimitiveMember<bool>(PipboyStatusData_IsMenuOpenKeySC);
    if (pValue->Value != bMenuOpened) {
        pValue->Value = bMenuOpened;
        pValue->SetDirty();
    }
}
}   // namespace ns_PipboyStatusData_UpdateMenuOpened

// @f4 0x140c45c30  game/interface/PipboyStatusData.cpp:297
namespace ns_PipboyStatusData_UpdatePipboyNotEquipped {


class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

private:
    class TESBoundObject* object;
    class Stack* stacks;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

class BGSInventoryList {
public:
    unsigned char inventoryEventState[0x58];
    BSTArray<BGSInventoryItem> inventory;
    unsigned char inventoryState[8];
    BSReadWriteLock inventoryLock;
};

class PlayerCharacter {
public:
    unsigned char referenceState[0xf8];
    BGSInventoryList* inventoryList;
};
extern "C" PlayerCharacter* pPlayer_2;

enum BIPED_OBJECT : int;
class PipboyStatusData;
struct FindPipboy {
    PipboyStatusData* status;
    const BIPED_OBJECT& slot;
    bool& found;
};
struct VisitPipboyContainer {
    BGSInventoryItem& scratchItem;
    const FindPipboy& findPipboy;
};
extern "C" BIPED_OBJECT TESObjectREFR_GetPipboyObject(const PlayerCharacter* player);
extern "C" TESContainer* TESObjectREFR_HasContainer(PlayerCharacter* player);
extern "C" bool BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(const BSTArray<BGSInventoryItem>* items, const FindPipboy& findPipboy);
extern "C" bool TESContainer_ForEachContainerObject_lambda_95757d19(const TESContainer* container, const VisitPipboyContainer& visitor);

class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    uintptr_t HashKey() const { return reinterpret_cast<uintptr_t>(data); }

private:
    const char* data;
};
extern "C" const BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC;
namespace BSCRC32 { void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed); }

template <class Key, class Value> class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Key& key) const
    {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.HashKey(), 0);
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

private:
    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

namespace Json { class Value; }

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value& value) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);
    virtual bool IsContainer() const;
    virtual void MarkDirty();

private:
    unsigned uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            MarkDirty();
        }
    }

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T> void GetPrimitiveMember(const BSFixedString& key, PipboyPrimitiveValue<T>*& member)
    {
        const auto* entry = memberMap.Find(key);
        if (entry)
            member = static_cast<PipboyPrimitiveValue<T>*>(entry->value);
    }

private:
    BSTHashMap<BSFixedString, PipboyValue*> memberMap;
};

class PipboyStatusData {
    void UpdatePipboyNotEquipped();

    unsigned char statusState[0xd0];
    PipboyObject* status;
};

// src: PC_PDB_2019 0x140c45c30
void PipboyStatusData::UpdatePipboyNotEquipped()
{
    bool bpipboyFound = false;
    if (pPlayer_2) {
        const BIPED_OBJECT pipboyObject = TESObjectREFR_GetPipboyObject(pPlayer_2);
        const FindPipboy findPipboy = { this, pipboyObject, bpipboyFound };
        PlayerCharacter* player = pPlayer_2;
        if (BGSInventoryList* list = player->inventoryList) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(list->inventoryLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(&list->inventory, findPipboy);
        } else if (TESContainer* container = TESObjectREFR_HasContainer(player)) {
            const VisitPipboyContainer visitor = { BGSInventoryItem::GetScratchItem(), findPipboy };
            TESContainer_ForEachContainerObject_lambda_95757d19(container, visitor);
        }
    }
    PipboyPrimitiveValue<bool>* notEquipped = nullptr;
    status->GetPrimitiveMember(PipboyStatusData_IsPipboyNotEquippedKeySC, notEquipped);
    const bool newValue = !bpipboyFound;
    notEquipped->SetValue(newValue);
}
}   // namespace ns_PipboyStatusData_UpdatePipboyNotEquipped

// @f4 0x140c45d80  game/interface/PipboyStatusData.cpp:291
namespace ns_PipboyStatusData_UpdateInVatsPlayback {
namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSFixedString
{
    uint64_t data;

    inline bool operator==(const BSFixedString& arOther) const
    {
        return data == arOther.data;
    }
};

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void NotifyChanged();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    uint64_t unk08;
    uint64_t unk10;
    T value;

    inline void SetValue(T aValue)
    {
        if (value != aValue)
        {
            value = aValue;
            NotifyChanged();
        }
    }
};

struct PipboyMemberEntry
{
    BSFixedString key;
    PipboyValue* value;
    PipboyMemberEntry* pNext;
};

struct PipboyMemberTable
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    PipboyMemberEntry* pSentinel;
    uint64_t unk20;
    PipboyMemberEntry* pEntries;

    inline PipboyMemberEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.data, 0);
        PipboyMemberEntry* pFound = 0;
        if (pEntries)
        {
            PipboyMemberEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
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

    inline bool Find(const BSFixedString& arKey, PipboyValue*& arpValue) const
    {
        PipboyMemberEntry* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arpValue = pEntry->value;
            return true;
        }
        return false;
    }
};

class PipboyObject
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pParentValue;
    PipboyMemberTable memberMap;

    template <class T>
    inline void SetMemberValue(const BSFixedString& arKey, const T& arValue)
    {
        PipboyValue* pVal = 0;
        memberMap.Find(arKey, pVal);
        static_cast<PipboyPrimitiveValue<T>*>(pVal)->SetValue(arValue);
    }
};


extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern BSFixedString PipboyStatusData_IsInVatsPlaybackKeySC;

class PipboyDataGroup
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t pPendingUnregistersA_pBuffer; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t PipboyDataMutex_CriticalSection_DebugInfo; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t PipboyDataMutex_CriticalSection_SpinCount; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8;
    uint64_t unkC0; uint64_t unkC8;
};

class PipboyArray;
class PipboyStatusData : public PipboyDataGroup
{
public:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;

private:
    void UpdateInVatsPlayback();
};

// src: PC_PDB_2019 0x140c45d80
void PipboyStatusData::UpdateInVatsPlayback()
{
    rStatusObject.SetMemberValue<bool>(PipboyStatusData_IsInVatsPlaybackKeySC, BSTSingletonSDMBase_pinstanceS_VATS->eMode != 0);
}
}   // namespace ns_PipboyStatusData_UpdateInVatsPlayback

// @f4 0x140c45e40  game/interface/PipboyStatusData.cpp:322
namespace ns_PipboyStatusData_IsObjectPipboy {
class PipboyStatusData;
struct Player;

struct BGSBipedObjectForm {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual uint8_t FillsBipedSlot(uint32_t value);
};

struct Object {
    uint8_t unk00[0x14];
    uint32_t value;
    uint8_t ClearDataComponent[2];
    uint8_t type;
    uint8_t unk1b[0x1c5];
    BGSBipedObjectForm subObject;
};

struct GlobalThing {
    uint8_t unk00[0x14];
    uint32_t value;
};

extern Player* pPlayer_2;
extern GlobalThing* PipboyDusty_pForm;

uint32_t TESObjectREFR_GetPipboyObject(void* arg);

uint8_t PipboyStatusData_IsObjectPipboy(const PipboyStatusData* arg, Object* arObject)
{
    uint32_t kind = TESObjectREFR_GetPipboyObject(pPlayer_2);

    if (arObject->type != 0x1d)
        return 0;
    if (!arObject->subObject.FillsBipedSlot(kind))
        return 0;

    return arObject->value != PipboyDusty_pForm->value;
}
}   // namespace ns_PipboyStatusData_IsObjectPipboy

// @f4 0x140c45ea0  game/interface/PipboyStatusData.cpp:331
namespace ns_PipboyStatusData_IsObjectPipboy_BIPED_OBJECT {
class PipboyStatusData;
struct BGSBipedObjectForm
{
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual bool FillsBipedSlot(int value);
};

struct Object
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
    uint8_t ClearDataComponent[2];
    uint8_t unknown01a;
    uint8_t unknown01b[0x1c5];
    BGSBipedObjectForm unknown1e0;
};

struct GlobalData
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

extern GlobalData* PipboyDusty_pForm;

uint8_t PipboyStatusData_IsObjectPipboy_BIPED_OBJECT(const PipboyStatusData* context, Object* arObject, int pipboyObject)
{
    if (arObject->unknown01a != 0x1d)
        return false;
    if (!arObject->unknown1e0.FillsBipedSlot(pipboyObject))
        return false;
    return arObject->unknown014 != PipboyDusty_pForm->unknown014;
}
}   // namespace ns_PipboyStatusData_IsObjectPipboy_BIPED_OBJECT

// @f4 0x140c45ef0  game/interface/PipboyStatusData.cpp:357
namespace ns_PipboyStatusData_IsInAnimation {


template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class BGSSynchronizedAnimationManager {
public:
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR> aRef) const;
};

class PlayerCharacter {
public:
    bool GetUnderAIControl();

    // src: CommonLibF4 Actor.h, Actor::BOOL_FLAGS and ActorState::interactingState
    bool IsGettingOnOffMount() const { return (uiFlags & (1u << 3)) != 0; }
    enum INTERACTING_STATE : unsigned int { kNotInteracting, kWaitingToInteract, kInteracting, kWaitingToStopInteracting };

    char pad000[0x134];
    unsigned int : 18;
    INTERACTING_STATE interactingState : 2;
    char pad138[0x43C - 0x138];
    unsigned int uiFlags;
};

class PipboyManager {
public:
    // src: CommonLibF4 PipboyManager.h
    char pad000[0x1A8];
    int loweringReason;
    char pad1AC[0x1C6 - 0x1AC];
    bool pipboyOpening;
    bool pipboyClosing;
};

extern NiPointer<PlayerCharacter> pPlayer_2;
extern BSPointerHandle<TESObjectREFR> hPlayer_2;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

class PipboyStatusData {
    bool IsInAnimation() const;
};

// src: PC_PDB_2019 0x140c45ef0
bool PipboyStatusData::IsInAnimation() const
{
    if (!pPlayer_2) {
        return false;
    }
    if (pPlayer_2->IsGettingOnOffMount()
            || BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->IsReferenceInSynchronizedScene(hPlayer_2)
            || pPlayer_2->GetUnderAIControl()
            || pPlayer_2->interactingState == PlayerCharacter::kWaitingToInteract
            || pPlayer_2->interactingState == PlayerCharacter::kWaitingToStopInteracting
            || BSTSingletonSDMBase_pinstanceS_PipboyManager->pipboyOpening || BSTSingletonSDMBase_pinstanceS_PipboyManager->pipboyClosing || BSTSingletonSDMBase_pinstanceS_PipboyManager->loweringReason != 0) {
        return true;
    }
    return false;
}
}   // namespace ns_PipboyStatusData_IsInAnimation

// @f4 0x140c45fe0  game/interface/PipboyStatusData.cpp:304
namespace ns_PipboyStatusData_lambda_bf5eea74_operator_call {
extern char* PipboyDusty_pForm;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatusData_lambda_bf5eea74_operator_call(char* self, char* arItem)
{
    char* value1 = *reinterpret_cast<char**>(arItem);
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    uint8_t value3 = *((value1 + 0x1A));
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value2);
    if (value3 == 0x1D) {
        char* value5 = *reinterpret_cast<char**>((value1 + 0x1E0));
        uint8_t result6 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>((value1 + 0x1E0)))[7]((value1 + 0x1E0), value4);
        if (result6 != 0) {
            char* value7 = PipboyDusty_pForm;
            uint32_t value8 = *reinterpret_cast<uint32_t*>((value7 + 0x14));
            uint32_t value9 = *reinterpret_cast<uint32_t*>((value1 + 0x14));
            if (value9 != value8) {
                char* value10 = *reinterpret_cast<char**>((self + 0x10));
                *value10 = 1;
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyStatusData_lambda_bf5eea74_operator_call

// @f4 0x140c46060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatusData_lambda_565ac508_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_565ac508_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_565ac508_operator_call

// @f4 0x140c460e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatusData_lambda_696ff3c3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_696ff3c3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_696ff3c3_operator_call

// @f4 0x140c46160  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatusData_lambda_996e1f85_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_996e1f85_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_996e1f85_operator_call

// @f4 0x140c461e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatusData_lambda_36f178c1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_36f178c1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_36f178c1_operator_call

// @f4 0x140c46260  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatusData_lambda_04328f16_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_04328f16_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_04328f16_operator_call

// @f4 0x140c462d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_a8deb537_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_a8deb537_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatusData_lambda_a8deb537_operator_call

// @f4 0x140c46320  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_a8deb537_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_a8deb537_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatusData_lambda_a8deb537_helper_func_cdecl

// @f4 0x140c46380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_12a18adb_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatusData_lambda_12a18adb_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_12a18adb_operator_call

// @f4 0x140c463a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_12a18adb_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatusData_lambda_12a18adb_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_12a18adb_helper_func_cdecl

// @f4 0x140c463d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_604bea3b_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatusData_lambda_604bea3b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_604bea3b_operator_call

// @f4 0x140c463f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_604bea3b_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatusData_lambda_604bea3b_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_604bea3b_helper_func_cdecl

// @f4 0x140c46440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_e10f84fe_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: PDB 1.10.155 - BSResource::Entry ref-count control word
struct ResourceEntryCtrl {
    volatile unsigned int Value;  // offset 0x0c in ResourceEntry
};

// src: PDB 1.10.155 - BSResource::Entry<...>
struct ResourceEntry {
    char pad0[0x0c];
    ResourceEntryCtrl Ctrl;
};

// src: PDB 1.10.155 - BSResource::EntryDBBase<...>::ForceLoadEntry
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* dbBase, ResourceEntry* entry);

// src: PDB 1.10.155 - <lambda_e10f84fe9d4a90297b44bf737a28d2ec>::operator()
char PipboyStatusData_lambda_e10f84fe_operator_call(void* aHandle, ResourceEntry** a2)
{
    ResourceEntry* entry = *a2;
    unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace ns_PipboyStatusData_lambda_e10f84fe_operator_call

// @f4 0x140c46490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_e10f84fe_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_e10f84fe_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatusData_lambda_e10f84fe_helper_func_cdecl

// @f4 0x140c46510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_6e70976e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatusData_lambda_6e70976e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_6e70976e_operator_call

// @f4 0x140c46530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatusData_lambda_6e70976e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatusData_lambda_6e70976e_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_6e70976e_helper_func_cdecl

// @f4 0x140c46580  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_PipboyStatusData_lambda_95757d19_operator_call {
// Interface embedded in the form at +0x1E0; slot 7 tests a count against it.
struct BGSBipedObjectForm
{
	virtual void Unk00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk05();
	virtual void Unk06();
	virtual bool AcceptsCount(uint32_t a_count);
};

struct Form
{
	uint8_t  unk000[0x14];
	uint32_t formID;    // 014
	uint8_t  unk018[0x2];
	uint8_t  formType;  // 01A
	uint8_t  unk01B[0x1E0 - 0x1B];
	BGSBipedObjectForm tester; // 1E0
};

extern Form* PipboyDusty_pForm;

struct CountExtra
{
	uint8_t  unk00[0x20];
	uint32_t count;  // 20
};

struct InventoryEntry
{
	uint32_t count;  // 00
	Form*    object; // 08
};

struct CurrentItem
{
	void Set(uint32_t a_count, Form* a_object)
	{
		object = a_object;
		if (extra)
			extra->count = a_count < 1 ? 1 : a_count;
	}

	Form*       object;  // 00
	CountExtra* extra;   // 08
};

struct SearchState
{
	void*     unk00;          // 00
	uint32_t* requiredCount;  // 08
	bool*     found;          // 10
};

struct FindItemFunctor
{
	uint32_t operator()(InventoryEntry* a_entry);

	CurrentItem* current;  // 00
	SearchState* state;    // 08
};

uint32_t FindItemFunctor::operator()(InventoryEntry* a_entry)
{
	uint32_t result = 1;
	if (a_entry) {
		current->Set(a_entry->count, a_entry->object);

		Form* form = current->object;
		SearchState* search = state;
		uint32_t required = *search->requiredCount;
		if (form->formType == 0x1D && form->tester.AcceptsCount(required) &&
			form->formID != PipboyDusty_pForm->formID) {
			*search->found = true;
			result = 0;
		}
	}
	return result;
}
}   // namespace ns_PipboyStatusData_lambda_95757d19_operator_call

// @f4 0x140c46630  game/interface/PipboyArray.h:158
namespace ns_PipboyArray_CreateElement_float {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	float f18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyPrimitiveValue_float_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, Result1*);

Result1* PipboyArray_CreateElement_float(unsigned __int64 auiArg0, float aValue)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	PipboyValue_ctor(r1, auiArg0);
	r1->pVtable = PipboyPrimitiveValue_float_vftable;
	r1->f18 = aValue;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace ns_PipboyArray_CreateElement_float

// @f4 0x140c466c0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74 {
// addr: 0x140c466c0
// src: Fallout4 PC_PDB_2019 0x140c466c0 BSTArray ForEach over inventory items

struct ActorValueOwner
{
    virtual void v00(); virtual void GetActorValue(); virtual void GetPermanentActorValue(); virtual void GetBaseActorValue();
    virtual void SetBaseActorValue(); virtual void ModBaseActorValue(); virtual void ModActorValue();
    virtual bool Check(unsigned int id);
};

struct Form
{
    char pad00[0x14];
    uint32_t formID;            // 0x14
    char pad18[2];
    uint8_t formType;           // 0x1a
    char pad1b[0x1e0 - 0x1b];
    ActorValueOwner owner;    // 0x1e0
};

struct Item
{
    Form* object;
    void* stack;
};

struct Singleton { char pad[0x14]; uint32_t formID; };
extern Singleton* PipboyDusty_pForm;

struct Functor
{
    void* pad0;
    const uint32_t* pID;        // 0x08
    bool* pFound;               // 0x10
    bool operator()(Item& item) const
    {
        Form* form = item.object;
        uint32_t id = *pID;
        if (form->formType == 0x1d && form->owner.Check(id) && form->formID != PipboyDusty_pForm->formID)
        {
            *pFound = true;
            return false;
        }
        return true;
    }
};

struct ItemArray
{
    Item* data;       // 0x00
    char pad08[8];
    uint32_t count;             // 0x10

    Item* begin() const { return count ? data : 0; }
    Item* end() const { return count ? data + count : 0; }
    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(const Functor& functor) const;
};

int ItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(const Functor& functor) const
{
    Item* it = count == 0 ? 0 : data;
    Item* last = count == 0 ? 0 : data + count;
    int r = 1;
    for (; it != last; ++it)
    {
        if (!functor(*it))
        {
            r = 0;
            break;
        }
    }
    return r;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74

// @f4 0x140c46780  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_bf5eea74 {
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

    void BGSInventoryList_ForEach_lambda_bf5eea74(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_bf5eea74(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_bf5eea74

// @f4 0x140c467d0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_95757d19 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The part of a holotape/terminal-like object that says whether it is available at a given rank.
class BGSBipedObjectForm
{
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot28();
    virtual void Slot30();
    virtual bool IsAvailable(uint32_t auiValue);
};

class TESBoundObject
{
public:
    uint8_t GetFormType() const { return cFormType; }
    uint32_t GetFormID() const { return iFormID; }

    uint8_t formHeader[0x14];
    uint32_t iFormID;
    uint8_t formFlags[2];
    uint8_t cFormType;
    uint8_t objectData[0x1c5];
    BGSBipedObjectForm kAvailability;
};

extern TESBoundObject* PipboyDusty_pForm;

struct ContainerObject
{
    uint32_t i;
    TESBoundObject* pObj;
};

// One stack of an inventory item.
struct Stack
{
    void SetCount(uint32_t auiCount) { uiCount = auiCount; }

    uint8_t stackHeader[0x20];
    uint32_t uiCount;
};

struct BGSInventoryItem
{
    void Set(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->SetCount(auiCount < 1 ? 1 : auiCount);
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

inline bool IsOtherAvailableObject(const TESBoundObject* apObject, uint32_t auiValue)
{
    return apObject->GetFormType() == 0x1d && const_cast<TESBoundObject*>(apObject)->kAvailability.IsAvailable(auiValue) &&
           apObject->GetFormID() != PipboyDusty_pForm->GetFormID();
}

// Stops at the first item that is available at the captured value and is not the excluded object.
struct FindAvailableItemFunctor
{
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        const TESBoundObject* pObject = arItem.pObject;
        if (IsOtherAvailableObject(pObject, *pValue))
        {
            *pFound = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    void* pOwner;
    uint32_t* pValue;
    bool* pFound;
};

// Turns each container entry into a temporary inventory item and hands it to the item functor.
struct ContainerObjectFunctor
{
    BSContainer::ForEachResult operator()(ContainerObject& arObject) const
    {
        pItem->Set(arObject.pObj, arObject.i);
        return (*pItemFunctor)(*pItem);
    }

    BGSInventoryItem* pItem;
    const FindAvailableItemFunctor* pItemFunctor;
};

class TESContainer
{
public:
    BSContainer::ForEachResult ForEachContainerObject(const ContainerObjectFunctor& arFunc);

    void* pComponentVtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// TESContainer::ForEachContainerObject for the functor above.
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerObjectFunctor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        BSContainer::ForEachResult eObjectResult = BSContainer::kContinue;
        if (pObject)
            eObjectResult = arFunc(*pObject);
        eResult = eObjectResult;
        if (eObjectResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_95757d19

// @f4 0x140c46998
namespace ns_PipboyStatusData_vector_deleting_dtor {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0x90];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c46998
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor

// @f4 0x140c469a4
namespace ns_PipboyStatusData_vector_deleting_dtor_2 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0x98];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469a4
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_2

// @f4 0x140c469b0
namespace ns_PipboyStatusData_vector_deleting_dtor_3 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0xa0];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469b0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_3

// @f4 0x140c469bc
namespace ns_PipboyStatusData_vector_deleting_dtor_4 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0xa8];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469bc
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_4

// @f4 0x140c469c8
namespace ns_PipboyStatusData_vector_deleting_dtor_5 {
// src: RTTI and constructor signature for PipboyDataGroup
struct PipboyValueChangedEvent;
namespace LoadingStatusChanged { struct Event; }

// src: reasoned partial layout of the primary group and preceding event sinks.
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    struct CriticalSection
    {
        void* debugInfo;
        long lockCount;
        long recursionCount;
        void* owningThread;
        void* lockSemaphore;
        uintptr_t spinCount;
    };

    CriticalSection lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> changes;
    const void* playerLifeStateChangedVtable;
    const void* playerInDialogueChangedVtable;
    const void* menuOpenCloseVtable;
    const void* inventoryListVtable;
};

// src: RTTI PipboyStatusData. Only the sink whose destructor is being
// adjusted needs a virtual destructor in this view of the base classes.
class PipboyStatusData : public PipboyDataGroup, public BSTEventSink<LoadingStatusChanged::Event>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_5

// @f4 0x140c469d4
namespace ns_PipboyStatusData_vector_deleting_dtor_6 {
// src: RTTI PipboyStatusData, secondary event sink
namespace VATSEvents {
    struct ModeChange;
}

// src: reasoned from the position of the secondary base.
// Only the extent of the preceding subobjects is known here.
class PipboyStatusPrimary
{
public:
    virtual ~PipboyStatusPrimary();

private:
    std::aligned_storage<0xC0 - sizeof(void*), 8>::type state;
};

class PipboyStatusData :
    public PipboyStatusPrimary,
    public BSTEventSink<VATSEvents::ModeChange>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData, deleting destructor for the event sink
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_6

// @f4 0x140c469e0
namespace ns_PipboyStatusData_vector_deleting_dtor_7 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0xc0];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469e0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_7

// @f4 0x140c469f0
namespace ns_PipboyStatusData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyStatusData;

void PipboyStatusData_dtor(PipboyStatusData* object);  // PipboyStatusData's destructor

// src: RTTI (slot 0 of PipboyStatusData's vtable, .?AVPipboyStatusData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatusData* object, unsigned int flags)
{
    PipboyStatusData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyStatusData_scalar_deleting_dtor

// @f4 0x142a93690  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData

// @f4 0x142a936c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyStatusData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a936d0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a93720  game/interface/PipboyStatusData.cpp:28
namespace ns_init_PipboyStatusData_IsDataUnavailableKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsDataUnavailableKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsDataUnavailableFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsDataUnavailableKeySC, "IsDataUnavailable");
    atexit_atonexit(atexit_PipboyStatusData_IsDataUnavailableKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsDataUnavailableKeySC

// @f4 0x142a93750  game/interface/PipboyStatusData.cpp:34
namespace ns_init_PipboyStatusData_IsInAnimationKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInAnimationKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInAnimationKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInAnimationFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInAnimationKeySC, "IsInAnimation");
    atexit_atonexit(atexit_PipboyStatusData_IsInAnimationKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsInAnimationKeySC

// @f4 0x142a93780  game/interface/PipboyStatusData.cpp:37
namespace ns_init_PipboyStatusData_IsInAutoVanityKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInAutoVanityKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInAutoVanityKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInAutoVanityFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInAutoVanityKeySC, "IsInAutoVanity");
    atexit_atonexit(atexit_PipboyStatusData_IsInAutoVanityKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsInAutoVanityKeySC

// @f4 0x142a937b0  game/interface/PipboyStatusData.cpp:35
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInVatsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInVatsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInVatsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInVatsKeySC, "IsInVats");
    atexit_atonexit(atexit_PipboyStatusData_IsInVatsKeySC);
}

// @f4 0x142a937e0  game/interface/PipboyStatusData.cpp:36
namespace ns_init_PipboyStatusData_IsInVatsPlaybackKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInVatsPlaybackKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInVatsPlaybackKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInVatsPlaybackFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInVatsPlaybackKeySC, "IsInVatsPlayback");
    atexit_atonexit(atexit_PipboyStatusData_IsInVatsPlaybackKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsInVatsPlaybackKeySC

// @f4 0x142a93810  game/interface/PipboyStatusData.cpp:29
namespace ns_init_PipboyStatusData_IsLoadingKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsLoadingKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsLoadingKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsLoadingFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsLoadingKeySC, "IsLoading");
    atexit_atonexit(atexit_PipboyStatusData_IsLoadingKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsLoadingKeySC

// @f4 0x142a93840  game/interface/PipboyStatusData.cpp:32
namespace ns_init_PipboyStatusData_IsMenuOpenKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsMenuOpenKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsMenuOpenKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsMenuOpenFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsMenuOpenKeySC, "IsMenuOpen");
    atexit_atonexit(atexit_PipboyStatusData_IsMenuOpenKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsMenuOpenKeySC

// @f4 0x142a93870  game/interface/PipboyStatusData.cpp:33
namespace ns_init_PipboyStatusData_IsPipboyNotEquippedKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPipboyNotEquippedKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPipboyNotEquippedFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPipboyNotEquippedKeySC, "IsPipboyNotEquipped");
    atexit_atonexit(atexit_PipboyStatusData_IsPipboyNotEquippedKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsPipboyNotEquippedKeySC

// @f4 0x142a938a0  game/interface/PipboyStatusData.cpp:30
namespace ns_init_PipboyStatusData_IsPlayerDeadKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPlayerDeadKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPlayerDeadKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerDeadFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerDeadKeySC, "IsPlayerDead");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerDeadKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerDeadKeySC

// @f4 0x142a938d0  game/interface/PipboyStatusData.cpp:31
namespace ns_init_PipboyStatusData_IsPlayerInDialogueKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPlayerInDialogueKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPlayerInDialogueKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerInDialogueFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerInDialogueKeySC, "IsPlayerInDialogue");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerInDialogueKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerInDialogueKeySC

// @f4 0x142a93900  game/interface/PipboyStatusData.cpp:38
namespace ns_init_PipboyStatusData_IsPlayerMovementLockedSC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPlayerMovementLockedSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPlayerMovementLockedSC();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerMovementLockedFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerMovementLockedSC, "IsPlayerMovementLocked");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerMovementLockedSC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerMovementLockedSC

// @f4 0x142a93930  game/interface/PipboyStatusData.cpp:39
namespace ns_init_PipboyStatusData_IsPlayerPipboyLockedSC {

extern FixedString PipboyStatusData_IsPlayerPipboyLockedSC;
void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_PipboyStatusData_IsPlayerPipboyLockedSC();
int atexit_atonexit(void (*cleanup)());

void init_PipboyStatusData_IsPlayerPipboyLockedSC()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerPipboyLockedSC, "IsPlayerPipboyLocked");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerPipboyLockedSC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerPipboyLockedSC

// @f4 0x142a939b0  game/interface/PipboyStatusData.cpp:43
namespace ns_init_PipboyStatusData_MinigameFormIdArrayKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_MinigameFormIdArrayKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_MinigameFormIdArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMinigameFormIdsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_MinigameFormIdArrayKeySC, "MinigameFormIds");
    atexit_atonexit(atexit_PipboyStatusData_MinigameFormIdArrayKeySC);
}
}   // namespace ns_init_PipboyStatusData_MinigameFormIdArrayKeySC

// @f4 0x142a939e0  game/interface/PipboyStatusData.cpp:41
namespace ns_init_PipboyStatusData_PipboyEffectColorKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_PipboyEffectColorKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_PipboyEffectColorKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEffectColorFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_PipboyEffectColorKeySC, "EffectColor");
    atexit_atonexit(atexit_PipboyStatusData_PipboyEffectColorKeySC);
}
}   // namespace ns_init_PipboyStatusData_PipboyEffectColorKeySC

// @f4 0x142a93a10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyStatusData {
extern float DEG_1_PipboyStatusData;
extern float real_41700000;
extern float DEG_15_PipboyStatusData;

void init_DEG_15_PipboyStatusData()
{
	DEG_15_PipboyStatusData = real_41700000 * DEG_1_PipboyStatusData;
}
}   // namespace ns_init_DEG_15_PipboyStatusData

// @f4 0x142a93a30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyStatusData {
extern float DEG_TO_RAD_PipboyStatusData;
extern float DEG_1_PipboyStatusData;

void init_DEG_1_PipboyStatusData()
{
    DEG_1_PipboyStatusData = DEG_TO_RAD_PipboyStatusData;
}
}   // namespace ns_init_DEG_1_PipboyStatusData

// @f4 0x142a93a50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyStatusData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatusData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyStatusData, 0);
}

// @f4 0x142a93a60  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatusData {
extern float fHk2BSScaleSC_PipboyStatusData;
extern float fBS2HkScaleSC_PipboyStatusData;

float init_bhkConvert_fBS2HkScaleSC_PipboyStatusData()
{
    fBS2HkScaleSC_PipboyStatusData = 1.0f / fHk2BSScaleSC_PipboyStatusData;
    return 1.0f / fHk2BSScaleSC_PipboyStatusData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatusData

// @f4 0x142a93a80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatusData {
extern float DEG_15_PipboyStatusData;
extern float fMaxAngleToConsiderForwardC_PipboyStatusData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatusData()
{
    fMaxAngleToConsiderForwardC_PipboyStatusData = DEG_15_PipboyStatusData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatusData

// @f4 0x142a93aa0  bspathfinding/MovementDefines.h:205
extern float DEG_1_PipboyStatusData;
extern float fSmallAngleS_PipboyStatusData;

void init_Movement_Constants_fSmallAngleS_PipboyStatusData()
{
    fSmallAngleS_PipboyStatusData = DEG_1_PipboyStatusData;
}

// @f4 0x142a93ac0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatusData {
extern float DEG_1_PipboyStatusData;
extern float fSmallAngleSpeedS_PipboyStatusData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyStatusData()
{
    fSmallAngleSpeedS_PipboyStatusData = DEG_1_PipboyStatusData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatusData

// @f4 0x142a93ae0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatusData {
extern float fBS2HkScaleSC_PipboyStatusData;
extern float vBS2HkScaleSC_PipboyStatusData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyStatusData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyStatusData;

void init_bhkConvert_vBS2HkScaleSC_PipboyStatusData()
{
	vBS2HkScaleSC_PipboyStatusData = fBS2HkScaleSC_PipboyStatusData;
	vBS2HkScaleSC_m128_f32_1_PipboyStatusData = fBS2HkScaleSC_PipboyStatusData;
	vBS2HkScaleSC_m128_f32_2_PipboyStatusData = fBS2HkScaleSC_PipboyStatusData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatusData

// @f4 0x142a93b10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatusData {
extern float fHk2BSScaleSC_PipboyStatusData;
extern float vHk2BSScaleSC_PipboyStatusData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyStatusData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyStatusData;

void init_bhkConvert_vHk2BSScaleSC_PipboyStatusData()
{
	vHk2BSScaleSC_PipboyStatusData = fHk2BSScaleSC_PipboyStatusData;
	vHk2BSScaleSC_m128_f32_1_PipboyStatusData = fHk2BSScaleSC_PipboyStatusData;
	vHk2BSScaleSC_m128_f32_2_PipboyStatusData = fHk2BSScaleSC_PipboyStatusData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatusData

// @f4 0x142bd4390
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

// @f4 0x142bd43f0
namespace ns_atexit_PipboyStatusData_IsDataUnavailableKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsDataUnavailableKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsDataUnavailableKeySC() { BSFixedString_dtor(&PipboyStatusData_IsDataUnavailableKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsDataUnavailableKeySC

// @f4 0x142bd4400
namespace ns_atexit_PipboyStatusData_IsInAnimationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInAnimationKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInAnimationKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInAnimationKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInAnimationKeySC

// @f4 0x142bd4410
namespace ns_atexit_PipboyStatusData_IsInAutoVanityKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInAutoVanityKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInAutoVanityKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInAutoVanityKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInAutoVanityKeySC

// @f4 0x142bd4420
namespace ns_atexit_PipboyStatusData_IsInVatsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInVatsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInVatsKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInVatsKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInVatsKeySC

// @f4 0x142bd4430
namespace ns_atexit_PipboyStatusData_IsInVatsPlaybackKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInVatsPlaybackKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInVatsPlaybackKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInVatsPlaybackKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInVatsPlaybackKeySC

// @f4 0x142bd4440
namespace ns_atexit_PipboyStatusData_IsLoadingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsLoadingKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsLoadingKeySC() { BSFixedString_dtor(&PipboyStatusData_IsLoadingKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsLoadingKeySC

// @f4 0x142bd4450
namespace ns_atexit_PipboyStatusData_IsMenuOpenKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsMenuOpenKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsMenuOpenKeySC() { BSFixedString_dtor(&PipboyStatusData_IsMenuOpenKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsMenuOpenKeySC

// @f4 0x142bd4460
namespace ns_atexit_PipboyStatusData_IsPipboyNotEquippedKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPipboyNotEquippedKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPipboyNotEquippedKeySC() { BSFixedString_dtor(&PipboyStatusData_IsPipboyNotEquippedKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsPipboyNotEquippedKeySC

// @f4 0x142bd4470
namespace ns_atexit_PipboyStatusData_IsPlayerDeadKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerDeadKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerDeadKeySC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerDeadKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsPlayerDeadKeySC

// @f4 0x142bd4480
namespace ns_atexit_PipboyStatusData_IsPlayerInDialogueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerInDialogueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerInDialogueKeySC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerInDialogueKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsPlayerInDialogueKeySC

// @f4 0x142bd4490
namespace ns_atexit_PipboyStatusData_IsPlayerMovementLockedSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerMovementLockedSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerMovementLockedSC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerMovementLockedSC); }
}   // namespace ns_atexit_PipboyStatusData_IsPlayerMovementLockedSC

// @f4 0x142bd44a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerPipboyLockedSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerPipboyLockedSC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerPipboyLockedSC); }

// @f4 0x142bd4500
namespace ns_atexit_PipboyStatusData_MinigameFormIdArrayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_MinigameFormIdArrayKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_MinigameFormIdArrayKeySC() { BSFixedString_dtor(&PipboyStatusData_MinigameFormIdArrayKeySC); }
}   // namespace ns_atexit_PipboyStatusData_MinigameFormIdArrayKeySC

// @f4 0x142bd4510
namespace ns_atexit_PipboyStatusData_PipboyEffectColorKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_PipboyEffectColorKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_PipboyEffectColorKeySC() { BSFixedString_dtor(&PipboyStatusData_PipboyEffectColorKeySC); }
}   // namespace ns_atexit_PipboyStatusData_PipboyEffectColorKeySC
