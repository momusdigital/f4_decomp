// Functions of shared/misc/BGSAnimAudioStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <cstdint>
#include <cstring>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/Part.h"
#include "shared/PointerPair.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TableEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/FixedString.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "BSSoundHandle.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/BSContainer.h"

// @f4 0x14016c090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimAudioStateManager_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAnimAudioStateManager_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_3917b636_operator_call

// @f4 0x14016c0e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimAudioStateManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimAudioStateManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimAudioStateManager_lambda_4b841932_operator_call

// @f4 0x14016c130  shared/misc/BGSAnimAudioStateManager.cpp:242
namespace ns_BGSAnimSoundStateManager_KillSDM {
extern "C" void BSSpinLock_Lock(long*, int);
extern "C" void BSTScatterTableBase_KillTable_lambda_ec90030d(uint8_t*, uint8_t*, int);

extern "C" long AnimSoundLock;
extern "C" long AnimSoundLock_uiLockCount;
extern "C" uint8_t AnimSoundMap_at_8[];

void BGSAnimSoundStateManager_KillSDM()
{
    BSSpinLock_Lock(&AnimSoundLock, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    BSTScatterTableBase_KillTable_lambda_ec90030d(AnimSoundMap_at_8, storagePtr, 0);
    long count = AnimSoundLock_uiLockCount;
    long remaining = count - 1;
    if (remaining == 0)
    {
        AnimSoundLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&AnimSoundLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&AnimSoundLock_uiLockCount);
    }
}
}   // namespace ns_BGSAnimSoundStateManager_KillSDM

// @f4 0x14016c190  shared/misc/BGSAnimAudioStateManager.cpp:248
namespace ns_BGSAnimSoundStateManager_Update {
extern bool AnimSoundMap_at_8[];
extern "C" void BSTScatterTableBase_ConditionalRemoveImpl_RefAnimSounds(__int64, __int64);

__forceinline void Help_1(__int64& v1001, __int64& v1002)
{
    __int64 v_lh0;
    v1001 = ((__int64)&v_lh0);
    v1002 = (__int64)((__int64)AnimSoundMap_at_8);
}

void BGSAnimSoundStateManager_Update(void)
{
    __int64 v1001;
    __int64 v1002;
    Help_1(v1001, v1002);
    BSTScatterTableBase_ConditionalRemoveImpl_RefAnimSounds((__int64)(v1002), (__int64)(v1001));
    return;
}
}   // namespace ns_BGSAnimSoundStateManager_Update

// @f4 0x14016c1b0  shared/misc/BGSAnimAudioStateManager.cpp:256
namespace ns_BGSAnimSoundStateManager_Revert {
extern "C" void BSSpinLock_Lock(long*, int);
extern "C" void BSTScatterTableBase_KillTable_lambda_ec90030d(uint8_t*, uint8_t*, int);

extern "C" long AnimSoundLock;
extern "C" long AnimSoundLock_uiLockCount;
extern "C" uint8_t AnimSoundMap_at_8[];

void BGSAnimSoundStateManager_Revert()
{
    BSSpinLock_Lock(&AnimSoundLock, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    BSTScatterTableBase_KillTable_lambda_ec90030d(AnimSoundMap_at_8, storagePtr, 0);
    long count = AnimSoundLock_uiLockCount;
    long remaining = count - 1;
    if (remaining == 0)
    {
        AnimSoundLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&AnimSoundLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&AnimSoundLock_uiLockCount);
    }
}
}   // namespace ns_BGSAnimSoundStateManager_Revert

// @f4 0x14016ca60  shared/misc/BGSAnimAudioStateManager.cpp:370
namespace ns_BGSAnimSoundStateManager_StartSavedSound {
struct Actor;
struct SceneObject;
struct ActorActionContext;


struct ActorDispatch
{
    void (*otherOperations[140])();
    SceneObject* (*getModel)(Actor* actor);
};

struct Actor
{
    const ActorDispatch* dispatch;
};

extern Actor* TESObjectREFR_pPlayerRefr;
Form* BGSAudio_GetSoundDescriptor_uint(uint32_t formId);
uint32_t BSFixedString_QLength(const FixedString* text);
SceneObject* BSUtilities_GetObjectByName(SceneObject* root, const FixedString* name,
                           bool includeRoot, bool searchChildren);
void PlayAnimSound(Actor* actor, ActorActionContext* context, const FixedString* name,
                   SceneObject* model, Form* form, bool isPlayer);

void BGSAnimSoundStateManager_StartSavedSound(Actor* arSourceRef, ActorActionContext* arSoundKey, const FixedString* arNodeName, uint32_t aDescriptorID)
{
    Form* form = BGSAudio_GetSoundDescriptor_uint(aDescriptorID);
    SceneObject* model = arSourceRef->dispatch->getModel(arSourceRef);
    if (BSFixedString_QLength(arNodeName) && model)
    {
        model = BSUtilities_GetObjectByName(model, arNodeName, true, true);
    }
    if (form && model)
    {
        PlayAnimSound(arSourceRef, arSoundKey, arNodeName, model, form, arSourceRef == TESObjectREFR_pPlayerRefr);
    }
}
}   // namespace ns_BGSAnimSoundStateManager_StartSavedSound

// @f4 0x14016cb20  shared/misc/BGSAnimAudioStateManager.cpp:386
namespace ns_BGSAnimSoundStateManager_QPlayTag {
// src: reasoned name

extern unsigned char PlayTagC[];

void* BGSAnimSoundStateManager_QPlayTag()
{
    return PlayTagC;
}
}   // namespace ns_BGSAnimSoundStateManager_QPlayTag

// @f4 0x14016cb30  shared/misc/BGSAnimAudioStateManager.cpp:393
namespace ns_BGSAnimSoundStateManager_QPlayAtTag {
// src: reasoned name

extern unsigned char PlayAtTagC[];

void* BGSAnimSoundStateManager_QPlayAtTag()
{
    return PlayAtTagC;
}
}   // namespace ns_BGSAnimSoundStateManager_QPlayAtTag

// @f4 0x14016cb40  shared/misc/BGSAnimAudioStateManager.cpp:400
namespace ns_BGSAnimSoundStateManager_QStopTag {
// src: reasoned name

extern unsigned char StopTagC[];

void* BGSAnimSoundStateManager_QStopTag()
{
    return StopTagC;
}
}   // namespace ns_BGSAnimSoundStateManager_QStopTag

// @f4 0x14016cb50  shared/misc/BGSAnimAudioStateManager.cpp:407
namespace ns_BGSAnimSoundStateManager_QReleaseTag {
struct SharedState;
extern SharedState ReleaseTagC;

SharedState* BGSAnimSoundStateManager_QReleaseTag()
{
    return &ReleaseTagC;
}
}   // namespace ns_BGSAnimSoundStateManager_QReleaseTag

// @f4 0x14016cb60  shared/misc/BGSAnimAudioStateManager.cpp:414
namespace ns_BGSAnimSoundStateManager_QReleaseAllTag {
// src: reasoned name

extern unsigned char ReleaseAllTagC[];

void* BGSAnimSoundStateManager_QReleaseAllTag()
{
    return ReleaseAllTagC;
}
}   // namespace ns_BGSAnimSoundStateManager_QReleaseAllTag

// @f4 0x14016cb70  shared/misc/BGSAnimAudioStateManager.cpp:424
namespace ns_BGSAnimSoundStateManager_IsAnimSoundTag {
extern "C" uint64_t ReleaseAllTagC;
extern "C" uint64_t PlayTagC;
extern "C" uint64_t PlayAtTagC;
extern "C" uint64_t StopTagC;
extern "C" uint64_t ReleaseTagC;

extern "C" uint8_t BGSAnimSoundStateManager_IsAnimSoundTag(uint64_t* arTag, uint32_t aPayloadLen)
{
    uint64_t value = *arTag;
    uint8_t isDefault = (value == ReleaseAllTagC);
    if (isDefault != 0 || aPayloadLen == 0) {
        return isDefault;
    }
    if (value == PlayTagC || value == PlayAtTagC || value == StopTagC || value == ReleaseTagC) {
        return 1;
    }
    return 0;
}
}   // namespace ns_BGSAnimSoundStateManager_IsAnimSoundTag

// @f4 0x14016cbc0  game/ai/AIProcess.h:1380
namespace ns_BGSAnimAudioStateManager_lambda_4b15148e_ctor {
void* BGSAnimAudioStateManager_lambda_4b15148e_ctor(void** self, void* _ArEquippedItemArray) { *self = _ArEquippedItemArray; return self; }
}   // namespace ns_BGSAnimAudioStateManager_lambda_4b15148e_ctor

// @f4 0x14016cbd0  game/ai/AIProcess.h:1380
namespace ns_BGSAnimAudioStateManager_lambda_4b15148e_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSAnimAudioStateManager_lambda_4b15148e_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_4b15148e_operator_call

// @f4 0x14016cc00  game/ai/AIProcess.h:1395
namespace ns_BGSAnimAudioStateManager_lambda_faef6b0b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSAnimAudioStateManager_lambda_faef6b0b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_faef6b0b_operator_call

// @f4 0x14016cc20  shared/misc/BGSAnimAudioStateManager.cpp:64
namespace ns_BGSAnimAudioStateManager_lambda_788da6c5_operator_call {
struct Context;
struct Arg;

// An item with a part at +0x04.  src: reasoned name
struct Item {
    uint32_t unknown000;
    Part part;
};

void BSSoundHandle_Release(Part* part, bool value);

// Turns the item's part on; always continues.
int BGSAnimAudioStateManager_lambda_788da6c5_operator_call(Context* context, Arg* arg, Item** arspEntry)
{
    BSSoundHandle_Release(&(*arspEntry)->part, true);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_788da6c5_operator_call

// @f4 0x14016cc50  shared/misc/BGSAnimAudioStateManager.cpp:64
namespace ns_BGSAnimAudioStateManager_lambda_788da6c5_helper_func_cdecl {
struct Context;

// An item with a part at +0x04.  src: reasoned name
struct Item {
    uint32_t unknown000;
    Part part;
};

void BSSoundHandle_Release(Part* part, bool value);

// Turns the item's part on; always continues.
int BGSAnimAudioStateManager_lambda_788da6c5_helper_func_cdecl(Context* context, Item** arspEntry)
{
    BSSoundHandle_Release(&(*arspEntry)->part, true);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_788da6c5_helper_func_cdecl

// @f4 0x14016d1f0  shared/misc/BGSAnimAudioStateManager.cpp:176
namespace ns_BGSAnimAudioStateManager_lambda_0761635c_helper_func_cdecl {
extern "C" void BGSAnimAudioStateManager_lambda_0761635c_operator_call(uint32_t param_rcx, uint32_t* param_rdx, void* param_r8, void* param_r9);

void BGSAnimAudioStateManager_lambda_0761635c_helper_func_cdecl(void* ahRef, void* arspSounds, void* arRemoveRef)
{
    uint32_t param_rcx_val = *(uint32_t*)ahRef;
    void* param_r9_val = arRemoveRef;
    uint32_t out_val = param_rcx_val;

    BGSAnimAudioStateManager_lambda_0761635c_operator_call(0, &out_val, arspSounds, param_r9_val);
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_0761635c_helper_func_cdecl

// @f4 0x14016d3e0  shared/misc/BGSAnimAudioStateManager.cpp:181
extern "C" void BSSpinLock_Lock(long*, int);
extern "C" void BSTScatterTableBase_KillTable_lambda_ec90030d(uint8_t*, uint8_t*, int);

extern "C" long AnimSoundLock;
extern "C" long AnimSoundLock_uiLockCount;
extern "C" uint8_t AnimSoundMap_at_8[];

void StopAllAnimSounds()
{
    BSSpinLock_Lock(&AnimSoundLock, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    BSTScatterTableBase_KillTable_lambda_ec90030d(AnimSoundMap_at_8, storagePtr, 0);
    long count = AnimSoundLock_uiLockCount;
    long remaining = count - 1;
    if (remaining == 0)
    {
        AnimSoundLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&AnimSoundLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&AnimSoundLock_uiLockCount);
    }
}

// @f4 0x14016d440  shared/misc/BGSAnimAudioStateManager.cpp:184
extern "C" {
    void RefAnimSounds_StopAllSounds(void* param);
}

int32_t BGSAnimAudioStateManager_lambda_ec90030d_operator_call(void* self, void* parameter0, void** arspSounds)
{
    RefAnimSounds_StopAllSounds(*arspSounds);
    return 1;
}

// @f4 0x14016d460  shared/misc/BGSAnimAudioStateManager.cpp:187
namespace ns_BGSAnimAudioStateManager_lambda_ec90030d_helper_func_cdecl {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void RefAnimSounds_StopAllSounds(unsigned __int64);

unsigned int BGSAnimAudioStateManager_lambda_ec90030d_helper_func_cdecl(void*, Arg1* arspSounds)
{
	RefAnimSounds_StopAllSounds(arspSounds->u0);
	return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_ec90030d_helper_func_cdecl

// @f4 0x14016d600  shared/misc/BGSAnimAudioStateManager.cpp:204
namespace ns_BGSAnimAudioStateManager_lambda_d652fd56_operator_call {
class TESBoundObject
{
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
	virtual void Unk4E();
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
	virtual void* Find(void* a_key);  // 2E8
};

// src: reasoned - search functor: stores the first non-null Find(key) result and stops there.
struct FindFirstFunctor
{
	uint32_t BGSAnimAudioStateManager_lambda_d652fd56_operator_call(TESBoundObject* const& a_target);

	void** result;  // 00
	void*  key;     // 08
};

uint32_t FindFirstFunctor::BGSAnimAudioStateManager_lambda_d652fd56_operator_call(TESBoundObject* const& arEquippedWeapon)
{
	*result = arEquippedWeapon->Find(key);
	return *result == 0;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_d652fd56_operator_call

// @f4 0x14016d650  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimAudioStateManager_lambda_88db3036_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAnimAudioStateManager_lambda_88db3036_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_88db3036_operator_call

// @f4 0x14016d6d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimAudioStateManager_lambda_572cdcc0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAnimAudioStateManager_lambda_572cdcc0_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_572cdcc0_operator_call

// @f4 0x14016d760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimAudioStateManager_lambda_89bfad0e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAnimAudioStateManager_lambda_89bfad0e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_89bfad0e_operator_call

// @f4 0x14016d780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimAudioStateManager_lambda_89bfad0e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAnimAudioStateManager_lambda_89bfad0e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_89bfad0e_helper_func_cdecl

// @f4 0x14016d7d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimAudioStateManager_lambda_c112a383_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimAudioStateManager_lambda_c112a383_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimAudioStateManager_lambda_c112a383_operator_call

// @f4 0x14016d820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimAudioStateManager_lambda_c112a383_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimAudioStateManager_lambda_c112a383_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimAudioStateManager_lambda_c112a383_helper_func_cdecl

// @f4 0x14016d8c0  game/ai/AIProcess.h:1441
namespace ns_BGSAnimAudioStateManager_lambda_886cb0b6_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_886cb0b6_operator_call

// @f4 0x14016d900  game/ai/AIProcess.h:1453
namespace ns_BGSAnimAudioStateManager_lambda_5d31bbd0_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSAnimAudioStateManager_lambda_5d31bbd0_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_5d31bbd0_operator_call

// @f4 0x14016d930  game/ai/AIProcess.h:1453
namespace ns_BGSAnimAudioStateManager_lambda_28440554_operator_call {
// The provider's virtual table block; slot 0x2e8 resolves a stored value.
// src: reasoned name
struct ProviderVTable {
    void* unknown[0x5d];
    void* (*Resolve)(void* self, void* argument);  // 0x2e8
};

// A provider object: its table pointer.
// src: reasoned name
struct Provider {
    ProviderVTable* vtable;  // 0x00
};

// The link target: the slot written by the resolve and the argument handed to it.
// src: reasoned name
struct LinkTarget {
    void** slot;      // 0x00
    void* argument;   // 0x08
};

// Resolves a value through the provider and stores it in the target slot.
// Tells whether the slot ended up empty.
// src: reasoned name
bool Link_Resolve(LinkTarget** self, Provider** arEquippedItem)
{
    LinkTarget* target = *self;
    Provider* provider = *arEquippedItem;
    *target->slot = provider->vtable->Resolve(provider, target->argument);
    return *target->slot == NULL;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_28440554_operator_call

// @f4 0x14016d990  game/ai/AIProcess.h:1441
namespace ns_BGSAnimAudioStateManager_lambda_41f87138_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSAnimAudioStateManager_lambda_41f87138_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_41f87138_operator_call

// @f4 0x14016d9f0  game/ai/AIProcess.h:1441
namespace ns_BGSAnimAudioStateManager_lambda_e7548c45_operator_call {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int BGSAnimAudioStateManager_lambda_e7548c45_operator_call(uint64_t *self,int64_t *arEquippedItem)
{
  uint64_t *value1;
  uint64_t value2;

  arEquippedItem = (int64_t *)*arEquippedItem;
  if (*(char *)((int64_t)arEquippedItem + 0x1a) == *(char *)*self) {
    value1 = *(uint64_t **)self[1];
    value2 = ((Callback2R)(*(uint64_t *)(*arEquippedItem + 0x2e8)))((uint64_t)(arEquippedItem), (uint64_t)(value1[1]));
    *(uint64_t *)*value1 = value2;
    return *(int64_t *)*value1 == 0;
  }
  return true;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_e7548c45_operator_call

// @f4 0x14016da90  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds {
extern "C" {
    void __fastcall BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* dst, const void* src);
    void __fastcall BSTScatterTableEntry_dtor_RefAnimSounds(void* entry);
}

struct RmEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    RmEntry* next;
};

struct OutFunctor {
    uint64_t* outVal;
};

struct RmTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry* sentinel;

    // Removes a matching key from the scatter table, copies out its value, and destroys the entry.
    // src: PC_PDB_2019 0x14016da90
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

bool RmTable::ConditionalRemoveAt(RmEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, OutFunctor& arFunctor) {
    bool removed = false;
    if (apTable) {
        RmEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            uint32_t k = arKey;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(arFunctor.outVal, &cur->val);
                    RmEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        BSTScatterTableEntry_dtor_RefAnimSounds(cur);
                    } else {
                        BSTScatterTableEntry_dtor_RefAnimSounds(cur);
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds

// @f4 0x14016dba0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

inline void HeapFree(void* a_ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(a_ptr, false);
}

// Reference-counted object holding a name; freed through the memory manager when the last reference goes.
struct AnimSoundEntry
{
    static void operator delete(void* a_ptr) { HeapFree(a_ptr); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
    uint32_t unk04;
    uint64_t unk08;
    BSFixedString name;
};

struct NamedRefPtr
{
    NamedRefPtr& operator=(const NamedRefPtr& a_rhs)
    {
        AnimSoundEntry* incoming = a_rhs.ptr;
        AnimSoundEntry* old = ptr;
        if (incoming != old) {
            if (incoming) {
                incoming->IncRef();
            }
            ptr = incoming;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    AnimSoundEntry* ptr;
};

// One slot of a scatter table keyed by BSFixedString.
struct NamedRefEntry
{
    BSFixedString key;
    NamedRefPtr value;
    NamedRefEntry* next;
};

void BSTScatterTableEntry_dtor_AnimSoundEntry(NamedRefEntry* a_entry);

struct NamedRefTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;
    NamedRefEntry* sentinel;
};

// Copies the removed value out of the table.
struct NamedRefCopyFunctor
{
    NamedRefPtr* result;

    void operator()(const NamedRefPtr& a_value) const
    {
        *result = a_value;
    }
};

// Removes the entry with the given key from its bucket chain, handing its value to the functor first.
bool BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(NamedRefTable* a_this, NamedRefEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, NamedRefCopyFunctor* arFunctor)
{
    bool result = false;
    if (apTable) {
        NamedRefEntry* entry = &apTable[auiHashValue & (a_this->capacity - 1)];
        if (entry->next) {
            NamedRefEntry* prev = 0;
            do {
                if (entry->key.data == arKey->data) {
                    (*arFunctor)(entry->value);
                    NamedRefEntry* next = entry->next;
                    result = true;
                    if (next == a_this->sentinel) {
                        if (prev) {
                            prev->next = a_this->sentinel;
                        }
                        BSTScatterTableEntry_dtor_AnimSoundEntry(entry);
                    } else {
                        BSTScatterTableEntry_dtor_AnimSoundEntry(entry);
                        memcpy_s(entry, sizeof(NamedRefEntry), next, sizeof(NamedRefEntry));
                        next->next = 0;
                    }
                    ++a_this->free;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!result && entry != a_this->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry

// @f4 0x14016def0  bscore/BSTScatterTable.h:1181
extern "C" {
uint32_t __fastcall BGSAnimAudioStateManager_lambda_0d39bfce_operator_call(void* visitor, void* key, void* val, bool* outErase);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
void* __fastcall BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* dst, const void* src);
void __fastcall BSTScatterTableEntry_dtor_AnimSoundEntry(void* obj);
}

struct IterEntry {
    uint64_t key;
    uint64_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x14016def0
    void VisitAndPrune(void* visitor);
};
void IterTable::VisitAndPrune(void* visitor) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    uint32_t st = 1;
    while (cur != end2) {
        if (st != 1) {
            break;
        }
        bool doErase = false;
        st = BGSAnimAudioStateManager_lambda_0d39bfce_operator_call(visitor, &cur->key, &cur->val, &doErase);
        if (doErase) {
            if (cur) {
                IterEntry* next = cur->next;
                if (next) {
                    IterEntry* toFree;
                    if (next == sentinel) {
                        uint32_t h;
                        BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                        IterEntry* bucket = &entries[h & (capacity - 1)];
                        if (bucket != cur) {
                            while (bucket->next != cur) { bucket = bucket->next; }
                            bucket->next = sentinel;
                        }
                        toFree = cur;
                        ++cur;
                    } else {
                        BSFixedString_operator_assign(&cur->key, &next->key);
                        BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(&cur->val, &next->val);
                        cur->next = next->next;
                        if (next < cur) { ++cur; }
                        toFree = next;
                    }
                    BSTScatterTableEntry_dtor_AnimSoundEntry(toFree);
                    ++freeCount;
                }
                bool go2 = true;
                while (go2) {
                    if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
                }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}

// @f4 0x14016e0a0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45 {
struct TESBoundObject
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void v78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void v82();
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
    virtual void* Resolve(void* arg);
    char pad[0x1a - 8];
    uint8_t cFormType;           // 0x1a
};

struct Slot
{
    void** out;             // 0x00
    void* arg;              // 0x08
};

struct Query
{
    uint8_t* kind;          // 0x00
    Slot** slot;  // 0x08
};

struct Entry
{
    TESBoundObject* obj;     // 0x00
    char pad08[0x20];
};

struct Array
{
    Entry* data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(Query* query);
};

int Array::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(Query* functor)
{
    int result = 1;
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        TESBoundObject* obj = it->obj;
        if (obj->cFormType == *functor->kind)
        {
            Slot* slot = *functor->slot;
            *slot->out = obj->Resolve(slot->arg);
            result = *slot->out == 0;
        }
        else
            result = 1;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45

// @f4 0x14016e160  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_28440554 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_28440554(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_28440554

// @f4 0x14016e210  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_d652fd56 {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_d652fd56

// @f4 0x14016e2b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_AnimSoundEntry {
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



// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace {
// The sound of one animation event.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AnimSoundEntry {
    uint32_t refCount;
    BSSoundHandle sound;
};
}

// A hash table: names to animation sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AnimSoundTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<AnimSoundEntry> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_788da6c5ea08fe4d0b93c55262e44eaf_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_AnimSoundEntry(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_788da6c5ea08fe4d0b93c55262e44eaf_: releases each sound (its type has no name in C++).
struct ReleaseSounds788da6c5 {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSTSmartPointer<AnimSoundEntry>& entry)
    {
        entry->sound.Release(true);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void AnimSoundTable::BSTScatterTableBase_ForEachImpl_AnimSoundEntry<ReleaseSounds788da6c5>(ReleaseSounds788da6c5& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_AnimSoundEntry

// @f4 0x14016e350  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager {
void BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager

// @f4 0x14016e3c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_2 {
struct SharedResource;

struct ResourcePointer
{
    SharedResource* resource;
};

struct ResourceEntry
{
    uint32_t key;
    ResourcePointer value;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t reserved00;
    uint32_t capacity;
    uint64_t reserved08;
    ResourceEntry* endOfChain;
};

ResourcePointer& BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(ResourcePointer* destination, const ResourcePointer& source);

inline ResourceEntry* FindResource(const ResourceTable* table, ResourceEntry* buckets,
                                   uint32_t hash, const uint32_t* key)
{
    ResourceEntry* found = 0;
    if (buckets)
    {
        ResourceEntry* entry = &buckets[(table->capacity - 1) & hash];
        if (entry && entry->next)
        {
            const uint32_t lookupKey = *key;
            do
            {
                if (entry->key == lookupKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != table->endOfChain);
        }
    }
    return found;
}

bool BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_2(const ResourceTable* table, ResourceEntry* apTable, uint32_t auiHashValue,
                  const uint32_t* aKey, ResourcePointer* aValue)
{
    ResourceEntry* entry = FindResource(table, apTable, auiHashValue, aKey);
    const bool found = entry != 0;
    if (found)
    {
        BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(aValue, entry->value);
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_2

// @f4 0x14016e430  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_RefAnimSounds {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern char BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry[];   // inner table functor: void(const BSFixedString&, const BSTSmartPointer<AnimSoundEntry>&)
void BSTScatterTableBase_KillTable_AnimSoundEntry(void* apTable, void* apFunctor, bool abFreeMemory);   // inner BSTScatterTableBase<BSFixedString, AnimSoundEntry...>::KillTable

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle { public: uint32_t iHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
};

struct BSTSmartPointerIntrusiveRefCount {
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->~T();
            GetMemoryManager().Deallocate(p, false);
        }
    }
    T* pObject;
};

namespace {
class RefAnimSounds {
public:
    ~RefAnimSounds() { BSTScatterTableBase_KillTable_AnimSoundEntry(&kSounds, BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry, true); }
    uint64_t unk00;
    char kSounds[0x28];          // 08 BSTHashMap<BSFixedString, BSTSmartPointer<AnimSoundEntry>>
    volatile long uiRefCount;    // 30
};
}

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> RefAnimSoundsPtr;

template <class K, class V>
struct BSTScatterTableDefaultKVStorage {
    K GetKey() const { return key; }
    K key;     // 00
    V value;   // 08
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry* pNext;   // 10
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E, uint32_t N> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class H, class A>
struct BSTScatterTableTraits {
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType EntryType;
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory);
    uint32_t unk00;
    uint32_t uiCapacity;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiFreeIndex;   // 0c
    const EntryType* pSentinel;   // 10
    uint64_t unk18;
    EntryType* pEntries;    // 20
};

typedef BSTScatterTableTraits<RefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefHandle>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage>, 8> > RefAnimSoundsTraits;
typedef void RefAnimSoundsFunctor(const RefHandle&, const RefAnimSoundsPtr&);

// src: PC_PDB_2019 0x14016e430
template <>
template <>
void BSTScatterTableBase<RefAnimSoundsTraits>::KillTable<RefAnimSoundsFunctor>(RefAnimSoundsFunctor& aFunctor, bool abFreeMemory) {
    if (pEntries) {
        EntryType* pEntry = pEntries;
        uint32_t uiCount = uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->GetKey(), pEntry->value);
                RefAnimSounds* pSounds = pEntry->value.pObject;
                pEntry->pNext = 0;
                RefAnimSoundsPtr::Release(pSounds);
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            void* pMemory = pEntries;
            GetMemoryManager().Deallocate(pMemory, false);
            uiCapacity = 0;
            pEntries = 0;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiFreeIndex = uiCapacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_RefAnimSounds

// @f4 0x14016e550  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_AnimSoundEntry {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Entry* entry = static_cast<Entry*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->unk08);
                    RefCounted* rbx = static_cast<RefCounted*>(entry->unk08);
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&rbx->refCount) == 0) {
                            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
                        }
                    }
                    BSFixedString_dtor(entry);
                }
                entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            void* block = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AnimSoundEntry

// @f4 0x14016e670  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_ec90030d {
// src: reasoned name from the reference count released by the table.
struct ReferencedFormTable;

// src: reasoned names from the occupied slots and their chain links.
struct FormTableEntry;

struct FormTableSlot {
    ReferencedFormTable* table;
    FormTableEntry* next;
};

struct FormTableEntry {
    uint32_t formID;
    FormTableSlot slot;
};

// src: reasoned names from the slot walk and the free-slot bookkeeping.
struct FormTable {
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormTableEntry* endOfChain;
    void* allocationContext;
    FormTableEntry* entries;
};

// src: reasoned names from the nested cleanup and atomic reference release.
struct ReferencedFormTable {
    uintptr_t owner;
    FormTable table;
    long refCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry;

void RefAnimSounds_StopAllSounds(ReferencedFormTable* table);
void BSTScatterTableBase_KillTable_AnimSoundEntry(FormTable* table, const void* endOfChain, bool releaseStorage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// src: reasoned name from clearing occupied slots and optionally freeing their storage.
void ClearFormTable(FormTable* table, const void* aFunctor, bool abFreeMemory)
{
    FormTableEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                FormTableSlot& slot = entry->slot;
                if (slot.next) {
                    RefAnimSounds_StopAllSounds(slot.table);
                    ReferencedFormTable* referencedTable = slot.table;
                    slot.next = nullptr;
                    if (referencedTable && _InterlockedDecrement(&referencedTable->refCount) == 0) {
                        BSTScatterTableBase_KillTable_AnimSoundEntry(&referencedTable->table, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry, true);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Instance_cbuffer.Deallocate(referencedTable, false);
                    }
                }
                ++entry;
            } while (remaining);
        }

        if (abFreeMemory) {
            FormTableEntry* entries = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(entries, false);
            table->capacity = 0;
            table->entries = nullptr;
        }
    } else {
        table->capacity = 0;
    }

    table->freeIndex = table->freeCount = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_ec90030d

// @f4 0x14016e790  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager {
struct RefAnimSounds {
    uint64_t unk00[6];
    volatile long refCount;
};

struct SmartPtr;
extern "C" {
void BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(SmartPtr* dst, const SmartPtr* src);
}

struct SmartPtr {
    RefAnimSounds* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RefAnimSounds(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14016e790
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RefAnimSounds(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager

// @f4 0x14016e920  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_2 {
struct BSFixedString;
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};

struct AnimSoundEntry {
    volatile long refCount;
    uint32_t hSound_iSoundID;
    uint64_t unk08;
    uint64_t NodeName;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSFixedString_dtor(uint64_t* m);
}

struct SmartPtr {
    AnimSoundEntry* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        AnimSoundEntry* old = ptr;
        AnimSoundEntry* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(&old->NodeName);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_AnimSoundEntry(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const SmartPtr* value);

struct ScatterEntry {
    BSFixedString key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AnimSoundEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14016e920
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimSoundEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_AnimSoundEntry(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_AnimSoundEntry(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_2

// @f4 0x14016eaf0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RefAnimSounds(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_RefAnimSounds(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager

// @f4 0x14016eb80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager_2 {
void BSTScatterTableBase_Rehash_AnimSoundEntry(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_AnimSoundEntry(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager_2

// @f4 0x14016eee0  bscore/bsautolock.h:104
namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSAnimAudioStateManager {
uint64_t BSSpinLock_Lock(uint64_t, uint32_t);

uint64_t BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSAnimAudioStateManager(uint64_t self, uint64_t apLock)
{
    *reinterpret_cast<uint64_t*>(self) = apLock;
    if (apLock == 0) {
        return self;
    }
    BSSpinLock_Lock(apLock, 0);
    return self;
}
}   // namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSAnimAudioStateManager

// @f4 0x14016f080  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_AnimSoundEntry {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_AnimSoundEntry(TargetObject* object, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(object, aKey);
    object->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_AnimSoundEntry

// @f4 0x14016f0e0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_AnimSoundEntry {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct AnimSoundEntry {
    volatile long refCount;
};

struct Result {
    BSFixedString str;
    AnimSoundEntry* ref;
    void* unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_AnimSoundEntry(Result* self, void* apNext, const void* aKey, AnimSoundEntry** aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    self->ref = *aValue;
    AnimSoundEntry* ref = *aValue;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_AnimSoundEntry

// @f4 0x14016f210  shared/misc/BGSAnimAudioStateManager.cpp:51
namespace ns_AnimSoundEntry_ctor {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();
    void* pData;
};


class BSSoundHandle
{
public:
    BSSoundHandle() throw() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

struct LocalAnimSoundEntry
{
    LocalAnimSoundEntry(const BGSSoundDescriptorForm* apSound, float aMaxDistSq, const BSFixedString& arNodeName, bool aActive, bool aIsLoop) throw();

    uint32_t uiCount;
    BSSoundHandle hSound;
    BSFixedString sNodeName;
    const BGSSoundDescriptorForm* pSound;
    float fMaxDistSq;
    bool bActive;
    bool bIsLoop;
};

// src: PC_PDB_2019 0x14016f210 (`anonymous namespace'::AnimSoundEntry::AnimSoundEntry)
LocalAnimSoundEntry::LocalAnimSoundEntry(const BGSSoundDescriptorForm* apSound, float aMaxDistSq, const BSFixedString& arNodeName, bool aActive, bool aIsLoop) throw()
    : uiCount(0), sNodeName(arNodeName), pSound(apSound), fMaxDistSq(aMaxDistSq), bActive(aActive), bIsLoop(aIsLoop)
{
}
}   // namespace ns_AnimSoundEntry_ctor

// @f4 0x14016f320  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_RefAnimSounds {
extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
};

struct Node {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void HandleDetail_AsKeyStorage_dtor_RefAnimSounds(Cls* self)
{
    Node* node = static_cast<Node*>(self->ptr08);
    if (node != nullptr) {
        if (_InterlockedDecrement(&node->refCount30) == 0) {
            BSTScatterTableBase_KillTable_AnimSoundEntry(node->unk08, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address, true);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RefAnimSounds

// @f4 0x14016f480  shared/misc/handletypes.h:144
namespace ns_BSTScatterTableDefaultKVStorage_dtor_RefAnimSounds {
extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
};

struct Node {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_RefAnimSounds(Cls* self)
{
    Node* node = static_cast<Node*>(self->ptr08);
    if (node != nullptr) {
        if (_InterlockedDecrement(&node->refCount30) == 0) {
            BSTScatterTableBase_KillTable_AnimSoundEntry(node->unk08, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address, true);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_RefAnimSounds

// @f4 0x14016f4f0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_AnimSoundEntry {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableDefaultKVStorage_dtor_AnimSoundEntry(void** self) {
    long* ref = static_cast<long*>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(ref) == 0) {
        BSFixedString_dtor(reinterpret_cast<uint8_t*>(ref) + 0x10);
        HeapFree(ref);
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_AnimSoundEntry

// @f4 0x14016f560  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_RefAnimSounds {
struct MemoryManager;
struct BucketEntry;
struct BucketValue;

struct BucketTable
{
    uint32_t entryCount;
    uint32_t bucketCount;
    void* allocator;
    BucketEntry* freeEntries;
    BucketEntry* endEntries;
    BucketEntry* entries;
};

struct RefAnimSounds
{
    void* allocator;
    BucketTable table;
    long references;
};

struct TableHandle
{
    void* allocator;
    RefAnimSounds* shared;
    BucketEntry* current;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry(BucketEntry* entry, BucketValue* value);
void BSTScatterTableBase_KillTable_AnimSoundEntry(BucketTable* table, void (*destroy)(BucketEntry*, BucketValue*), bool freeEntries);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableEntry_dtor_RefAnimSounds(TableHandle* handle)
{
    RefAnimSounds* shared = handle->shared;
    handle->current = 0;

    if (shared && _InterlockedDecrement(&shared->references) == 0)
    {
        BSTScatterTableBase_KillTable_AnimSoundEntry(&shared->table, BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_RefAnimSounds

// @f4 0x14016f5d0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_AnimSoundEntry {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint64_t unk10;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void BSTScatterTableEntry_dtor_AnimSoundEntry(Cls* self)
{
    RefCounted* rbx = static_cast<RefCounted*>(self->unk08);
    self->unk10 = 0;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_AnimSoundEntry

// @f4 0x14016f660  bscore/BSTScatterTable.h:753
namespace ns_BSTScatterTableKernel_dtor_RefAnimSounds {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_RefAnimSounds()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_RefAnimSounds

// @f4 0x14016f670  bscore/BSTScatterTable.h:753
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_AnimSoundEntry()
{
}

// @f4 0x14016f680  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTSmartPointer_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_dtor(RefCounted** self)
{
    RefCounted* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x14016f6e0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_dtor {
extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(void* self, void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
    uint32_t unk34;
};

extern "C" void BSTSmartPointer_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_dtor(void** self)
{
    RefCounted* obj = static_cast<RefCounted*>(*self);
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable_AnimSoundEntry(reinterpret_cast<uint8_t*>(obj) + 8, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address, 1);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
}
}   // namespace ns_BSTSmartPointer_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x14016f7b0  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_RefAnimSounds {
void BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(uint32_t*, uint32_t*);

void* BSTScatterTableEntry_operator_assign_RefAnimSounds(void* apArg1, void* aRhs)
{
    uint32_t value = *(uint32_t*)(aRhs);
    *(uint32_t*)(apArg1) = value;
    BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)aRhs + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)aRhs + 0x10);
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_RefAnimSounds

// @f4 0x14016f7f0  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_AnimSoundEntry {
extern "C" void BSFixedString_operator_assign(void* self);
extern "C" void BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* self, void* other);

extern "C" void* BSTScatterTableEntry_operator_assign_AnimSoundEntry(void* self, void* aRhs)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(aRhs);
    BSFixedString_operator_assign(self);
    BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_AnimSoundEntry

// @f4 0x14016f830  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(RefCounted** self, RefCounted** aRhs)
{
    RefCounted* incoming = *aRhs;
    RefCounted* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(current) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager

// @f4 0x14016f8b0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager_2 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted* BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager_2(RefCounted** self, RefCounted* apRhs)
{
    RefCounted* old = *self;
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        *self = apRhs;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(old) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return reinterpret_cast<RefCounted*>(self);
}
}   // namespace ns_BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager_2

// @f4 0x14016f920  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager {
extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address;

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls {
    void* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(Cls* self, void** aRhs)
{
    void* rax = *aRhs;
    void* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rdi)->refCount) == 0) {
                BSTScatterTableBase_KillTable_AnimSoundEntry(reinterpret_cast<uint8_t*>(rdi) + 8, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address, true);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager

// @f4 0x14016f9a0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager_2 {
extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address;

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls {
    RefCounted* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager_2(Cls* self, RefCounted* apRhs)
{
    RefCounted* old = self->ptr;
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        self->ptr = apRhs;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_KillTable_AnimSoundEntry(reinterpret_cast<uint8_t*>(old) + 8, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address, true);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager_2

// @f4 0x14016fb60  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_RefAnimSounds {
void BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_RefAnimSounds(void* apArg1, void* apArg2, void* arValue)
{
    BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(*(void**)apArg1, arValue);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_RefAnimSounds

// @f4 0x14016fb80  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_AnimSoundEntry {
void BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_AnimSoundEntry(void* apArg1, void* apArg2, void* arValue)
{
    BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(*(void**)apArg1, arValue);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_AnimSoundEntry

// @f4 0x14016fba0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RefAnimSounds {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableEntry_dtor_RefAnimSounds(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTScatterTableEntry_scalar_deleting_dtor_RefAnimSounds(void* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor_RefAnimSounds(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RefAnimSounds

// @f4 0x14016fc00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimSoundEntry {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableEntry_dtor_AnimSoundEntry(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTScatterTableEntry_scalar_deleting_dtor_AnimSoundEntry(void* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor_AnimSoundEntry(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimSoundEntry

// @f4 0x14016fc60
namespace ns_AnimSoundEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* AnimSoundEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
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
}   // namespace ns_AnimSoundEntry_scalar_deleting_dtor

// @f4 0x14016fcc0
namespace ns_RefAnimSounds_scalar_deleting_dtor {
extern "C" {
void BSTScatterTableBase_KillTable_AnimSoundEntry(void* p, const void* q, uint8_t flag);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
extern const uint8_t BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address[];
}

void* RefAnimSounds_scalar_deleting_dtor(void* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable_AnimSoundEntry(static_cast<uint8_t*>(self) + 8, BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address, 1);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_RefAnimSounds_scalar_deleting_dtor

// @f4 0x14016fd50  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_RefAnimSounds {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_RefAnimSounds(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_RefAnimSounds(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RefAnimSounds

// @f4 0x14016fda0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimSoundEntry {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_AnimSoundEntry(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_AnimSoundEntry(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimSoundEntry

// @f4 0x14016ff50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RefAnimSounds {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RefAnimSounds(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RefAnimSounds

// @f4 0x14016ff90  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_AnimSoundEntry {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AnimSoundEntry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_AnimSoundEntry

// @f4 0x1401700a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_3 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_3(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_3

// @f4 0x140170100  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_4 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_4(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAnimAudioStateManager_4

// @f4 0x140170160  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_RefAnimSounds {
// Looks up a key in a scatter table keyed by 32-bit values and copies its value out; false when the key is absent.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// The 8-byte value type (a private stand-in); BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager copies one into another.
struct Value
{
    unsigned char unknown000[8];
};
void BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(Value& target, const Value& source);

// BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        unsigned char unknown004[4];
        Value value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_RefAnimSounds(const uint32_t& key, Value& value);

    unsigned char unknown000[4];
    uint32_t capacity;
    unsigned char unknown008[8];
    Entry* sentinel;
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_RefAnimSounds(const uint32_t& aKey, Value& aValue)
{
    uint32_t hash = HashKey(aKey);
    Entry* found = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(aValue, found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RefAnimSounds

// @f4 0x140170200  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_AnimSoundEntry {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_AnimSoundEntry(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_AnimSoundEntry

// @f4 0x1401702a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_RefAnimSounds {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_RefAnimSounds(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_RefAnimSounds(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RefAnimSounds

// @f4 0x140170300  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_AnimSoundEntry {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_AnimSoundEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_AnimSoundEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AnimSoundEntry

// @f4 0x140170480  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_RefAnimSounds {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_RefAnimSounds()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RefAnimSounds

// @f4 0x140170490  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry

// @f4 0x140170560  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_RefAnimSounds {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_RefAnimSounds(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_3(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RefAnimSounds
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140170670  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_AnimSoundEntry {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_AnimSoundEntry(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AnimSoundEntry
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140170780  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_AnimSoundEntry_Release {
struct BSFixedString
{
    void* pData;
};

struct AnimSoundEntry
{
    long uiRefCount;
    uint64_t unidentified08;
    BSFixedString NodeName;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(BSFixedString* payload);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

void BSTSmartPointerIntrusiveRefCount_AnimSoundEntry_Release(AnimSoundEntry* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSFixedString_dtor(&apPtr->NodeName);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_AnimSoundEntry_Release

// @f4 0x1401707d0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_RefAnimSounds_Release {
extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(void* self, void* a, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefAnimSounds {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_RefAnimSounds_Release(RefAnimSounds* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        BSTScatterTableBase_KillTable_AnimSoundEntry(&apPtr->unk08, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry_address, true);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_RefAnimSounds_Release

// @f4 0x140170830  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_RefAnimSounds {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct FormScatterTable
{
    void* BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(void* entries, uint32_t hash, const uint32_t& key, void** value);
    void* Insert(const uint32_t& key, void* value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        void* item = value;
        return BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(entries, hash, key, &item);
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t grow;
    void* sentinel;
    void* unk18;
    void* entries;
};

struct FormScatterMap
{
    void* InsertForm(const uint32_t& key, void* value);

    void* vtable;
    FormScatterTable table;
};

// src: reasoned name (hashes the key and inserts the value into the scatter table)
void* FormScatterMap::InsertForm(const uint32_t& aKey, void* aValue)
{
    return table.Insert(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_RefAnimSounds

// @f4 0x140170890  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_AnimSoundEntry {
// BSTHashMapBase_RemoveAt_AnimSoundEntry: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_AnimSoundEntry(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_AnimSoundEntry(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_AnimSoundEntry

// @f4 0x1401708f0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_RefAnimSounds {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_RefAnimSounds(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_RefAnimSounds

// @f4 0x140170920  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_AnimSoundEntry {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_AnimSoundEntry(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_AnimSoundEntry

// @f4 0x140170950  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSAnimAudioStateManager {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefAnimSounds>, ...>
struct ScatterEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    ScatterEntry* pNext;   // +0x10
};

// BSTScatterTableBase for animation-sound references
struct ScatterTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    ScatterEntry* pTerminator;         // +0x10
    unsigned char gap18;
    ScatterEntry* pTable;              // +0x20
};

// Iterator of the same table
struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

static bool IsEmpty(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* destination, const void* source);
extern "C" void BSTScatterTableEntry_dtor_RefAnimSounds(ScatterEntry* entry);

// BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x140170950
ScatterIterator* BSTScatterTableBase_RemoveAtImpl_BGSAnimAudioStateManager(ScatterTable* table, ScatterIterator* result, const ScatterIterator* aWhere)
{
    ScatterEntry* pCurr = aWhere->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                BSCRC32_GenerateCRC_2(&aiCRC, pCurr->Key, 0);
                ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* predecessor = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;

                BSTSmartPointer_operator_assign_RefAnimSounds_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            BSTScatterTableEntry_dtor_RefAnimSounds(pNext);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, aWhere->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = aWhere->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSAnimAudioStateManager

// @f4 0x140170a40  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSAnimAudioStateManager_2 {
struct MapEntry;
struct MapValue;

// Hash map keyed by a 32-bit id (BSTHashMap-style); only the entry table pointer is named.
struct IdMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, int seed);
void BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(IdMap* map, MapEntry* entries, uint32_t hash, const uint32_t* key, MapValue** value);

// Inserts value under key: hashes the key, then hands both to the map's insert.
void BSTScatterTableBase_RemoveAtImpl_BGSAnimAudioStateManager_2(IdMap* map, const uint32_t* aKey, MapValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    MapValue* entryValue = value;
    BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(map, map->entries, hash, aKey, &entryValue);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSAnimAudioStateManager_2

// @f4 0x140170aa0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager {
struct BSFixedString {
    const char* pData;
};

struct EntryValue;
struct EntryReference {
    EntryValue* pointer;
};

struct TableEntry {
    BSFixedString key;
    EntryReference value;
    TableEntry* next;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uintptr_t value, uint32_t seed);
extern void BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);
extern void BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(EntryReference* destination, const EntryReference* source);
extern void BSTScatterTableEntry_dtor_AnimSoundEntry(TableEntry* entry);

struct TableIterator {
    TableEntry* current;
    TableEntry* end;

    TableIterator(TableEntry* entry, TableEntry* limit) : current(entry), end(limit) {}

    void SkipEmpty() {
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }
};

struct ResourceTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* endOfChain;
    void* allocator;
    TableEntry* entries;

    TableIterator BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager(const TableIterator& position);
};

TableIterator ResourceTable::BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager(const TableIterator& aWhere) {
    TableEntry* current = aWhere.current;
    if (current) {
        TableEntry* removed = current->next;
        if (removed) {
            if (removed == endOfChain) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uintptr_t>(current->key.pData), 0);
                TableEntry* first = entries + ((capacity - 1) & hash);
                if (first != current) {
                    TableEntry* previous = first;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = endOfChain;
                }
                removed = current;
                ++current;
            } else {
                BSFixedString_operator_assign(&current->key, &removed->key);
                BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(&current->value, &removed->value);
                current->next = removed->next;
                if (removed < current)
                    ++current;
            }
            BSTScatterTableEntry_dtor_AnimSoundEntry(removed);
            ++freeCount;
        }

        TableIterator next(current, aWhere.end);
        next.SkipEmpty();
        current = next.current;
    }
    return TableIterator(current, aWhere.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager

// @f4 0x140170ba0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager_2 {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* const& value);
    bool BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager_2(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager_2(const uint64_t& aKey, MapValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    MapValue* inserted = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(entries, hash, aKey, inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager_2

// @f4 0x140170c20  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager {
extern "C" {
    void BSFixedString_operator_assign(void* param);
    void BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager(void* param, void* aRhs) {
    BSFixedString_operator_assign(param);
    BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager((uint8_t*)param + 8, (uint8_t*)aRhs + 8);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager

// @f4 0x140170c50  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager_2 {
extern "C" {
    void BSFixedString_operator_assign(void* param);
    void BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager_2(void* self, void* aKey, void* aValue) {
    void* rbx = self;
    void* rdi = aValue;

    BSFixedString_operator_assign(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_operator_assign_AnimSoundEntry_BSTSmartPointerIntrusiveRefCount_BGSAnimAudioStateManager(arg_rcx, arg_rdx);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_AnimSoundEntry_BGSAnimAudioStateManager_2

// @f4 0x140170ca0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_3 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RefAnimSounds(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_3(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RefAnimSounds(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_3

// @f4 0x140170df0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_4 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_AnimSoundEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_4(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimSoundEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_4

// @f4 0x140170f40  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RefAnimSounds(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager_3(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RefAnimSounds(map);
    }
}

// @f4 0x140170fd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_AnimSoundEntry(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSAnimAudioStateManager_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_AnimSoundEntry(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimAudioStateManager_4

// @f4 0x1401710c0  shared/misc/BGSAnimAudioStateManager.cpp:62
namespace ns_RefAnimSounds_StopAllSounds {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// The game's RefAnimSounds is in an anonymous namespace, which cannot be named in a matching symbol.
namespace AnimAudio
{
    // src: reasoned names (a sound handle after a 4-byte id)
    struct AnimSound
    {
        unsigned int uiEventID;
        BSSoundHandle kHandle;
    };

    class RefAnimSounds
    {
    public:
        // RefAnimSounds::StopAllSounds
        void StopAllSounds();

        BSTHashMap<unsigned int, AnimSound*, BSTDefaultScatterTable> kSounds;
    };

    // src: PC_PDB_2019 0x1401710c0
    void RefAnimSounds::StopAllSounds()
    {
        for (BSTHashMap<unsigned int, AnimSound*, BSTDefaultScatterTable>::const_iterator it = kSounds.begin(), itEnd = kSounds.end(); it != itEnd; ++it)
            it->kValue->kHandle.Release(true);
    }
}
}   // namespace ns_RefAnimSounds_StopAllSounds

// @f4 0x1429ad0f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimAudioStateManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimAudioStateManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimAudioStateManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimAudioStateManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimAudioStateManager

// @f4 0x1429ad120  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAnimAudioStateManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ad130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager

// @f4 0x1429ad140  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager

// @f4 0x1429ad150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager

// @f4 0x1429ad160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager

// @f4 0x1429ad170  shared/misc/BGSAnimAudioStateManager.cpp:73
namespace ns_init_AnimSoundLock {
extern uint32_t AnimSoundLock_uiLockCount;

void init_AnimSoundLock()
{
    AnimSoundLock_uiLockCount = 0;
}
}   // namespace ns_init_AnimSoundLock

// @f4 0x1429ad180  shared/misc/BGSAnimAudioStateManager.cpp:72
namespace ns_init_AnimSoundMap {
void atexit_AnimSoundMap();
void atexit_atonexit(void (*callback)());

void init_AnimSoundMap() { atexit_atonexit(atexit_AnimSoundMap); }
}   // namespace ns_init_AnimSoundMap

// @f4 0x1429ad190  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSAnimAudioStateManager {
extern float DEG_1_BGSAnimAudioStateManager;
extern float DEG_15_BGSAnimAudioStateManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSAnimAudioStateManager()
{
    DEG_15_BGSAnimAudioStateManager = DEG_1_BGSAnimAudioStateManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSAnimAudioStateManager

// @f4 0x1429ad1b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSAnimAudioStateManager {
extern float DEG_TO_RAD_BGSAnimAudioStateManager;
extern float DEG_1_BGSAnimAudioStateManager;

void init_DEG_1_BGSAnimAudioStateManager()
{
    DEG_1_BGSAnimAudioStateManager = DEG_TO_RAD_BGSAnimAudioStateManager;
}
}   // namespace ns_init_DEG_1_BGSAnimAudioStateManager

// @f4 0x1429ad1d0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimAudioStateManager {
extern unsigned char EmptyIdentifierSC_BGSAnimAudioStateManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimAudioStateManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAnimAudioStateManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimAudioStateManager

// @f4 0x1429ad1e0  shared/misc/BGSAnimAudioStateManager.cpp:76
namespace ns_init_PlayAtTagC {
struct BSFixedString;
extern BSFixedString PlayAtTagC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PlayAtTagC();
int atexit_atonexit(void (*function)());

// Builds the global "SoundPlayAt" string and schedules its release.  src: STRING "SoundPlayAt"
int init_PlayAtTagC()
{
    BSFixedString_ctor_char(&PlayAtTagC, "SoundPlayAt");
    return atexit_atonexit(atexit_PlayAtTagC);
}
}   // namespace ns_init_PlayAtTagC

// @f4 0x1429ad210  shared/misc/BGSAnimAudioStateManager.cpp:75
namespace ns_init_PlayTagC {
struct BSFixedString;
extern BSFixedString PlayTagC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PlayTagC();
int atexit_atonexit(void (*function)());

// Builds the global "SoundPlay" string and schedules its release.  src: STRING "SoundPlay"
int init_PlayTagC()
{
    BSFixedString_ctor_char(&PlayTagC, "SoundPlay");
    return atexit_atonexit(atexit_PlayTagC);
}
}   // namespace ns_init_PlayTagC

// @f4 0x1429ad240  shared/misc/BGSAnimAudioStateManager.cpp:79
namespace ns_init_ReleaseAllTagC {
struct BSFixedString;
extern BSFixedString ReleaseAllTagC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ReleaseAllTagC();
int atexit_atonexit(void (*function)());

// Builds the global "SoundAnimationEnd" string and schedules its release.  src: STRING "SoundAnimationEnd"
int init_ReleaseAllTagC()
{
    BSFixedString_ctor_char(&ReleaseAllTagC, "SoundAnimationEnd");
    return atexit_atonexit(atexit_ReleaseAllTagC);
}
}   // namespace ns_init_ReleaseAllTagC

// @f4 0x1429ad270  shared/misc/BGSAnimAudioStateManager.cpp:78
struct BSFixedString;
extern BSFixedString ReleaseTagC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ReleaseTagC();
int atexit_atonexit(void (*function)());

// Builds the global "SoundRelease" string and schedules its release.  src: STRING "SoundRelease"
int init_ReleaseTagC()
{
    BSFixedString_ctor_char(&ReleaseTagC, "SoundRelease");
    return atexit_atonexit(atexit_ReleaseTagC);
}

// @f4 0x1429ad2a0  shared/misc/BGSAnimAudioStateManager.cpp:77
namespace ns_init_StopTagC {
struct BSFixedString;
extern BSFixedString StopTagC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_StopTagC();
int atexit_atonexit(void (*function)());

// Builds the global "SoundStop" string and schedules its release.  src: STRING "SoundStop"
int init_StopTagC()
{
    BSFixedString_ctor_char(&StopTagC, "SoundStop");
    return atexit_atonexit(atexit_StopTagC);
}
}   // namespace ns_init_StopTagC

// @f4 0x1429ad2d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAnimAudioStateManager {
extern float fHk2BSScaleSC_BGSAnimAudioStateManager;
extern float fBS2HkScaleSC_BGSAnimAudioStateManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSAnimAudioStateManager()
{
    fBS2HkScaleSC_BGSAnimAudioStateManager = 1.0f / fHk2BSScaleSC_BGSAnimAudioStateManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAnimAudioStateManager

// @f4 0x1429ad2f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimAudioStateManager {
extern float DEG_15_BGSAnimAudioStateManager;
extern float fMaxAngleToConsiderForwardC_BGSAnimAudioStateManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimAudioStateManager()
{
    fMaxAngleToConsiderForwardC_BGSAnimAudioStateManager = DEG_15_BGSAnimAudioStateManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimAudioStateManager

// @f4 0x1429ad310  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimAudioStateManager {
extern float DEG_15_BGSAnimAudioStateManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimAudioStateManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimAudioStateManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimAudioStateManager = DEG_15_BGSAnimAudioStateManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimAudioStateManager

// @f4 0x1429ad330  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSAnimAudioStateManager {
extern float DEG_1_BGSAnimAudioStateManager;
extern float fSmallAngleS_BGSAnimAudioStateManager;

void init_Movement_Constants_fSmallAngleS_BGSAnimAudioStateManager()
{
    fSmallAngleS_BGSAnimAudioStateManager = DEG_1_BGSAnimAudioStateManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSAnimAudioStateManager

// @f4 0x1429ad350  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAnimAudioStateManager {
extern float DEG_1_BGSAnimAudioStateManager;
extern float fSmallAngleSpeedS_BGSAnimAudioStateManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAnimAudioStateManager()
{
    fSmallAngleSpeedS_BGSAnimAudioStateManager = DEG_1_BGSAnimAudioStateManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAnimAudioStateManager

// @f4 0x1429ad370  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAnimAudioStateManager {
extern "C" float fBS2HkScaleSC_BGSAnimAudioStateManager;
extern "C" float vBS2HkScaleSC_BGSAnimAudioStateManager;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSAnimAudioStateManager;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSAnimAudioStateManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSAnimAudioStateManager()
{
    float v = fBS2HkScaleSC_BGSAnimAudioStateManager;
    vBS2HkScaleSC_BGSAnimAudioStateManager = v;
    vBS2HkScaleSC_m128_f32_1_BGSAnimAudioStateManager = v;
    vBS2HkScaleSC_m128_f32_2_BGSAnimAudioStateManager = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAnimAudioStateManager

// @f4 0x1429ad3a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAnimAudioStateManager {
extern "C" float fHk2BSScaleSC_BGSAnimAudioStateManager;
extern "C" float vHk2BSScaleSC_BGSAnimAudioStateManager;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSAnimAudioStateManager;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSAnimAudioStateManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSAnimAudioStateManager()
{
    float v = fHk2BSScaleSC_BGSAnimAudioStateManager;
    vHk2BSScaleSC_BGSAnimAudioStateManager = v;
    vHk2BSScaleSC_m128_f32_1_BGSAnimAudioStateManager = v;
    vHk2BSScaleSC_m128_f32_2_BGSAnimAudioStateManager = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAnimAudioStateManager

// @f4 0x142b585c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimAudioStateManager {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimAudioStateManager

// @f4 0x142b58620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimAudioStateManager

// @f4 0x142b58630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimAudioStateManager

// @f4 0x142b58640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimAudioStateManager

// @f4 0x142b58650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimAudioStateManager

// @f4 0x142b58660
namespace ns_atexit_AnimSoundMap {
extern unsigned char AnimSoundMap_at_8[];
void BSTScatterTableBase_KillTable_BSPointerHandle_RefAnimSounds(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_RefAnimSounds(void*);
void BSTScatterTableKernel_NoOpFunctor_RefAnimSounds();

void atexit_AnimSoundMap()
{
    BSTScatterTableBase_KillTable_BSPointerHandle_RefAnimSounds(AnimSoundMap_at_8, BSTScatterTableKernel_NoOpFunctor_RefAnimSounds, 1);
    BSTScatterTableKernel_dtor_RefAnimSounds(AnimSoundMap_at_8);
}
}   // namespace ns_atexit_AnimSoundMap

// @f4 0x142b58690
namespace ns_atexit_PlayAtTagC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayAtTagC;
void BSFixedString_dtor(void *object);

void atexit_PlayAtTagC() { BSFixedString_dtor(&PlayAtTagC); }
}   // namespace ns_atexit_PlayAtTagC

// @f4 0x142b586a0
namespace ns_atexit_PlayTagC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayTagC;
void BSFixedString_dtor(void *object);

void atexit_PlayTagC() { BSFixedString_dtor(&PlayTagC); }
}   // namespace ns_atexit_PlayTagC

// @f4 0x142b586b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReleaseAllTagC;
void BSFixedString_dtor(void *object);

void atexit_ReleaseAllTagC() { BSFixedString_dtor(&ReleaseAllTagC); }

// @f4 0x142b586c0
namespace ns_atexit_ReleaseTagC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReleaseTagC;
void BSFixedString_dtor(void *object);

void atexit_ReleaseTagC() { BSFixedString_dtor(&ReleaseTagC); }
}   // namespace ns_atexit_ReleaseTagC

// @f4 0x142b586d0
namespace ns_atexit_StopTagC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StopTagC;
void BSFixedString_dtor(void *object);

void atexit_StopTagC() { BSFixedString_dtor(&StopTagC); }
}   // namespace ns_atexit_StopTagC
